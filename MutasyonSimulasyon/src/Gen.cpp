#include "Gen.hpp"

// Yapılandırıcı: Gen'i başlatır
GenNode::GenNode(const std::string& g) : gen(g), next(nullptr) {}

// Yıkıcı: Gerekirse özel işlemler yapılabilir
GenNode::~GenNode() {
    // Şu an için özel bir işlem gerekmiyor
}
