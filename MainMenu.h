/**
 * Dosya: MainMenu.h
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: Acilis menusu: giris, ders listesi, cikis.
 */

#ifndef MAINMENU_H
#define MAINMENU_H

#include "Menu.h"

class MainMenu : public Menu {
public:
    void display(Department& dept) override;
};

#endif
