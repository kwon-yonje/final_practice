#include "playlist.h"
#include <vector>
#include <memory>
#include <sstream>
#include <utility>

int main()
{
    using namespace kwonyonje2649061;

    std::cout << "[1]\n";
    std::istringstream in{ "Hype 3 Ditto 4 OMG 5" };
    playlist p1{ makePlaylist(in, 3) };
    p1.setBest(1);
    std::cout << p1 << p1.totalMinutes() << "\n";

    std::cout << "[2]\n";
    playlist p2;
    p2 = p1;
    p2[0] = song{ "Super", 2 };
    p2.setBest(0);
    std::cout << p1 << p2;

    std::cout << "[3]\n";
    auto sp1{ std::make_shared<playlist>(p1) };
    std::shared_ptr<playlist> sp2{ sp1 };
    std::weak_ptr<playlist> wp{ sp1 };
    (*sp2)[2] = song{ "ETA", 3 };
    std::cout << (*sp1)[2] << p1[2];
    std::cout << sp1.use_count() << " " << sp2.use_count() << "\n";

    std::cout << "[4]\n";
    std::unique_ptr<playlist> up{ std::make_unique<playlist>(std::move(p1)) };
    std::cout << p1 << up->size() << "\n";
    p1 = std::move(*up);
    std::cout << *up << p1.size() << "\n";

    std::cout << "[5]\n";
    sp1.reset();
    std::cout << (wp.expired() ? "expired" : "alive") << "\n";
    sp2.reset();
    std::cout << (wp.expired() ? "expired" : "alive") << "\n";

    std::cout << "[6]\n";
    std::vector<playlist> v;
    v.push_back(p1);
    v.push_back(playlist{ 1 });
    for (const auto& e : v) std::cout << e;
    std::cout << v.size() << "/" << v.capacity() << "\n";
    return 0;
}
