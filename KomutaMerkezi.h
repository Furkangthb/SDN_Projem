#ifndef KOMUTA_MERKEZI_H
#define KOMUTA_MERKEZI_H

#include <iostream>
#include <string>

#include "GuvenlikVeHiz.h"
#include "AnaKontrolcu.h"

class KomutaMerkezi {
private:
    GuvenlikVeHiz* yonetici;
    AnaKontrolcu* controller;
    bool calisiyor;

public:
    KomutaMerkezi(GuvenlikVeHiz* gh, AnaKontrolcu* ak)
        : yonetici(gh), controller(ak), calisiyor(true) {}

    void baslat() {
        std::string komut, ip;
        int sure;

        while (calisiyor) {
            std::cout << "\n=== SDN PANEL ===\n"
                      << "1. Banla (IP gir)\n"
                      << "2. Ban Kaldir (IP gir)\n"
                      << "3. Yavaslat (IP + ms)\n"
                      << "4. Hizlandir (IP)\n"
                      << "5. Durum\n"
                      << "6. MAC Tablosu\n"
                      << "9. Cikis\nSecim > ";

            std::cin >> komut;

            if (komut == "1") {
                std::cout << "Yasaklanacak IP: ";
                std::cin >> ip;
                yonetici->yasakla(ip);
            }
            else if (komut == "2") {
                std::cout << "Ban kaldirilacak IP: ";
                std::cin >> ip;
                yonetici->yasagiKaldir(ip);
            }
            else if (komut == "3") {
                std::cout << "IP ve gecikme (ms): ";
                std::cin >> ip >> sure;
                yonetici->hizSiniriKoy(ip, sure * 1000);
            }
            else if (komut == "4") {
                std::cout << "Hizlandirilacak IP: ";
                std::cin >> ip;
                yonetici->hizSiniriKoy(ip, 0);
            }
            else if (komut == "5") {
                yonetici->durumuGoster();
            }
            else if (komut == "6") {
                controller->macTablosunuGoster();
            }
            else if (komut == "9") {
                calisiyor = false;
            }
        }
    }
};

#endif
