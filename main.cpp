#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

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

int main() {
    vector<menuItemType> menuList;

    getData(menuList);
    if (menuList.size() == 0) {
        cout << "Meniu nuskaityti nepavyko." << endl;
        return 1;
    }
    cout << "Meniu nuskaitytas sėkmingai. Patiekalų: " << menuList.size() << endl;

    int n = menuList.size();
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". " << menuList[i].menuItem << " - " << menuList[i].menuPrice << endl;
    }

    return 0;
}
