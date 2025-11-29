#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <random>


class PlatezhnyyShlyuz {
public:
    bool zaprosTransaktsii(double amount, const std::string& card) const {
        std::cout << "\t[PlatezhnyyShlyuz] Obrabotka transaktsii: " << amount << "...\n";

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distrib(0, 99);

        return distrib(gen) < 85;
    }
};

class AdministratorPloshchadki {
public:
    void uvedomitOBronirovanii(int bookingId) const {
        std::cout << "\t[Administrator] Polucheno uvedomlenie o bronirovanii #" << bookingId << ".\n";
    }
    void podgotovitZadachi() const {
        std::cout << "\t[Administrator] Podgotovka spiska zadach dlya meropriyatiya.\n";
    }
};

class Menedzher {
public:
    void poluchitOtet(const std::string& report) const {
        std::cout << "\t[Menedzher] Poluchen otet: " << report << "\n";
    }
};

class Podryadchiki {
public:
    void poluchitUvedomlenie(const std::string& task) const {
        std::cout << "\t[Podryadchiki] Nachata rabota po zadache: " << task << "\n";
    }
    void podtverditVypolnenie(const std::string& task) const {
        std::cout << "\t[Podryadchiki] Zadacha '" << task << "' vypolnena.\n";
    }
};


class Sistema {
private:
    std::shared_ptr<PlatezhnyyShlyuz> gateway;
    std::shared_ptr<AdministratorPloshchadki> admin;
    std::shared_ptr<Menedzher> manager;
    std::shared_ptr<Podryadchiki> contractors;

public:
    Sistema(std::shared_ptr<PlatezhnyyShlyuz> g,
        std::shared_ptr<AdministratorPloshchadki> a,
        std::shared_ptr<Menedzher> m,
        std::shared_ptr<Podryadchiki> c)
        : gateway(g), admin(a), manager(m), contractors(c) {
    }

    std::string proveritDostupnost(const std::string& venue, const std::string& date) const {
        std::cout << "[Sistema] Proverka dostupnosti ploshchadki '" << venue << "' na datu " << date << ".\n";

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distrib(0, 1);
        bool available = (distrib(gen) == 0);

        if (available) {
            double price = 50000.0;
            return "DOSTUPNO. Stoimost: " + std::to_string(price);
        }
        else {
            return "NEDOSTUPNO. Predlozhenie: 15.12.2025.";
        }
    }

    bool podtverditBronirovanie(int bookingId, double amount, const std::string& card, const std::string& clientEmail) {
        std::cout << "[Sistema] Zapros na predoplatu. Summa: " << amount << "\n";

        bool paymentSuccess = gateway->zaprosTransaktsii(amount, card);

        if (paymentSuccess) {
            std::cout << "[Sistema] Platezh uspeshen. Bronirovanie #" << bookingId << " podtverzhdeno.\n";
            std::cout << "[Sistema] --> Otpravka uvedomleniya Klientu: " << clientEmail << "\n";
            admin->uvedomitOBronirovanii(bookingId);
            return true;
        }
        else {
            std::cout << "[Sistema] Platezh otklonen. --> Otpravka uvedomleniya Klientu o povtore oplaty.\n";
            return false;
        }
    }

    void organizovat(int bookingId) {
        admin->podgotovitZadachi();
        std::vector<std::string> tasks = { "Dekoratsii", "Zakupka edy", "Nastrojka oborudovaniya" };

        std::cout << "\t[Sistema] Nachalo parallel'nogo uvedomleniya podryadchikov...\n";
        for (const auto& task : tasks) {
            contractors->poluchitUvedomlenie(task);
            contractors->podtverditVypolnenie(task);
        }
        std::cout << "\t[Sistema] Zadachi podryadchikov sinhronizirovany.\n";
        std::cout << "[Sistema] Otpravka otcheta o gotovnosti administratoru.\n";
    }

    void zavershit(const std::string& clientEmail) {
        std::cout << "[Sistema] --> Zapros otziva u klienta: " << clientEmail << "\n";
        std::string feedback = "Otzyv: Otlichno (5/5)";
        manager->poluchitOtet("Otchet po otzyvam: " + feedback);
    }
};

int main() {
    auto gateway = std::make_shared<PlatezhnyyShlyuz>();
    auto admin = std::make_shared<AdministratorPloshchadki>();
    auto manager = std::make_shared<Menedzher>();
    auto contractors = std::make_shared<Podryadchiki>();

    Sistema bookingSystem(gateway, admin, manager, contractors);

    const std::string CLIENT_EMAIL = "client@event.kz";
    const int BOOKING_ID = 8801;
    const double AMOUNT = 50000.0;
    const std::string CARD_INFO = "4111-...";

    std::cout << "=== NACHALO PROTSESSA BRONIROVANIYA ===\n";

    std::string status = bookingSystem.proveritDostupnost("Glavnyy zal", "10.12.2025");
    std::cout << "[Klient] Poluchen otvet: " << status << "\n";

    if (status.find("DOSTUPNO") != std::string::npos) {
        std::cout << "\n=== 2. PODTVERZHDENIE I OPLATA ===\n";

        if (bookingSystem.podtverditBronirovanie(BOOKING_ID, AMOUNT, CARD_INFO, CLIENT_EMAIL)) {

            std::cout << "\n=== 3. ORGANIZATSIYA MEROPRIYATIYA ===\n";
            bookingSystem.organizovat(BOOKING_ID);

            std::cout << "\n=== 4. ZAVERSHENIE MEROPRIYATIYA ===\n";
            bookingSystem.zavershit(CLIENT_EMAIL);
        }
        else {
            std::cout << "\n[Klient] Bronirovanie ne zaversheno iz-za otkaza v platezhe.\n";
        }
    }
    else {
        std::cout << "\n[Klient] Ploshchadka nedostupna. Protsess zavershen.\n";
    }

    std::cout << "\n=== KONETS PROTSESSA BRONIROVANIYA ===\n";
    return 0;
}