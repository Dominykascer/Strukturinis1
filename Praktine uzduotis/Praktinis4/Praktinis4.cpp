//
// Created by domin on 27/11/2026.
//

#include "Praktinis4.h"
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <iomanip>
#include <windows.h>

using namespace std;


 string Data = "meniu.txt";
 string Receipt = "Receipt.txt";

struct menuItemType {

string Dish;
    double Price;

};

//----------VEKTORIAI--------------//
vector<menuItemType> meniu;
vector<int> choice;
//----------VEKTORIAI--------------//


// Counts UTF-8 characters (not raw bytes)
size_t utf8Length(const string& s) {
    size_t count = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) { // counts leading bytes of UTF-8 sequences
            ++count;
        }
    }
    return count;
}


//----------Funkcijos--------------//

//------------------------MENIU-----------------------//
void showMenu() {
    const int dishColWidth = 38; // visual width for dish names
    cout<<setw(40)<<"========== PUSRYCIU MENIU =========="<<endl;

    for (int i = 0; i < meniu.size(); i++) {

        size_t visLen = utf8Length(meniu[i].Dish);
        int padding = (visLen < dishColWidth) ? static_cast<int>(dishColWidth - visLen) : 1;

        cout << right << setw(2) << (i + 1) << ". "
             << left << meniu[i].Dish << string(padding, ' ')
             << right << setw(6) << fixed << setprecision(2) << meniu[i].Price
             << " EUR" << '\n';
    }
    cout<<setw(40)<<"========== PUSRYCIU MENIU =========="<<endl;
}

//------------------------MENIU------------------------//
//------------------------UZSAKYMAS------------------------//
void Order() {

    choice.resize(meniu.size(), 0);
    int numeris, kiekis;

    while (true) {
        cout<<"Pasirinkite patiekala ( 0 - baigti uzsakyma)"<<endl;
        cin>>numeris;
        if (numeris >= 1 && numeris < meniu.size()) {
            cout << "Kiek porciju norite?" << endl;
            cin >> kiekis;

            if (kiekis > 0) {

                choice[numeris - 1] += kiekis;

            } else {

                cout << "Neteisingas porciju kiekis!" << endl;

            }

        } else if ( numeris == 0) {
            break;
        }else {
                    cout<<"Tokio patiekalo numerio nera bandykite dar karta!"<<endl;
        }
    }
}

//------------------------UZSAKYMAS------------------------//

void Check() {
    double pvm;
    double galutineSuma = 0.0;
    double subtotal = 0;
    for (int i = 0; i < meniu.size(); i++) {
        if (choice[i] > 0) {
          double  dishT = meniu[i].Price * choice[i];
subtotal += dishT;
        }

    }

            pvm = subtotal * 0.21;
        galutineSuma = galutineSuma + pvm;
}


//----------Funkcijos--------------//

int main () {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    //----Apsibrez----//
  string e;
    //----Apsibrez----//


    ifstream Praktinis4(Data);
    if (!Praktinis4.is_open()) {
        cout << "Nepavyko atidaryti failo"<< endl;

        return 1;

    }
    else {

  getline(Praktinis4, e);

        while (getline(Praktinis4, e )){


            stringstream ss(e);
            string Dish;
            string priceS;

            getline(ss, Dish, ',');
            getline(ss, priceS, ',');



         double Price = stod(priceS);


            menuItemType laikinas;
            laikinas.Dish = Dish;
            laikinas.Price = Price;
            meniu.push_back(laikinas);
        }

showMenu();

        Order();



        // ------------Visos prekes-------------------//

    }
    Praktinis4.close();
   return 0;
}
