#pragma once
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
using namespace std;

struct Sekwencja {
    string id;
    string dna;
    vector<int> qual;

    string daneFiltrowane;  //nukleotyd spelniajacy warunki filtrowania
    vector<int> pozycje;    //zapisujemy oryginalne pozycje nukleotydow
};

struct Wierzcholek {
    int numerSekwencji;
    int pozycja;
    string podciag;
};

void wczytajFasta(ifstream& fasta, vector<Sekwencja>& sekwencje) {  //referencje do vectora zeby nie dzialac na kopii tylko na jego oryginale w main()
    string linia;
    Sekwencja s;    //tymczasowy obiekt ktory pozniej przesyla dane do vectora sekwencje

    while (getline(fasta, linia)) { //wczytywanie kazdej linii z fasta
        if (linia.empty()) {
            continue;
        }
        if (linia[0] == '>') {
            if (!s.id.empty()) {
                sekwencje.push_back(s); //wrzucanie do vectora id i dna
            }

            s.dna.clear();
            s.id = linia.substr(1, linia.find(' ') - 1);    //ustawianie id
        }
        else {
            s.dna += linia; //ustawianie dna i dodawanie calosci zeby miec jedno dna na kazda sekwencje
        }
    }
    if (!s.id.empty()) {
        sekwencje.push_back(s); //wrzucenie ostatniej sekwencji do vectora
    }
}

void wczytajQual(ifstream& qual, vector<Sekwencja>& sekwencje) {
    string linia;
    string id;
    int q;  //aktualnie odczytana ocena wiarygodnosci
    int index = -1;

    while (getline(qual, linia)) {
        if (linia.empty()) {
            continue;
        }
        if (linia[0] == '>') {
            id = linia.substr(1, linia.find(' ') - 1);  //substr(znak od ktorego wczytujemy, dlugosc wczytywania)

            index = -1;

            for (int i = 0; i < sekwencje.size(); i++) {
                if (sekwencje[i].id == id) {  //szukanie wspolnych sekwencji (id)
                    index = i;
                    break;
                }
            }
        }
        else {
            istringstream iss(linia);   //tworzymy strumien odczytanej linii tekstu (aby byl int)
            while (iss >> q) {  //zczytywanie kazdej liczby z qual osobno (iss dziala jak cin)
                if (index != -1) {
                    sekwencje[index].qual.push_back(q); //dodajemy liczby z qual do odpowiednich obiektow
                }
            }
        }
    }
}

bool sprawdzDane(const vector<Sekwencja>& sekwencje) {
    for (int i = 0; i < sekwencje.size(); i++) {
        if (sekwencje[i].dna.size() != sekwencje[i].qual.size()) {  //porownuje liczbe nukleotydow z liczba wiarygodnosci jesli sa rozne to wywala blad
            cout << "Niezgodna dlugosc DNA i QUAL: " << sekwencje[i].id << endl;
            return false;
        }
    }
    if (sekwencje.empty()) {
        cout << "Brak wczytanych sekwencji" << endl;
        return false;
    }
    return true;
}

void filtrujSekwencje(vector<Sekwencja>& sekwencje, int prog) {  //zlozonosc O(n*m) n - liczba sekwencji, m - maksymalna dlugosc pojedynczej sekwencji
    for (int i = 0; i < sekwencje.size(); i++) {

        sekwencje[i].daneFiltrowane.clear();
        sekwencje[i].pozycje.clear();   //czyszczenie poprzednich wynikow

        for (int j = 0; j < sekwencje[i].dna.size(); j++) { //przechodzimy przez kazdy nukleotyd
            if (sekwencje[i].qual[j] >= prog) { //porownujemy z progiem
                sekwencje[i].daneFiltrowane += sekwencje[i].dna[j]; //zapisujemy przefiltrowane dna laczac w jeden ciag
                sekwencje[i].pozycje.push_back(j + 1);  //do vectora wrzucamy jego oryginalna pozycje
            }
        }
    }
}

void generujWierzcholki(const vector<Sekwencja>& sekwencje, vector<Wierzcholek>& wierzcholki, int k) {

    wierzcholki.clear();

    for (int i = 0; i < sekwencje.size(); i++) {
        for (int j = 0; j + k <= sekwencje[i].daneFiltrowane.size(); j++) {
            Wierzcholek v;
            v.numerSekwencji = i + 1;
            v.pozycja = sekwencje[i].pozycje[j];
            v.podciag = sekwencje[i].daneFiltrowane.substr(j, k);
            wierzcholki.push_back(v);
        }
    }
}

void budujGraf(const vector<Wierzcholek>& wierzcholki, vector<vector<int>>& graf, int k) {

    graf.clear();
    graf.resize(wierzcholki.size());

    for (int i = 0; i < wierzcholki.size(); i++) {
        for (int j = i + 1; j < wierzcholki.size(); j++) {
            if (wierzcholki[i].numerSekwencji != wierzcholki[j].numerSekwencji &&
                wierzcholki[i].podciag == wierzcholki[j].podciag &&
                abs(wierzcholki[i].pozycja - wierzcholki[j].pozycja) <= 10 * k) {   //abs - wartosc bezwgledna

                graf[i].push_back(j);
                graf[j].push_back(i);
            }
        }
    }
}

bool czySasiedzi(const vector<vector<int>>& graf, int a, int b) {    //a - indeks pierwszego wierzcholka, b - indeks drugiego
    for (int i = 0; i < graf[a].size(); i++) {
        if (graf[a][i] == b) {
            return true;
        }
    }
    return false;
}

int liczPolaczenia(const vector<vector<int>>& graf, const vector<int>& rozwiazanie, int kandydat) {    //oblicza liczbe polaczen kandydata z rozwiazaniem
    int liczbaPolaczen = 0;
    for (int i = 0; i < rozwiazanie.size(); i++) {
        if (czySasiedzi(graf, rozwiazanie[i], kandydat)) {
            liczbaPolaczen++;
        }
    }
    return liczbaPolaczen;
}

int heurystyka(const vector<Wierzcholek>& wierzcholki, //sprawdzenie numerow sekwencji
    const vector<vector<int>>& graf,    //sprawdzenie polaczen
    int liczbaSekwencji,    //docelowa liczba wierzcholkow w rozwiazaniu
    vector<int>& najlepszeRozwiazanie) {    //koncowy wynik
    
    najlepszeRozwiazanie.clear();
    int najlepszaLiczbaKrawedzi = -1;   //wartosc -1 aby 0 rowniez spelnialo warunki
    for (int i = 0; i < wierzcholki.size(); i++) {      //rozpoczynamy nowa probe
        vector<int> rozwiazanie;    //aktualnie wybierane wierzcholki
        vector<bool> wykorzystane(liczbaSekwencji, false);  //informacja o wykorzystanych sekwencjach
        int liczbaKrawedzi = 0;     //liczba wszystkich krawedzi w aktualnym rozwiazaniu

        rozwiazanie.push_back(i);
        wykorzystane[wierzcholki[i].numerSekwencji - 1] = true;

        while (rozwiazanie.size() < liczbaSekwencji) {      //uzupelniamy rozwiazanie
            int najlepszyKandydat = -1;     //indeks najlepszego kandydata
            int maksPolaczen = -1;      //liczba jego polaczen z aktualnym rozwiazaniem

            for (int j = 0; j < wierzcholki.size(); j++) {      //szukamy najlepszego kandydata
                int numer = wierzcholki[j].numerSekwencji;  //numer sekwencji kandydata
                if (wykorzystane[numer - 1] == false) {
                    int polaczenia = liczPolaczenia(graf, rozwiazanie, j);

                    if (polaczenia > maksPolaczen) {    //podstawiamy najlepszego kandydata
                        maksPolaczen = polaczenia;
                        najlepszyKandydat = j;
                    }
                }
            }

            if (najlepszyKandydat == -1) {  //zabezpieczenie zeby nie odwolywac sie pozniej do wartosci -1
                break;
            }

            rozwiazanie.push_back(najlepszyKandydat);   //dodanie kandydata do rozwiazania
            wykorzystane[wierzcholki[najlepszyKandydat].numerSekwencji - 1] = true;     //oznaczenie go jako wykorzystanego
            liczbaKrawedzi += maksPolaczen;      //zwiekszamy liczbe krawedzi o ilosci krawedzi u kandydata
        }

        if (rozwiazanie.size() == liczbaSekwencji && liczbaKrawedzi > najlepszaLiczbaKrawedzi) {    //sprawdzamy czy rozwiazanie jest kompletne (czy sie nie przerwalo) i czy obecne jest lepsze od najlepszego
            najlepszeRozwiazanie = rozwiazanie;
            najlepszaLiczbaKrawedzi = liczbaKrawedzi;
        }
    }
    return najlepszaLiczbaKrawedzi;
}