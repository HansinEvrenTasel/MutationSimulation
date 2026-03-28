/** 
* ./src/DNAList.cpp
* DNAList sınıfını tanımlar ve DNA verilerini bağlı liste olarak saklar, kromozomları dosyadan okuyp liste haline getirir ve üzerlerinde
çaprazlama mutasyon vb. işlemleri yapar.
* 2. Öğretim Veri yapıları B grubu
* 1. Ödev
* 22.11.2024
* Hansın Evren Taşel - hansin.tasel@ogr.sakarya.edu.tr
*/
#include "DNAList.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

// Kurucu
DNAList::DNAList() : head(nullptr), tail(nullptr), yeniBaslangic(nullptr) {}

// Yıkıcı
DNAList::~DNAList() {
    KromozomNode* currentKromozom = head;
    while (currentKromozom) {
        KromozomNode* tempKromozom = currentKromozom;
        currentKromozom = currentKromozom->next;

        // Gen listesini temizle
        GenNode* currentGen = tempKromozom->firstGen;
        while (currentGen) {
            GenNode* tempGen = currentGen;
            currentGen = currentGen->next;
            delete tempGen;
        }
        delete tempKromozom;
    }
}

// Dosyadan tüm DNA'yı okur ve bağlı listeye ekler
void DNAList::okuVeEkle(const std::string& dosyaAdi) {
    std::ifstream inputFile(dosyaAdi);

    if (!inputFile.is_open()) {
        std::cerr << "Dosya acilamadi: " << dosyaAdi << std::endl;
        return;
    }

    std::string line;
    while (std::getline(inputFile, line)) {
        ekleKromozom(line); // Her satırı yeni bir kromozom olarak ekle
    }

    inputFile.close();
    std::cout << "Dosya basariyla okundu ve bagil listeye eklendi." << std::endl;
}

// Yeni bir kromozom ekler
void DNAList::ekleKromozom(const std::string& kromozom) {
    KromozomNode* newKromozom = new KromozomNode();
    std::istringstream iss(kromozom);
    std::string gen;

    // Genleri ekle
    while (iss >> gen) {
        newKromozom->ekleGen(gen);
    }

    // Listeye ekle
    if (!head) {
        head = newKromozom;
        tail = newKromozom;
    } else {
        tail->next = newKromozom;
        tail = newKromozom;
    }

    if (!yeniBaslangic) {
        yeniBaslangic = newKromozom; // İlk çaprazlamadan sonra eklenen ilk kromozom
    }
}

// Tüm DNA'yı yazdır
void DNAList::yazdir() {
    KromozomNode* temp = head;
    int index = 0;

    while (temp) {
        std::cout << "Kromozom " << index++ << ": ";
        temp->yazdir();
        temp = temp->next;
    }
}

// Çaprazlama
void DNAList::caprazlama(int index1, int index2) {
    KromozomNode* kromozom1 = head;
    KromozomNode* kromozom2 = head;

    // İndeksleri bul
    int i = 0;
    while (kromozom1 && i < index1) {
        kromozom1 = kromozom1->next;
        i++;
    }

    i = 0;
    while (kromozom2 && i < index2) {
        kromozom2 = kromozom2->next;
        i++;
    }

    if (!kromozom1 || !kromozom2) {
        std::cerr << "Gecersiz indeksler!" << std::endl;
        return;
    }

    // Genleri ayır ve çaprazla
    std::string left1 = kromozom1->getLeft();
    std::string right1 = kromozom1->getRight();
    std::string left2 = kromozom2->getLeft();
    std::string right2 = kromozom2->getRight();

    // Yeni kromozomlar
    std::string yeniKromozom1 = left1 + " " + right2;
    std::string yeniKromozom2 = left2 + " " + right1;

    // Ekleyip yazdır
    ekleKromozom(yeniKromozom1);
    ekleKromozom(yeniKromozom2);
    std::cout << "Yeni Kromozom 1: " << yeniKromozom1 << std::endl;
    std::cout << "Yeni Kromozom 2: " << yeniKromozom2 << std::endl;
}

void DNAList::mutasyon(int kromozomIndeks, int genIndeks) {
    KromozomNode* tempKromozom = head;
    int index = 0;

    // Kromozom indeksine ulaş
    while (tempKromozom && index < kromozomIndeks) {
        tempKromozom = tempKromozom->next;
        index++;
    }

    if (!tempKromozom) {
        std::cerr << "Gecersiz kromozom indeksi!" << std::endl;
        return;
    }

    GenNode* tempGen = tempKromozom->firstGen;
    GenNode* prevGen = nullptr; // Bir önceki gene işaretçi
    index = 0;

    // Gen indeksine ulaş
    while (tempGen && index < genIndeks) {
        prevGen = tempGen;
        tempGen = tempGen->next;
        index++;
    }

    if (!tempGen) {
        std::cerr << "Gecersiz gen indeksi!" << std::endl;
        return;
    }

    // Mevcut genin değerini "X" olarak değiştir
    tempGen->gen = "X";

    // Mutasyona uğramış kromozomu yazdır
    std::cout << "Mutasyona ugrayan kromozom: ";
    tempKromozom->yazdir();
}

void DNAList::otomatikIslem(const std::string& dosyaAdi) {
    std::ifstream inputFile(dosyaAdi);

    if (!inputFile.is_open()) {
        std::cerr << "Islemler dosyasi acilamadi: " << dosyaAdi << std::endl;
        return;
    }

    std::string islem; // İşlem türü 
    int param1, param2;

    while (inputFile >> islem >> param1 >> param2) {
        if (islem == "C" || islem == "c") {
            std::cout << "Caprazlama islemi: Kromozom " << param1 << " ve " << param2 << "\n";
            caprazlama(param1, param2);
        } else if (islem == "M" || islem == "m") {
            std::cout << "Mutasyon islemi: Kromozom " << param1 << ", Gen " << param2 << "\n";
            mutasyon(param1, param2);
        } else {
            std::cerr << "Gecersiz islem: " << islem << "\n";
        }
    }

    inputFile.close();
    std::cout << "Tum islemler tamamlandi.\n";
}

void DNAList::ekranaYaz() const {
    if (!head) { // Liste boşsa işlem yapma
        std::cout << "Liste bos.\n";
        return;
    }

    KromozomNode* tempKromozom = head;

    while (tempKromozom) {
        GenNode* firstGen = tempKromozom->firstGen;
        GenNode* currentGen = tempKromozom->firstGen;
        char firstGenChar = firstGen->gen[0]; // İlk genin karakterini al
        char smallestGenChar = firstGenChar; // İlk genden küçük bir gen bulunursa bu güncellenecek

        // Sağdan sola genleri karşılaştır
        while (currentGen) {
            char currentChar = currentGen->gen[0]; // Mevcut genin ilk karakteri
            if (currentChar < smallestGenChar) {  // Daha küçük bir gen bulundu
                smallestGenChar = currentChar;
            }
            currentGen = currentGen->next;
        }

        // Yazdır
        std::cout << smallestGenChar << std::endl;

        // Bir sonraki kromozoma geç
        tempKromozom = tempKromozom->next;
    }
}



