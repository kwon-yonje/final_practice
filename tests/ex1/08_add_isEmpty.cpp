// 항목: addMinutes · isEmpty() const
// 힌트: void addMinutes(int m) { if (tPtr) *tPtr += m; }  bool isEmpty() const
#include "check.h"
#include "timeOfDayPtr.h"
#include <utility>
using namespace kwonyonje2649061;
int main(){
 timeOfDayPtr a{23,50}; a.addMinutes(15);
 std::ostringstream o; o<<a; CHECK(o.str()=="00:05\n","23:50 + 15분 출력이 "<<show(o.str()));
 const timeOfDayPtr c; CHECK(!c.isEmpty(),"데이터가 있는데 isEmpty()가 true");
 Capture cap; timeOfDayPtr b{std::move(a)}; cap.take();
 a.addMinutes(5);   // nullptr일 때 터지면 안 됨
 CHECK(a.isEmpty(),"이동 후 isEmpty()가 false");
 PASS(); }
