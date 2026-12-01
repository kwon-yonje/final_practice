// 항목: vector 재할당 때 복사가 아니라 이동
// 힌트: 이동생성자에 noexcept가 있어야 vector가 기존 원소를 이동으로 옮김
#include "check.h"
#include "timeOfDayPtr.h"
#include <vector>
#include <utility>
using namespace kwonyonje2649061;
int main(){
 timeOfDayPtr a{1,0}, b{2,0};
 std::vector<timeOfDayPtr> v;
 Capture cap; v.push_back(a); std::string m1=cap.take();
 CHECK(m1=="copy constructor\n","push_back(L값) 메시지가 "<<show(m1));
 v.push_back(std::move(b)); std::string m2=cap.take();
 CHECK(m2=="move constructor\nmove constructor\n","push_back(std::move) 메시지가 "<<show(m2)<<" (새 원소 이동 + 재할당 이동, 2번이어야 함)");
 PASS(); }
