#ifndef KROMOZOM_HPP
#define KROMOZOM_HPP

#include "Gen.hpp"
#include <string>

class KromozomNode {
    friend class DNAList; // DNAList sınıfını arkadaş olarak tanımla
private:
    GenNode* firstGen;  // İlk gene işaretçi
    GenNode* tailGen;   // Son gene işaretçi (performans için)
    KromozomNode* next; // Bir sonraki kromozoma işaretçi
public:
   
    KromozomNode();     // Kurucu
    ~KromozomNode();    // Yıkıcı

    void ekleGen(const std::string& gen); // Yeni bir gen ekler
    void yazdir();                        // Tüm genleri yazdırır
    std::string getLeft();                // Kromozomun sol yarısını döndürür
    std::string getRight();               // Kromozomun sağ yarısını döndürür
};

#endif // KROMOZOM_HPP
