// 항목: resize — 늘리기 · 줄이기 · 이동된 객체
// 힌트: player* temp = new player[newN]; for (i < n && i < newN) temp[i] = arr[i]; delete[] arr; arr = temp; n = newN;
#include "check.h"
#include "playerArray.h"
using namespace kwonyonje2649061;
int main(){
 playerArray a; a[0]=player{"kim",95}; a[2]=player{"park",100};
 a.resize(4);
 CHECK(a.size()==4,"resize(4) 후 size가 "<<a.size());
 std::ostringstream _o; a.printAll(_o); std::string s=_o.str(); CHECK(s=="kim 095\nnone 000\npark 100\nnone 000\n","resize(4) 후 printAll이 "<<show(s));
 a.resize(1); CHECK(a.size()==1 && a[0].getName()=="kim","resize(1) 후 값이 다름");
 playerArray m{std::move(a)}; a.resize(2);
 CHECK(a.size()==2 && a[1].getName()=="none","이동된(빈) 객체에서 resize(2) 결과가 다름");
 PASS(); }
