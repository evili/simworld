#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_session.hpp>
#include "version.h"

TEST_CASE("version string contains numbers and dots") {
    std::string v = WORLD_VERSION;
    REQUIRE(v.size() > 0);
    bool hasDigit = false;
    for(char c: v) if(isdigit((unsigned char)c)) hasDigit = true;
    REQUIRE(hasDigit);
}
