#ifndef MYLIB_H
#define MYLIB_H
#include <iostream>
#include <ctime>
#include <stdexcept>
#include <exception>
#include <list>
#include <deque>
#include <type_traits>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <cstdlib>
#include <numeric>
#include <chrono>
using std::cin;
using std::cout;
using std::vector;
using std::list;
using std::deque;
using std::left;
using std::setw;
using std::string;
using std::endl;
using std::fixed;
using std::setprecision;
using std::sort;
using std::accumulate;
using std::ofstream;
using std::ifstream;
using std::cerr;
using std::chrono::high_resolution_clock;
using std::chrono::duration;
using std::istringstream;
using std::ostringstream;
using std::terminate;

// struct Studentas
// {
//     string vardas, pavarde;
//     vector<int> pazymiai;
//     int egzaminas;
//     double galutinis;
//     double galutinis_mediana;
// };

class Zmogus
{
    private:
        string vardas;
        string pavarde;
    public:
        //!Default konstruktorius
        Zmogus()
        {
            vardas="Vardas";
            pavarde="Pavarde";
        }
        //!Konstruktorius su parametrais
        Zmogus(string A, string B) : vardas{A}, pavarde{B} {}
        string getVardas() const
        {
            return vardas;
        }
        string getVardas() { return vardas; }
        void setVardas(const string& v) { vardas = v; }
        string getPavarde() const
        {
            return pavarde;
        }
        string getPavarde() { return pavarde; }
        void setPavarde(const string& p) { pavarde = p;}
        //!Kopijavimo konstruktorius
        Zmogus(const Zmogus & s) : vardas{s.vardas}, pavarde{s.pavarde} {}
        //!Move konstruktorius
        Zmogus(Zmogus && s) : vardas{s.vardas}, pavarde{s.pavarde} 
        {
            s.vardas.clear();
            s.pavarde.clear();
        }
        //!Kopijavimo priskyrimas
        Zmogus & operator=(const Zmogus& s)
        {
            if(&s == this)
                return *this;
            vardas=s.vardas;
            pavarde=s.pavarde;
            return *this;
        }
        //!Move priskyrimas
        Zmogus & operator=(Zmogus&& s)
        {
            if(&s == this)
                return *this;
            vardas=s.vardas;
            pavarde=s.pavarde;

            s.vardas.clear();
            s.pavarde.clear();
            return *this;
        }
        virtual void Spausdinti() const = 0;
        //!Destruktorius 
        virtual ~Zmogus()
        {
            vardas.clear();
            pavarde.clear();
        }

};
class Studentas : public Zmogus 
{
    private:
        int egzaminas;
        double galutinis;
        double galutinis_mediana;
        vector<int>pazymiai;
    public:
        //!Default konstruktorius
        Studentas() : Zmogus()
        {
            egzaminas=0;
            galutinis=0;
            galutinis_mediana=0;
        }
        //!Konstruktorius su parametrais
        Studentas(string A, string B, vector<int>C, int D) : Zmogus(A, B), pazymiai{C}, egzaminas{D} 
        {
            galutinis = Galutinis();
            galutinis_mediana = Galutinis_mediana();
        }
        int getEgzaminas() const
        {
            return egzaminas;
        }
        int getEgzaminas() { return egzaminas; }
        double getGalutinis() const
        {
            return galutinis;
        }
        double getGalutinis() { return galutinis; }
        double getGalutinis_mediana() const
        {
            return galutinis_mediana;
        }
        double getGalutinis_mediana() { return galutinis_mediana; }
        //!Kopijavimo konstruktorius
        Studentas(const Studentas & s) : Zmogus(s), pazymiai{s.pazymiai}, egzaminas{s.egzaminas}, galutinis{s.galutinis}, galutinis_mediana{s.galutinis_mediana} {}
        //!Move konstruktorius
        Studentas(Studentas && s) : Zmogus(std::move(static_cast<Zmogus&>(s))), pazymiai{std::move(s.pazymiai)}, egzaminas{s.egzaminas}, galutinis{s.galutinis}, galutinis_mediana{s.galutinis_mediana}
        {
            s.pazymiai.clear();
            s.egzaminas=0;
            s.galutinis=0;
            s.galutinis_mediana=0;
        }
        //!Kopijavimo priskyrimas
        Studentas & operator=(const Studentas& s)
        {
            if(&s == this)
                return *this;
            Zmogus::operator=(s);
            pazymiai.clear();
            pazymiai=s.pazymiai;
            egzaminas=s.egzaminas;
            galutinis=s.galutinis;
            galutinis_mediana=s.galutinis_mediana;
            return *this;
        }
        //!Move priskyrimas
        Studentas & operator=(Studentas&& s)
        {
            if(&s == this)
                return *this;
            Zmogus::operator=(std::move(static_cast<Zmogus&>(s)));
            pazymiai.clear();
            pazymiai=s.pazymiai;
            egzaminas=s.egzaminas;
            galutinis=s.galutinis;
            galutinis_mediana=s.galutinis_mediana;

            s.pazymiai.clear();
            s.egzaminas=0;
            s.galutinis=0;
            s.galutinis_mediana=0;
            return *this;
        }
        void Spausdinti() const override 
        {
            cout<<getVardas()<<" "<<getPavarde()<<endl;
        }
        //!Įvesties metodas vieno žmogaus duomenims nuskaityti
        friend std::istream& operator>>(std::istream& in, Studentas& A)
        {
            string temp_vardas, temp_pavarde;
            in>>temp_vardas>>temp_pavarde;
            A.setVardas(temp_vardas);
            A.setPavarde(temp_pavarde);
            int x;
            while(in>>x)
            {
                A.pazymiai.push_back(x);
            }
            if(!A.pazymiai.empty())
            {
                A.egzaminas=A.pazymiai.back();
                A.pazymiai.pop_back();
            }
            A.galutinis = A.Galutinis();
            A.galutinis_mediana = A.Galutinis_mediana();
            return in;
        }
        //!Išvesties metodas vieno žmogaus duomenims išspausdinti
        friend std::ostream& operator<<(std::ostream& out, const Studentas& A)
        {
            out<<left<<setw(20)<<A.getVardas()<<setw(20)<<A.getPavarde()<<setw(20)<<fixed<<setprecision(2)<<A.galutinis<<setw(20)<<fixed<< setprecision(2)<<A.galutinis_mediana<<endl;
            return out;
        }
        //!Funkcija, apskaičiuojanti galutinį studento balą pagal vidurkį
        double Galutinis() 
        {
            return (pazymiai.empty()) ? egzaminas*0.6 : accumulate(pazymiai.begin(), pazymiai.end(), 0.0)/pazymiai.size()*0.4 + egzaminas*0.6;
        }
        //!Funkcija, apskaičiuojanti galutinį studento balą pagal medianą
        double Galutinis_mediana()
        {
            sort(pazymiai.begin(), pazymiai.end());
            if(pazymiai.empty())
                return egzaminas*0.6;
            else return (pazymiai.size()%2==1) ? pazymiai[pazymiai.size()/2]*0.4+egzaminas*0.6 : (pazymiai[pazymiai.size()/2]+pazymiai[pazymiai.size()/2-1])/2.0*0.4+egzaminas*0.6;
        }
        //!Destruktorius        
        ~Studentas()
        {
            pazymiai.clear();
            egzaminas=0;
            galutinis=0;
            galutinis_mediana=0;
        }
        //!Metodas, palyginantis du studentus, ir grąžinantis 'true', jei jų duomenys sutampa, ir 'false', jei nesutampa
        bool operator ==(const Studentas A) const
        {
            if(getVardas()==A.getVardas() && getPavarde()== A.getPavarde() && getEgzaminas()==A.getEgzaminas() && getGalutinis()==A. getGalutinis() && getGalutinis_mediana()==A.getGalutinis_mediana())
                return true;
            else return false;
        }
        //!Metodas, patikrinantis, ar visi duomenys buvo ištrinti
        bool Clear()
        {
            return (getVardas().empty()) && (getPavarde().empty()) && (pazymiai.empty()) && (egzaminas==0) && (galutinis==0) && (galutinis_mediana==0);
        }
};
template <typename T>
class Vector
{
    private:
        T* data;
        size_t _size;
        size_t _capacity;

        void resize()
        {
            size_t new_capacity=(_capacity==0) ? 1 : _capacity*2;
            T* new_data=new T[new_capacity];
            for(int i=0; i<_size; i++)
            {
                new_data[i]=data[i];
            }
            delete [] data;
            data=new_data;
            _capacity=new_capacity;
        }
    public:
        Vector() : _size{0}, _capacity{0}, data{nullptr} {}
        Vector(int s)
        {
            _size=s;
            _capacity=s;
            data=new T[s];
        }
        Vector(size_t s, T val)
        {
            _size=s;
            _capacity=s;
            data=new T[s];
            std::fill_n(data, s, val);
        }
        ~Vector()
        {
            delete [] data;
            _size=0;
            _capacity=0;
        }
        void push_back(const T& value)
        {
            if(_size>=_capacity)
                resize();
            data[_size]=value;
            _size++;
        }
        void pop_back()
        {
            try
            {
                if(_size>0)
                {
                    _size--;
                }
                else throw std::out_of_range("Vektorius jau tuscias");
            }
            catch (const std::out_of_range& e)
            {
                cout << e.what();
                exit(0);
            }
        }
        void reserve(size_t new_capacity)
        {
            if(new_capacity<=_capacity)
                return;
            T* new_data=new T[new_capacity];
            for(size_t i=0; i<_size; i++)
            {
                new_data[i]=data[i];
            }
            delete [] data;
            data=new_data;
            _capacity=new_capacity;
        }
        void resize(size_t new_size, const T& value=T())
        {
            try
            {
                if(new_size>=0)
                {
                    if(new_size>_capacity)
                        reserve(std::max(new_size, _capacity*2));
                    if(new_size>_size)
                    {
                        for(size_t i=_size; i<new_size; i++)
                            data[i]=value;
                    }
                    _size=new_size;
                }
                else throw std::exception("Netinkamas dydis");
            }
            catch (const std::exception& e)
            {
                cout << e.what();
                exit(0);
            }            
        }
        void clear()
        {
            _size=0;
            _capacity=0;
            delete [] data;
            data=nullptr;
        }
        void shrink_to_fit()
        {
            if(_size==_capacity)
                return;
            T* new_data=new T[_size];
            for(size_t i=0; i<_size; i++)
                new_data[i]=data[i];
            delete [] data;
            data=new_data;
            _capacity=_size;
        }
        void insert(T* pos, const T& value)
        {
            try
            {
                


                if(_size>0)
                {
                    size_t index = pos - data;
                    cout<<index<<endl;
                    if(index<=_size)
                    {
                        if(_size==_capacity)
                            resize();
                        pos = data + index;
                        for(T* p=data+_size; p>pos; --p)
                            *p=*(p-1);
                        *pos=value;
                        _size++;
                    }
                    else throw std::out_of_range("Indeksas uz vektoriaus ribu");    
                }
                else if(_size==0 && pos==begin())
                    push_back(value);
                else throw std::out_of_range("Netinkamas indeksas"); 
            }
            catch(const std::exception& e)
            {
                cout<<e.what();
                exit(0);
            }
        } 
        void insert(T* pos, int count, const T& value)
        {
            try
            {
                if(_size>0)
                {
                    size_t index = pos - data;
                    if(index<=_size)
                    {
                        if(_size+count>_capacity)
                            reserve(_size+count);
                        pos = data + index;
                        for(T* p=data+_size+count-1; p>pos; --p)
                            *p=*(p-count);
                        for(T* p=pos; p<pos+count; p++)
                        {
                            *p=value;
                            _size++;
                        }    
                    }
                    else throw std::out_of_range("Indeksas uz vektoriaus ribu");    
                }
                else if(_size==0 && pos==begin())
                {
                    for(int i=0; i<count; i++)
                        push_back(value);
                }
                else throw std::out_of_range("Netinkamas indeksas"); 
                
            }
            catch(const std::exception& e)
            {
                cout<<e.what();
                exit(0);
            }
            
            
        }
        void erase(T* pos)
        {
            try
            {
                if(pos>=data && pos<data+_size && !empty())
                {
                    size_t index = pos - data;
                    for(size_t i=index; i<_size-1; i++)
                    {
                        data[i]=data[i+1];
                    }
                    _size--;    
                }
                else throw std::out_of_range("Iteratorius uz vektoriaus ribu");
            }
            catch(const std::exception& e)
            {
                cout<<e.what();
                exit(0);
            }
        }
        void erase(T* pos1, T* pos2)
        {
            try
            {
                if(pos1>=data && pos2<=data+_size)
                {
                    size_t index1 = pos1 - data;
                    size_t index2 = pos2 - data;
                    if(index1<=index2)
                    {
                        size_t count = pos2-pos1;
                        for(size_t i=index1; i+count<_size; i++)
                            data[i]=data[i+count];
                        _size-=count;    
                    }
                    else throw std::out_of_range("Netinkami iteratoriai");
                }
                else throw std::out_of_range("Iteratoriai uz vektoriaus ribu");

            }
            catch(const std::exception& e)
            {
                cout<<e.what();
                exit(0);
            }
            
        }
        void assign(size_t count, const T& value)
        {
            clear();
            if(count>_capacity)
            {
                delete [] data;
                _capacity=count;
                data=new T[_capacity];
            }
            for(size_t i=0; i<count; i++)
            {
                data[i]=value;
            }
            _size=count;
        }
        template <typename InputIt>
        void assign(InputIt first, InputIt last)
        {
            size_t count = std::distance(first, last);
            clear();
            
            if (count>_capacity)
            {
                delete[] data;
                _capacity=count;
                data=new T[_capacity];
            }
            
            _size=0;
            for (; first != last; ++first)
            {
                data[_size++]=*first;
            }
        }
        T& front()
        {
            return data[0];
        }
        const T& front() const
        {
            return data[0];
        }
        T& back()
        {
            return data[_size-1];
        }
        const T& back() const
        {
            return data[_size-1];
        }
        T* begin() { return data; }
        const T* begin() const { return data; }
        const T* cbegin() const { return data; }
        T* end() { return data+_size; }
        const T* end() const { return data+_size; }
        const T* cend() const { return data+_size; }
        T* rbegin() { return data+_size-1; }
        const T* rbegin() const { return data+_size-1; }
        T* rend() { return data-1; }
        const T* rend() const { return data-1; }
        size_t size() const { return _size; }
        size_t capacity() const { return _capacity; }
        size_t max_size() const { return std::numeric_limits<size_t>::max() / sizeof(T); }
        bool empty() const { return _size==0; }
        bool operator==(const Vector &A) const
        {
            if(_size!=A._size)
                return false;
            for(int i=0; i<_size; i++)
            {
                if(data[i]!=A.data[i])
                    return false;
            }
            return true;
        }
        bool operator!=(const Vector &A) const
        {
            return !(*this==A);
        }
        T& operator[](size_t index)
        {
            try
            {    
                if(index>=_size || index<0)
                    throw std::out_of_range("Indeksas uz vektoriaus ribu");
            }
            catch (const std::out_of_range& e)
            {
                cout << e.what();
                exit(0);
            }
            return data[index];
        }
        const T& operator[](size_t index) const
        {
            try
            {    
                if(index>=_size || index<0)
                    throw std::out_of_range("Indeksas uz vektoriaus ribu");
            }
            catch (const std::out_of_range& e)
            {
                cout << e.what();
                exit(0);
            }
            return data[index];
        }
        T& at(size_t index)
        {
            try
            {    
                if(index>=_size || index<0)
                    throw std::out_of_range("Indeksas uz vektoriaus ribu");
            }
            catch (const std::out_of_range& e)
            {
                cout << e.what();
                exit(0);
            }
            return data[index];
        }
        const T& at(size_t index) const
        {
            try
            {    
                if(index>=_size || index<0)
                    throw std::out_of_range("Indeksas uz vektoriaus ribu");
            }
            catch (const std::out_of_range& e)
            {
                cout << e.what();
                exit(0);
            }
            return data[index];
        }
        Vector(std::initializer_list<T>il) : _size{static_cast<size_t>(il.size())}, _capacity{static_cast<size_t>(il.size())}, data{new T[il.size()]}
        {
            std::copy(il.begin(), il.end(), data);
        }
        Vector(const Vector& v) : _size{v._size}, _capacity{v._capacity}, data{new T[v._capacity]}
        {
            for(size_t i=0; i<_size; i++)
            {
                data[i]=v.data[i];
            }
        }
        Vector& operator=(Vector & v)
        {
            if(&v == this)
                return *this;
            T* p=new T[v._capacity];
            for(size_t i=0; i<_size; i++)
                p[i]=v.data[i];
            delete [] data;
            data=p;
            _size=v._size;
            _capacity=v._capacity;
            return *this;
        }
        Vector(Vector&& v) : _size{v._size}, _capacity{v._capacity}, data{v.data}
        {
            v.data=nullptr;
            v._size=0;
            v._capacity=0;
        }
        Vector& operator=(Vector&& v)
        {
            if(&v == this)
                return *this;
            delete [] data;
            data=v.data;
            _size=v._size;
            _capacity=v._capacity;
            v.data=nullptr;
            v._size=0;
            v._capacity=0;
            return *this;
        }
        void swap(Vector& a, Vector& b)
        {
            Vector temp { std::move(a) };
            a=std::move(b);
            b=std::move(temp);
        }
};
#endif