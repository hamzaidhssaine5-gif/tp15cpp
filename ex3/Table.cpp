#include <iostream>
#include <vector>
#include <list>
#include <string>
using namespace std;

class TableHachage {
private:
    int taille;
    vector<list<pair<int, string>>> table;

    int hachage(int cle) {
        return cle % taille;
    }

public:
    TableHachage(int t = 10) : taille(t) {
        table.resize(taille);
    }

    void inserer(int cle, const string& valeur) {
        int index = hachage(cle);
        for (auto& p : table[index]) {
            if (p.first == cle) {
                p.second = valeur;
                return;
            }
        }
        table[index].push_back({cle, valeur});
    }

    string rechercher(int cle) {
        int index = hachage(cle);
        for (auto& p : table[index]) {
            if (p.first == cle) return p.second;
        }
        return "Non trouve";
    }

    void supprimer(int cle) {
        int index = hachage(cle);
        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (it->first == cle) {
                table[index].erase(it);
                return;
            }
        }
    }

    void afficher() {
        for (int i = 0; i < taille; i++) {
            cout << i << ": ";
            for (auto& p : table[i])
                cout << "[" << p.first << ", " << p.second << "] ";
            cout << endl;
        }
    }
};

int main() {
    TableHachage th(5);
    int choix, cle;
    string valeur;

    while (true) {
        cout << "\n1. Inserer\n2. Rechercher\n3. Supprimer\n4. Afficher\n5. Quitter\nChoix: ";
        cin >> choix;
        if (choix == 1) {
            cout << "Cle: "; cin >> cle;
            cout << "Valeur: "; cin >> valeur;
            th.inserer(cle, valeur);
        } else if (choix == 2) {
            cout << "Cle: "; cin >> cle;
            cout << "Resultat: " << th.rechercher(cle) << endl;
        } else if (choix == 3) {
            cout << "Cle: "; cin >> cle;
            th.supprimer(cle);
        } else if (choix == 4) {
            th.afficher();
        } else if (choix == 5) break;
    }
}
