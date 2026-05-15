#include <iostream>
#include "catch.hpp"
#include "mylib.h"

TEST_CASE("Default konstruktorius", "[vector]")
{
    Vector<int>v;
    REQUIRE(v.size()==0);
    REQUIRE(v.capacity()==0);
    REQUIRE(v.empty());
}
TEST_CASE("Konstruktorius su dydzio parametru", "[vector]")
{
    Vector<int>v(5);
    REQUIRE(v.size()==5);
    REQUIRE(v.capacity()==5);
    // for(int i=0; i<v.size(); i++)
    //     REQUIRE(v[i]==0);
}
TEST_CASE()
{
    
}
