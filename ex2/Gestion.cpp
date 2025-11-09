#include <iostream>
#include <stdexcept>
using namespace std;

class Noeud {
public:
    int valeur;
    Noeud* suivant;
    Noeud(int v) : valeur(v), suivant(nullptr) {}
};

class File {
private:
    Noeud* debut;
    Noeud* fin;
    int capacite;
    int compteur;
public:
    File(int c = 10) : debut(nullptr), fin(nullptr), capacite(c), compteur(0) {}

    void enfiler(int valeur) {
        if (estPleine()) {
            cout << "File pleine !" << endl;
            return;
        }
        Noeud* n = new Noeud(valeur);
        if (estVide()) debut = fin = n;
        else {
            fin->suivant = n;
            fin = n;
        }
        compteur++;
    }

    int defiler() {
        if (estVide()) throw runtime_error("File vide !");
        Noeud* tmp = debut;
        int val = tmp->valeur;
        debut = debut->suivant;
        delete tmp;
        compteur--;
        if (!debut) fin = nullptr;
        return val;
    }

    bool estVide() { return compteur == 0; }
    bool estPleine() { return compteur == capacite; }

    void afficher() {
        Noeud* t = debut;
        while (t) {
            cout << t->valeur << " ";
            t = t->suivant;
        }
        cout << endl;
    }

    ~File() {
        while (!estVide()) defiler();
    }
};

int main() {
    File f(5);
    int choix, val;
    while (true) {
        cout << "\n1. Enfiler\n2. Defiler\n3. Afficher\n4. Quitter\nChoix: ";
        cin >> choix;
        try {
            if (choix == 1) {
                cout << "Valeur: ";
                cin >> val;
                f.enfiler(val);
            } else if (choix == 2) {
                cout << "Défilé: " << f.defiler() << endl;
            } else if (choix == 3) {
                f.afficher();
            } else if (choix == 4) break;
        } catch (exception& e) {
            cout << "Erreur: " << e.what() << endl;
        }
    }
}
