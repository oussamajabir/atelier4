#include <iostream>
#include <vector>
using namespace std;

class Client {
private:
    string nom;
    string CIN;
    int idClient;

public:
    Client(string n, string cin, int id) : nom(n), CIN(cin), idClient(id) {}

    friend class AgentBancaire;
    friend class Banque;

    void afficher() const {
        cout << "Client: " << nom << " | CIN: " << CIN << " | ID: " << idClient << endl;
    }
};

class CompteBancaire {
private:
    string numero;
    double solde;
    int codeSecret;
    Client* proprietaire;

public:
    CompteBancaire(string num, double solde, int code, Client* c)
        : numero(num), solde(solde), codeSecret(code), proprietaire(c) {}

    void depot(double s) { solde += s; }
    bool retrait(double s) { if (solde >= s) { solde -= s; return true; } return false; }

    friend class AgentBancaire;
    friend class Banque;
};

class AgentBancaire {
    string nom;
public:
    AgentBancaire(string n) : nom(n) {}

    void voirCode(const CompteBancaire& c) const {
        cout << "Agent " << nom << " voit le code secret: " << c.codeSecret << endl;
    }

    void transfert(CompteBancaire& src, CompteBancaire& dest, double montant) {
        if (src.retrait(montant)) {
            dest.depot(montant);
            cout << "Transfert effectué par " << nom << endl;
        } else {
            cout << "Solde insuffisant !" << endl;
        }
    }
};

class Banque {
    vector<Client*> clients;
    vector<CompteBancaire*> comptes;

public:
    void ajouterClient(Client* c) { clients.push_back(c); }
    void ajouterCompte(CompteBancaire* c) { comptes.push_back(c); }

    void afficherAudit() {
        cout << "\n=== RAPPORT COMPLET BANQUE ===\n";
        for (auto c : comptes) {
            cout << "Compte: " << c->numero
                 << " | Solde: " << c->solde
                 << " | Code secret: " << c->codeSecret << endl;
            cout << "Propriétaire: " << c->proprietaire->nom << endl;
        }
    }
};

int main() {
    Client c1("Ahmed", "AB123", 1);
    Client c2("Sara", "CD456", 2);

    CompteBancaire cb1("C001", 5000, 1234, &c1);
    CompteBancaire cb2("C002", 2000, 5678, &c2);

    AgentBancaire agent("Oussama");

    Banque banque;
    banque.ajouterClient(&c1);
    banque.ajouterClient(&c2);
    banque.ajouterCompte(&cb1);
    banque.ajouterCompte(&cb2);

    cb1.depot(500);
    cb2.retrait(300);
    agent.transfert(cb1, cb2, 1000);

    agent.voirCode(cb1);

    banque.afficherAudit();

    return 0;
}
