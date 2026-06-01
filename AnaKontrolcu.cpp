#include "AnaKontrolcu.h"
#include "AgYoneticisi.h"
#include "GuvenlikVeHiz.h"
#include "protokol.h"

#include <iostream>
#include <cstring>
#include <unistd.h>
#include <iomanip>
#include <ctime>
#include <vector>  
#include <thread>  

#define ETH_TYPE_IP  0x0800
#define ETH_TYPE_ARP 0x0806
#define MAC_TIMEOUT 60   // saniye

AnaKontrolcu::AnaKontrolcu(GuvenlikVeHiz* gh, int port)
    : yonetici(gh)
{
    ag = new AgYoneticisi(port);
}

AnaKontrolcu::~AnaKontrolcu() {
    delete ag;
}

uint64_t AnaKontrolcu::macCevir(uint8_t mac[6]) {
    uint64_t sonuc = 0;
    for (int i = 0; i < 6; i++)
        sonuc = (sonuc << 8) | mac[i];
    return sonuc;
}

void AnaKontrolcu::macAgingTemizle() {
    time_t simdi = time(nullptr);

    for (auto it = mac_defteri.begin(); it != mac_defteri.end(); ) {
        if (simdi - it->second.son_gorulme > MAC_TIMEOUT) {
            it = mac_defteri.erase(it);
        } else {
            ++it;
        }
    }
}

void AnaKontrolcu::macTablosunuGoster() {
    macAgingTemizle();

    std::cout << "\n--- MAC OGRENME TABLOSU ---\n";
    if (mac_defteri.empty()) {
        std::cout << "(Bos)\n";
    }

    for (const auto& [mac, kayit] : mac_defteri) {
        std::cout << std::hex << std::setw(12) << std::setfill('0')
                  << mac << std::dec
                  << " --> Port " << kayit.port << "\n";
    }
    std::cout << "--------------------------\n";
}

void AnaKontrolcu::calistir() {
    ag->baglantiBekle();

    while (true) {
        int okunan = ag->veriOku(tampon, sizeof(tampon));
        if (okunan <= 0) break;

        ofp_header* baslik = (ofp_header*)tampon;

        if (baslik->type == OFPT_HELLO) {
            ofp_header cevap = {1, OFPT_HELLO, htons(8), baslik->xid};
            ag->veriGonder(&cevap, sizeof(cevap));
        }
        else if (baslik->type == OFPT_ECHO_REQUEST) {
            ofp_header cevap = {1, OFPT_ECHO_REPLY, htons(8), baslik->xid};
            ag->veriGonder(&cevap, sizeof(cevap));
        }
        else if (baslik->type == OFPT_PACKET_IN) {
            islemYap(baslik);
        }
    }
}

void AnaKontrolcu::islemYap(ofp_header* genel_baslik) {
    macAgingTemizle();

    ofp_packet_in* pi = (ofp_packet_in*)genel_baslik;
    ethernet_header* eth = (ethernet_header*)((char*)genel_baslik + 18);

    uint16_t ether_type = ntohs(eth->eth_type);
    uint64_t src_mac = macCevir(eth->smac);
    uint64_t dst_mac = macCevir(eth->dmac);
    uint16_t giris_portu = ntohs(pi->in_port);

    mac_defteri[src_mac] = { giris_portu, time(nullptr) };

    
    if (ether_type == ETH_TYPE_ARP) {
        arp_header* arp = (arp_header*)((char*)eth + 14);
        uint32_t sender_ip = arp->sender_ip; 

        if (arp_guvenlik_tablosu.count(sender_ip)) {
            auto& kayit = arp_guvenlik_tablosu[sender_ip];

            // Eger MAC adresleri tutmuyorsa SALDIRI var demektir!
            if (kayit.mac != src_mac) { 
                std::string sahte_ip_str = ProtokolYardimcisi::ipToString(sender_ip);
                std::cout << ">> [ARP SPOOF] SALDIRI TESPIT EDILDI! (" << sahte_ip_str << " taklit ediliyor)\n";

                
                uint32_t saldirgan_ip = 0;
                bool bulundu = false;

               
                for (const auto& [ip, arp_kaydi] : arp_guvenlik_tablosu) {
                    if (arp_kaydi.mac == src_mac) { 
                        saldirgan_ip = ip;
                        bulundu = true;
                        break;
                    }
                }

                if (bulundu) {
                    std::string saldirgan_ip_str = ProtokolYardimcisi::ipToString(saldirgan_ip);
                    std::cout << ">> [GUVENLIK] Saldirganin gercek IP'si bulundu: " << saldirgan_ip_str << "\n";
                    std::cout << ">> [BAN] " << saldirgan_ip_str << " BANLANIYOR!\n";
                    yonetici->yasakla(saldirgan_ip_str);
                } else {
                    std::cout << ">> [UYARI] Saldirganin gercek IP'si bilinmiyor, sadece paket dusuruluyor.\n";
                }
                // ------------------------------

                return; 
            }
            
            else if (kayit.port != giris_portu) {
                kayit.port = giris_portu; 
                std::cout << ">> [BILGI] " << ProtokolYardimcisi::ipToString(sender_ip) << " port degistirdi.\n";
            }

        } else {
            arp_guvenlik_tablosu[sender_ip] = { src_mac, giris_portu };
        }
    }

    uint16_t cikis_portu = 0xFFFB; // FLOOD
    
    if (dst_mac != 0xFFFFFFFFFFFF && mac_defteri.count(dst_mac)) {
        cikis_portu = mac_defteri[dst_mac].port;
    }

    
    int gecikme_miktari = 0; // Gecikmeyi burada saklayacağız

    if (ether_type == ETH_TYPE_IP) {
        ipv4_header* ip = (ipv4_header*)((char*)eth + 14);

        std::string src_ip = ProtokolYardimcisi::ipToString(ip->src_ip);
        std::string dst_ip = ProtokolYardimcisi::ipToString(ip->dst_ip);

        if (yonetici->engelliMi(src_ip, dst_ip)) {
            std::cout << ">> [BLOK] " << src_ip << " -> " << dst_ip << "\n";
            return;
        }

        
        gecikme_miktari = yonetici->gecikmeHesapla(src_ip);
    }

    ofp_action_output aksiyon = {htons(0), htons(8), htons(cikis_portu), 0};
    ofp_packet_out po{};
    po.header = {1, OFPT_PACKET_OUT, htons(0), genel_baslik->xid};
    po.buffer_id = pi->buffer_id;
    po.in_port = pi->in_port;
    po.actions_len = htons(8);

    char gonder[4096];
    int len = 0;

    memcpy(gonder + len, &po, sizeof(po)); len += sizeof(po);
    memcpy(gonder + len, &aksiyon, sizeof(aksiyon)); len += sizeof(aksiyon);

    if (pi->buffer_id == 0xFFFFFFFF) {
        int veri_len = ntohs(pi->header.length) - 18;
        memcpy(gonder + len, (char*)genel_baslik + 18, veri_len);
        len += veri_len;
    }

    ((ofp_header*)gonder)->length = htons(len);

   
    if (gecikme_miktari > 0) {
        // Veriyi kopyala ve yeni isciye ver
        std::vector<char> kopya_veri(gonder, gonder + len);
        
        std::thread([this, kopya_veri, len, gecikme_miktari]() {
            usleep(gecikme_miktari); // Sadece bu thread uyur
            this->ag->veriGonder(kopya_veri.data(), len);
        }).detach();

    } else {
        // Gecikme yoksa direkt gonder
        ag->veriGonder(gonder, len);
    }
}