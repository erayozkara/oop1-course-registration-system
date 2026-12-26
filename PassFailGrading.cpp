/**
 * Dosya: PassFailGrading.cpp
 * Yazar: Gökhan Çimşir
 * ID: 152120241029
 * Tarih: 26.12.2026
 * Açıklama: PassFailGrading sınıfının gerçeklemesi.
 */

#include "PassFailGrading.h"
#include <cmath>

std::string PassFailGrading::letterFor(double average, bool passed) const {
    const double rounded = std::round(average * 100.0 + 1e-9) / 100.0;
    return (passed && rounded >= 60.0) ? "YT" : "YZ";
}
