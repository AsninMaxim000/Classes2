#include <iostream>
#include <fstream>
#include <string>
#include <vector>

class Address {
private:
    std::string city;
    std::string street;
    int house;
    int apartment;

public:
    Address(const std::string& c, const std::string& s, int h, int a)
        : city(c), street(s), house(h), apartment(a) {
    }

    std::string get_output_address() const {
        return city + ", " + street + ", " + std::to_string(house) + ", " + std::to_string(apartment);
    }
};

int main() {
    std::ifstream fin("in.txt");
    if (!fin) {
        std::cerr << "Не удалось открыть файл in.txt для чтения\n";
        return 1;
    }

    int N;
    fin >> N;
    fin.ignore(); // чтобы пропустить символ переноса строки после числа

    // Используем вектор для удобства, он динамический
    std::vector<Address> addresses;
    addresses.reserve(N);

    for (int i = 0; i < N; ++i) {
        std::string city, street;
        int house, apartment;

        std::getline(fin, city);
        std::getline(fin, street);
        fin >> house >> apartment;
        fin.ignore(); // пропускаем символ переноса строки после чисел

        addresses.emplace_back(city, street, house, apartment);
    }

    fin.close();

    std::ofstream fout("out.txt");
    if (!fout) {
        std::cerr << "Не удалось открыть файл out.txt для записи\n";
        return 2;
    }

    fout << N << "\n";
    // Выводим адреса в обратном порядке
    for (int i = N - 1; i >= 0; --i) {
        fout << addresses[i].get_output_address() << "\n";
    }

    fout.close();
    return 0;
}
