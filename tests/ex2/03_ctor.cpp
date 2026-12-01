// 항목: 생성자 (기본값 3) · size() const · printAll
// 힌트: playerArray(int size = 3) : n{ size }, arr{ new player[n] } {}
#include "check.h"
#include "playerArray.h"
using namespace kwonyonje2649061;
int main(){
 const playerArray a; CHECK(a.size()==3,"기본 크기가 "<<a.size());
 std::ostringstream _o; a.printAll(_o); std::string s=_o.str(); CHECK(s=="none 000\nnone 000\nnone 000\n","기본 생성 printAll(os) 출력이 "<<show(s));
 playerArray b{5}; CHECK(b.size()==5,"playerArray{5}의 size가 "<<b.size());
 { Capture cap; b.printAll(); std::string t=cap.take(); CHECK(t.size()==45,"printAll() 기본값(std::cout) 출력 길이가 이상함: "<<show(t)); }
 PASS(); }
