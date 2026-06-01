#include <thread>
#include <iostream>

#include "GuvenlikVeHiz.h"
#include "AnaKontrolcu.h"
#include "KomutaMerkezi.h"

int main() {
    std::cout << ">>> SDN CONTROLLER <<<\n";

    GuvenlikVeHiz* guvenlik = new GuvenlikVeHiz();
    AnaKontrolcu* controller = new AnaKontrolcu(guvenlik, 6653);
    KomutaMerkezi* panel = new KomutaMerkezi(guvenlik, controller);

    std::thread t(&AnaKontrolcu::calistir, controller);
    panel->baslat();

    t.detach();

    delete panel;      // Önce paneli sil
    delete controller; // Sonra controller'ı sil (içindeki thread detach olduğu için sorun olmaz ama socket kapanır)
    delete guvenlik;   // En son paylaşılan kaynağı sil
    return 0;
}


/*#h1 penceresine yaz:
python3 -m http.server 8000

# h2 penceresine yaz:
wget http://10.0.0.1:8000/Test.png

rm Test.png
wget http://10.0.0.1:8000/Test.png

arping -c 3 -S 10.0.0.1 10.0.0.2

*/