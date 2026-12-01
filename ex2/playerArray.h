// [예제 2-B] playerArray.h — 동적 배열과 클래스 (dayOfYearDynamicArray 응용)
//
// 2-0. 헤더가드를 넣고 player.h를 포함하세요. 헤더에는 using 지시자를 쓰지 마세요.
// 2-1. 본인이름학번 네임스페이스 안에 playerArray 클래스를 정의하고 멤버함수는 모두 인라인으로.
// 2-2. private 멤버변수: 크기를 나타내는 int형 n, player형 동적 배열을 가리키는 포인터
//      (생성자 초기화 리스트에서 n을 이용해 배열을 만들 것이므로 선언 순서에 주의)
// 2-3. 생성자: int 매개변수(기본값 3)로 크기를 받아 player 배열을 동적할당
// 2-4. 소멸자: 동적할당한 배열을 해제
// 2-5. 복사생성자: 깊은 복사 (원본 배열이 nullptr이면 nullptr)
// 2-6. 복사=연산자: 자기할당 검사, 기존 배열 해제 후 깊은 복사, *this를 참조로 리턴
// 2-7. 이동생성자: noexcept, 소유권 이전 후 원본은 n=0, nullptr
// 2-8. 이동=연산자: noexcept, 자기할당 검사, 기존 배열 해제 후 소유권 이전, *this 참조 리턴
// 2-9. size(): 크기 리턴 (const 멤버함수)
// 2-10. []연산자 두 개
//       - player& operator[](int)              : 일반 객체용
//       - const player& operator[](int) const  : const 객체용
//       범위를 벗어나면 "illegal index" 출력(줄바꿈) 후 std::exit(1)
// 2-11. resize(int newN): newN 크기의 새 배열을 만들어 앞에서부터 가능한 만큼 원소를 복사하고,
//       기존 배열을 해제한 뒤 새 배열로 교체 (늘어난 칸은 player 기본값 none 0)
//       이동된 뒤(nullptr, n=0)의 객체에서 호출해도 문제가 없어야 함
// 2-12. printAll: 매개변수 std::ostream& (기본값 std::cout), const 멤버함수
//       배열이 있으면 원소를 순서대로 << 로 출력, 없으면 "no data (nullptr)" 출력 후 줄바꿈
// 2-13. 입력연산자 >> (friend): 배열의 원소 n개를 앞에서부터 차례로 읽음 (player의 >> 이용)

