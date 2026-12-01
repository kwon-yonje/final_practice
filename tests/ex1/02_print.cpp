// 항목: print(std::ostream&) const · << · nullptr일 때
// 힌트: void print(std::ostream& os = std::cout) const { if (tPtr) tPtr->print(os); else os << "no data (nullptr)\n"; }
#include "check.h"
#include "timeOfDayPtr.h"
#include <utility>
using namespace kwonyonje2649061;
int main(){
 const timeOfDayPtr c{7,30};
 { Capture cap; c.print(); std::string s=cap.take(); CHECK(s=="07:30\n","print() 기본값(std::cout) 출력이 "<<show(s)); }
 std::ostringstream o; o << c; CHECK(o.str()=="07:30\n","<< 출력이 "<<show(o.str()));
 timeOfDayPtr a{1,1};
 { Capture cap; timeOfDayPtr b{std::move(a)}; cap.take(); }
 std::ostringstream o2; o2 << a; CHECK(o2.str()=="no data (nullptr)\n","이동된 객체 출력이 "<<show(o2.str()));
 PASS(); }
