// 항목: 복사생성자 — 곡 목록 · 최애곡 둘 다 깊은 복사
// 힌트: list{ new song[n] } + for 복사, best{ copy.best ? new song{ *copy.best } : nullptr }
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
int main(){
 playlist a; a[0]=song{"Hype",3}; a.setBest(0);
 playlist b{a};
 CHECK(&b[0]!=&a[0],"곡 목록이 얕은 복사됨");
 b[0]=song{"X",1}; b.setBest(0);
 std::ostringstream _o; _o << a; std::string s=_o.str(); CHECK(s=="1. Hype (3min)\n2. none (0min)\nbest: Hype (3min)\n","복사본을 바꿨더니 원본 출력이 "<<show(s));
 playlist c; playlist d{c};
 std::ostringstream o2; o2<<d; CHECK(o2.str().find("best: none")!=std::string::npos,"최애곡이 nullptr인 원본을 복사했는데 "<<show(o2.str()));
 playlist m{std::move(a)}; playlist e{a};
 std::ostringstream o3; o3<<e; CHECK(o3.str()=="no data (nullptr)\n","이동된(빈) 원본을 복사한 출력이 "<<show(o3.str()));
 PASS(); }
