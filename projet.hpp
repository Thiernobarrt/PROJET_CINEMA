#ifndef __CINEMA__
#define __CINEMA__
#include <iostream>
#include <string>
#include <iomanip>
#include <memory>
#include <windows.h>
using namespace std;
const int MAX = 500;
struct Date
{
    int jour;
    int mois;
    int annee;

    bool valide()
    {
        if(this->annee < 1900 || this->mois < 1 || this->mois > 12)
        {
            return false;
        }

        int jours[] = {31,28,31,30,31,30,31,31,30,31,30,31};

        if(this->annee % 400 == 0 || (this->annee % 4 == 0 && this->annee % 100 != 0 ))
        {
            jours[1] = 29;
        }

        return this->jour >= 1 && this->jour <= jours[this->mois -1];
    }

    void saisi()
    {
        do
        {
            cout <<"Donner la date:" <<endl;
            cout <<"Jour: ";
            cin >> this->jour;
            cout <<"Mois: ";
            cin >> this->mois;
            cout <<"Annee: ";
            cin >> this->annee;

            if(!this->valide())
            {
                cout <<"Date invalide. Ressayer"<<endl;
            }

        } while (!this->valide());
    }

    void Afficher()
    {
        cout << this->jour <<"/ "<< this->mois <<"/"<< this->annee << endl;     
    }
    int convertir()
    {
        return this->annee * 10000 + this->mois * 100 + this->jour;
    }        
    bool egal(Date d)
    {
        return this->jour == d.jour && this->mois == d.mois && this->annee == d.annee;
    }

};
struct Cinema
{
    int code;
    string titre;
    int nb_place;
    float pu;
    int nb_place_vendues;
    Date date;
    
    void Saisir()
    {
        cout <<"Code: ";
        cin >> this->code;
        cout <<"Titre: ";
        cin >> this->titre;
        do
        {
            cout <<"Nombre de place: ";
            cin >> this->nb_place;
        } while (nb_place <= 0);

        do
        {
            cout <<"Prix unitaire: ";
            cin >> this->pu;
        } while (this->pu < 0);

        do
        {
            cout <<"Nombre de place vendu: ";
            cin >> this->nb_place_vendues;
        } while (this->nb_place_vendues < 0 || this->nb_place_vendues >= this->nb_place);

        cout <<"Date de projection: " << endl;
        this->date.saisi();   
    }
    float montantTotal()
    {
        return this->pu * this->nb_place_vendues;
    }
    bool guichetFermer()
    {
        return this->nb_place_vendues == this->nb_place;
    }

    void Afficher()
    {
        cout <<"\ncode: " << this->code << endl;
        cout <<"Titre du film joue: " << this->titre << endl;
        cout <<"Nombre de place de la salle: " << this->nb_place << endl;
        cout <<"Le prix unitaire d une place: " << this->pu << endl;
        cout <<"Le nombre de place vendues: " << this->nb_place_vendues << endl;
        cout <<"Date: ";
        this->date.Afficher();
        cout <<"Sitaution d une entree(montant totale): " << this->montantTotal() << endl;
        cout <<"Guichet ferme: ";

        if(guichetFermer())
        {
            cout <<"\nC'est Fermer" << endl;
        }
        else
        {
            cout <<"\nC'est Ouvert" << endl;
        }
        cout << endl;
    }

    void Modifier()
    {
        int choix = 0;
        cout <<"\n1.Donner le code a modifier: ";
        cout <<"\n2.Donner le titre a modifier: ";
        cout <<"\n3.Donner le nombre de place modifier: ";
        cout <<"\n4.Donner le prix unitaire a modifier: ";
        cout <<"\n5.Donner le nombre place vendues a modifier: ";
        cout <<"\n6.Donner la date a modifier: ";
        cout <<"\nDonner votre choix pour modifier(1-6): ";
        cin >> choix;
        
        switch (choix)
        {
        case 1:
            cout <<"Donner le nouveau code: ";
            cin >> this->code;
            break;
        case 2:
            cout << "Donner le nouveau titre: ";
            cin >> this->titre;
            break;
        case 3:
            cout <<"Donner le nouveau nombre de places: ";
            cin >> this->nb_place;
            break;
        case 4:
            cout <<"Donner le nouveau prix: ";
            cin >> this->pu;
            break;
        case 5:
            cout <<"Donner le nouveau nombre de place vendues: ";
            cin >>this->nb_place_vendues;
            break;
        case 6:
            cout <<"Donner la nouvelle date: ";
            this->date.saisi();
            break;
        default:
            cout <<"Numero invalide.";
            break;
        }
    }
};
//===============fonctions externe===================
int Rechercher(Cinema tab[], int count, int code)
{
    
    for (size_t i = 0; i < count; i++)
    {
        if(code == tab[i].code)
        {
            return i;
        }
    }
    return -1;
}

//============================== 1 ============================
void Enregistrer(Cinema tab[], int &count)
{
    if(count >= MAX)
    {
        cout <<"Tableau plein." << endl;
        return;
    }
    Cinema c;
    c.Saisir();

    if(Rechercher(tab, count, c.code) != -1)
    {
        cout <<"ce code existe deja" << endl;
        return;
    }

    tab[count] = c; 
    count++;
    cout <<"enregistrement reussi." << endl;
}

//========================== 2 =====================================
void RechercherEntree(Cinema tab[], int count)
    {
        int code;
        cout <<"Donner le code a rechercher: ";
        cin >> code;

        int i = Rechercher(tab, count, code);
        if(i == -1)
        {
            cout <<"Entree introuvable";
        }
        else
        {
            tab[i].Afficher();
        }
    }
    //========================== 3 ===========================
    void SupprimerEntree(Cinema tab[], int count)
    {
        int code;
        cout <<"Donner le code a supprimer: ";
        cin >> code;

        int i = Rechercher(tab, count, code);

        if(i == -1)
        {
            cout <<"Entree introuvable";
        }
        for (size_t j = i; j < count - 1; j++)
        {
            tab[j] = tab[j + 1];
        }

        count--;
        cout <<"Suppression reussi" << endl;
    }
    //========================= 4 =================================
    void ModifierEntree(Cinema tab[], int count)
    {
        int code;
        cout <<"Donner le code a rechercher: ";
        cin >> code;

        int i = Rechercher(tab, count, code);
        if(i == -1)
        {
            cout <<"Entree introuvable";
        }
        else
        {
            tab[i].Modifier();
        }
        cout <<"Modification reussi" << endl;
    }
    //=======================5=============
    void SituationEntree(Cinema tab[], int count)
    {
        int code;
        int i = Rechercher(tab, count, code);
        if(i == -1)
        {
            cout <<"Entree introuvable";
            return;
        }
        cout <<"\n========================SITUATION D'UNE ENTREE======================" << endl;
        cout <<"\nLe nombre total de place: "<< tab[i].nb_place << endl;
        cout <<"Le nombre de place vendues: "<< tab[i].nb_place_vendues << endl;
        cout <<"Montant total: " << tab[i].montantTotal() << endl;
    }
    //======6=======
    void ListeUneDate(Cinema tab[], int count)
    {
        Date d;
        cout <<"Liste des entree a une date donnee: ";
        d.saisi();
        bool trouve = false;
        for (size_t i = 0; i < count; i++)
        {
            if (tab[i].date.egal(d))
            {
                tab[i].Afficher();
                trouve = true;
            }
        }
        if(!trouve)
        {
            cout <<"\nAucune entree trouve pour cette date!." << endl;
        }
    }
    //======7=====
    void ListeDeuxDates(Cinema tab[], int count)
    {
        Date d1, d2; int d;
        cout <<"Donner la date de debut a rechercher: ";
        d1.saisi();
        cout <<"Donner la date de fin a rechercher: ";
        d2.saisi();
        bool trouve = false;
        if(d1.convertir() < d2.convertir())
        {
            cout <<"Periode invalide" << endl;
            return;
        }
        for (size_t i = 0; i < count; i++)
        {
            d = tab[i].date.convertir();
            if (d >= d1.convertir() && d >= d2.convertir())
            {
                tab[i].Afficher();
                trouve = true;
            }
            
        }
        if(!trouve)
        {
            cout <<"\nAucune entree trouve pour ces date!." << endl;
        }
        
    }
    //======8=====
    void ListeToutesEntree(Cinema tab[], int count)
    {
        if(count == 0)
        {
            cout <<"\nLe tableau est vide." << endl;
        }
        for (size_t i = 0; i < count; i++)
        {
            tab[i].Afficher();
        }
        
    }
    void ListeFilmUneDate(Cinema tab[], int count)
    {
        Date d; string titre;
        cout <<"Donner le titre du film: ";
        cin >> titre;
        cout <<"Date recherchee: ";
        d.saisi();
        bool trouve = false;
        for (size_t i = 0; i < count; i++)
        {
            if (tab[i].date.egal(d))
            {
                tab[i].Afficher();
                trouve = true;
            }
        }
        if(!trouve)
        {
            cout <<"\nAucune entree trouve pour cette date!." << endl;
        }
    }

    //=================10============
    void ListeFilmEntreDate(Cinema tab[], int count)
    {
        string titre; Date d1, d2; int d;
        cout <<"Donner le titre du film: ";
        cin >> titre;
        
        cout <<"Donner la 1er date a rechercher: ";
        d1.saisi();
        cout <<"Donner la 2eme date a rechercher: ";
        d2.saisi();
        bool trouve = false;
        if(d1.convertir() < d2.convertir())
        {
            cout <<"Periode invalide" << endl;
            return;
        }
        for (size_t i = 0; i < count; i++)
        {
            d = tab[i].date.convertir();
            if (tab[i].titre == titre && d >= d1.convertir() && d >= d2.convertir())
            {
                tab[i].Afficher();
                trouve = true;
            }
            
        }
        if(!trouve)
        {
            cout <<"Aucune entree trouve pour ces date!." << endl;
        }
    }

    //========================11================
    void SituationGlobal(Cinema tab[], int count, int totalNbPlace = 0, int totalNbPlaceVendues = 0, float montantTotal = 0)
    {
        for (size_t i = 0; i < count; i++)
        {
            totalNbPlace += tab[i].nb_place;
            totalNbPlaceVendues += tab[i].nb_place_vendues;
            montantTotal += tab[i].montantTotal();
        }
        cout <<"\n========================SITUATION GLOBAL DES ENTREE======================" << endl;
        cout <<"Nombre d entree: " << count << endl;
        cout <<"Nombre total de place: " << totalNbPlace << endl;
        cout <<"Nombre total de place vendues: " << totalNbPlaceVendues << endl;
        cout <<"Montant total: " << montantTotal << " FG" << endl;
    }

    //================12===============
    void Rentabilite(Cinema tab[], int count, bool max, int indice = 0)
    {
        if (count == 0)
        {
            cout <<"Aucune entree enregistre." << endl;
        }
        for (size_t i = 1; i < count; i++)
        {
            if (max)
            {
                if (tab[i].montantTotal() > tab[indice].montantTotal())
                {
                   indice = i;
                }
                
            }
            else
            {
                if (tab[i].montantTotal() < tab[indice].montantTotal())
                {
                   indice = i;
                }
                
            }
            
        }
        cout << (max ? "L entree qui a plus de benefice: " : "\nLentree qui a moins de benefice: ") << endl;
        tab[indice].Afficher();
    }

    //=========================14=====================
    void ToutesEntreeGuichetFerme(Cinema tab[], int count, bool trouve = false)
    {
        for (size_t i = 0; i < count; i++)
        {
            if (tab[i].guichetFermer())
            {
                tab[i].guichetFermer();
                trouve = true;
            }
            
        }
        if (!trouve)
        {
           cout <<"\nAucun guichet fermer." << endl;
        }
    }

    bool Identification()
    {
        string nom, motPasse;
        cout <<"Entrer le nom de l utilisateur: ";
        cin >> nom;
        cout <<"Entrer le mot de passe: ";
        cin >> motPasse;
        if(nom =="Ly" && motPasse == "1234")
        {
            cout <<"\nBienvenu dans l'application" << endl;
            return true;
        }
        cout <<"\nIdentification incorrecte." << endl;
        return false;
    }

    void menu(Cinema tab[], int count)
    {
        int choix = 0;
        do
        {
            menu:
            system("cls");
            cout << endl;
            cout <<"===============================MENU GENERAL==============================" << endl;
            cout <<"= 1.Enregistrer une entree                                              =" << endl;
            cout <<"= 2.Rechercher une entree a partir de son code                          =" << endl;
            cout <<"= 3.Supprimer une entree                                                =" << endl;
            cout <<"= 4.Modifier une entree                                                 =" << endl;
            cout <<"= 5.Situation d une entree                                              =" << endl;
            cout <<"= 6.Liste des entree a une date donnee                                  =" << endl;
            cout <<"= 7.Liste des entree entre deux dates                                   =" << endl;
            cout <<"= 8.Liste de toutes les entrees                                         =" << endl;
            cout <<"= 6.Liste des entree d un film a une date donnee                        =" << endl;
            cout <<"= 10.Liste des entree d un film entre deux dates                        =" << endl;
            cout <<"= 11.Situation global des entree                                        =" << endl;
            cout <<"= 12.Entree qui a rapporter plus de benefice                            =" << endl;
            cout <<"= 13.Entree qui a rapporter moins de benefice                           =" << endl;
            cout <<"= 14.Toutes les entrees a guichet ferme                                 =" << endl;
            cout <<"= 0.Quitter l application                                               =" << endl;
            cout <<"=========================================================================" << endl;

            cout <<"\nEntrer votre choix: ";
            cin >> choix;
            switch (choix)
            {
            case 1: Enregistrer(tab, count);
                Sleep(2000);
                goto menu;
            case 2: RechercherEntree(tab, count);
                Sleep(2000);
                goto menu;
            case 3: SupprimerEntree(tab, count);
                Sleep(2000);
                goto menu;
            case 4: ModifierEntree(tab, count);
                Sleep(2000);
                goto menu;
            case 5: SituationEntree(tab, count);
                Sleep(2000);
                goto menu;
            case 6: ListeUneDate(tab, count);
                Sleep(2000);
                goto menu;
            case 7: ListeDeuxDates(tab, count);
                Sleep(2000);
                goto menu;
            case 8: ListeToutesEntree(tab, count);
                Sleep(2000);
                goto menu;
            case 9: ListeFilmUneDate(tab, count);
                Sleep(2000);
                goto menu;
            case 10: ListeFilmEntreDate(tab, count);
                Sleep(2000);
                goto menu;
            case 11: SituationGlobal(tab, count);
                Sleep(2000);
                goto menu;
            case 12: Rentabilite(tab, count, true);
                Sleep(2000);
                goto menu;
            case 13: Rentabilite(tab, count, false);
                Sleep(2000);
                goto menu;
            case 14: ToutesEntreeGuichetFerme(tab, count);
                Sleep(2000);
                goto menu;
            case 0: system("exit");
            cout <<"Fermeture de l application" << endl;
                
            default: cout <<"Choix invalide!...." << endl;
                break;
            }
        } while (choix != 0);
    }
#endif
