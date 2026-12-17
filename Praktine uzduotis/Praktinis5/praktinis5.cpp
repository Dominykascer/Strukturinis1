//
// Created by domin on 17/12/2026.
//

#include "praktinis5.h"
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <iomanip>
#include <windows.h>

using namespace std;


 string Data = "meniu.txt";
 string Receipt = "receipt.txt";


class MenuItem {
  private:
    string menuItem;
    double menuPrice;

public:
    MenuItem() {
        menuItem = "";
        menuPrice = 0.0;
    }

MenuItem(string name, double price ) {
    menuItem = name;
    menuPrice = price;
}
    string getName() const {

        return menuItem;
    }

    double getPrice () const {
        return menuPrice;
    }

    void setName(string name) {
        menuItem = name;
    }

    void setPrice(double price) {

        if (price > 0.0) {
            menuPrice = price;
        }
    }

};




//----------Dinaminis masyvas--------------//
MenuItem* menuList = nullptr;
int menuCount = 0;
int* choice = nullptr;
//----------Dinaminis masyvas--------------//

//----------Funkcijos--------------//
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


//-----------------------DATA-----------------------//
void GetData() {
    string e;

    ifstream Praktinis5(Data);
    if (!Praktinis5.is_open()) {
        cout << "Nepavyko atidaryti failo"<< endl;

    }
    else {

        getline(Praktinis5, e);

        while (getline(Praktinis5, e )){

            menuCount++;
 }
        menuList = new MenuItem[menuCount];

          int i = 0;

Praktinis5.clear(); // isvalo fialo busenos zymas
           Praktinis5.seekg(0); //grizta i pradzia failo

        getline(Praktinis5, e);

          while (getline(Praktinis5, e )){


            stringstream ss(e);
            string Dish;
            string priceS;

            getline(ss, Dish, ',');
            getline(ss, priceS);

            double Price = stod(priceS);

            menuList[i] = MenuItem(Dish, Price);
            i++;
}

    }
    Praktinis5.close();
}
//-----------------------DATA-----------------------//

//------------------------MENIU-----------------------//
void showMenu() {
    const int dishColWidth = 38; // visual width for dish names
    cout<<setw(40)<<"========== PUSRYCIU MENIU =========="<<endl;

    for (int i = 0; i < menuCount; i++) {

        size_t visLen = utf8Length(menuList[i].getName());
        int padding = (visLen < dishColWidth) ? static_cast<int>(dishColWidth - visLen) : 1;

        cout << right << setw(2) << (i + 1) << ". "
             << left << menuList[i].getName() << string(padding, ' ')
             << right << setw(6) << fixed << setprecision(2) << menuList[i].getPrice()
             << " EUR" << '\n';
    }
    cout<<setw(40)<<"========== PUSRYCIU MENIU =========="<<endl;
}

//------------------------MENIU------------------------//

//------------------------UZSAKYMAS------------------------//
void Order() {

    choice = new int[menuCount]();


    int numeris, kiekis;

    while (true) {
        cout<<"Pasirinkite patiekala nuo 1 iki " <<menuCount<<"(spauskite 0 norint uzbaigti uzsakyma): "<<endl;
        cin>>numeris;
        if (numeris >= 1 && numeris <= menuCount) {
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

//------------------------CEKIS------------------------//

void printCheck(ostream &out) {
    double pvm;
    double Finalsum = 0.0;
    double Totaldish = 0;

    out<<"========================================================================"<<endl;
    out<<right<<setw(40)<<"Restorano Cekis"<<endl;
    out<<"========================================================================"<<endl;
    out << left << setw(42) << "Patiekalas"
     << right << setw(8) << "Kiekis"
     << right << setw(15) << "Suma" << endl;

    for (int i = 0; i < menuCount; i++) {
        if (choice[i] > 0) {
          double  dishT = menuList[i].getPrice() * choice[i];
            Totaldish += dishT;

            const int dishColWidth = 42;

            size_t visLen = utf8Length(menuList[i].getName());
            int padding = (visLen < dishColWidth)
                              ? dishColWidth - visLen
                              : 1;

            out << left << menuList[i].getName() << string(padding, ' ')
                << right << setw(8) << choice[i]
                << right << setw(15) << fixed << setprecision(2) << dishT<<" EUR"<< endl;
        }
    }
            pvm = Totaldish * 0.21;
        Finalsum = Totaldish + pvm;
    out<<"========================================================================"<<endl;
    out << left << setw(50) << "Tarpine suma:"
     << right << setw(15) << fixed << setprecision(2) << Totaldish
     << " EUR" << endl;

    out << left << setw(50) << "PVM (21%):"
        << right << setw(15) << pvm << " EUR" << endl;

    out << left << setw(50) << "Galutine kaina:"
        << right << setw(15) << Finalsum << " EUR" << endl;
    out<<"========================================================================"<<endl;
}
//------------------------CEKIS------------------------//
//----------Funkcijos--------------//

int main () {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

 GetData();
    showMenu();
        Order();
            printCheck(cout);
                ofstream check(Receipt);
                    if (!check.is_open()) {
                        cout << "Nepavyko sukurti cekio failo!" << endl;

                    }else {
                        printCheck(check);
                        cout<<"Cekis atspausdintas!"<<endl;
                        check.close();
                    }

    delete[] choice;
    choice = nullptr;
    delete[] menuList;
    menuList = nullptr;
   return 0;
}
