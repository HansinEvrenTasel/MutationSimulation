#ifndef GEN_HPP
#define GEN_HPP

#include <string>

class GenNode {
public:
    std::string gen; // Genin değeri
    GenNode* next;   // Bir sonraki gene işaretçi

    // Yapılandırıcı
    GenNode(const std::string& g);

    // Yıkıcı
    ~GenNode();
};

#endif // GEN_HPP
