// [제공 파일] timeOfDay.h — 수정하지 마세요.
// 시:분을 나타내는 클래스 (dayOfYear와 같은 역할)
#pragma once
#include <iostream>

namespace kwonyonje2649061
{
    class timeOfDay
    {
        int hour;
        int minute;
        void normalize()
        {
            while (minute >= 60) { minute -= 60; ++hour; }
            while (minute < 0) { minute += 60; --hour; }
            hour %= 24;
            if (hour < 0) hour += 24;
        }
    public:
        timeOfDay(int h = 0, int m = 0) : hour{ h }, minute{ m } { normalize(); }

        void input(std::istream& is = std::cin)
        {
            is >> hour >> minute;
            normalize();
        }
        friend std::istream& operator>>(std::istream& is, timeOfDay& t)
        {
            t.input(is);
            return is;
        }
        // 09:05 형식. 채움문자는 출력 후 원래대로 돌려놓음
        void print(std::ostream& os = std::cout) const
        {
            char old = os.fill('0');
            os.width(2); os << hour << ":";
            os.width(2); os << minute << "\n";
            os.fill(old);
        }
        friend std::ostream& operator<<(std::ostream& os, const timeOfDay& t)
        {
            t.print(os);
            return os;
        }
        int getHour() const { return hour; }
        int getMinute() const { return minute; }
        timeOfDay& operator+=(int m)
        {
            minute += m;
            normalize();
            return *this;
        }
        friend bool operator==(const timeOfDay& a, const timeOfDay& b)
        {
            return a.hour == b.hour && a.minute == b.minute;
        }
    };
}
