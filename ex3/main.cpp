// [예제 3] main.cpp — 테스트
// 각 단계 시작에 [1], [2] ... 를 한 줄로 출력하세요. (채점기가 출력을 비교합니다)
//
// 5-0. playlist.h, <vector>, <memory>, <sstream>, <utility>를 포함하세요.
//      using 지시자는 main의 { } 블록 안에서만 사용합니다.
// [1] 문자열 "Hype 3 Ditto 4 OMG 5"로 std::istringstream in을 만들고
//     makePlaylist로 곡 3개짜리 playlist p1을 만든 뒤 1번 곡을 최애곡으로 설정
//     p1을 << 로 출력한 다음, 총 재생시간(분)을 한 줄로 출력
// [2] 기본 크기의 playlist p2를 만들고 p1을 복사 할당
//     p2의 0번 곡을 song{"Super", 2}로 바꾸고, 0번 곡을 최애곡으로 설정
//     p1, p2 순서로 << 출력
// [3] make_shared로 p1을 복사한 playlist를 가리키는 sp1 생성
//     sp2를 sp1로 초기화, weak_ptr wp를 sp1로 초기화
//     sp2가 가리키는 playlist의 2번 곡을 song{"ETA", 3}으로 바꿈
//     sp1이 가리키는 playlist의 2번 곡, p1의 2번 곡 순서로 출력
//     sp1, sp2의 use_count를 "2 2" 처럼 출력
// [4] make_unique로 p1을 "이동"시켜 만든 playlist를 가리키는 unique_ptr up 생성
//     p1을 출력하고, up이 가리키는 playlist의 size 출력
//     up이 가리키는 playlist를 다시 p1에 이동 할당
//     up이 가리키는 playlist를 출력하고, p1의 size 출력
// [5] sp1.reset() 후 wp가 expired면 "expired", 아니면 "alive" 출력
//     sp2.reset() 후 다시 같은 방식으로 출력
// [6] playlist형 vector v에 p1을 복사로, 크기 1짜리 임시 playlist를 push_back
//     범위 기반 for로 원소를 << 출력한 뒤 "size/capacity" 출력
//
// ※ 실행 결과는 채점기에서 확인하세요. [3]에서 p1의 2번 곡이 바뀌는지 먼저 예측해 보세요.

