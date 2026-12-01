// 항목: 생성자 (int, int) 기본값 0, 0 / (const timeOfDay&)
// 힌트: timeOfDayPtr(int h = 0, int m = 0) : tPtr{ new timeOfDay{ h, m } } {}
#include "check.h"
#include "timeOfDayPtr.h"
using namespace kwonyonje2649061;
int main(){
 std::ostringstream o1,o2,o3; timeOfDayPtr a{9,5}; a.print(o1);
 CHECK(o1.str()=="09:05\n","timeOfDayPtr{9,5} 출력이 "<<show(o1.str()));
 timeOfDayPtr d; d.print(o2); CHECK(o2.str()=="00:00\n","기본 생성 출력이 "<<show(o2.str())<<" (기본값 0, 0)");
 timeOfDay x{13,7}; timeOfDayPtr b{x}; b.print(o3); CHECK(o3.str()=="13:07\n","timeOfDayPtr{timeOfDay{13,7}} 출력이 "<<show(o3.str()));
 PASS(); }
