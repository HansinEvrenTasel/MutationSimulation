#ifndef DNALIST_HPP
#define DNALIST_HPP

#include "Kromozom.hpp"
#include <string>

class DNAList {
private:
    KromozomNode* head;  // İlk kromozoma işaretçi
    KromozomNode* tail;  // Son kromozoma işaretçi (performans için)
    KromozomNode* yeniBaslangic; // Son çaprazlamadan sonra eklenen ilk kromozom

public:
    DNAList();          // Kurucu
    ~DNAList();         // Yıkıcı

    void okuVeEkle(const std::string& dosyaAdi); // Dosyadan kromozomları okur
    void ekleKromozom(const std::string& kromozom); // Yeni bir kromozom ekler
    void yazdir();      // Tüm kromozomları yazdırır
    void caprazlama(int index1, int index2); // Çaprazlama yapar
    void mutasyon(int kromozomIndeks, int genIndeks); // Mutasyon işlemi
    void otomatikIslem(const std::string& dosyaAdi); // Otomatik işlemleri uygular
    void ekranaYaz() const; // Kromozom genlerini karşılaştırarak ekrana yazdırır

};

#endif // DNALIST_HPP
