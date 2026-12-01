// 항목: 이동생성자 — noexcept · 배열 주소 그대로 · 원본 0/nullptr
// 힌트: playerArray(playerArray&& move) noexcept : n{ move.n }, arr{ move.arr } { move.n = 0; move.arr = nullptr; }
#include "check.h"
#include "playerArray.h"
using namespace kwonyonje2649061;
int main(){
 CHECK(std::is_nothrow_move_constructible<playerArray>::value,"이동생성자에 noexcept가 없음 (또는 이동생성자가 없음)");
 playerArray a; player* p=&a[0];
 playerArray b{std::move(a)};
 CHECK(&b[0]==p,"이동받은 객체가 새 배열을 만듦 — 이동이 아니라 복사 (주소만 가져와야 함)");
 CHECK(a.size()==0,"이동 후 원본 size가 "<<a.size()<<" (0이어야 함)");
 std::ostringstream _o; a.printAll(_o); std::string s=_o.str(); CHECK(s=="no data (nullptr)\n","이동 후 원본 printAll이 "<<show(s));
 PASS(); }
