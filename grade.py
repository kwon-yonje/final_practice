#!/usr/bin/env python3
"""고프실 기말 대비 자동채점기

사용법
  python3 grade.py          # 예제 1, 2, 3 전부
  python3 grade.py 2        # 예제 2만
  python3 grade.py 1 3 -v   # 실패 항목의 컴파일 에러 / 메모리 오류 원문까지 보기
"""
import os
import re
import subprocess
import sys
import difflib
import tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.abspath(__file__))
TITLES = {
    1: "timeOfDayPtr — 포인터 멤버 1개 + 특수 멤버함수 5개 + 스마트 포인터",
    2: "player / playerArray — 스트림 매개변수 + 동적 배열 + vector",
    3: "playlist — 단일 객체 포인터 + 동적 배열 포인터를 함께",
}
HEADERS = {1: ["timeOfDayPtr.h"], 2: ["player.h", "playerArray.h"], 3: ["playlist.h"]}
PREFER = {1: ["timeOfDayPtr.h", "main.cpp"], 2: ["playerArray.h", "player.h", "main.cpp"], 3: ["playlist.h", "main.cpp"]}
CXX = os.environ.get("CXX", "g++")
FLAGS = ["-std=c++17", "-g", "-O0", "-fsanitize=address,undefined", "-fno-omit-frame-pointer"]

USE_COLOR = sys.stdout.isatty()
def c(code, s):
    return f"\033[{code}m{s}\033[0m" if USE_COLOR else s
OK, NG = c("32", "통과"), c("31", "실패")

MEM_RULES = [
    (r"alloc-dealloc-mismatch \(operator new \[\] vs operator delete\)",
     "new[] 로 만든 배열을 delete 로 해제함 → delete[] 를 써야 함"),
    (r"alloc-dealloc-mismatch \(operator new vs operator delete \[\]\)",
     "new 로 만든 객체 하나를 delete[] 로 해제함 → delete 를 써야 함"),
    (r"not malloc\(\)-ed[\s\S]*operator new\[\]",
     "new[] 로 만든 배열을 delete 로 해제함 → delete[] 를 써야 함"),
    (r"not malloc\(\)-ed",
     "new 로 만들지 않은 주소를 해제함 → delete / delete[] 짝, 초기화 안 된 포인터 확인"),
    (r"attempting double-free",
     "같은 메모리를 두 번 해제함 → 얕은 복사를 했거나, 이동 후 원본 포인터를 nullptr로 안 바꿈"),
    (r"heap-use-after-free",
     "이미 해제한 메모리를 사용함 → 자기할당 검사(this != &x) 누락, 또는 delete 후 그 메모리를 다시 읽음"),
    (r"heap-buffer-overflow",
     "배열 범위를 벗어나 접근함 → for 범위, resize의 복사 개수(i < n && i < newN) 확인"),
    (r"detected memory leaks",
     "메모리 누수 → 소멸자 또는 할당연산자에서 기존 메모리를 해제하지 않음"),
    (r"SEGV|stack-overflow|bad_alloc|requested allocation size",
     "잘못된 주소 접근 → nullptr 검사, 이동 후 원본 정리(nullptr·0), 멤버 선언 순서(int n이 먼저) 확인"),
    (r"runtime error:",
     "정의되지 않은 동작 (UB) 발생"),
]


def strip_comments(src):
    src = re.sub(r"/\*.*?\*/", "", src, flags=re.S)
    return re.sub(r"//[^\n]*", "", src)


def first_error(text):
    for line in text.splitlines():
        if "error" in line:
            line = re.sub(r"^[^:]*/", "", line)  # 경로 줄이기
            return line.strip()[:220]
    lines = [l for l in text.splitlines() if l.strip()]
    return (lines[0][:220] if lines else "알 수 없는 오류")


def mem_problem(stderr, prefer=()):
    for pat, msg in MEM_RULES:
        if re.search(pat, stderr):
            where = ""
            locs = re.findall(r"#\d+ 0x[0-9a-f]+ in .*?((?:tests/)?ex\d/[\w.]+\.(?:h|cpp):\d+)", stderr)
            mine = [l for l in locs if not l.startswith("tests/")]
            for f in prefer:
                pick = [l for l in mine if "/" + f + ":" in l]
                if pick:
                    mine = pick
                    break
            if mine or locs:
                where = f"  [{(mine or locs)[0]}]"
            if pat == r"runtime error:":
                rm = re.search(r"runtime error: ([^\n]+)", stderr)
                msg += ": " + (rm.group(1)[:150] if rm else "")
            return msg + where
    return None


def run(cmd, timeout=20, env=None):
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, env=env,
                           errors="replace")
        return p.returncode, p.stdout, p.stderr
    except subprocess.TimeoutExpired:
        return None, "", "시간 초과 (무한 루프?)"


def asan_env(leaks=True):
    env = dict(os.environ)
    env["ASAN_OPTIONS"] = f"detect_leaks={1 if leaks else 0}:alloc_dealloc_mismatch=1:abort_on_error=0"
    env["UBSAN_OPTIONS"] = "print_stacktrace=1"
    return env


def exec_with_asan(exe):
    code, out, err = run([exe], env=asan_env(True))
    if "LeakSanitizer has encountered a fatal error" in err or "LeakSanitizer does not work" in err:
        code, out, err = run([exe], env=asan_env(False))  # 누수 검사를 못 하는 환경
    return code, out, err


def parse_meta(path):
    meta = {"name": os.path.basename(path), "hint": "", "exit": 0, "out": None}
    with open(path, encoding="utf-8") as f:
        for line in f:
            if not line.startswith("//"):
                break
            if line.startswith("// 항목:"):
                meta["name"] = line.split(":", 1)[1].strip()
            elif line.startswith("// 힌트:"):
                meta["hint"] = line.split(":", 1)[1].strip()
            elif line.startswith("// 기대종료:"):
                meta["exit"] = int(line.split(":", 1)[1])
            elif line.startswith("// 기대출력:"):
                meta["out"] = line.split(":", 1)[1].strip()
    return meta


def grade_test(src_dir, test_path, build, prefer=()):
    meta = parse_meta(test_path)
    exe = os.path.join(build, os.path.basename(test_path)[:-4])
    code, _, err = run([CXX, *FLAGS, "-I", src_dir, "-I", os.path.join(ROOT, "tests"), test_path, "-o", exe], timeout=90)
    if code != 0:
        return meta, False, "컴파일 실패: " + first_error(err), err
    code, out, err = exec_with_asan(exe)
    mp = mem_problem(err, prefer)
    if mp:
        return meta, False, "메모리 오류: " + mp, err
    if code is None:
        return meta, False, err, err
    fm = re.search(r"FAIL: ([^\n]*)", err)
    if fm:
        return meta, False, fm.group(1), err
    if meta["exit"]:
        if code == meta["exit"] and (meta["out"] is None or meta["out"] in out):
            return meta, True, "", ""
        return meta, False, f"종료코드 {code}, 출력 {out.strip()[:80]!r} (기대: 종료코드 {meta['exit']}, {meta['out']!r} 출력)", err
    if code == 0 and "PASS" in err:
        return meta, True, "", ""
    return meta, False, f"비정상 종료 (종료코드 {code})", err


def grade_main(src_dir, n, build, prefer=()):
    name = "main.cpp 컴파일 · 실행 결과가 기대 출력과 같음 · 메모리 오류 없음"
    exp_path = os.path.join(ROOT, "tests", f"ex{n}", "expected.txt")
    expected = open(exp_path, encoding="utf-8").read()
    exp_exit = 1 if n == 2 else 0
    exe = os.path.join(build, "main")
    code, _, err = run([CXX, *FLAGS, "-I", src_dir, os.path.join(src_dir, "main.cpp"), "-o", exe], timeout=90)
    if code != 0:
        return {"name": name, "hint": ""}, False, "컴파일 실패: " + first_error(err), err
    code, out, err = exec_with_asan(exe)
    mp = mem_problem(err, prefer)
    if mp:
        return {"name": name, "hint": ""}, False, "메모리 오류: " + mp, err
    norm = lambda s: [l.rstrip() for l in s.rstrip().splitlines()]
    a, e = norm(out), norm(expected)
    if a != e:
        diff = list(difflib.unified_diff(e, a, "기대 출력", "내 출력", lineterm="", n=1))
        shown = "\n".join(diff[:40]) + ("\n   ..." if len(diff) > 40 else "")
        return {"name": name, "hint": ""}, False, "출력이 다름 (- 기대 / + 내 출력)\n" + shown, ""
    if code != exp_exit:
        return {"name": name, "hint": ""}, False, f"종료코드 {code} (기대 {exp_exit})", err
    return {"name": name, "hint": ""}, True, "", ""


def static_checks(src_dir, n):
    res = []
    bad, empty = [], []
    for h in HEADERS[n]:
        p = os.path.join(src_dir, h)
        src = strip_comments(open(p, encoding="utf-8").read()) if os.path.exists(p) else ""
        if "class" not in src:
            empty.append(h)
        if re.search(r"using\s+namespace", src):
            bad.append(h)
    why = ("아직 클래스를 작성하지 않은 헤더: " + ", ".join(empty)) if empty else \
          ("using namespace가 있는 헤더: " + ", ".join(bad)) if bad else ""
    res.append(({"name": "헤더파일에 using 지시자 없음", "hint": "헤더에서는 std::cout 처럼 지정자 사용"},
                not why, why, ""))
    mp = os.path.join(src_dir, "main.cpp")
    m = strip_comments(open(mp, encoding="utf-8").read()) if os.path.exists(mp) else ""
    ui, mi = m.find("using namespace"), m.find("int main")
    ok = mi >= 0 and (ui < 0 or ui > mi)
    res.append(({"name": "main.cpp: using 지시자는 main 블록 안에서만", "hint": "int main() { using namespace kwonyonje2649061; ..."},
                ok, "" if ok else ("main 함수가 아직 없음" if mi < 0 else "main 밖(파일 위쪽)에 using namespace가 있음"), ""))
    if n in (2, 3):
        h, elem = ("playerArray.h", "player") if n == 2 else ("playlist.h", "song")
        p = os.path.join(src_dir, h)
        src = strip_comments(open(p, encoding="utf-8").read()) if os.path.exists(p) else ""
        cls = src[src.find("class"):] if "class" in src else ""
        i_n = re.search(r"\bint\s+\w+\s*[;{=]", cls)
        i_p = re.search(elem + r"\s*\*\s*\w+\s*[;{=]", cls)
        ok = bool(i_n and i_p and i_n.start() < i_p.start())
        res.append(({"name": "멤버 선언 순서: int n → 포인터",
                     "hint": f"초기화 리스트는 선언 순서대로 실행됨. {elem}* 를 먼저 선언하면 new {elem}[n] 할 때 n이 쓰레기값"},
                    ok, "" if ok else ("int 크기 멤버나 포인터 멤버를 찾지 못함" if not (i_n and i_p) else "포인터가 int n보다 먼저 선언됨"), ""))
    if n in (1, 2):
        vec = re.search(r"void\s+printVector\s*\(([^)]*)\)", m)
        ok = bool(vec and re.search(r"const\s+std::vector\s*<[^>]+>\s*&", vec.group(1)))
        res.append(({"name": "printVector는 vector를 const& 로 받음",
                     "hint": "void printVector(const std::vector<…>& v) — 값으로 받으면 원소마다 복사생성자"},
                    ok, "" if ok else ("printVector 함수가 없음" if not vec else "매개변수가 const std::vector<…>& 가 아님"), ""))
    return res


def grade_ex(n, use_solution, verbose):
    src_dir = os.path.join(ROOT, "solutions" if use_solution else "", f"ex{n}")
    tdir = os.path.join(ROOT, "tests", f"ex{n}")
    tests = sorted(os.path.join(tdir, f) for f in os.listdir(tdir) if f.endswith(".cpp"))
    with tempfile.TemporaryDirectory() as build:
        jobs = []
        with ThreadPoolExecutor(max_workers=os.cpu_count() or 2) as ex:
            for t in tests:
                b = os.path.join(build, os.path.basename(t)[:-4] + "_d")
                os.makedirs(b)
                jobs.append(ex.submit(grade_test, src_dir, t, b, PREFER[n]))
            mb = os.path.join(build, "main_d"); os.makedirs(mb)
            jobs.append(ex.submit(grade_main, src_dir, n, mb, PREFER[n]))
            results = static_checks(src_dir, n) + [j.result() for j in jobs]

    print(c("1", f"\n━━ 예제 {n}  {TITLES[n]}"))
    passed = 0
    for i, (meta, ok, why, raw) in enumerate(results, 1):
        passed += ok
        print(f" {i:>2}. [{OK if ok else NG}] {meta['name']}")
        if not ok:
            for line in why.splitlines():
                print(c("33", "       " + line))
            if meta.get("hint") and not why.startswith("메모리 오류"):
                print(c("36", "       힌트: " + meta["hint"]))
            if verbose and raw:
                print(c("2", "\n".join("       | " + l for l in raw.strip().splitlines()[:25])))
    print(c("1", f" 점수 {passed} / {len(results)}"))
    return n, passed, len(results), results


def write_summary(all_res):
    path = os.environ.get("GITHUB_STEP_SUMMARY")
    if not path:
        return
    with open(path, "a", encoding="utf-8") as f:
        for n, p, t, results in all_res:
            f.write(f"### 예제 {n} — {p} / {t}\n\n| # | 항목 | 결과 | 이유 |\n|---|---|---|---|\n")
            for i, (meta, ok, why, _) in enumerate(results, 1):
                reason = "" if ok else why.splitlines()[0].replace("|", "\\|")
                f.write(f"| {i} | {meta['name']} | {'✅' if ok else '❌'} | {reason} |\n")
            f.write("\n")


def main():
    args = sys.argv[1:]
    verbose = "-v" in args
    use_solution = "--solution" in args
    nums = [int(a) for a in args if a.isdigit()] or [1, 2, 3]
    all_res = [grade_ex(n, use_solution, verbose) for n in nums]
    tp = sum(r[1] for r in all_res); tt = sum(r[2] for r in all_res)
    print(c("1", f"\n총점 {tp} / {tt}") + ("" if tp == tt else "   (자세한 에러 원문: python3 grade.py <번호> -v)"))
    write_summary(all_res)


if __name__ == "__main__":
    main()
