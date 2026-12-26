/**
 * Dosya: Menu.cpp
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: Menu sinifinin method gerceklemesi.
 */

#include "Menu.h"
#include <iostream>
#include <sstream>

Menu::~Menu() {}

std::string Menu::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw InputClosed();
    }
    // Windows satir sonu kalintisini temizle
    if (!line.empty() && line[line.size() - 1] == '\r') {
        line.erase(line.size() - 1);
    }
    return line;
}

int Menu::readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::istringstream in(readLine(prompt));
        int value;
        char extra;
        // Sayi okunmali, arkasinda fazladan karakter kalmamali ve aralikta olmali
        if (in >> value && !(in >> extra) && value >= min && value <= max) {
            return value;
        }
        std::cout << "Gecersiz giris. " << min << " ile " << max << " arasinda bir sayi girin.\n";
    }
}

double Menu::readDouble(const std::string& prompt) {
    while (true) {
        std::istringstream in(readLine(prompt));
        double value;
        char extra;
        if (in >> value && !(in >> extra)) {
            return value;
        }
        std::cout << "Gecersiz giris. Bir sayi girin (ondalik icin nokta).\n";
    }
}
