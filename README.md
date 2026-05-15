# Objektinis-programavimas

## V3.0 versija

## **Vector** klasės funkcijų aprašymai: ##

1. **pop_back()** - pašalina paskutinį elementą iš vektoriaus. Jei *_size > 0*, tiesiog sumažiname *_size* vienetu. Jei vektorius jau tuščias, grąžinama klaidą *std::out_of_range*.
2. **erase(T* pos)** - pašalina elementą pagal rodyklę (pos):
- patikrina, ar pos yra vektoriaus ribose (data <= pos < data + _size) ir ar vektorius netuščias
- Apskaičiuoja indeksą: index = pos - data
- Perstumia visus elementus po to indekso vienu į kairę
- Sumažina _size
3. **assign(T* first, T* last)** - priskiria vektoriui naujus duomenis iš intervalo [first, last):
- Suskaičiuoja, kiek elementų bus (count)
- Išvalo senus duomenis (clear())
- Jei reikia daugiau vietos nei turima *_capacity* - atlaisvina seną atmintį ir sukuria naują masyvą
- Nukopijuoja elementus iš intervalo į *data*
- Atnaujina *_size*
4. **operator==** - palygina du vektorius:
- Jei dydžiai skiriasi - *false*
- Jei bent vienas elementas skiriasi - *false*
- Jei visi elementai vienodi - *true*
5. **operator[](size_t index)** - leidžia pasiekti elementą pagal indeksą (kaip masyve):
- Jei indeksas už ribų (index >= _size) - klaida
- Kitu atveju grąžina nuorodą į elementą (T&), todėl galima elementą skaityti *(v[1])* ir keisti *(v[1] = 5)*

## std::vector ir Vector klasės objektų užpildymo spartos analizė ir atminties perskirstymo palyginimas ##

Lentelei imami 3 testų duomenys ir pateikiamas jų vidurkis, matuojamas sekundėmis. Testui atlikti buvo naudoti **std::vector** ir **Vector** tipo konteineriai su failais, kuriuose buvo 10000, 100000, 1000000, 10000000 ir 100000000 elementų.

| Failų dydžiai | vector | Nuosava Vector klasė |
| -------- | -------- | -------- |
| 10000 | 0,0001042 | 6,81333E-05 |
| 100000 | 0,0004541 | 0,0004279 |
| 1000000 | 0,003626267 | 0,0032637 |
| 10000000 | 0,043559767 | 0,043039633 |
| 100000000 | 0,368765333 | 0,409501667 |

Kaip matome, su mažesnės apimties failais nuosava klasė **Vector** objektus užpildydavo greičiau.

Užpildant 100000000 elementų vektorių, tiek **std::vector**, tiek **Vector** atmintį perskirstė 27 kartus.

## std::vector ir Vector klasės objektų funkcijų spartos analizė ##

Kiekvienai lentelei imami 3 testų duomenys ir pateikiamas jų vidurkis, matuojamas sekundėmis. Testui atlikti buvo naudoti **std::vector** ir **Vector** tipo konteineriai.

**std::vector analizė**

| Failų dydžiai | 100000 dydžio failas | 1000000 dydžio failas | 10000000 dydžio failas |
| -------- | -------- | -------- | -------- |
| Failo nuskaitymas | 0,234228667 | 3,44333 | 19,3182 |
| Rikiavimas | 0,127980667 | 1,722416667 | 21,453 |
| Skirstymas į 2 kategorijas | 0,019669367 | 0,213469 | 1,47654 |
| Spausdinimas | 0,310449333 | 2,115636667 | 29,9362 |
| Iš viso | 0,694103 | 7,495836667 | 72,1852 |

**Vector analizė**

| Failų dydžiai | 100000 dydžio failas | 1000000 dydžio failas | 10000000 dydžio failas |
| -------- | -------- | -------- | -------- |
| Failo nuskaitymas | 0,247238 | 3,25985 | 18,28723333 |
| Rikiavimas | 0,122469667 | 1,99058 | 22,06856667 |
| Skirstymas į 2 kategorijas | 0,016863033 | 0,185901333 | 1,356126667 |
| Spausdinimas | 0,220026 | 2,772513333 | 23,42366667 |
| Iš viso | 0,608370667 | 8,20978 | 65,138 |

Kaip matome, nuosava klasė **Vector** dažniau veikdavo greičiau negu **std::vector**.