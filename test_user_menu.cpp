/**
 * Dosya: test_user_menu.cpp
 * Yazar: Ahmet Faruk Tulumen (152120231124)
 * Tarih: 26.12.2026
 * Aciklama: Kullanici hiyerarsisi ve menu girdi dayanikliligi testleri.
 */

#include "../Department.h"
#include "../Instructor.h"
#include "../MainMenu.h"
#include "../Student.h"
#include <iostream>
#include <sstream>
#include <string>

static int failures = 0;

static void check(bool condition, const std::string& label) {
    std::cout << (condition ? "[GECTI] " : "[KALDI] ") << label << "\n";
    if (!condition) {
        ++failures;
    }
}

// Verilen metni klavyeden girilmis gibi okutur, ekrana yazilani dondurur
template <typename Action>
static std::string runWithInput(const std::string& input, Action action) {
    std::istringstream in(input);
    std::ostringstream out;
    std::streambuf* oldIn = std::cin.rdbuf(in.rdbuf());
    std::streambuf* oldOut = std::cout.rdbuf(out.rdbuf());
    std::cin.clear();
    action();
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    std::cin.clear();
    return out.str();
}

static bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

int main() {
    Department dept("Test Bolumu");
    Student* student = new Student(1, "Test Ogrenci", "ogr", "gizli123", 30);
    Instructor* teacher = new Instructor(2, "Test Hoca", "hoca", "gizli456", "Dr.");
    dept.addUser(student);  // sahiplik Department'ta, delete gerekmez
    dept.addUser(teacher);

    // Polymorphism: ayni User* tipi farkli davranir
    User* users[] = {student, teacher};
    check(users[0]->getRole() == "Student", "Student rolu");
    check(users[1]->getRole() == "Instructor", "Instructor rolu");
    check(student->getMaxCredits() == 30, "maxCredits");
    check(teacher->getTitle() == "Dr.", "title");

    check(users[0]->checkAccount("ogr", "gizli123"), "Dogru sifre kabul edilir");
    check(!users[0]->checkAccount("ogr", "yanlis"), "Yanlis sifre reddedilir");
    check(!users[0]->checkAccount("hoca", "gizli123"), "Yanlis kullanici adi reddedilir");

    for (int i = 0; i < 2; ++i) {
        const std::string out = runWithInput("", [&]() { users[i]->printProperties(); });
        check(contains(out, users[i]->getRole()), "printProperties rolu yazar");
        check(!contains(out, "gizli"), "printProperties sifreyi yazmaz");
    }

    // Hatali girdiler atlanip ilk gecerli deger alinmali
    int value = 0;
    runWithInput("abc\n\n2x\n99\n2\n", [&]() { value = Menu::readInt("", 1, 3); });
    check(value == 2, "readInt harf, bos satir ve aralik disini atlar");

    double number = 0.0;
    runWithInput("on\n7.5\n", [&]() { number = Menu::readDouble(""); });
    check(number == 7.5, "readDouble harfi atlar");

    MainMenu menu;
    std::string out = runWithInput("abc\n1\nogr\nyanlis\n3\n", [&]() { menu.display(dept); });
    check(contains(out, "Gecersiz giris"), "Menu harf girilince uyarir");
    check(contains(out, "Hata:"), "Yanlis sifrede program cokmez");

    out = runWithInput("", [&]() { menu.display(dept); });
    check(contains(out, "Girdi kapandi"), "Girdi kapaninca sonsuz donguye girmez");

    std::cout << (failures == 0 ? "Tum testler gecti.\n" : "Bazi testler kaldi.\n");
    return failures == 0 ? 0 : 1;
}
