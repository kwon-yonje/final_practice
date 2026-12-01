// 항목: 스마트 포인터와 함께 — make_shared(복사) · make_unique(이동)
// 힌트: make_shared<playlist>(p)는 복사생성자, make_unique<playlist>(std::move(p))는 이동생성자
#include "check.h"
#include "playlist.h"
using namespace kwonyonje2649061;
#include <memory>
int main(){
 playlist p; p.setBest(0); song* addr=&p[0];
 auto sp{std::make_shared<playlist>(p)}; (*sp)[0]=song{"X",1};
 CHECK(p[0].getTitle()=="none","make_shared로 만든 복사본을 바꿨더니 원본도 바뀜");
 auto up{std::make_unique<playlist>(std::move(p))};
 CHECK(&(*up)[0]==addr && p.size()==0,"make_unique<playlist>(std::move(p))가 이동하지 않음");
 PASS(); }
