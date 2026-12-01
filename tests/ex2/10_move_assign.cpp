// 항목: 이동=연산자 — noexcept · 기존 해제 · 소유권 이전 · 자기할당
// 힌트: if (this != &move) { delete[] arr; n = move.n; arr = move.arr; move.n = 0; move.arr = nullptr; } return *this;
#include "check.h"
#include "playerArray.h"
using namespace kwonyonje2649061;
int main(){
 CHECK(std::is_nothrow_move_assignable<playerArray>::value,"이동=에 noexcept가 없음 (또는 이동=가 없음)");
 CHECK((std::is_same<decltype(std::declval<playerArray&>() = std::declval<playerArray&&>()), playerArray&>::value),"이동=의 리턴형이 playerArray& 가 아님");
 playerArray a; player* p=&a[0]; playerArray b{5};
 b = std::move(a);
 CHECK(b.size()==3 && &b[0]==p,"이동 할당이 주소를 그대로 가져오지 않음");
 CHECK(a.size()==0,"이동 할당 후 원본 size가 "<<a.size());
 std::ostringstream _o; a.printAll(_o); std::string s=_o.str(); CHECK(s=="no data (nullptr)\n","이동 할당 후 원본 printAll이 "<<show(s));
 playerArray& r=b; b = std::move(r); CHECK(b.size()==3 && &b[0]==p,"자기 이동 할당 후 데이터가 사라짐 (자기할당 검사)");
 PASS(); }
