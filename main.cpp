#include "funkcijos.h"
#define CATCH_CONFIG_RUNNER
#include "catch.hpp"
void testuoti_vektoriu()
{
    int argc=2;
    char* argv[]={(char*)"testai", (char*)"[vector]"};
    Catch::Session().run(argc, argv);
}
void testuoti()
{
    int argc=2;
    char* argd[]={(char*)"testai", (char*)"[Studentas]"};
    Catch::Session().run(argc, argd);
}

int main()
{
    srand(static_cast<unsigned>(time(NULL)));

    int choice;
    cout<<"===Meniu==="<<endl;
    cout<<"1. Naudoti vektorius"<<endl;
    cout<<"2. Naudoti list"<<endl;
    cout<<"3. Naudoti deque"<<endl;
    cout<<"4. Programos testavimas 1 (failu generavimas)"<<endl;
    cout<<"5. Programos testavimas 2 (generuotu failu apdorojimas)"<<endl;
    cout<<"6. Programos testavimas 3 (strategiju lyginimas)"<<endl;
    cout<<"7. Greiciausios strategijos spartos analize su skirtingais optimizavimo flag'ais"<<endl;
    cout<<"8. Testuoti vector ir Vector uzpildymo sparta ir lyginti atminties perskistymo skaiciu"<<endl;
    cout<<"9. Std::vector ir Vector operaciju spartos analize"<<endl;
    cout<<"10. Testuoti Studento konstruktoriu, kopijavimo, perkelimo metodus ir kitas operacijas"<<endl;
    cout<<"11. Testuoti nuosavos Vector klases funkcijas"<<endl;
    cout<<"12. Baigti darba"<<endl;
    while(true)
    {
        try
        {
            cin>>choice;
            if(cin.fail() || choice<1 || choice>12)
                throw std::runtime_error("Iveskite skaiciu 1-12: ");

            cin.ignore(1000, '\n');
            break;
        }
        catch(const std::exception& e)
        {
            cerr<<"Klaida! "<<e.what()<<endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
    switch(choice)
    {
        case 1:
        {
            Vector<Studentas> studentai;
            vector_list_deque(studentai);
            break;
        }
        case 2:
        {    
            list<Studentas> studentai;
            vector_list_deque(studentai);
            break;
        }
        case 3:
        {
            deque<Studentas> studentai;
            vector_list_deque(studentai);
            break;
        }
        case 4:
        {
            testas_1(1000);
            testas_1(10000);
            testas_1(100000);
            testas_1(1000000);
            testas_1(10000000);
            exit(0);
        }
        case 5:
        {
            Vector<Studentas> studentai;
            list<Studentas> studentai1;
            deque<Studentas> studentai2;
            cout<<"1000 irasu failai:"<<endl;
            cout<<"Vector testas:"<<endl;
            testas_2(studentai, 1000);
            cout<<"List testas:"<<endl;
            testas_2(studentai1, 1000);
            cout<<"Deque testas:"<<endl;
            testas_2(studentai2, 1000);

            cout<<"10000 irasu failai:"<<endl;
            cout<<"Vector testas:"<<endl;
            testas_2(studentai, 10000);
            cout<<"List testas:"<<endl;
            testas_2(studentai1, 10000);
            cout<<"Deque testas:"<<endl;
            testas_2(studentai2, 10000);

            cout<<"100000 irasu failai:"<<endl;
            cout<<"Vector testas:"<<endl;
            testas_2(studentai, 100000);
            cout<<"List testas:"<<endl;
            testas_2(studentai1, 100000);
            cout<<"Deque testas:"<<endl;
            testas_2(studentai2, 100000);

            cout<<"1000000 irasu failai:"<<endl;
            cout<<"Vector testas:"<<endl;
            testas_2(studentai, 1000000);
            cout<<"List testas:"<<endl;
            testas_2(studentai1, 1000000);
            cout<<"Deque testas:"<<endl;
            testas_2(studentai2, 1000000);

            cout<<"10000000 irasu failai:"<<endl;
            cout<<"Vector testas:"<<endl;
            testas_2(studentai, 10000000);
            cout<<"List testas:"<<endl;
            testas_2(studentai1, 10000000);
            cout<<"Deque testas:"<<endl;
            testas_2(studentai2, 10000000);
            exit(0);
        }
        case 6:
        {
            Vector<Studentas> studentai;
            list<Studentas> studentai1;
            deque<Studentas> studentai2;
            cout<<"1000 irasu failai:"<<endl;
            cout<<"--Vector--"<<endl;
            testas_3(studentai, 1000);
            cout<<"--List--"<<endl;
            testas_3(studentai1, 1000);
            cout<<"--Deque--"<<endl;
            testas_3(studentai2, 1000);
            
            cout<<endl<<"10000 irasu failai:"<<endl;
            cout<<"--Vector--"<<endl;
            testas_3(studentai, 10000);
            cout<<"--List--"<<endl;
            testas_3(studentai1, 10000);
            cout<<"--Deque--"<<endl;
            testas_3(studentai2, 10000);

            cout<<endl<<"100000 irasu failai:"<<endl;
            cout<<"--Vector--"<<endl;
            testas_3(studentai, 100000);
            cout<<"--List--"<<endl;
            testas_3(studentai1, 100000);
            cout<<"--Deque--"<<endl;
            testas_3(studentai2, 100000);
            
            cout<<endl<<"1000000 irasu failai:"<<endl;
            cout<<"--Vector--"<<endl;
            testas_3(studentai, 1000000);
            cout<<"--List--"<<endl;
            testas_3(studentai1, 1000000);
            cout<<"--Deque--"<<endl;
            testas_3(studentai2, 1000000);

            cout<<endl<<"10000000 irasu failai:"<<endl;
            cout<<"--Vector--"<<endl;
            testas_3(studentai, 10000000);
            cout<<"--List--"<<endl;
            testas_3(studentai1, 10000000);
            cout<<"--Deque--"<<endl;
            testas_3(studentai2, 10000000);

            break;
        }
        case 7:
        {
            Vector<Studentas> studentai;
            dar_vienas_testas(studentai, 100000);
            dar_vienas_testas(studentai, 1000000);
            exit(0);
        }
        case 8:
        {
            spartos_analize(10000);
            spartos_analize(100000);
            spartos_analize(1000000);
            spartos_analize(10000000);
            spartos_analize(100000000);
            atminties_perskirstymai();
            exit(0);
        }
        case 9:
        {
            Vector<Studentas> studentai;
            vector<Studentas> studentai1;
            cout<<endl<<"100000 irasu failai:"<<endl;
            cout<<"--std::vector--"<<endl;
            dar_vienas_testas(studentai, 100000);
            cout<<"--Vector--"<<endl;
            dar_vienas_testas(studentai1, 100000);

            cout<<endl<<"1000000 irasu failai:"<<endl;
            cout<<"--std::vector--"<<endl;
            dar_vienas_testas(studentai, 1000000);
            cout<<"--Vector--"<<endl;
            dar_vienas_testas(studentai1, 1000000);

            cout<<endl<<"10000000 irasu failai:"<<endl;
            cout<<"--std::vector--"<<endl;
            dar_vienas_testas(studentai, 10000000);
            cout<<"--Vector--"<<endl;
            dar_vienas_testas(studentai1, 10000000);
            exit(0);
        }
        case 10:
        {
            testuoti();
            exit(0);
        }
        case 11:
        {
            testuoti_vektoriu();
            exit(0);
        }
        
        case 12:
            exit(0);
    }

    return 0;
}