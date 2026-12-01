// [예제 2-A] player.h — 스트림 매개변수 (dayOfYear.h를 istream/ostream 버전으로 바꾼 실습 응용)
// 위쪽 클래스 뼈대는 제공됩니다. 표시된 위치에 함수 4개를 추가하세요.
#pragma once
#include <iostream>
#include <string>

namespace kwonyonje2649061
{
    class player
    {
        std::string name;
        int score;
    public:
        player(const std::string& nm = "none", int s = 0) : name{ nm }, score{ s } {}
        std::string getName() const { return name; }
        int getScore() const { return score; }
        void addScore(int s) { score += s; }

        // 1-1. input: 매개변수 std::istream& (기본값 std::cin)
        //      이름, 점수 순서로 읽기 (안내 문구는 출력하지 않음)

        // 1-2. 입력연산자 >>: input을 이용 (friend)

        // 1-3. print: 매개변수 std::ostream& (기본값 std::cout), const 멤버함수
        //      "이름 점수" 다음 줄바꿈. 점수는 출력폭 3, 빈칸 채움문자 '0' → kim 095, lee 007
        //      출력이 끝나면 채움문자를 원래 값으로 되돌려 놓을 것 (fill은 이전 값을 리턴함)

        // 1-4. 출력연산자 <<: print를 이용 (friend)

    };
}
