#include <iostream>
#include <fstream>
#include <string>
#include <Windows.h>

class Address {
private:
    std::string city;
    std::string street;
    int houseNumber;
    int apartmentNumber;

public:
    Address() : houseNumber(0), apartmentNumber(0) {}

    Address(const std::string& city, const std::string& street, int house, int apartment)
        : city(city), street(street), houseNumber(house), apartmentNumber(apartment) {
    }

    std::string getOutputAddress() const {
        return city + ", " + street + ", " + std::to_string(houseNumber) + ", " + std::to_string(apartmentNumber);
    }
};

int main() {
    // Устанавливаем кодировку для русского языка в консоли
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::ifstream inFile("in.txt");
    std::ofstream outFile("out.txt");

    if (!inFile.is_open()) {
        std::cerr << "Ошибка открытия файла in.txt" << std::endl;
        return 1;
    }

    int N;
    inFile >> N;

    std::cout << "Прочитано адресов: " << N << std::endl;

    Address* addresses = new Address[N];

    for (int i = 0; i < N; ++i) {
        std::string city, street;
        int house, apartment;

        inFile >> city >> street >> house >> apartment;
        addresses[i] = Address(city, street, house, apartment);

        std::cout << "Адрес " << (i + 1) << " прочитан: " << city << std::endl;
    }

    inFile.close();

    outFile << N << std::endl;
    for (int i = N - 1; i >= 0; --i) {
        outFile << addresses[i].getOutputAddress() << std::endl;
    }

    outFile.close();

    std::cout << "\nЗапись в файл out.txt выполнена!" << std::endl;
    std::cout << "Адреса записаны в обратном порядке:" << std::endl;
    for (int i = N - 1; i >= 0; --i) {
        std::cout << "  " << addresses[i].getOutputAddress() << std::endl;
    }

    delete[] addresses;

    std::cout << "\nПрограмма завершена." << std::endl;

    return 0;
}