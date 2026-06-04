# Sistem Management Cinematograf — Proiect POO (Tema 3)

Proiect C++ care extinde Tema 2 cu templates, design patterns si Singleton.
Gestioneaza proiectii de film, vanzarea biletelor cu reduceri configurabile,
notificari automate si persistenta incasarilor intre sesiuni.

Datele se incarca automat din `date.txt` la pornire.

## Compilare si rulare

```
make
make run
```

## Ce e nou fata de Tema 2

Tema 2 avea o ierarhie de proiectii cu functii virtuale si exceptii proprii.
Tema 3 pastreaza tot ce era si adauga:

- **Clasa template Pret\<T\>** — preturile nu mai sunt mereu `double`. Se pot reprezenta ca `double` (RON), `int` (puncte fidelitate) sau `float`.
- **Strategy** — reducerile nu mai sunt un `enum + switch` in Bilet. Fiecare tip de reducere e o clasa separata, interschimbabila fara sa modifici Bilet.
- **Observer** — cand se vinde un bilet sau sala se umple, proiectia notifica automat toti observatorii inregistrati.
- **Singleton** — Casa de Tickete e un singur punct global de evidenta a vanzarilor, cu persistenta in fisier intre sesiuni.

## Ce face programul

La pornire incarca salile, proiectiile si biletele din `date.txt`, demonstreaza
template-ul, Strategy si Observer, apoi afiseaza un meniu interactiv:

- **Afisare toate proiectiile** — lista cu tip, data, bilete vandute si incasare
- **Raport detaliat** — detalii complete cu eficienta financiara
- **Harta locuri** — vizualizare grafica a locurilor ocupate si libere
- **Vanzare bilet** — alegi locul si tipul de reducere, notificarile se trimit automat
- **Anulare bilet** — anulezi dupa ID, locul devine liber
- **Chitanta bilet** — afisare chitanta formatata
- **Cautare dupa titlu** — cauti proiectii dupa cuvant cheie
- **Top proiectii** — top N sortate dupa incasare
- **Sumar Casa de Tickete** — total bilete si incasari din toate sesiunile

## Clase

### Pret\<T\> *(template)*

Clasa template pentru reprezentarea preturilor. Parametrul `T` poate fi
`double`, `float` sau `int`. Are o metoda membra `aplicaReducere(procent)`
care returneaza un `Pret<T>` nou cu valoarea redusa, dependenta de `T`.
Operatorul `<<` este supraincarcat ca functie friend template.

Functia libera template `afiseazaRaport<T>()` primeste orice vector de
elemente cu `operator<<` si afiseaza o lista formatata.

### StrategieReducere *(Strategy pattern)*

Clasa abstracta cu metoda virtuala pura `getReducere()`. Inlocuieste
`enum + switch` din Tema 2. Derivate:

**ReducereAdult** — 0%, fara reducere.

**ReducereCopil** — 30% reducere.

**ReducereSenior** — 20% reducere.

**ReducereStudent** — 15% reducere.

**ReducereFidelitate** — procent configurabil la constructie, implicit 25%.

### Observer *(Observer pattern)*

Interfata abstracta cu metoda `notifica(eveniment, titluFilm, detalii)`.
Evenimentele posibile: `LOC_OCUPAT`, `SALA_PLINA`, `BILET_ANULAT`, `PRET_MODIFICAT`.

**ObservatorAfisaj** — afiseaza notificarea colorat in terminal.

**ObservatorLog** — scrie notificarea in fisierul `cinema.log`.

Clasa `SubiectObservabil` tine lista de observatori si expune
`notificaToti()` pentru derivate.

### CasaDeTickete *(Singleton pattern)*

Un singur punct global de evidenta a vanzarilor. Accesat prin
`CasaDeTickete::getInstance()`. Nu poate fi copiat. Salveaza fiecare
vanzare in `incasari.txt` cu `ios::app` si citeste totalul la pornire
pentru a cumula incasarile intre sesiuni.

### Bilet

Foloseste Strategy in loc de enum. Primeste in constructor o referinta la
`StrategieReducere`, o cloneaza intern si aplica reducerea prin
`strategie_->getReducere()`. Pretul final este calculat folosind `Pret<double>`.

### Sala

Retine capacitatea si starea fiecarui loc printr-un `vector<bool>`.
Arunca `EroareSala` daca locul e ocupat sau indexul e invalid.

### Proiectie *(abstracta, NVI, SubiectObservabil)*

Mosteneste `SubiectObservabil`. La fiecare vanzare notifica observatorii
cu `LOC_OCUPAT` si, daca sala s-a umplut, cu `SALA_PLINA`. Ierarhie:

**ProiectieStandard** — pret fix, sala 2D sau 3D.

**ProiectieIMAX** — pret baza inmultit cu un multiplicator.

**ProiectieSpeciala** — premiera, festival sau retrospectiva, pret premium.

**ProiectieVIP** — pret baza plus taxa servicii (open bar, scaune reclinabile).

### Cinematograf

Retine `vector<Proiectie*>` si apeleaza functiile virtuale prin pointer de baza.
Are `adaugaObserverGlobal()` care inregistreaza un observer la toate proiectiile
existente si la orice proiectie adaugata ulterior.

## Ierarhia de exceptii

```
std::runtime_error
    |__ EroareCinematograf
            |__ EroareBilet
            |__ EroareSala
            |__ EroareProiectie
```

## Formatul fisierului date.txt

```
[SALI]
id|nume|capacitate|tip          # tip: 2D / 3D / IMAX

[PROIECTII]
standard|titlu|id_sala|data|pret_baza
imax|titlu|id_sala|data|pret_baza|multiplicator
speciala|titlu|id_sala|data|pret|premiera/festival/retrospectiva
vip|titlu|id_sala|data|pret_baza|taxa_servicii

[BILETE]
index_proiectie|nr_loc|adult/copil/senior/student
```

Liniile cu `#` sunt comentarii.
