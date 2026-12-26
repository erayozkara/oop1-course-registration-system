/**
 * Dosya: GradingPolicy.h
 * Yazar: Gökhan Çimşir
 * ID: 152120241029
 * Tarih: 26.12.2026
 * Açıklama: Notlandırma stratejilerinin soyut temel sınıfı (Strategy Pattern).
 */

#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <string>

class GradingPolicy {
public:
    virtual ~GradingPolicy();

    // Ortalamaya ve baraj durumuna göre harf notunu döndürür
    virtual std::string letterFor(double average, bool passed) const = 0;
};

#endif
