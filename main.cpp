#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

const string RESTORANAS = "Saulėtas rytas";
const int MAX_PORCIJU = 50;
const int PAVADINIMO_PLOTIS = 40;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

void getData(vector<menuItemType> &menuList) {
    ifstream fin("meniu.txt");
    if (!fin.is_open()) {
        cout << "Klaida: nepavyko atidaryti failo meniu.txt" << endl;
        return;
    }

    string antraste;
    getline(fin, antraste);

    int eilutesNr = 1;
    string pavadinimas;

    while (getline(fin, pavadinimas, ',')) {
        eilutesNr++;

        double kaina;
        string likutis;

        fin >> kaina;
        if (fin.fail()) {
            cout << "Klaida: " << eilutesNr << "-oje failo eilutėje nepavyko nuskaityti kainos." << endl;
            menuList.clear();
            return;
        }

        getline(fin, likutis);
        if (likutis.length() > 0 && likutis[likutis.length() - 1] == '\r') {
            likutis.erase(likutis.length() - 1);
        }

        if (likutis != "") {
            cout << "Klaida: " << eilutesNr << "-os failo eilutės formatas netinkamas "
                 << "(turi būti: Pavadinimas,Kaina)." << endl;
            menuList.clear();
            return;
        }
        if (pavadinimas == "") {
            cout << "Klaida: " << eilutesNr << "-oje failo eilutėje tuščias patiekalo pavadinimas." << endl;
            menuList.clear();
            return;
        }
        if (kaina <= 0) {
            cout << "Klaida: " << eilutesNr << "-oje failo eilutėje kaina turi būti teigiama." << endl;
            menuList.clear();
            return;
        }

        menuItemType patiekalas;
        patiekalas.menuItem = pavadinimas;
        patiekalas.menuPrice = kaina;
        menuList.push_back(patiekalas);
    }

    fin.close();
}

int ilgisSimboliais(string tekstas) {
    int ilgis = 0;
    int n = tekstas.length();
    for (int i = 0; i < n; i++) {
        unsigned char baitas = tekstas[i];
        if (baitas < 128 || baitas > 191) {
            ilgis++;
        }
    }
    return ilgis;
}

void spausdintiPavadinima(ostream &out, string pavadinimas, int plotis) {
    out << pavadinimas;
    int tarpai = plotis - ilgisSimboliais(pavadinimas);
    for (int i = 0; i < tarpai; i++) {
        out << " ";
    }
}

void showMenu(vector<menuItemType> &menuList) {
    int n = menuList.size();

    cout << endl;
    cout << "Sveiki atvykę į restoraną „" << RESTORANAS << "“" << endl;
    cout << endl;
    cout << "=== PUSRYČIŲ MENIU ===" << endl;
    cout << left << setw(4) << "Nr";
    spausdintiPavadinima(cout, "Patiekalas", PAVADINIMO_PLOTIS);
    cout << right << setw(6) << "Kaina" << endl;
    cout << string(4 + PAVADINIMO_PLOTIS + 7, '-') << endl;

    cout << fixed << setprecision(2);
    for (int i = 0; i < n; i++) {
        cout << left << setw(4) << i + 1;
        spausdintiPavadinima(cout, menuList[i].menuItem, PAVADINIMO_PLOTIS);
        cout << right << setw(6) << menuList[i].menuPrice << "€" << endl;
    }

    cout << endl;
    cout << "Kaip užsakyti:" << endl;
    cout << " - įveskite patiekalo numerį (1-" << n << "), tada porcijų skaičių (1-" << MAX_PORCIJU << ");" << endl;
    cout << " - tą patį patiekalą galima pasirinkti kelis kartus, porcijos susumuojamos;" << endl;
    cout << " - kai baigsite, vietoj patiekalo numerio įveskite 0." << endl;
}

void ivestiUzsakyma(vector<menuItemType> &menuList, vector<int> &kiekiai) {
    int n = menuList.size();
    int nr;

    do {
        cout << endl;
        cout << "Patiekalo numeris (1-" << n << ", 0 - baigti): ";
        cin >> nr;
        while (cin.fail() || nr < 0 || nr > n) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Tokio patiekalo nėra. Įveskite skaičių nuo 1 iki " << n << " (0 - baigti): ";
            cin >> nr;
        }

        if (nr != 0) {
            int porcijos;
            cout << "Porcijų skaičius (1-" << MAX_PORCIJU << "): ";
            cin >> porcijos;
            while (cin.fail() || porcijos < 1 || porcijos > MAX_PORCIJU) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Neteisingas porcijų skaičius. Įveskite skaičių nuo 1 iki " << MAX_PORCIJU << ": ";
                cin >> porcijos;
            }

            kiekiai[nr - 1] = kiekiai[nr - 1] + porcijos;
            cout << "Pridėta: " << porcijos << " x " << menuList[nr - 1].menuItem
                 << " (iš viso šio patiekalo: " << kiekiai[nr - 1] << ")" << endl;
        }
    } while (nr != 0);
}

int main() {
    vector<menuItemType> menuList;

    getData(menuList);
    if (menuList.size() == 0) {
        cout << "Meniu nuskaityti nepavyko." << endl;
        return 1;
    }

    showMenu(menuList);

    vector<int> kiekiai(menuList.size(), 0);
    ivestiUzsakyma(menuList, kiekiai);

    cout << endl;
    cout << "Jūsų užsakymas:" << endl;
    int n = menuList.size();
    for (int i = 0; i < n; i++) {
        if (kiekiai[i] > 0) {
            cout << kiekiai[i] << " x " << menuList[i].menuItem << endl;
        }
    }

    return 0;
}
