// 항목: 이동=연산자 — noexcept · 기존 둘 다 해제 · 소유권 이전 · 자기할당
// 힌트: if (this != &move) { delete[] list; delete best; ...이전...; 원본 정리 } return *this;
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
int main(){
 CHECK(std::is_nothrow_move_assignable<playlist>::value,"이동=에 noexcept가 없음 (또는 없음)");
 CHECK((std::is_same<decltype(std::declval<playlist&>() = std::declval<playlist&&>()), playlist&>::value),"이동=의 리턴형이 playlist& 가 아님");
 playlist a{3}; a.setBest(0); song* p=&a[0];
 playlist b; b.setBest(1);
 b = std::move(a);
 CHECK(b.size()==3 && &b[0]==p,"이동 할당이 주소를 그대로 가져오지 않음");
 CHECK(a.size()==0,"이동 할당 후 원본 size가 "<<a.size());
 std::ostringstream _o; _o << a; std::string s=_o.str(); CHECK(s=="no data (nullptr)\n","이동 할당 후 원본 출력이 "<<show(s));
 playlist& r=b; b = std::move(r); CHECK(b.size()==3 && &b[0]==p,"자기 이동 할당 후 데이터가 사라짐 (자기할당 검사)");
 PASS(); }
