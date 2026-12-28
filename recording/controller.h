#pragma once
#include <iosfwd>
#include <random>

namespace recording {
using Play = int (*)(std::mt19937&, std::istream&, std::ostream&);
int run(Play play);
void stop();
}
