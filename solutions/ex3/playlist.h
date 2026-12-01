#pragma once
#include <iostream>
#include <cstdlib>
#include "song.h"

namespace kwonyonje2649061
{
    class playlist
    {
        int n;
        song* list;    // new song[n]  → delete[]
        song* best;    // new song{..} → delete
    public:
        playlist(int size = 2) : n{ size }, list{ new song[n] }, best{ nullptr } {}
        ~playlist()
        {
            delete[] list;
            delete best;
        }

        playlist(const playlist& copy)
            : n{ copy.n },
              list{ copy.list ? new song[copy.n] : nullptr },
              best{ copy.best ? new song{ *copy.best } : nullptr }
        {
            if (list)
                for (int i = 0; i < n; ++i) list[i] = copy.list[i];
        }
        playlist& operator=(const playlist& copy)
        {
            if (this != &copy)
            {
                delete[] list;
                delete best;
                n = copy.n;
                if (copy.list)
                {
                    list = new song[n];
                    for (int i = 0; i < n; ++i) list[i] = copy.list[i];
                }
                else list = nullptr;
                best = copy.best ? new song{ *copy.best } : nullptr;
            }
            return *this;
        }
        playlist(playlist&& move) noexcept
            : n{ move.n }, list{ move.list }, best{ move.best }
        {
            move.n = 0;
            move.list = nullptr;
            move.best = nullptr;
        }
        playlist& operator=(playlist&& move) noexcept
        {
            if (this != &move)
            {
                delete[] list;
                delete best;
                n = move.n;
                list = move.list;
                best = move.best;
                move.n = 0;
                move.list = nullptr;
                move.best = nullptr;
            }
            return *this;
        }

        int size() const { return n; }

        song& operator[](int i)
        {
            if (i < 0 || i >= n)
            {
                std::cout << "illegal index\n";
                std::exit(1);
            }
            return list[i];
        }
        const song& operator[](int i) const
        {
            if (i < 0 || i >= n)
            {
                std::cout << "illegal index\n";
                std::exit(1);
            }
            return list[i];
        }

        void setBest(int i)
        {
            song* temp = new song{ (*this)[i] };
            delete best;
            best = temp;
        }

        int totalMinutes() const
        {
            int sum{ 0 };
            for (int i = 0; i < n; ++i) sum += list[i].getMinutes();
            return sum;
        }

        void print(std::ostream& os = std::cout) const
        {
            if (!list)
            {
                os << "no data (nullptr)\n";
                return;
            }
            for (int i = 0; i < n; ++i) os << i + 1 << ". " << list[i];
            os << "best: ";
            if (best) os << *best;
            else os << "none\n";
        }
        friend std::ostream& operator<<(std::ostream& os, const playlist& p)
        {
            p.print(os);
            return os;
        }
        friend std::istream& operator>>(std::istream& is, playlist& p)
        {
            for (int i = 0; i < p.n; ++i) is >> p.list[i];
            return is;
        }
    };

    inline playlist makePlaylist(std::istream& is, int n)
    {
        playlist p{ n };
        is >> p;
        return p;
    }
}
