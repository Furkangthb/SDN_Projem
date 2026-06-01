#ifndef GUVENLIK_VE_HIZ_H
#define GUVENLIK_VE_HIZ_H

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <mutex>

class GuvenlikVeHiz {
private:
    std::vector<std::string> kara_liste; 
    std::map<std::string, int> hiz_limiti_listesi; 
    std::mutex kilit;

public:
    GuvenlikVeHiz() {}

    void yasakla(const std::string& ip) {
        std::lock_guard<std::mutex> guard(kilit);
        if (std::find(kara_liste.begin(), kara_liste.end(), ip) == kara_liste.end()) {
            kara_liste.push_back(ip);
            std::cout << ">> [LOG] " << ip << " yasaklandi." << std::endl;
        }
    }

    void yasagiKaldir(const std::string& ip) {
        std::lock_guard<std::mutex> guard(kilit);
        auto it = std::remove(kara_liste.begin(), kara_liste.end(), ip);
        if (it != kara_liste.end()) {
            kara_liste.erase(it, kara_liste.end());
            std::cout << ">> [LOG] " << ip << " yasagi kalkti." << std::endl;
        }
    }

    void hizSiniriKoy(const std::string& ip, int gecikme_us) {
        std::lock_guard<std::mutex> guard(kilit);
        hiz_limiti_listesi[ip] = gecikme_us;
        std::cout << ">> [LOG] " << ip << " gecikmesi: " << gecikme_us/1000 << "ms oldu." << std::endl;
    }

    void durumuGoster() {
        std::lock_guard<std::mutex> guard(kilit);
        std::cout << "\n--- RAPOR ---" << std::endl;
        std::cout << "[Yasaklilar]: ";
        for(const auto& ip : kara_liste) std::cout << ip << " ";
        std::cout << "\n[Hiz Sinirlari]:" << std::endl;
        for(const auto& [ip, hiz] : hiz_limiti_listesi) {
            if(hiz > 0) std::cout << "  " << ip << ": " << hiz/1000 << "ms" << std::endl;
        }
        std::cout << "-------------\n" << std::endl;
    }

    bool engelliMi(const std::string& src, const std::string& dst) {
        std::lock_guard<std::mutex> guard(kilit);
        for (const auto& ip : kara_liste) {
            if (src == ip || dst == ip) return true;
        }
        return false;
    }

    int gecikmeHesapla(const std::string& src) {
        std::lock_guard<std::mutex> guard(kilit);
        if (hiz_limiti_listesi.count(src)) return hiz_limiti_listesi[src];
        return 0;
    }
};

#endif