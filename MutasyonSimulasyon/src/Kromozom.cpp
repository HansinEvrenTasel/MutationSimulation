#include "Kromozom.hpp"
#include <iostream>
#include <sstream>

KromozomNode::KromozomNode() : firstGen(nullptr), tailGen(nullptr), next(nullptr) {}

KromozomNode::~KromozomNode() {
    GenNode* currentGen = firstGen;
    while (currentGen) {
        GenNode* tempGen = currentGen;
        currentGen = currentGen->next;
        delete tempGen;
    }
}

// Yeni bir gen ekler
void KromozomNode::ekleGen(const std::string& gen) {
    GenNode* newGen = new GenNode(gen);

    if (!firstGen) {
        firstGen = newGen;
        tailGen = newGen;
    } else {
        tailGen->next = newGen;
        tailGen = newGen;
    }
}

// Tüm genleri yazdırır
void KromozomNode::yazdir() {
    GenNode* temp = firstGen;
    while (temp) {
        std::cout << temp->gen << " ";
        temp = temp->next;
    }
    std::cout << std::endl;
}

// Kromozomun sol yarısını döndürür
std::string KromozomNode::getLeft() {
    GenNode* temp = firstGen;
    std::ostringstream left;
    int count = 0;

    // Eleman sayısını hesapla
    while (temp) {
        count++;
        temp = temp->next;
    }

    int mid = count / 2; // Ortayı belirle
    temp = firstGen;

    for (int i = 0; i < mid; i++) {
        left << temp->gen << " ";
        temp = temp->next;
    }

    return left.str();
}

// Kromozomun sağ yarısını döndürür
std::string KromozomNode::getRight() {
    GenNode* temp = firstGen;
    std::ostringstream right;
    int count = 0;

    // Eleman sayısını hesapla
    while (temp) {
        count++;
        temp = temp->next;
    }

    int mid = count / 2; // Ortayı belirle
    if (count % 2 != 0) mid++; // Tek elemanlıysa ortadaki elemanı atla
    temp = firstGen;

    for (int i = 0; i < mid; i++) {
        temp = temp->next;
    }

    while (temp) {
        right << temp->gen << " ";
        temp = temp->next;
    }

    return right.str();
}
