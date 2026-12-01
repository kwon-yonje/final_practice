// 항목: 복사=연산자 — 크기 다른 대상 · 자기할당 · 참조 리턴
// 힌트: if (this != &copy) { delete[] arr; n = copy.n; arr = new player[n]; for ... } return *this;
#include "check.h"
#include "playerArray.h"
using namespace kwonyonje2649061;
int main(){
 CHECK((std::is_same<decltype(std::declval<playerArray&>() = std::declval<const playerArray&>()), playerArray&>::value),"복사=의 리턴형이 playerArray& 가 아님");
 playerArray a; a[2]=player{"park",100};
 playerArray b{1}; b = a;
 CHECK(b.size()==3,"크기 1에 크기 3을 복사 할당했는데 size가 "<<b.size()<<" (n도 복사)");
 CHECK(b[2].getName()=="park","복사 할당 후 원소 값이 다름");
 CHECK(&b[0] != &a[0],"얕은 복사");
 playerArray c{2}; c = b = a; CHECK(c.size()==3,"c = b = a 연쇄 할당 실패");
 playerArray& r=b; b = r; CHECK(b.size()==3 && b[2].getName()=="park","자기할당 b = b 후 값이 깨짐 (자기할당 검사)");
 PASS(); }
