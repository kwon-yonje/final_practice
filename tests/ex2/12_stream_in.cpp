// 항목: >> — 배열 전체 읽기
// 힌트: for (int i = 0; i < a.n; ++i) is >> a.arr[i]; return is;
#include "check.h"
#include "playerArray.h"
using namespace kwonyonje2649061;
int main(){
 std::istringstream in{"kim 95 lee 7 park 100 choi 1"}; playerArray a, b{1};
 in >> a >> b;
 std::ostringstream _o; a.printAll(_o); std::string s=_o.str(); CHECK(s=="kim 095\nlee 007\npark 100\n","in >> a 후 printAll이 "<<show(s));
 CHECK(b[0].getName()=="choi","in >> a >> b 연쇄 입력 실패 (istream& 리턴)");
 PASS(); }
