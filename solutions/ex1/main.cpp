#include "timeOfDayPtr.h"
#include <vector>
#include <memory>
#include <utility>

namespace kwonyonje2649061
{
    void printVector(const std::vector<timeOfDayPtr>& v)
    {
        for (const auto& e : v)
            std::cout << e;
        std::cout << v.size() << "/" << v.capacity() << "\n";
    }
}

int main()
{
    using namespace kwonyonje2649061;

    std::cout << "[1]\n";
    timeOfDayPtr t1{ 9, 5 };
    std::cout << t1;

    std::cout << "[2]\n";
    timeOfDayPtr t2{ t1 };
    t2.addMinutes(70);
    std::cout << t1 << t2;

    std::cout << "[3]\n";
    timeOfDayPtr t3{ std::move(t1) };
    std::cout << t1 << t3;

    std::cout << "[4]\n";
    t1 = t2;
    t2 = std::move(t3);
    std::cout << t1 << t2 << t3;

    std::cout << "[5]\n";
    std::vector<timeOfDayPtr> v;
    printVector(v);
    v.push_back(t1);
    printVector(v);
    v.push_back(std::move(t2));
    printVector(v);

    std::cout << "[6]\n";
    auto up1{ std::make_unique<timeOfDayPtr>(23, 50) };
    up1->addMinutes(15);
    std::cout << *up1;
    std::unique_ptr<timeOfDayPtr> up2{ std::move(up1) };
    if (up1) std::cout << "up1 has data\n";
    else std::cout << "up1 is empty\n";
    std::cout << *up2;

    std::cout << "[7]\n";
    auto sp1{ std::make_shared<timeOfDayPtr>(12, 0) };
    std::shared_ptr<timeOfDayPtr> sp2{ sp1 };
    std::weak_ptr<timeOfDayPtr> wp{ sp1 };
    std::cout << sp1.use_count() << " " << sp2.use_count() << "\n";
    sp1.reset();
    std::cout << sp1.use_count() << " " << sp2.use_count() << "\n";
    if (!wp.expired())
    {
        auto sp3{ wp.lock() };
        std::cout << sp3.use_count() << "\n";
    }
    sp2.reset();
    if (wp.expired()) std::cout << "expired\n";
    else std::cout << "alive\n";
    return 0;
}
