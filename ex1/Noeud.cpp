#include <iostream>
using namespace std;

class Noeud {
public:
    int valeur;
    Noeud* suivant;
    Noeud(int v) : valeur(v), suivant(nullptr) {}
};

class ListeChainee {
private:
    Noeud* tete;
public:
    ListeChainee() : tete(nullptr) {}

    void ajouterDebut(int valeur) {
        Noeud* n = new Noeud(valeur);
        n->suivant = tete;
        tete = n;
    }

    void ajouterFin(int valeur) {
        Noeud* n = new Noeud(valeur);
        if (!tete) tete = n;
        else {
            Noeud* t = tete;
            while (t->suivant) t = t->suivant;
            t->suivant = n;
        }
    }

    void supprimer(int valeur) {
        if (!tete) return;
        if (tete->valeur == valeur) {
            Noeud* tmp = tete;
            tete = tete->suivant;
            delete tmp;
            return;
        }
        Noeud* t = tete;
        while (t->suivant && t->suivant->valeur != valeur) t = t->suivant;
        if (t->suivant) {
            Noeud* tmp = t->suivant;
            t->suivant = t->suivant->suivant;
            delete tmp;
        }
    }

    void afficher() {
        Noeud* t = tete;
        while (t) {
            cout << t->valeur << " ";
            t = t->suivant;
        }
        cout << endl;
    }

    int taille() {
        int c = 0;
        Noeud* t = tete;
        while (t) {
            c++;
            t = t->suivant;
        }
        return c;
    }

    ~ListeChainee() {
        Noeud* t = tete;
        while (t) {
            Noeud* s = t->suivant;
            delete t;
            t = s;
        }
    }

    class Iterateur {
        Noeud* courant;
    public:
        Iterateur(Noeud* n) : courant(n) {}
        bool fin() { return courant == nullptr; }
        void suivant() { if (courant) courant = courant->suivant; }
        int valeur() { return courant->valeur; }
    };

    Iterateur debut() { return Iterateur(tete); }
};

int main() {
    ListeChainee l;
    l.ajouterDebut(3);
    l.ajouterFin(5);
    l.ajouterFin(8);
    l.ajouterDebut(1);
    l.afficher();
    cout << "Taille: " << l.taille() << endl;
    l.supprimer(5);
    l.afficher();
    for (auto it = l.debut(); !it.fin(); it.suivant()) cout << it.valeur() << " ";
    cout << endl;
}
