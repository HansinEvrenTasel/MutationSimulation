/** 
* ./src/main.cpp
* Kullanıcıya arayüz sunar ve gen üzerinde yapılacak işlemleri sunar.
* 2. Öğretim Veri yapıları B grubu
* 1. Ödev
* 22.11.2024
* Hansın Evren Taşel - hansin.tasel@ogr.sakarya.edu.tr
*/
#include "DNAList.hpp"
#include <iostream>

int main() {
    DNAList dna;
    dna.okuVeEkle("Dna.txt"); // Dosyadan verileri okuyup bağlı listeye aktarır

    int secim = 0;
    while (secim != 6) {
        std::cout << "\n=== MENU ===\n";
        std::cout << "1 - Caprazlama\n";
        std::cout << "2 - Tum Kromozomlari Yazdir\n";
        std::cout << "3 - Mutasyon\n";
        std::cout << "4 - Otomatik Islemleri Uygula\n";
        std::cout << "5 - Ekrana Yaz\n";
        std::cout << "6 - Cikis\n";
        std::cout << "Seciminizi girin: ";
        std::cin >> secim;

        if (secim == 1) {
            int index1, index2;
            std::cout << "Caprazlama icin iki kromozomun indekslerini girin (0'dan baslar): ";
            std::cin >> index1 >> index2;

            dna.caprazlama(index1, index2);

        } else if (secim == 2) {
            dna.yazdir(); // Tum kromozomlari yazdir
        } else if (secim == 3) {
            int kromozomIndeks, genIndeks;
            std::cout << "Mutasyon icin kromozom indeksini girin: ";
            std::cin >> kromozomIndeks;
            std::cout << "Mutasyon icin gen indeksini girin: ";
            std::cin >> genIndeks;

            dna.mutasyon(kromozomIndeks, genIndeks);
        } else if (secim == 4) {
            dna.otomatikIslem("islemler.txt"); // Otomatik işlemleri uygula
        } else if (secim == 5) {
            dna.ekranaYaz(); // Her kromozomun ilk genini karşılaştırıp ekrana yaz
        } else if (secim == 6) {
            std::cout << "Cikis yapiliyor...\n";
        } else {
            std::cout << "Gecersiz secim! Lutfen tekrar deneyin.\n";
        }
    }

    return 0;
}
