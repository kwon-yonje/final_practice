// 항목: 복사=연산자 — 메시지 · 해제 후 깊은 복사 · 자기할당 · 참조 리턴
// 힌트: if (this != &copy) { delete tPtr; tPtr = copy.tPtr ? new timeOfDay{ *copy.tPtr } : nullptr; } return *this;
#include "check.h"
#include "timeOfDayPtr.h"
using namespace kwonyonje2649061;
int main(){
 CHECK((std::is_same<decltype(std::declval<timeOfDayPtr&>() = std::declval<const timeOfDayPtr&>()), timeOfDayPtr&>::value),"복사=의 리턴형이 timeOfDayPtr& 가 아님");
 timeOfDayPtr a{9,5}, b{1,1};
 Capture cap; b = a; std::string m=cap.take();
 CHECK(m=="copy assignment\n","복사= 메시지가 "<<show(m));
 b.addMinutes(10);
 std::ostringstream oa; oa<<a; CHECK(oa.str()=="09:05\n","복사 할당 후 대상을 바꿨더니 원본도 바뀜 — 얕은 복사");
 timeOfDayPtr& r=b; b = r; cap.take();
 std::ostringstream ob; ob<<b; CHECK(ob.str()=="09:15\n","자기할당 b = b 후 값이 "<<show(ob.str()));
 PASS(); }
