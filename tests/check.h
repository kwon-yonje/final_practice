// 채점용 도우미 — 수정하지 마세요.
#pragma once
#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <type_traits>
#include <utility>

#define CHECK(cond, msg)                                       \
    do {                                                       \
        if (!(cond)) {                                         \
            std::cout.flush();                                 \
            std::cerr << "FAIL: " << msg << "\n";              \
            std::exit(2);                                      \
        }                                                      \
    } while (0)

// std::cout으로 나간 출력을 잠깐 가로채기
struct Capture
{
    std::ostringstream buf;
    std::streambuf* old;
    Capture() : old{ std::cout.rdbuf(buf.rdbuf()) } {}
    ~Capture() { std::cout.rdbuf(old); }
    std::string take()
    {
        std::string s = buf.str();
        buf.str("");
        return s;
    }
};

inline std::string show(const std::string& s)
{
    std::string r;
    for (char c : s) r += (c == '\n') ? std::string("\\n") : std::string(1, c);
    return "\"" + r + "\"";
}

#define PASS() do { std::cout.flush(); std::cerr << "PASS\n"; return 0; } while (0)
