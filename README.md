# Objektinis-programavimas

## V1.1 versija

Kiekvienai lentelei imami 3 testų duomenys ir pateikiamas jų vidurkis, matuojamas sekundėmis. Testui atlikti buvo naudoti **vector** tipo konteineriai, atlikti tyrimai su skirtingomis optimizavimo vėliavėlėmis - **o1**, **o2** ir **o3**

**Klasių analizė**

| Failų dydžiai | 100000 dydžio failas | 1000000 dydžio failas |
| -------- | -------- | -------- |
| Failo nuskaitymas | 0,178971333 | 1,711526667 |
| Rikiavimas | 0,247536 | 3,258963333 |
| Skirstymas į 2 kategorijas | 0,0115029 | 0,118587333 |
| Spausdinimas | 0,149683 | 1,124083333 |
| Iš viso | 0,590147 | 6,214986667 |

**Struktūrų analizė**

| Failų dydžiai | 100000 dydžio failas | 1000000 dydžio failas |
| -------- | -------- | -------- |
| Failo nuskaitymas | 0,153855667 | 3,47111 |
| Rikiavimas | 0,0717167 | 0,896167333 |
| Skirstymas į 2 kategorijas | 0,013489367 | 0,237404333 |
| Spausdinimas | 0,122633667 | 1,14252 |
| Iš viso | 0,363875333 | 5,74894 |


***Optimizavimo vėliavėlių analizė***

Matuojamas tik bendras programos veikimo laikas

**100 000 dydžio failas**

| Implementacija | Build flag | Testo vykdymo laikas | .exe failo dydis |
| -------- | -------- | -------- | -------- |
| CLASS | O1 | 0,453891 | 347 KB |
| CLASS | O2 | 0,460904667 | 327 KB |
| CLASS | O3 | 0,470426 | 352 KB |
| STRUCT | O1 | 0,402349667 | 352 KB |
| STRUCT | O2 | 0,378048667 | 319 KB | 
| STRUCT | O3 | 0,387034667 | 334 KB | 

**1 000 000 dydžio failas**

| Implementacija | Build flag | Testo vykdymo laikas | .exe failo dydis |
| -------- | -------- | -------- | -------- |
| CLASS | O1 | 4,51037 | 347 KB |
| CLASS | O2 | 4,501266667 | 327 KB |
| CLASS | O3 | 4,508686667 | 352 KB |
| STRUCT | O1 | 5,888936667 | 352 KB |
| STRUCT | O2 | 5,683196667 | 319 KB |
| STRUCT | O3 | 5,554806667 | 334 KB |

Matome, jog be optimizavimo vėliavėlių programos su klasėmis veikdavo truputį lėčiau negu su struktūromis, tačiau su optimizavimo vėliavėlėmis didesnės apimties failai apdorojami greičiau pasitelkiant klases.

![alt text](<Screenshot 2026-04-03 002301.png>) 
![alt text](<Screenshot 2026-04-03 002413.png>)


## V1.2 versija

| Metodas | Paskirtis |
| -------- | -------- |
| Default konstruktorius | Automatiškai priskiria reikšmes |
| Konstruktorius su parametrais | Priskiria specifines reikšmes |
| Getteriai | Grąžina tam tikro vieno parametro reikšmę |
| Kopijavimo konstruktorius | Nukopijuoja visas tam tikro objekto reikšmes |
| Kopijavimo priskyrimas | Nukopijuoja visas tam tikro objekto reikšmes (skirtumas toks, kad jau yra sukurtas default objektas, kuriam priskiriamos kito objekto reikšmės pasitelkiant = ženklą) |
| Move konstruktorius | Perkelia visas vieno objekto reikšmes į kitą objektą ir ištrina pirmojo reikšmes |
| Move priskyrimas | Perkelia visas vieno objekto reikšmes į kitą objektą ir ištrina pirmojo reikšmes (skirtumas toks, jog jau yra sukurtas default objektas, kuriam priskiriamos kito objekto reikšmės pasitelkiant = ženklą) |
| Destruktorius | Ištrina objektui priskirtas reikšmes |
| Įvesties operatorius | Leidžia iš pasirinkto srauto nuskaityti vieno objekto duomenis |
| Išvesties operatorius | Leidžia į pasirinktą srautą įrašyti vieno objekto duomenis |

Perdengtas įvedimo operatorius operator>> turi nuskaityti duomenis iš srauto ir užpildyti objektą.

Perdengtas išvesties operatorius operator<< turi gražiai suformatuoti studento informaciją į tekstinį srautą.

![alt text](<Screenshot 2026-04-24 015915.png>)

## V1.5 versija

Sukurta bazinė klasė **Zmogus**, iš kurios išvesta klasė **Studentas**.

Klasė **Zmogus** yra abstrakti - tai reiškia, jog jos objektų kūrimas yra negalimas, galima kurti tik jos derived klasių objektus, šiuo atveju, **Studentas** klasės objektus.

![alt text](<Screenshot 2026-04-25 222104.png>)

Visi v1.2 versijoje realizuoti testai veikia su dabartine derived klase **Studentas**.

![alt text](<Screenshot 2026-04-25 221321.png>)

## V2.0 versija

Realizuoti pilnai veikiantys Unit (Catch) testai

![alt text](<Screenshot 2026-05-08 002220.png>)

## Naudojimo instrukcijos ##
1. Įsitikinkite, jog jūsų įrenginyje yra įdiegta CMake
- Atsidarykite Command Prompt arba PowerShell
- Įveskite: **cmake --version**
- Jei terminalas parodo versiją, viskas gerai. Jei ne, reikia įsidiegti CMake
2. Raskite **run.bat** failą (jis turi būti pagrindiniame projekto kataloge)
3. Paleiskite **run.bat** failą
- *1 variantas:* dukart spustelėkite failą
- *2 variantas:* atidarykite PowerShell arba Command Prompt, nueikite į projekto katalogą ir įveskite **.\run.bat**


## V3.0 versija

2.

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