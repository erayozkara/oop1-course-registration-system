/**
 * Dosya: MainMenu.cpp
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: MainMenu sinifinin method gerceklemesi.
 */

#include "MainMenu.h"
#include "Department.h"
#include "SystemException.h"
#include "User.h"
#include <iostream>

void MainMenu::display(Department& dept) {
    try {
        while (true) {
            std::cout << "\n=== Ders Kayit ve Not Sistemi ===\n"
                      << "1. Giris yap\n2. Dersleri listele\n3. Cikis\n";
            const int choice = readInt("Secim: ", 1, 3);
            if (choice == 3) {
                return;
            }
            try {
                if (choice == 1) {
                    const std::string user = readLine("Kullanici adi: ");
                    const std::string pass = readLine("Sifre: ");
                    User* account = dept.login(user, pass);
                    std::cout << "Hos geldiniz, " << account->getName() << ".\n";
                    // Hangi menunun acilacagina nesnenin kendisi karar verir
                    account->showMenu(dept);
                } else {
                    dept.listCourses();
                }
            } catch (const SystemException& e) {
                std::cout << "Hata: " << e.what() << "\n";
            }
        }
    } catch (const InputClosed&) {
        std::cout << "\nGirdi kapandi, cikiliyor.\n";
    }
}
