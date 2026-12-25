# oop1-course-registration-system
ESOGU OOP I Term Project - Course Registration and Grading System

## Derleme (macOS / C++11)

Tum uyelerin dosyalari tek dalda birlestikten sonra depo kok dizininde:

```bash
clang++ -std=c++11 -Wall -Wextra -pedantic *.cpp -o app
./app
```

Department ve Enrollment testleri (main.cpp haric):

```bash
clang++ -std=c++11 -Wall -Wextra -pedantic -I. $(ls *.cpp | grep -v '^main\.cpp$') tests/test_department_enrollment.cpp -o test_dept
./test_dept
```

Her test dosyasini ayri executable olarak derleyin. Testlerde assert'lerin calismasi icin -DNDEBUG kullanmayin.

## Ornek hesaplar

| Rol | Kullanici adi | Sifre |
|---|---|---|
| Instructor | syilmaz | 1234 |
| Instructor | akaya_hoca | 1234 |
| Student | akaya | 12345 |
| Student | ademir | 12345 |
| Student | mozturk | 12345 |
| Student | zcelik | 12345 |
| Student | esahin | 12345 |

- 101: Finalized. Ali 67.00 DC, Ayse 63.00 FF (final baraji).
- 102: Open. Bir bos kontenjan.
- 103: Grading. Mehmet 78.00 YT, Emre 48.00 YZ (kesinlestirildiginde).
- 104: Open. Mehmet burada 5 kredi, 103'te 3 kredi almistir.
- Mehmet'in 102'ye kaydi 8 + 4 > 10 oldugu icin reddedilir.

## Ekip

- Muntasir Adam Mohamed Adam: Assessment hiyerarsisi, SystemException
- Gokhan Cimsir: Course, GradingPolicy hiyerarsisi (Strategy)
- Ahmet Faruk Tulumen: User hiyerarsisi, menuler
- Eray Ozkara: Department, Enrollment, main, ilgili testler ve entegrasyon

Pull request sirasi: muntasir -> gokhan -> ahmet -> eray.
Main dalina dogrudan push yapilmaz.

