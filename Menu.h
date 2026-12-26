/**
 * Dosya: Menu.h
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: Menulerin soyut temel sinifi ve guvenli girdi okuma yardimcilari.
 */

#ifndef MENU_H
#define MENU_H

#include <string>

class Department;

class Menu {
public:
    // Girdi akisi kapanirsa (Ctrl+D / Ctrl+Z) sonsuz donguye girmemek icin firlatilir
    struct InputClosed {};

    virtual ~Menu();
    virtual void display(Department& dept) = 0;

    // Satir satir okuyup donusturur; harf girilse de std::cin bozulmaz
    static std::string readLine(const std::string& prompt);
    static int readInt(const std::string& prompt, int min, int max);
    static double readDouble(const std::string& prompt);
};

#endif
