/**
 * Dosya: LetterGrading.h
 * Yazar: Gökhan Çimşir
 * ID: 152120241029
 * Tarih: 26.12.2026
 * Açıklama: AA-FF harf notu stratejisi.
 */

#ifndef LETTERGRADING_H
#define LETTERGRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
};

#endif
