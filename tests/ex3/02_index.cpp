// 항목: []연산자 — 일반용 · const용
// 힌트: song& operator[](int i) / const song& operator[](int i) const
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
int main(){
 playlist p; p[1] = song{"OMG",5};
 const playlist& c{p}; CHECK(c[1].getTitle()=="OMG","p[1] 대입 후 값이 "<<c[1].getTitle());
 PASS(); }
