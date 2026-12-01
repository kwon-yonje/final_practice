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

        void input(std::istream& is = std::cin)
        {
            is >> name >> score;
        }
        friend std::istream& operator>>(std::istream& is, player& p)
        {
            p.input(is);
            return is;
        }
        void print(std::ostream& os = std::cout) const
        {
            os << name << " ";
            char old = os.fill('0');
            os.width(3);
            os << score << "\n";
            os.fill(old);
        }
        friend std::ostream& operator<<(std::ostream& os, const player& p)
        {
            p.print(os);
            return os;
        }
    };
}
