#include <iostream>
#include "catch.hpp"
#include "mylib.h"
TEST_CASE("Studento default konstruktorius", "[Studentas]")
{
    Studentas stud;
    REQUIRE(stud==Studentas("Vardas", "Pavarde", { }, 0));
}
TEST_CASE("Studento konstruktorius su parametrais", "[Studentas]")
{
    Studentas Stud("Vardenis", "Pavardenis", {5, 8, 3}, 9);
    REQUIRE(Stud==Studentas("Vardenis", "Pavardenis", {5, 8, 3}, 9));
}
// TEST_CASE("Destruktorius", "[Destruktorius]")
// {
//     {
//         Studentas s("Vardenis", "Pavardenis", {5,8,3}, 9);
//         s.~Studentas();
//         REQUIRE(s.Clear()==true);
//     }
// }
TEST_CASE("Studento kopijavimo konstruktorius", "[Studentas]")
{
    Studentas Stud("Vardenis", "Pavardenis", {5, 8, 3}, 9);
    Studentas stud(Stud);
    REQUIRE(stud==Stud);
}
TEST_CASE("Studento kopijavimo priskyrimas", "[Studentas]")
{
    Studentas Stud("Vardenis", "Pavardenis", {5, 8, 3}, 9);
    Studentas stud;
    stud=Stud;
    REQUIRE(stud==Stud);
}
TEST_CASE("Studento move konstruktorius", "[Studentas]")
{
    Studentas Stud("Vardenis", "Pavardenis", {5, 8, 3}, 9);
    Studentas stud(std::move(Stud));
    REQUIRE(stud==Studentas("Vardenis", "Pavardenis", {5, 8, 3}, 9));
    REQUIRE(Stud.Clear()==true);
}
TEST_CASE("Studento move priskyrimas", "[Studentas]")
{
    Studentas Stud("Vardenis", "Pavardenis", {5, 8, 3}, 9);
    Studentas stud;
    stud=std::move(Stud);
    REQUIRE(stud==Studentas("Vardenis", "Pavardenis", {5, 8, 3}, 9));
    REQUIRE(Stud.Clear()==true);
}
TEST_CASE("Studento ivesties metodas", "[Studentas]")
{
    std::istringstream in("Jonas Jonaitis 10 9 8 7");
    Studentas s;
    in >> s;
    REQUIRE(s.getVardas()=="Jonas");
    REQUIRE(s.getPavarde()=="Jonaitis");
    REQUIRE(s.getEgzaminas()==7);
}
TEST_CASE("Studento isvesties metodas", "[Studentas]")
{
    Studentas s1("Jonas", "Jonaitis", {10, 9, 8}, 7);
    std::ostringstream out;
    out << s1;
    REQUIRE(out.str().find("Jonas") != string::npos);
    REQUIRE(out.str().find("Jonaitis") != string::npos);
}
TEST_CASE("Studento getteriai", "[Studentas]")
{
    Studentas Stud("Vardenis", "Pavardenis", {5, 8, 3}, 9);
    REQUIRE(Stud.getVardas()=="Vardenis");
    REQUIRE(Stud.getPavarde()=="Pavardenis");
    REQUIRE(Stud.getEgzaminas()==9);
    REQUIRE(Stud.getGalutinis()==Stud.Galutinis());
    REQUIRE(Stud.getGalutinis_mediana()==Stud.Galutinis_mediana());
}
