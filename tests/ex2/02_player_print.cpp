// 항목: player: print(std::ostream&) const · fill/width · 채움문자 복구 · <<
// 힌트: char old = os.fill('0'); os.width(3); os << score << "\n"; os.fill(old);
#include "check.h"
#include "player.h"
using namespace kwonyonje2649061;
int main(){
 const player p{"lee",7};
 std::ostringstream o; p.print(o); CHECK(o.str()=="lee 007\n","print(os) 출력이 "<<show(o.str()));
 o.width(3); o << 5; CHECK(o.str()=="lee 007\n  5","print 뒤에 채움문자가 '0'으로 남아 있음: 다음 출력이 "<<show(o.str().substr(8))<<" (fill 복구 필요)");
 std::ostringstream o2; o2 << player{"kim",100}; CHECK(o2.str()=="kim 100\n","<< 출력이 "<<show(o2.str()));
 { Capture cap; p.print(); std::string s=cap.take(); CHECK(s=="lee 007\n","print() 기본값(std::cout) 출력이 "<<show(s)); }
 PASS(); }
