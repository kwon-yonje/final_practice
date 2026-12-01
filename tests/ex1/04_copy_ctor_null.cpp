// 항목: 복사생성자 — 원본이 nullptr이면 nullptr
// 힌트: tPtr{ copy.tPtr ? new timeOfDay{ *copy.tPtr } : nullptr }
#include "check.h"
#include "timeOfDayPtr.h"
#include <utility>
using namespace kwonyonje2649061;
int main(){
 timeOfDayPtr a{1,1};
 Capture cap; timeOfDayPtr m{std::move(a)}; timeOfDayPtr c{a}; cap.take();
 CHECK(c.isEmpty(),"빈 원본을 복사했는데 복사본이 비어 있지 않음");
 PASS(); }
