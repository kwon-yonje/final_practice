// 항목: setBest — 범위 검사는 []연산자로
// 힌트: song{ (*this)[i] } 처럼 []를 거치면 범위 검사가 자동
// 기대종료: 1
// 기대출력: illegal index
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
int main(){ playlist p; p.setBest(5); std::cerr << "FAIL: setBest(5)에서 종료되지 않음\n"; return 2; }
