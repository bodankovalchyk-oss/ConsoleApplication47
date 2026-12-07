
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

class Motorcycle {
private:
    string brand;
    string model;
    int year;
    int engine;
    double price;

public:
    Motorcycle() {
        year = 0;
        engine = 0;
        price = 0;
    }

    Motorcycle(string b, string m, int y, int e, double p) {
        brand = b;
        model = m;
        year = y;
        engine = e;
        price = p;
    }

    string getBrand() const {
        return brand;
    }

    void show() const {
        cout << "Marka: " << brand << endl;
        cout << "Model: " << model << endl;
        cout << "Rik vypusku: " << year << endl;
        cout << "Obiem dvyguna: " << engine << " sm3" << endl;
        cout << "Tsina: " << price << " UAH" << endl;
        cout << "-----------------------------" << endl;
    }

    void save(ofstream& file) const {
        file << brand << '\n';
        file << model << '\n';
        file << year << '\n';
        file << engine << '\n';
        file << price << '\n';
    }

    bool load(ifstream& file) {
        if (!getline(file, brand)) return false;
        if (!getline(file, model)) return false;

        if (!(file >> year >> engine >> price))
            return false;

        file.ignore(numeric_limits<streamsize>::max(), '\n');
        return true;
    }
};

class MotoGarage {
private:
    vector<Motorcycle> motorcycles;

public:
    void addMotorcycle() {
        string brand, model;
        int year, engine;
        double price;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter motorcycle brand: ";
        getline(cin, brand);

        cout << "Enter motorcycle model: ";
        getline(cin, model);

        cout << "Enter production year: ";
        cin >> year;

        cout << "Enter engine capacity: ";
        cin >> engine;

        cout << "Enter price: ";
        cin >> price;

        if (brand.empty() || model.empty() ||
            year < 1885 || year > 2100 ||
            engine <= 0 || price < 0) {
            cout << "Invalid data!" << endl;
            return;
        }

        motorcycles.emplace_back(brand, model, year, engine, price);

        cout << "Mototsykl uspishno dodano!" << endl;
    }

    void showAll() const {
        if (motorcycles.empty()) {
            cout << "Spysok mototsykliv porozhnii." << endl;
            return;
        }

        cout << "\n===== SPYSOK MOTOTSYKLIV =====" << endl;

        for (size_t i = 0; i < motorcycles.size(); i++) {
            cout << "\nMototsykl #" << i + 1 << endl;
            motorcycles[i].show();
        }
    }

    void searchMotorcycle() const {
        if (motorcycles.empty()) {
            cout << "Spysok porozhnii." << endl;
            return;
        }

        string search;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Vvedit marku dlia poshuku: ";
        getline(cin, search);

        bool found = false;

        for (const auto& motorcycle : motorcycles) {
            if (motorcycle.getBrand().find(search) != string::npos) {
                motorcycle.show();
                found = true;
            }
        }

        if (!found) {
            cout << "Mototsykl ne znaideno." << endl;
        }
    }

    void deleteMotorcycle() {
        if (motorcycles.empty()) {
            cout << "Nemaie mototsykliv dlia vydalennia." << endl;
            return;
        }

        showAll();

        int number;

        cout << "Vvedit nomer mototsykla: ";
        cin >> number;

        if (number < 1 || number >(int)motorcycles.size()) {
            cout << "Nepravylnyi nomer!" << endl;
            return;
        }

        motorcycles.erase(motorcycles.begin() + number - 1);

        cout << "Mototsykl vydaleno!" << endl;
    }

    void saveToFile() const {
        ofstream file("motorcycles.txt");

        if (!file.is_open()) {
            cout << "Pomylka vidkryttia failu!" << endl;
            return;
        }

        for (const auto& motorcycle : motorcycles) {
            motorcycle.save(file);
        }

        file.close();

        cout << "Dani uspishno zberezheni!" << endl;
    }

    void loadFromFile() {
        ifstream file("motorcycles.txt");

        if (!file.is_open()) {
            cout << "Fail ne znaideno!" << endl;
            return;
        }

        motorcycles.clear();

        while (true) {
            Motorcycle motorcycle;

            if (!motorcycle.load(file))
                break;

            motorcycles.push_back(motorcycle);
        }

        file.close();

        cout << "Zavantazheno mototsykliv: "
            << motorcycles.size() << endl;
    }

    void menu() {
        int choice = -1;

        do {
            cout << "\n";
            cout << "========== MOTOGARAGE ==========" << endl;
            cout << "1. Add motorcycle (Dodaty mototsykl)" << endl;
            cout << "2. Show motorcycles (Pokazaty mototsykly)" << endl;
            cout << "3. Search motorcycle (Znaity mototsykl)" << endl;
            cout << "4. Delete motorcycle (Vydalyty mototsykl)" << endl;
            cout << "5. Save data (Zberehty dani)" << endl;
            cout << "6. Load data (Zavantazhyty dani)" << endl;
            cout << "0. Exit (Vykhid)" << endl;
            cout << "================================" << endl;
            cout << "Your choice (Vash vybir): ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter a number!" << endl;
                continue;
            }

            switch (choice) {
            case 1:
                addMotorcycle();
                break;

            case 2:
                showAll();
                break;

            case 3:
                searchMotorcycle();
                break;

            case 4:
                deleteMotorcycle();
                break;

            case 5:
                saveToFile();
                break;

            case 6:
                loadFromFile();
                break;

            case 0:
                cout << "Dyakui za vykorystannia MotoGarage!" << endl;
                break;

            default:
                cout << "Wrong menu option!" << endl;
            }

        } while (choice != 0);
    }
};

int main() {
    MotoGarage garage;
    garage.menu();

    return 0;
}

