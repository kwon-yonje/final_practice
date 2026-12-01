// 항목: player: input(std::istream&) · >>
// 힌트: void input(std::istream& is = std::cin) { is >> name >> score; }
#include "check.h"
#include "player.h"
using namespace kwonyonje2649061;
int main(){
 std::istringstream in{"kim 95 lee 7"}; player p, q;
 p.input(in); CHECK(p.getName()=="kim" && p.getScore()==95,"input(in)으로 읽은 값이 "<<p.getName()<<" "<<p.getScore());
 in >> q; CHECK(q.getName()=="lee" && q.getScore()==7,">> 로 읽은 값이 "<<q.getName()<<" "<<q.getScore());
 PASS(); }
