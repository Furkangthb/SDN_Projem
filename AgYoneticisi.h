#ifndef AG_YONETICISI_H
#define AG_YONETICISI_H

#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdlib.h>
#include <cstring>

class AgYoneticisi {
private:
    int sunucu_fd;
    int istemci_fd;

public:
    AgYoneticisi(int port) {
        istemci_fd = -1; 
        sunucu_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (sunucu_fd == 0) { perror("Soket hatasi"); exit(EXIT_FAILURE); }

        int opt = 1;
        setsockopt(sunucu_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));
        
        sockaddr_in adres;
        adres.sin_family = AF_INET;
        adres.sin_addr.s_addr = INADDR_ANY;
        adres.sin_port = htons(port);
        
        if (bind(sunucu_fd, (struct sockaddr*)&adres, sizeof(adres)) < 0) {
            perror("Bind hatasi"); exit(EXIT_FAILURE);
        }
        if (listen(sunucu_fd, 3) < 0) {
            perror("Listen hatasi"); exit(EXIT_FAILURE);
        }
        std::cout << ">> [SISTEM] Port " << port << " dinleniyor..." << std::endl;
    }

    ~AgYoneticisi() {
        if(istemci_fd >= 0) close(istemci_fd);
        if(sunucu_fd >= 0) close(sunucu_fd);
    }

    void baglantiBekle() {
        sockaddr_in adres;
        int len = sizeof(adres);
        istemci_fd = accept(sunucu_fd, (struct sockaddr*)&adres, (socklen_t*)&len);
        if (istemci_fd < 0) { perror("Accept hatasi"); exit(EXIT_FAILURE); }
        std::cout << ">> [SISTEM] Switch baglandi!" << std::endl;
    }

    int veriOku(char* buffer, int boyut) {
        memset(buffer, 0, boyut);
        return read(istemci_fd, buffer, boyut);
    }

    void veriGonder(const void* veri, int boyut) {
        send(istemci_fd, veri, boyut, 0);
    }
};

#endif