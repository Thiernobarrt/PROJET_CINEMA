#include "projet.hpp"
#include <memory>
int main()
{
    auto tab = make_shared<Cinema[]>(MAX);
    int t = 0;
    cout <<"===============================================" << endl;
    cout <<"GESTION DE BILLETTERIE CINEMA" << endl;
    cout <<"===============================================" << endl;
    if (Identification())
    {
        menu(tab.get(), t);
    }
    return 0;
}