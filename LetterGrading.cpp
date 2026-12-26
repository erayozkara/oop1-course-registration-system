/**
 * Dosya: LetterGrading.cpp
 * Yazar: Gökhan Çimşir
 * ID: 152120241029
 * Tarih: 26.12.2026
 * Açıklama: LetterGrading sınıfının gerçeklemesi.
 */

#include "LetterGrading.h"
#include <cmath>

std::string LetterGrading::letterFor(double average, bool passed) const {
    // Barajı geçemeyen öğrenci, ortalaması ne olursa olsun kalır
    if (!passed) {
        return "FF";
    }

    // Harf notu 2 ondalığa yuvarlanmış ortalamaya göre verilir
    const double rounded = std::round(average * 100.0 + 1e-9) / 100.0;

    if (rounded >= 90.0) return "AA";
    if (rounded >= 85.0) return "BA";
    if (rounded >= 80.0) return "BB";
    if (rounded >= 75.0) return "CB";
    if (rounded >= 70.0) return "CC";
    if (rounded >= 65.0) return "DC";
    if (rounded >= 60.0) return "DD";
    if (rounded >= 50.0) return "FD";
    return "FF";
}
