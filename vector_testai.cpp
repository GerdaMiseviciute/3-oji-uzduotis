#include "catch.hpp"
#include "mylib.h"

TEST_CASE("Konstruktoriai ir rule of five", "[vector]")
{
    SECTION("Default konstruktorius")
    {
        Vector<int>v;
        REQUIRE(v.capacity()==0);
        REQUIRE(v.empty());
    }

    SECTION("Konstruktorius su dydzio parametru", "[vector]")
    {
        Vector<int>v(5);
        REQUIRE(v.size()==5);
        REQUIRE(v.capacity()==5);
    }

    SECTION("Konstruktorius su dydzio ir reiksmiu parametrais", "[vector]")
    {
        Vector<int>v(5, 3);
        REQUIRE(v.size()==5);
        REQUIRE(v.capacity()==5);
        for(int i=0; i<v.size(); i++)
            REQUIRE(v[i]==3);    
    }

    SECTION("Initializer list", "[vector]")
    {
        vector<int>v={4, 2, 6, 10, 5};
        int m[]={4, 2, 6, 10, 5};
        REQUIRE(v.size()==5);
        for(int i=0; i<v.size(); i++)
            REQUIRE(v[i]==m[i]);
    }

    SECTION("Copy konstruktorius")
    {
        Vector<int>v={2, 4, 6, 3};
        Vector<int>a(v);
        REQUIRE(a==v);
        REQUIRE(a.capacity()==v.capacity());

        a.at(0)=9;
        REQUIRE(a.at(0)==9);
        REQUIRE(v.at(0)==2);
    }

    SECTION("Copy priskyrimas")
    {
        Vector<int>v={2, 4, 6, 3};
        Vector<int>a;
        a=v;
        REQUIRE(a==v);
        REQUIRE(a.capacity()==v.capacity());

        a.at(0)=9;
        REQUIRE(a.at(0)==9);
        REQUIRE(v.at(0)==2);
    }

    SECTION("Move konstruktorius")
    {
        Vector<int>v={2, 4, 6, 3};
        Vector<int>a(std::move(v));
        REQUIRE(a.size()==4);
        REQUIRE(a.at(0)==2);
        REQUIRE(a.at(1)==4);
        REQUIRE(a.at(2)==6);
        REQUIRE(a.at(3)==3);
        REQUIRE(v.empty());
    }

    SECTION("Move priskyrimas")
    {
        Vector<int>v={2, 4, 6, 3};
        Vector<int>a;
        a=std::move(v);
        REQUIRE(a.size()==4);
        REQUIRE(a.at(0)==2);
        REQUIRE(a.at(1)==4);
        REQUIRE(a.at(2)==6);
        REQUIRE(a.at(3)==3);
        REQUIRE(v.empty());
    }

    SECTION("Assign")
    {
        Vector<int>v;
        v.push_back(1);
        v.push_back(2);
        
        REQUIRE(v.size() == 2);
        REQUIRE(v[0] == 1);
        REQUIRE(v[1] == 2);

        v.assign(5, 3);
        REQUIRE(v.size()==5);
        REQUIRE(v.capacity()==5);
        for(int i=0; i<v.size(); i++)
            REQUIRE(v[i]==3);    
    }

    SECTION("Assign (range)")
    {
        Vector<int>v={2,6,9,5,7,3};
        Vector<int>a;
        a.assign(v.begin()+1, v.begin()+4);
        REQUIRE(a.size()==3);
        REQUIRE(a.capacity()==3);
        for(int i=0; i<a.size(); i++)
            REQUIRE(a[i]==v[i+1]);
    }
}

TEST_CASE("Element access", "[vector]")
{
    Vector<int>v={3, 5, 7, 2, 8};
    const Vector<int>c={3, 5, 7, 2, 8};
    SECTION("at")
    {
        REQUIRE(v.at(0)==3);
        REQUIRE(c.at(0)==3);
        REQUIRE(v.at(1)==5);
        REQUIRE(c.at(1)==5);
        REQUIRE(v.at(2)==7);
        REQUIRE(c.at(2)==7);
        REQUIRE(v.at(3)==2);
        REQUIRE(c.at(3)==2);
        REQUIRE(v.at(4)==8);
        REQUIRE(c.at(4)==8);
        REQUIRE_THROWS_AS(v.at(5), std::out_of_range);
        REQUIRE_THROWS_AS(c.at(5), std::out_of_range);
        REQUIRE_THROWS_AS(v.at(-1), std::out_of_range);
        REQUIRE_THROWS_AS(c.at(-1), std::out_of_range);
    }

    SECTION("operator[]")
    {
        REQUIRE(v[0]==3);
        REQUIRE(c[0]==3);
        REQUIRE(v[1]==5);
        REQUIRE(c[1]==5);
        REQUIRE(v[2]==7);
        REQUIRE(c[2]==7);
        REQUIRE(v[3]==2);
        REQUIRE(c[3]==2);
        REQUIRE(v[4]==8);
        REQUIRE(c[4]==8);
        REQUIRE_THROWS_AS(v[5], std::out_of_range);
        REQUIRE_THROWS_AS(c[5], std::out_of_range);
        REQUIRE_THROWS_AS(v[-1], std::out_of_range);
        REQUIRE_THROWS_AS(c[-1], std::out_of_range);
    }

    SECTION("front()")
    {
        REQUIRE(v.front()==3);
        REQUIRE(c.front()==3);
    }

    SECTION("back()")
    {
        REQUIRE(v.back()==8);
        REQUIRE(c.back()==8);
    }

    SECTION("begin() ir cbegin()")
    {
        REQUIRE(*v.begin()==3);
        REQUIRE(*c.begin()==3);
        REQUIRE(*c.cbegin()==3);
    }

    SECTION("rbegin()")
    {
        REQUIRE(*v.rbegin()==8);
        REQUIRE(*c.rbegin()==8);
    }

    SECTION("end()")
    {
        REQUIRE(*(v.end()-1)==8);
        REQUIRE(*(c.end()-1)==8);
    }

    SECTION("rend()")
    {
        REQUIRE(*(v.rend()+1)==3);
        REQUIRE(*(c.rend()+1)==3);
    }
}

TEST_CASE("Capacity", "[vector]")
{
    Vector<int> v;

    SECTION("empty()")
    {
        REQUIRE(v.empty());
        REQUIRE(v.size() == 0);
    }

    SECTION("size() and capacity()")
    {
        v.push_back(1);
        v.push_back(2);

        REQUIRE_FALSE(v.empty());
        REQUIRE(v.size() == 2);
        REQUIRE(v.capacity() >= 2);  
    }

    SECTION("max_size()")
    {
        REQUIRE(v.max_size() > 100000);  
    }

    SECTION("reserve()")
    {
        size_t s = v.capacity();
        v.reserve(s + 10);
        REQUIRE(v.capacity() == s + 10);
        REQUIRE(v.size()==0);
    }

    SECTION("reserve()")
    {
        v.reserve(100);
        size_t cap = v.capacity();
        v.reserve(50);  
        REQUIRE(v.capacity() == cap);
        REQUIRE(v.size()==0);
    }

    SECTION("shrink_to_fit()")
    {
        for (int i = 0; i < 5; ++i)
        {
            v.push_back(i);
        }
        v.reserve(100);
        REQUIRE(v.capacity() >= 100);
        v.shrink_to_fit();
        REQUIRE(v.capacity() == v.size());
    }
}

TEST_CASE("Modifiers", "[vector]")
{
    SECTION("clear()")
    {
        Vector<int> v={1, 4, 6, 3, 7};
        REQUIRE_FALSE(v.size()==0);
        REQUIRE_FALSE(v.capacity()==0);
        v.clear();

        REQUIRE(v.size()==0);
        REQUIRE(v.capacity()==0);
    }

    SECTION("insert() (vienas elementas)")
    {
        Vector<int> v;
        v.push_back(1);
        v.push_back(3);

        v.insert(v.begin()+1, 2);  

        REQUIRE(v.at(0)==1);
        REQUIRE(v.at(1)==2);
        REQUIRE(v.at(2)==3);

        Vector<int> v2;
        REQUIRE_THROWS_AS(v.insert(v2.begin()+1, 10), std::out_of_range);
    }

    SECTION("insert() (range)")
    {
        Vector<int> v;
        v.push_back(1);
        v.push_back(3);

        v.insert(v.begin()+1, 2, 8); 
        
        REQUIRE(v.at(0)==1);
        REQUIRE(v.at(1)==8);
        REQUIRE(v.at(2)==8);
        REQUIRE(v.at(3)==3);

        Vector<int> v2;
        REQUIRE_THROWS_AS(v.insert(v2.begin()+1, 10, 2), std::out_of_range);
    }

    SECTION("erase() (vienas elementas)")
    {
        Vector<int> v;
        v.push_back(1);
        v.push_back(2);
        v.push_back(3);

        v.erase(v.begin()+1); 

        REQUIRE(v.size()==2);
        REQUIRE(v.at(0)==1);
        REQUIRE(v.at(1)==3);
    }

    SECTION("erase() (range)")
    {
        Vector<int> v;
        for (int i=1; i<=5; ++i)
            v.push_back(i);

        v.erase(v.begin()+1, v.begin()+4); 

        REQUIRE(v.size()==2);
        REQUIRE(v.at(0)==1);
        REQUIRE(v.at(1)==5);
    }

    SECTION("push_back()"){
        Vector<int> v;
        v.push_back(42);

        REQUIRE(v.size()==1);
        REQUIRE(v.at(0)==42);
    }

     SECTION("pop_back()"){
        Vector<int> v;
        v.push_back(10);
        v.push_back(20);
        v.pop_back();

        REQUIRE(v.size()==1);
        REQUIRE(v.at(0)==10);
    }

    SECTION("resize()"){
        Vector<int> v;
        v.reserve(2);
        v.push_back(1);
        v.push_back(2);
        v.push_back(3); 

        REQUIRE(v.size()==3);
        REQUIRE(v.at(0)==1);
        REQUIRE(v.at(1)==2);
        REQUIRE(v.at(2)==3);
        REQUIRE(v.capacity()>=3);
    }

    SECTION("swap()")
    {
        Vector<int> a, b;
        a.push_back(1);
        a.push_back(2);
        b.push_back(10);

        swap(a, b);

        REQUIRE(a.size()==1);
        REQUIRE(a.at(0)==10);
        REQUIRE(b.size()==2);
        REQUIRE(b.at(0)==1);
        REQUIRE(b.at(1)==2);
    }
}

TEST_CASE("Operatoriai", "[vector]")
{
    SECTION("== operatorius")
    {
        Vector<int>v={1, 2, 3, 4, 5};
        Vector<int>b={1, 2, 3, 4, 5};
        REQUIRE(v==b);
    }

    SECTION("!= operatorius")
    {
        Vector<int>v={1, 2, 3, 4, 5};
        Vector<int>a={1, 2, 3, 4};
        Vector<int>b={3, 2, 3, 4, 5};
        REQUIRE(v!=b);
        REQUIRE(a!=v);
    }
}
// TEST_CASE("Konstruktorius su dydzio parametru", "[vector]")
// {
    
// }
// TEST_CASE("Konstruktorius su dydzio ir reiksmiu parametrais", "[vector]")
// {
    
// }
// TEST_CASE("Initializer list", "[vector]")
// {
// }
// TEST_CASE("Initializer list", "[vector]")
// {

// }
