#pragma once
#include <iostream>
#include <cstdlib>
#include "player.h"

namespace kwonyonje2649061
{
    class playerArray
    {
        int n;
        player* arr;
    public:
        playerArray(int size = 3) : n{ size }, arr{ new player[n] } {}
        ~playerArray() { delete[] arr; }

        playerArray(const playerArray& copy) : n{ copy.n }
        {
            if (copy.arr)
            {
                arr = new player[n];
                for (int i = 0; i < n; ++i) arr[i] = copy.arr[i];
            }
            else arr = nullptr;
        }
        playerArray& operator=(const playerArray& copy)
        {
            if (this != &copy)
            {
                delete[] arr;
                n = copy.n;
                if (copy.arr)
                {
                    arr = new player[n];
                    for (int i = 0; i < n; ++i) arr[i] = copy.arr[i];
                }
                else arr = nullptr;
            }
            return *this;
        }
        playerArray(playerArray&& move) noexcept : n{ move.n }, arr{ move.arr }
        {
            move.n = 0;
            move.arr = nullptr;
        }
        playerArray& operator=(playerArray&& move) noexcept
        {
            if (this != &move)
            {
                delete[] arr;
                n = move.n;
                arr = move.arr;
                move.n = 0;
                move.arr = nullptr;
            }
            return *this;
        }

        int size() const { return n; }

        player& operator[](int i)
        {
            if (i < 0 || i >= n)
            {
                std::cout << "illegal index\n";
                std::exit(1);
            }
            return arr[i];
        }
        const player& operator[](int i) const
        {
            if (i < 0 || i >= n)
            {
                std::cout << "illegal index\n";
                std::exit(1);
            }
            return arr[i];
        }

        void resize(int newN)
        {
            player* temp = new player[newN];
            for (int i = 0; i < n && i < newN; ++i) temp[i] = arr[i];
            delete[] arr;
            arr = temp;
            n = newN;
        }

        void printAll(std::ostream& os = std::cout) const
        {
            if (arr)
                for (int i = 0; i < n; ++i) os << arr[i];
            else os << "no data (nullptr)\n";
        }

        friend std::istream& operator>>(std::istream& is, playerArray& a)
        {
            for (int i = 0; i < a.n; ++i) is >> a.arr[i];
            return is;
        }
    };
}
