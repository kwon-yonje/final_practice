// [예제 1] timeOfDayPtr.h — 포인터와 클래스2 (실습9 dayOfYearPtr 응용)
// timeOfDay.h는 제공됩니다(수정 금지). 아래 문제에 맞게 이 파일을 작성하세요.
//
// 1-0. 헤더가드를 넣고 timeOfDay.h를 포함하세요.
// 1-1. 본인이름학번 네임스페이스(kwonyonje2649061) 안에 timeOfDayPtr 클래스를 정의하고
//      멤버함수는 모두 인라인으로 구현하세요. 헤더파일에는 using 지시자를 쓰지 마세요.
// 1-2. private 멤버변수: timeOfDay형을 가리키는 포인터 하나
// 1-3. 생성자 두 개, 모두 new로 동적할당
//      - (int 시, int 분) 기본값 0, 0
//      - (const timeOfDay&)
// 1-4. 소멸자: 동적할당한 데이터를 해제
// 1-5. 복사생성자: 깊은 복사 (원본 포인터가 nullptr이면 nullptr), "copy constructor" 출력
// 1-6. 복사=연산자: "copy assignment" 출력, 자기할당 검사, 기존 메모리 해제 후 깊은 복사,
//      *this를 참조로 리턴
// 1-7. 이동생성자: noexcept, "move constructor" 출력, 소유권 이전 후 원본은 nullptr
// 1-8. 이동=연산자: noexcept, "move assignment" 출력, 자기할당 검사, 해제 후 소유권 이전,
//      *this를 참조로 리턴
//      (1-5 ~ 1-8의 메시지는 모두 std::cout으로, 끝에 줄바꿈)
// 1-9. addMinutes(int): 가리키는 데이터가 있으면 그 시간에 분을 더함 (timeOfDay의 += 이용)
//      isEmpty(): 포인터가 nullptr이면 true (const 멤버함수)
// 1-10. print: 매개변수 std::ostream& (기본값 std::cout), const 멤버함수
//       데이터가 있으면 timeOfDay의 print로 출력, 없으면 "no data (nullptr)" 출력 후 줄바꿈
// 1-11. 출력연산자 <<: print를 이용 (friend)

