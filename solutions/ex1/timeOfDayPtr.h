#pragma once
#include <iostream>
#include "timeOfDay.h"

namespace kwonyonje2649061
{
    class timeOfDayPtr
    {
        timeOfDay* tPtr{ nullptr };
    public:
        timeOfDayPtr(int h = 0, int m = 0) : tPtr{ new timeOfDay{ h, m } } {}
        timeOfDayPtr(const timeOfDay& t) : tPtr{ new timeOfDay{ t } } {}
        ~timeOfDayPtr() { delete tPtr; }

        timeOfDayPtr(const timeOfDayPtr& copy)
            : tPtr{ copy.tPtr ? new timeOfDay{ *copy.tPtr } : nullptr }
        {
            std::cout << "copy constructor\n";
        }
        timeOfDayPtr& operator=(const timeOfDayPtr& copy)
        {
            std::cout << "copy assignment\n";
            if (this != &copy)
            {
                delete tPtr;
                tPtr = copy.tPtr ? new timeOfDay{ *copy.tPtr } : nullptr;
            }
            return *this;
        }
        timeOfDayPtr(timeOfDayPtr&& move) noexcept : tPtr{ move.tPtr }
        {
            std::cout << "move constructor\n";
            move.tPtr = nullptr;
        }
        timeOfDayPtr& operator=(timeOfDayPtr&& move) noexcept
        {
            std::cout << "move assignment\n";
            if (this != &move)
            {
                delete tPtr;
                tPtr = move.tPtr;
                move.tPtr = nullptr;
            }
            return *this;
        }

        void addMinutes(int m)
        {
            if (tPtr) *tPtr += m;
        }
        bool isEmpty() const { return tPtr == nullptr; }

        void print(std::ostream& os = std::cout) const
        {
            if (tPtr) tPtr->print(os);
            else os << "no data (nullptr)\n";
        }
        friend std::ostream& operator<<(std::ostream& os, const timeOfDayPtr& t)
        {
            t.print(os);
            return os;
        }
    };
}
