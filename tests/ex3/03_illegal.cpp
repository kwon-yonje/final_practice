// 항목: []연산자 — 범위 밖이면 illegal index, exit(1)
// 힌트: if (i < 0 || i >= n) { std::cout << "illegal index\n"; std::exit(1); }
// 기대종료: 1
// 기대출력: illegal index
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
int main(){ const playlist p; std::cout << p[2]; std::cerr << "FAIL: p[2]에서 종료되지 않음\n"; return 2; }
