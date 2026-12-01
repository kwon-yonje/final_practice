// 항목: >> — 곡 n개 읽기 · makePlaylist
// 힌트: for (...) is >> p.list[i];  inline playlist makePlaylist(std::istream& is, int n) { playlist p{ n }; is >> p; return p; }
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
int main(){
 std::istringstream in{"Hype 3 Ditto 4 OMG 5 ETA 3"};
 playlist p; in >> p; CHECK(p[1].getTitle()=="Ditto","in >> p 후 1번 곡이 "<<p[1].getTitle());
 playlist q{makePlaylist(in, 2)};
 CHECK(q.size()==2 && q[0].getTitle()=="OMG" && q[1].getTitle()=="ETA","makePlaylist(in, 2) 결과가 다름");
 PASS(); }
