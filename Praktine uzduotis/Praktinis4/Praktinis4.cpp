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


const string Data = "meniu.txt";
const string Receipt = "Receipt.txt";

struct menuItemType {

string Dish;
    double Price;

};

//----------VEKTORIAI--------------//
vector<menuItemType> meniu;
vector<int> choice;
//----------VEKTORIAI--------------//



//----------Funkcijos--------------//
void showMenu() {

    cout<<setw(40)<<"========== PUSRYCIU MENIU =========="<<endl;

    for (int i = 0; i < meniu.size(); i++) {


            cout<<setw(5)<< i + 1;
            cout<<setw(35)<<meniu[i].Dish;
            cout<< setw(10) << fixed << setprecision(2);
            cout<< meniu[i].Price << " EUR" << endl;

    }

    // Instructions for the customer
    cout<<setw(40)<<"========== PUSRYCIU MENIU =========="<<endl;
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
        cout<<"Neatsidare failas";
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



        // ------------Visos prekes-------------------//

    }
    Praktinis4.close();
   return 0;
}
