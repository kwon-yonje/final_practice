// 항목: 이동=연산자 — noexcept · 메시지 · 해제 후 소유권 이전 · 참조 리턴
// 힌트: if (this != &move) { delete tPtr; tPtr = move.tPtr; move.tPtr = nullptr; } return *this;
#include "check.h"
#include "timeOfDayPtr.h"
#include <utility>
using namespace kwonyonje2649061;
int main(){
 CHECK(std::is_nothrow_move_assignable<timeOfDayPtr>::value,"이동=에 noexcept가 없음 (또는 이동=가 없음)");
 CHECK((std::is_same<decltype(std::declval<timeOfDayPtr&>() = std::declval<timeOfDayPtr&&>()), timeOfDayPtr&>::value),"이동=의 리턴형이 timeOfDayPtr& 가 아님");
 timeOfDayPtr a{9,5}, b{1,1};
 Capture cap; b = std::move(a); std::string m=cap.take();
 CHECK(m=="move assignment\n","이동= 메시지가 "<<show(m));
 CHECK(a.isEmpty(),"이동 할당 후 원본이 nullptr가 아님");
 std::ostringstream ob; ob<<b; CHECK(ob.str()=="09:05\n","이동 할당 받은 객체 출력이 "<<show(ob.str()));
 timeOfDayPtr& r=b; b = std::move(r); cap.take();
 std::ostringstream o2; o2<<b; CHECK(o2.str()=="09:05\n","자기 이동 할당 후 값이 "<<show(o2.str())<<" (자기할당 검사 필요)");
 PASS(); }
