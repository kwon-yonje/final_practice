// 항목: []연산자 — 음수 인덱스 · const 버전도 검사
// 힌트: const 버전에도 같은 범위 검사
// 기대종료: 1
// 기대출력: illegal index
#include "check.h"
#include "playerArray.h"
using namespace kwonyonje2649061;
int main(){ const playerArray a; std::cout << a[-1]; std::cerr << "FAIL: const 객체 a[-1]에서 종료되지 않음\n"; return 2; }
