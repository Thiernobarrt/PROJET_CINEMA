#ifndef __CINEMA__
#define __CINEMA__
#include <iostream>
#include <string>
#include <iomanip>
#include <memory>
#include <windows.h>
using namespace std;
struct Date
{
    int Jour;
    int Mois;
    int Annee;
};
struct Cinema
{
    int code;
    string titre;
    int nb_place;
    float pu;
    int nb_place_vendues;
    Date date;
    void ajouter(Cinema int tab[], int &t)
    {
        
    }
};
#endif