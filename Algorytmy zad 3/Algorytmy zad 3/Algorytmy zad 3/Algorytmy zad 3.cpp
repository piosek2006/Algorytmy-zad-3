#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

struct Sekwencja {
    string id;
    string dna;
    vector<int> qual;
};

int main()
{
    vector<Sekwencja> sekwencje;
    Sekwencja s;
    s.id = "test1";
    s.dna = "ATCG";
    s.qual = { 30, 25, 15, 32 };
    sekwencje.push_back(s);

    for (int i = 0; i < sekwencje.size(); i++) {
        cout << "Identyfikator: " << sekwencje[i].id << endl;
        cout << "DNA: " << sekwencje[i].dna << endl;
        cout << "Wiarygodnosc: ";
        for (int j = 0; j < sekwencje[i].qual.size(); j++) {
            cout << sekwencje[i].qual[j] << " ";
        }
        cout << endl;
    }
}

