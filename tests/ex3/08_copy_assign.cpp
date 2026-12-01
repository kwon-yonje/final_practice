// 항목: 복사=연산자 — 기존 둘 다 해제 · 깊은 복사 · 자기할당 · 참조 리턴
// 힌트: delete[] list; delete best; 후 복사생성자와 같은 방법으로 복사, return *this;
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
int main(){
 CHECK((std::is_same<decltype(std::declval<playlist&>() = std::declval<const playlist&>()), playlist&>::value),"복사=의 리턴형이 playlist& 가 아님");
 playlist a{3}; a[2]=song{"OMG",5}; a.setBest(2);
 playlist b{1}; b.setBest(0);
 b = a;
 CHECK(b.size()==3,"복사 할당 후 size가 "<<b.size());
 CHECK(&b[0]!=&a[0],"얕은 복사");
 a.setBest(0);
 std::ostringstream _o; _o << b; std::string s=_o.str(); CHECK(s.find("best: OMG (5min)")!=std::string::npos,"원본 최애곡을 바꿨더니 복사본 출력이 "<<show(s)<<" (최애곡도 깊은 복사)");
 playlist& r=b; b = r; std::ostringstream o2; o2<<b; CHECK(o2.str()==s,"자기할당 b = b 후 출력이 바뀜: "<<show(o2.str()));
 PASS(); }
