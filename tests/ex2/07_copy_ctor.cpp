// 항목: 복사생성자 — 깊은 복사 (for로 원소 복사)
// 힌트: arr = new player[n]; for (int i = 0; i < n; ++i) arr[i] = copy.arr[i];
#include "check.h"
#include "playerArray.h"
using namespace kwonyonje2649061;
int main(){
 playerArray a; a[0]=player{"kim",95};
 playerArray b{a};
 CHECK(b.size()==3 && b[0].getName()=="kim","복사본 값이 다름");
 CHECK(&b[0] != &a[0],"복사본과 원본이 같은 배열을 가리킴 — 얕은 복사");
 b[0].addScore(1); CHECK(a[0].getScore()==95,"복사본을 바꿨더니 원본도 바뀜");
 playerArray m{std::move(a)}; playerArray e{a};
 std::ostringstream _o; e.printAll(_o); std::string s=_o.str(); CHECK(s=="no data (nullptr)\n","빈(nullptr) 원본을 복사한 printAll이 "<<show(s));
 PASS(); }
