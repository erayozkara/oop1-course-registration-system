/**
 * Dosya: PassFailGrading.h
 * Yazar: Gökhan Çimşir
 * ID: 152120241029
 * Tarih: 26.12.2026
 * Açıklama: Yeterli/yetersiz (YT/YZ) notlandırma stratejisi.
 */

#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H

#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
};

#endif
