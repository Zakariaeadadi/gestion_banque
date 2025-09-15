#include <iostream>
using namespace std;

class CompteBancaire {
    private :
    int numero;
    string nom;
    double solde;

    public :
    CompteBancaire() {
        numero = 0;
        nom = "";
        solde = 0;
    }
    CompteBancaire(int num, string nomClient, double s) {
        numero = num;
        nom = nomClient;
        solde = s;
    }
    int getNumero() {
        return numero;
    }
    void debiter(double montant) {
        if (montant <= solde)
        {
            solde -= montant;
        } else {
            cout << "Solde insuffisant!\n";
        }
    }
    void crediter(double montant) {
        solde += montant;
    }
    void afficher() {
        cout << "---------------------------------------------------------\n";
        cout << "Compte N : " << numero << " | nom : " << nom << " | solde : " << solde << " DH. \n";
        cout << "---------------------------------------------------------\n";
    }
};

class Banque {
    private :
    CompteBancaire comptes[1000];
    int nbrCompte;

    public :
    Banque() {
        nbrCompte = 0;
    }
    void ajouterMultiCompte(int n) {
       if (n < 1000)
       {
         for (int i = 0; i < n; i++)
        {
            int num;
            string nomClient;
            double montant;
            cout << "Entrer le numero de la carte : ";
            cin >> num;
            cin.ignore();
            cout << "Entrer votre nom : ";
            getline(cin,nomClient);
            cout << "Entrer votre solde : ";
            cin >> montant;
            comptes[nbrCompte++] = CompteBancaire(num, nomClient, montant) ;
            cout << "Operationt fait avec sucees.\n";
            cout << "----------------------------------\n";
        }
       } else {
        cout << "Le stock est pleine!\n";
       }
    }
    int ChercherCompte(int num) {
        for (int i = 0; i < nbrCompte; i++)
        {
            if (comptes[i].getNumero() == num)
            {
                return i;
            }
        }
        return -1;
    }
    void deposer(int num, double montant) {
        int index = ChercherCompte(num);
        if (index != -1)
        {
            comptes[index].crediter(montant);
        } else {
            cout << "Compte n'est pas trouvee!\n";
        }
    }
    void retirer(int num, double montant) {
        int index = ChercherCompte(num);
        if (index != -1)
        {
            comptes[index].debiter(montant);
        } else {
            cout << "Compte n'est pas trouvee!\n";
        }
        
    }
    void afficherCompte(int num) {
        int index = ChercherCompte(num);
        if (index != -1)
        {
            comptes[index].afficher();
        } else {
            cout << "Compte n'est pas trouvee!\n";
        }
    }
    void afficherTousComptes() {
        for (int i = 0; i < nbrCompte; i++)
        {
            comptes[i].afficher();
        }
    }
};

int main() {
    Banque b;
    int choix;
    int num;
    double montant;
    int n;

    do
    {
        cout << "1. Ajouter Compte.\n2. deposer un montant.\n3. retirer un montant.\n4. Afficher un compte.\n5. Quiter.\n";
        cout << "Choisir votre choix : ";
        cin >> choix;

        switch (choix)
        {
        case 1:
            cout << "Entrer le nombre de comptes qui va ajoutees : ";
            cin >> n;
            b.ajouterMultiCompte(n);
            break;
        
        case 2:
            cout << "Entrer le numero de la carte : ";
            cin >> num;
            cout << "Entrer le montant qui va deposer : ";
            cin >> montant;
            b.deposer(num, montant);
            break;
        
        case 3:
            cout << "Entrer le numero de la carte : ";
            cin >> num;
            cout << "Entrer le montant qui va retirer : ";
            cin >> montant;
            b.retirer(num, montant);
            break;
        
        case 4:
            cout << "Entrer le numero de la carte : ";
            cin >> num;
            b.afficherCompte(num);
            break;
        
        case 5:
            break;
        default:
            break;
        }
    } while (choix != 5);

    return 0;
}