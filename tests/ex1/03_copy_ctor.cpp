// 항목: 복사생성자 — 깊은 복사 + 메시지
// 힌트: new timeOfDay{ *copy.tPtr } 로 새로 만들어야 함 (주소 복사 X)
#include "check.h"
#include "timeOfDayPtr.h"
using namespace kwonyonje2649061;
int main(){
 timeOfDayPtr a{9,5};
 Capture cap; timeOfDayPtr b{a}; std::string m=cap.take();
 CHECK(m=="copy constructor\n","복사생성자 메시지가 "<<show(m));
 b.addMinutes(10);
 std::ostringstream oa,ob; oa<<a; ob<<b;
 CHECK(oa.str()=="09:05\n","복사본을 바꿨더니 원본도 "<<show(oa.str())<<" — 얕은 복사");
 CHECK(ob.str()=="09:15\n","복사본 출력이 "<<show(ob.str()));
 PASS(); }
