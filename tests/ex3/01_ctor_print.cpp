// 항목: 생성자 (기본값 2) · print(std::ostream&) const · <<
// 힌트: for: os << i + 1 << ". " << list[i];  마지막 줄 best: ... / best: none
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
int main(){
 const playlist p; CHECK(p.size()==2,"기본 크기가 "<<p.size());
 std::ostringstream _o; _o << p; std::string s=_o.str(); CHECK(s=="1. none (0min)\n2. none (0min)\nbest: none\n","기본 생성 출력이 "<<show(s));
 { Capture cap; p.print(); std::string t=cap.take(); CHECK(t=="1. none (0min)\n2. none (0min)\nbest: none\n","print() 기본값(std::cout) 출력이 "<<show(t)); }
 playlist q{3}; CHECK(q.size()==3,"playlist{3}의 size가 "<<q.size());
 PASS(); }
