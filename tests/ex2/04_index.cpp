// 항목: []연산자 — 일반용 · const용
// 힌트: player& operator[](int i) / const player& operator[](int i) const
#include "check.h"
#include "playerArray.h"
using namespace kwonyonje2649061;
int main(){
 playerArray a; a[1] = player{"lee",7}; a[2].addScore(3);
 const playerArray& c{a};
 CHECK(c[1].getName()=="lee","a[1] 대입 후 값이 "<<c[1].getName());
 CHECK(c[2].getScore()==3,"a[2].addScore(3) 후 점수가 "<<c[2].getScore()<<" (참조로 리턴해야 원본이 바뀜)");
 PASS(); }
