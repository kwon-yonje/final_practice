// 항목: 이동생성자 — noexcept · 메시지 · 원본 nullptr
// 힌트: timeOfDayPtr(timeOfDayPtr&& move) noexcept : tPtr{ move.tPtr } { ...; move.tPtr = nullptr; }
#include "check.h"
#include "timeOfDayPtr.h"
#include <utility>
using namespace kwonyonje2649061;
int main(){
 CHECK(std::is_nothrow_move_constructible<timeOfDayPtr>::value,"이동생성자에 noexcept가 없음 (또는 이동생성자가 없음)");
 timeOfDayPtr a{9,5};
 Capture cap; timeOfDayPtr b{std::move(a)}; std::string m=cap.take();
 CHECK(m=="move constructor\n","이동생성자 메시지가 "<<show(m));
 CHECK(a.isEmpty(),"이동 후 원본이 nullptr가 아님");
 std::ostringstream ob; ob<<b; CHECK(ob.str()=="09:05\n","이동받은 객체 출력이 "<<show(ob.str()));
 PASS(); }
