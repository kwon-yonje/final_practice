// 항목: 이동생성자 — noexcept · 두 포인터 이전 · 원본 0/nullptr/nullptr
// 힌트: : n{ move.n }, list{ move.list }, best{ move.best } { move.n = 0; move.list = nullptr; move.best = nullptr; }
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
int main(){
 CHECK(std::is_nothrow_move_constructible<playlist>::value,"이동생성자에 noexcept가 없음 (또는 없음)");
 playlist a; a.setBest(1); song* p=&a[0];
 playlist b{std::move(a)};
 CHECK(&b[0]==p,"이동인데 새 배열을 만듦 (주소만 가져와야 함)");
 CHECK(a.size()==0,"이동 후 원본 size가 "<<a.size());
 std::ostringstream _o; _o << a; std::string s=_o.str(); CHECK(s=="no data (nullptr)\n","이동 후 원본 출력이 "<<show(s));
 std::ostringstream o2; o2<<b; CHECK(o2.str().find("best: none (0min)")!=std::string::npos,"이동받은 객체의 최애곡이 없음: "<<show(o2.str()));
 PASS(); }
