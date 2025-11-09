#include <iostream>
#include <vector>
#include <string>
using namespace std;


class Telechargeable {
public:
    virtual void telecharger() const {
        cout << "[Téléchargement générique]" << endl;
    }

    void afficherMessage() const {
        cout << "Téléchargement en cours..." << endl;
    }
};


class Ressource {
protected:
    int id;
    string titre;
    string auteur;
    int annee;

public:
    Ressource(int id, string titre, string auteur, int annee)
        : id(id), titre(titre), auteur(auteur), annee(annee) {}

    virtual void afficherInfos() const {
        cout << "ID: " << id << " | Titre: " << titre
             << " | Auteur: " << auteur << " | Année: " << annee << endl;
    }

    virtual void telecharger() const = 0; // Méthode abstraite

    // Surcharge opérateur ==
    bool operator==(const Ressource& r) const {
        return this->id == r.id;
    }

    string getTitre() const { return titre; }
    string getAuteur() const { return auteur; }
    int    getAnnee() const { return annee; }

    virtual ~Ressource() {}
};


class Livre : public Ressource, public Telechargeable {
    int nbPages;
public:
    Livre(int id, string t, string a, int n, int nbP)
        : Ressource(id, t, a, n), nbPages(nbP) {}

    void afficherInfos() const override {
        cout << "[Livre] ";
        Ressource::afficherInfos();
        cout << "Pages: " << nbPages << endl;
    }

    void telecharger() const override {
        cout << "Téléchargement du livre: " << titre << endl;
    }
};


class Magazine : public Ressource, public Telechargeable {
    int numero;
public:
    Magazine(int id, string t, string a, int n, int num)
        : Ressource(id, t, a, n), numero(num) {}

    void afficherInfos() const override {
        cout << "[Magazine] ";
        Ressource::afficherInfos();
        cout << "Numéro: " << numero << endl;
    }

    void telecharger() const override {
        cout << "Téléchargement du magazine: " << titre << endl;
    }
};


class Video : public Ressource, public Telechargeable {
    int duree;
public:
    Video(int id, string t, string a, int n, int d)
        : Ressource(id, t, a, n), duree(d) {}

    void afficherInfos() const override {
        cout << "[Vidéo] ";
        Ressource::afficherInfos();
        cout << "Durée: " << duree << " min" << endl;
    }

    void telecharger() const override {
        cout << "Téléchargement de la vidéo: " << titre << endl;
    }
};


class Mediatheque {
    vector<Ressource*> ressources;

public:
    void ajouter(Ressource* r) {
        ressources.push_back(r);
    }

    void afficher() const {
        for (auto r : ressources)
            r->afficherInfos();
    }

    // --- Surcharges rechercher()
    void rechercher(string titre) const {
        cout << "\nRecherche par titre: " << titre << endl;
        for (auto r : ressources)
            if (r->getTitre() == titre)
                r->afficherInfos();
    }

    void rechercher(int annee) const {
        cout << "\nRecherche par année: " << annee << endl;
        for (auto r : ressources)
            if (r->getAnnee() == annee)
                r->afficherInfos();
    }

    void rechercher(string auteur, int annee) const {
        cout << "\nRecherche auteur + année: " << auteur << ", " << annee << endl;
        for (auto r : ressources)
            if (r->getAuteur() == auteur && r->getAnnee() == annee)
                r->afficherInfos();
    }
};


int main() {
    Mediatheque m;

    Livre L1(1, "C++ Avancé", "Bjarne", 2013, 500);
    Magazine M1(2, "Science", "Equipe", 2020, 45);
    Video V1(3, "Tutoriel C++", "OpenClassrooms", 2018, 120);

    // Ajout
    m.ajouter(&L1);
    m.ajouter(&M1);
    m.ajouter(&V1);

    // Affichage
    m.afficher();

    // Téléchargement
    cout << "\nTéléchargements :\n";
    L1.telecharger();
    M1.telecharger();
    V1.telecharger();

    // Comparaison
    cout << "\nComparaison : ";
    if (L1 == M1) cout << "Identiques";
    else cout << "Différents";

    // Recherche
    m.rechercher("Science");
    m.rechercher(2018);
    m.rechercher("Bjarne", 2013);

    return 0;
}
