// [제공 파일] song.h — 수정하지 마세요.
#pragma once
#include <iostream>
#include <string>

namespace kwonyonje2649061
{
    class song
    {
        std::string title;
        int minutes;
    public:
        song(const std::string& t = "none", int m = 0) : title{ t }, minutes{ m } {}

        // 제목 분 순서로 읽음 (예: Hype 3)
        void input(std::istream& is = std::cin) { is >> title >> minutes; }
        friend std::istream& operator>>(std::istream& is, song& s)
        {
            s.input(is);
            return is;
        }
        // Hype (3min)
        void print(std::ostream& os = std::cout) const
        {
            os << title << " (" << minutes << "min)\n";
        }
        friend std::ostream& operator<<(std::ostream& os, const song& s)
        {
            s.print(os);
            return os;
        }
        std::string getTitle() const { return title; }
        int getMinutes() const { return minutes; }
    };
}
