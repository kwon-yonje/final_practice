// 항목: vector 재할당 때 원소가 이동됨
// 힌트: 이동생성자 noexcept → 재할당해도 배열 주소가 그대로
#include "check.h"
#include "playerArray.h"
using namespace kwonyonje2649061;
#include <vector>
int main(){
 std::vector<playerArray> v; v.push_back(playerArray{2}); player* p=&v[0][0];
 v.push_back(playerArray{1});
 CHECK(&v[0][0]==p,"vector 재할당 때 기존 원소가 복사됨 (이동생성자 noexcept 확인)");
 PASS(); }
