// 항목: totalMinutes() const
// 힌트: for로 list[i].getMinutes()를 더함
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
int main(){
 playlist p{3}; p[0]=song{"a",3}; p[1]=song{"b",4}; p[2]=song{"c",5};
 const playlist& c{p}; CHECK(c.totalMinutes()==12,"총합이 "<<c.totalMinutes());
 PASS(); }
