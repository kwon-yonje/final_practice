# 고프실 기말 대비 — 포인터와 클래스2 + 동적 배열과 클래스 종합 예제 3개

실습9(dayOfYearPtr, 스마트 포인터)와 dayOfYearDynamicArray 실습에서 다룬 내용을
세 문제에 섞어 넣었습니다. 각 폴더의 파일을 열면 주석으로 문제가 적혀 있고, 그 아래에 직접 코드를 쓰면 됩니다.

| 예제 | 작성할 파일 | 주로 연습하는 것 |
|---|---|---|
| `ex1` | `timeOfDayPtr.h`, `main.cpp` | 포인터 멤버 1개 + 특수 멤버함수 5개(메시지 출력), `std::ostream&` print, vector push_back 복사/이동, unique_ptr · shared_ptr · weak_ptr |
| `ex2` | `player.h`(함수 4개 추가), `playerArray.h`, `main.cpp` | `std::istream&`/`std::ostream&` 매개변수, fill/width, 동적 배열 + 특수 멤버함수 5개, `[]` 일반/const 두 버전, resize, vector size/capacity |
| `ex3` | `playlist.h`, `main.cpp` | **new[] 배열 + new 단일 객체**를 한 클래스에서 함께 관리 (delete[] / delete 구분), 값으로 리턴하는 함수, make_shared(복사)·make_unique(이동) |

`timeOfDay.h`, `song.h`는 제공 파일이라 수정하지 않습니다. 네임스페이스는 `kwonyonje2649061`.

## 채점

터미널에서:

```bash
python3 grade.py        # 세 예제 전부
python3 grade.py 2      # 예제 2만
python3 grade.py 3 -v   # 실패 항목의 컴파일 에러 / 메모리 오류 원문까지
```

- 항목마다 따로 컴파일해서, 함수 하나를 못 써도 나머지 항목은 채점됩니다.
- **AddressSanitizer**로 실행해서 `delete` / `delete[]` 짝 틀림, 두 번 해제, 해제 후 사용, 메모리 누수를 잡아 한국어로 알려줍니다.
- `main.cpp`는 실행 결과를 기대 출력과 한 줄씩 비교합니다. 기대 출력은 문제에 일부러 적지 않았으니, 먼저 예측해 보고 채점하세요.
- 커밋해서 push하면 GitHub Actions 탭에서도 같은 채점이 돕니다.

정답은 `solutions/` 폴더에 있습니다 (다 풀고 여세요).
