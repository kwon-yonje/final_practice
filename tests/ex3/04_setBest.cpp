// 항목: setBest — 복사본을 new · 기존 최애곡 해제
// 힌트: song* temp = new song{ (*this)[i] }; delete best; best = temp;
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
int main(){
 playlist p{3}; p[0]=song{"Hype",3}; p[1]=song{"Ditto",4};
 p.setBest(1); p.setBest(0); p.setBest(1);
 p[1] = song{"Changed",9};
 std::ostringstream _o; _o << p; std::string s=_o.str(); CHECK(s.find("best: Ditto (4min)\n")!=std::string::npos,"setBest(1) 뒤 1번 곡을 바꿨더니 최애곡도 바뀜/다름 — 최애곡은 복사본이어야 함: "<<show(s));
 PASS(); }
