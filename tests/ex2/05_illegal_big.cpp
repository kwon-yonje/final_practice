// 항목: []연산자 — 범위 밖(n 이상)이면 illegal index, exit(1)
// 힌트: if (i < 0 || i >= n) { std::cout << "illegal index\n"; std::exit(1); }
// 기대종료: 1
// 기대출력: illegal index
#include "check.h"
#include "playerArray.h"
using namespace kwonyonje2649061;
int main(){ playerArray a; std::cout << a[3]; std::cerr << "FAIL: a[3]에서 종료되지 않음\n"; return 2; }
