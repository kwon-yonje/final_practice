// [예제 2-C] main.cpp — 테스트
// 각 단계 시작에 [1], [2] ... 를 한 줄로 출력하세요. (채점기가 출력을 비교합니다)
//
// 3-0. playerArray.h, <vector>, <sstream>, <utility>를 포함하세요.
//      using 지시자는 main의 { } 블록 안에서만 사용합니다.
// 3-1. 본인이름학번 네임스페이스 안에 printVector 함수를 정의하세요.
//      리턴 없음, 매개변수는 playerArray형 std::vector (복사가 일어나지 않게!)
//      범위 기반 for로 원소마다 printAll 호출, 그 뒤 "size/capacity" 출력
// [1] 문자열 "kim 95 lee 7 park 100"으로 std::istringstream in을 만들고,
//     크기 기본값으로 playerArray a1을 선언해 in에서 >> 로 읽은 뒤 a1.printAll()
// [2] 크기 1인 playerArray a2를 만들고 a1을 복사 할당
//     a2의 1번 원소에 30점을 더한 뒤 a1, a2 순서로 printAll
// [3] a2를 이동시켜 a3 생성, a2.printAll(), 그리고 a2와 a3의 size를 "0 3" 처럼 출력
// [4] a1을 크기 4로 resize하고 3번 원소에 player{"choi", 42}를 대입, a1.printAll()
//     a3를 크기 2로 resize하고 a3.printAll()
// [5] playerArray형 vector v 선언
//     a1을 복사로 push_back, a3를 이동으로 push_back 후 printVector
//     크기 1짜리 임시 playerArray를 push_back 후 printVector
// [6] a1을 가리키는 const 참조 cref를 만들고, cref[0]을 << 로 출력한 뒤 cref.size() 출력
//     마지막으로 a1[4]를 << 로 출력 (→ 범위를 벗어나므로 illegal index 후 종료되어야 함)
//
// ※ 실행 결과는 채점기에서 확인하세요. [5]의 capacity 값을 먼저 예측해 보세요.

