#include <iostream>
#include "header.h"

int main()
{
    ifstream fasta("instancja5.fasta");
    ifstream qual("instancja5.qual");
    vector<Sekwencja> sekwencje;    //dane wejsciowe i wyniki filtrowania
    vector <Wierzcholek> wierzcholki;   //wszystkie wystapienia podciagow
    vector<vector<int>> graf;   //polaczenia miedzy wierzcholkami (lista sasiedztwa)
    vector<int> najlepszeRozwiazanie;     //przechowuje najlepsze rozwiazanie heurystyki
    int prog;
    int k;

    if (!fasta.is_open() || !qual.is_open()) {
        cout << "Blad odczytu plikow\n";
        return 1;
    }

    wczytajFasta(fasta, sekwencje);
    wczytajQual(qual, sekwencje);

    if (sprawdzDane(sekwencje)) {
        cout << "Dane wczytane poprawnie" << endl;
    }
    else {
        cout << "Blad odczyu danych" << endl;
        return 1;
    }

    cout << "Liczba sekwencji: " << sekwencje.size() << endl;

    cout << "Podaj prog wiarygodnosci: ";
    cin >> prog;

    filtrujSekwencje(sekwencje, prog);

    /*for (int i = 0; i < sekwencje.size(); i++) {
        cout << endl << "Identyfikator: " << sekwencje[i].id << endl;
        cout << "Dlugosc przed filtrowaniem: " << sekwencje[i].dna.size() << endl;
        cout << "Dlugosc po filtrowaniu: " << sekwencje[i].daneFiltrowane.size() << endl;
        cout << "DNA po filtrowaniu: " << sekwencje[i].daneFiltrowane << endl;
        cout << "Pozycje: ";
        for (int j = 0; j < sekwencje[i].pozycje.size(); j++) {
            cout << sekwencje[i].pozycje[j] << " ";
        }
        cout << endl;
    }*/

    cout << "Podaj dlugosc podciagu k (4 - 9): ";
    cin >> k;
    if (k < 4 || k > 9) {
        cout << "Liczba poza zakresem" << endl;
        return 1;
    }
    else {
        generujWierzcholki(sekwencje, wierzcholki, k);
    }

    cout << "Liczba wierzcholkow: " << wierzcholki.size() << endl;

    /*for (int i = 0; i < wierzcholki.size(); i++) {
        cout << "Wierzcholek " << i << ": ";
        cout << "Sekwencja " << wierzcholki[i].numerSekwencji << ", ";
        cout << "Pozycja " << wierzcholki[i].pozycja << ", ";
        cout << wierzcholki[i].podciag << endl;
    }*/

    budujGraf(wierzcholki, graf, k);

    /*for (int i = 0; i < graf.size(); i++) {
        cout << "Wierzcholek " << i << ": ";
        for (int j = 0; j < graf[i].size(); j++) {
            cout << graf[i][j] << " ";
        }
        cout << endl;
    }*/

    int liczbaKrawedzi = heurystyka(wierzcholki, graf, sekwencje.size(), najlepszeRozwiazanie);

    if (najlepszeRozwiazanie.empty()) {
        cout << "Brak kompletnego rozwiazania" << endl;
    }
    else {
        for (int i = 0; i < najlepszeRozwiazanie.size(); i++) {
            int indeks = najlepszeRozwiazanie[i];
            cout << "Sekwencja: " << wierzcholki[indeks].numerSekwencji << " ";
            cout << "Pozycja: " << wierzcholki[indeks].pozycja << " ";
            cout << "Podciag: " << wierzcholki[indeks].podciag << endl;
        }
        int n = sekwencje.size();
        int maksKrawedzi = n * (n - 1) / 2; //wzor na maksymalna liczbe krawedzi
        cout << "Liczba krawedzi: " << liczbaKrawedzi << "/" << maksKrawedzi << endl;
    }
}