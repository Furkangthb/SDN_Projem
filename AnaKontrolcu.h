#ifndef ANA_KONTROLCU_H
#define ANA_KONTROLCU_H

#include <map>
#include <cstdint>
#include <ctime>

class GuvenlikVeHiz;
class AgYoneticisi;
struct ofp_header;

struct ArpKaydi {
    uint64_t mac;
    uint16_t port;
};

struct MacKaydi {
    uint16_t port;
    time_t son_gorulme;
};

class AnaKontrolcu {
public:
    AgYoneticisi* ag;
    GuvenlikVeHiz* yonetici;

    std::map<uint64_t, MacKaydi> mac_defteri;
    std::map<uint32_t, ArpKaydi> arp_guvenlik_tablosu;

    char tampon[4096];

    AnaKontrolcu(GuvenlikVeHiz* gh, int port);
    ~AnaKontrolcu();

    void calistir();
    void islemYap(ofp_header* genel_baslik);
    void macTablosunuGoster();

private:
    uint64_t macCevir(uint8_t mac[6]);
    void macAgingTemizle();   
};

#endif
