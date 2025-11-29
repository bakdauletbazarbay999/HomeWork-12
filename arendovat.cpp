#include <iostream>
#include <string>
#include <vector>
#include <memory> 
#include <random>
#include <ctime>


class Sistema {
public:
    void opublikovatVakansiyu(const std::string& title) const {
        std::cout << "[Sistema] Vakansiya '" << title << "' opublikovana.\n";
    }
    void dobavitSotrudnika(const std::string& name) const {
        std::cout << "[Sistema] Novyi sotrudnik '" << name << "' dobavlen v bazu dannykh.\n";
    }
    void otpravitOtkaz(const std::string& candidate) const {
        std::cout << "[Sistema] Kandidatu " << candidate << " otpravleno uvedomlenie ob otkaze.\n";
    }
};

class HRManager {
public:
    bool proveritZayavku(const std::string& title, int successChance) const {
        std::cout << "[HR] Proverka zayavki na vakansiyu: " << title << "...\n";

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distrib(0, 99);

        return distrib(gen) < successChance;
    }

    void uvedomitODorabotke(const std::string& manager) const {
        std::cout << "[HR] Uvedomlenie rukovoditelyu " << manager << ": Zayavka trebuet dorabotki.\n";
    }

    bool pervichnoeInterview(const std::string& candidate) const {
        std::cout << "[HR] Provedenie pervichnogo interview s kandidatom " << candidate << ".\n";

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distrib(0, 1);

        return distrib(gen) == 1;
    }

    void predlozhitOffer(const std::string& candidate) const {
        std::cout << "[HR] Kandidatu " << candidate << " predlozhen ofitsialnyi offer!\n";
    }

    void uvedomitIT() const {
        std::cout << "[HR] Uvedomlenie IT-otdela o neobkhodimosti nastroiki rabochego mesta.\n";
    }
};

class RukovoditelOtdela {
public:
    std::string sozdatiZayavku(const std::string& title) const {
        std::cout << "[Rukovoditel] Sozdana zayavka na vakansiyu: " << title << "\n";
        return title;
    }

    bool tekhnicheskoeSobesedovanie(const std::string& candidate) const {
        std::cout << "[Rukovoditel] Provedenie tekhnicheskogo sobesedovaniya s " << candidate << ".\n";

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distrib(0, 1);

        return distrib(gen) == 1;
    }
};

class Kandidat {
private:
    std::string name;
public:
    Kandidat(const std::string& n) : name(n) {}
    std::string getName() const { return name; }
    void podatZayavku() const {
        std::cout << "[Kandidat] " << name << " podayet zayavku.\n";
    }
    bool podtverditOffer() const {
        std::cout << "[Kandidat] " << name << " podtverzhdaet offer.\n";
        return true;
    }
};

class ITOtdel {
public:
    void nastrojitRabocheeMesto(const std::string& name) const {
        std::cout << "[IT] Nastroika rabochego mesta dlya novogo sotrudnika " << name << " zavershena.\n";
    }
};


void zapustitProtsessNayma(const std::string& jobTitle, const std::string& candidateName) {
    RukovoditelOtdela rukovoditel;
    HRManager hr;
    Sistema system;
    Kandidat candidate(candidateName);
    ITOtdel it;

    std::cout << "=== NACHALO PROTSESSA NAYMA: " << jobTitle << " ===\n";

    std::string zayavka = rukovoditel.sozdatiZayavku(jobTitle);

    bool zayavkaUtverzhdena = false;
    int popytka = 0;
    while (!zayavkaUtverzhdena && popytka < 5) {
        popytka++;
        zayavkaUtverzhdena = hr.proveritZayavku(zayavka, 80);

        if (!zayavkaUtverzhdena) {
            hr.uvedomitODorabotke("Rukovoditel");
            std::cout << "[Rukovoditel] Zayavka dorabotana i podana snova (Popytka " << popytka << ").\n";
        }
    }

    if (!zayavkaUtverzhdena) {
        std::cout << "[HR] Zayavka mnogokratno ne proshla proverku. Protsess ostanovlen.\n";
        return;
    }

    std::cout << "[HR] Zayavka utverzhdena! Perekhod k otboru.\n";

    system.opublikovatVakansiyu(jobTitle);
    candidate.podatZayavku();

    if (hr.proveritZayavku(candidateName, 90)) {
        std::cout << "[HR] Anketa kandidata " << candidateName << " podkhodyashchaya.\n";
    }
    else {
        std::cout << "[HR] Anketa kandidata " << candidateName << " otklonena.\n";
        system.otpravitOtkaz(candidateName);
        std::cout << "=== KONETS PROTSESSA (OTKLONENIE ANKETY) ===\n";
        return;
    }

    if (hr.pervichnoeInterview(candidateName)) {
        std::cout << "[HR] Pervichnoe interview proydeno uspeshno.\n";
        if (rukovoditel.tekhnicheskoeSobesedovanie(candidateName)) {
            std::cout << "[Rukovoditel] Tekhnicheskoe sobesedovanie proydeno uspeshno!\n";

            hr.predlozhitOffer(candidateName);

            if (candidate.podtverditOffer()) {
                system.dobavitSotrudnika(candidateName);
                hr.uvedomitIT();
                it.nastrojitRabocheeMesto(candidateName);
            }

        }
        else {
            std::cout << "[Rukovoditel] Tekhnicheskoe sobesedovanie provaleno.\n";
            system.otpravitOtkaz(candidateName);
        }
    }
    else {
        std::cout << "[HR] Pervichnoe interview provaleno.\n";
        system.otpravitOtkaz(candidateName);
    }

    std::cout << "=== KONETS PROTSESSA NAYMA ===\n";
}

int main() {
    zapustitProtsessNayma("Starshtiy Razrabotchik C++", "Alikhan");

    std::cout << "\n-------------------------------------------------\n";
    zapustitProtsessNayma("Mladshiy Analitik", "Madina");

    return 0;
}