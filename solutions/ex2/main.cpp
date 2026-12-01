#include "playerArray.h"
#include <vector>
#include <sstream>
#include <utility>

namespace kwonyonje2649061
{
    void printVector(const std::vector<playerArray>& v)
    {
        for (const auto& e : v)
            e.printAll();
        std::cout << v.size() << "/" << v.capacity() << "\n";
    }
}

int main()
{
    using namespace kwonyonje2649061;

    std::cout << "[1]\n";
    std::istringstream in{ "kim 95 lee 7 park 100" };
    playerArray a1;
    in >> a1;
    a1.printAll();

    std::cout << "[2]\n";
    playerArray a2{ 1 };
    a2 = a1;
    a2[1].addScore(30);
    a1.printAll();
    a2.printAll();

    std::cout << "[3]\n";
    playerArray a3{ std::move(a2) };
    a2.printAll();
    std::cout << a2.size() << " " << a3.size() << "\n";

    std::cout << "[4]\n";
    a1.resize(4);
    a1[3] = player{ "choi", 42 };
    a1.printAll();
    a3.resize(2);
    a3.printAll();

    std::cout << "[5]\n";
    std::vector<playerArray> v;
    v.push_back(a1);
    v.push_back(std::move(a3));
    printVector(v);
    v.push_back(playerArray{ 1 });
    printVector(v);

    std::cout << "[6]\n";
    const playerArray& cref{ a1 };
    std::cout << cref[0] << cref.size() << "\n";
    std::cout << a1[4];
    return 0;
}
