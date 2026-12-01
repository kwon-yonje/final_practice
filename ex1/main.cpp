// [예제 1] main.cpp — 테스트
// 각 단계 시작에 [1], [2] ... 를 한 줄로 출력하세요. (채점기가 출력을 비교합니다)
//
// 2-0. timeOfDayPtr.h, <vector>, <memory>, <utility>를 포함하세요.
//      using 지시자는 main의 { } 블록 안에서만 사용합니다.
// 2-1. 본인이름학번 네임스페이스 안에 printVector 함수를 정의하세요.
//      리턴 없음, 매개변수는 timeOfDayPtr형 std::vector (복사가 일어나지 않게!)
//      범위 기반 for로 원소를 하나씩 << 로 출력한 뒤, "size/capacity"를 출력
// [1] timeOfDayPtr 객체 t1을 9시 5분으로 생성, << 로 출력
// [2] t1을 복사해 t2 생성, t2에 70분을 더한 뒤 t1, t2 순서로 출력
// [3] t1을 이동시켜 t3 생성, t1, t3 순서로 출력
// [4] t1에 t2를 복사 할당, t2에 t3를 이동 할당, t1 t2 t3 순서로 출력
// [5] timeOfDayPtr형 vector v 선언 후 printVector
//     v에 t1을 복사로 push_back 후 printVector
//     v에 t2를 이동으로 push_back 후 printVector
// [6] make_unique로 23시 50분 timeOfDayPtr를 가리키는 unique_ptr up1 생성(auto 사용 가능)
//     up1이 가리키는 객체에 15분 더하고 출력
//     unique_ptr up2를 up1을 이동시켜 생성
//     up1이 비었으면 "up1 is empty", 아니면 "up1 has data" 출력, up2가 가리키는 값 출력
// [7] make_shared로 12시 0분 shared_ptr sp1 생성, sp2를 sp1로 초기화, weak_ptr wp를 sp1로 초기화
//     sp1, sp2의 use_count를 "2 2" 처럼 공백으로 구분해 출력
//     sp1.reset() 후 다시 두 use_count 출력
//     wp가 expired가 아니면 lock해서 shared_ptr sp3를 만들고 sp3의 use_count 출력
//     sp2.reset() 후 wp가 expired면 "expired", 아니면 "alive" 출력
//
// ※ 실행 결과는 일부러 적지 않았습니다. 코드를 쓰기 전에 [5]에서 어떤 메시지가 몇 번 찍힐지
//   먼저 예측해 보세요. 채점기에서 출력이 다르면 기대 출력과 한 줄씩 비교해 보여줍니다.

