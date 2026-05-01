#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <stdexcept>

/**
 * @struct Gear
 * @brief Bir vitesin numarasını ve oranını tutar.
 */
struct Gear {
    int gearNumber;
    double ratio;
};

/**
 * @class TransmissionAnalyzer
 * @brief Vites oranlarını hesaplayan ve verileri dışa aktaran ana sınıf.
 */
class TransmissionAnalyzer {
private:
    std::vector<Gear> gears;
    double finalDrive;
    double wheelDiameter; // Metre cinsinden lastik çapı

public:
    // Yapıcı fonksiyon (Constructor)
    TransmissionAnalyzer(double fd, double wd) : finalDrive(fd), wheelDiameter(wd) {
        if (fd <= 0 || wd <= 0) {
            throw std::invalid_argument("Final drive ve lastik capi pozitif olmalidir.");
        }
    }

    // Yeni vites ekleme fonksiyonu
    void addGear(int num, double ratio) {
        if (ratio <= 0) {
            throw std::invalid_argument("Vites orani pozitif olmalidir.");
        }
        gears.push_back({num, ratio});
    }

    // Hız hesaplama formülü (km/h)
    double calculateSpeed(double rpm, double gearRatio) const {
        const double PI = 3.14159265;
        // Formül: (RPM * PI * Çap * 60) / (Vites Oranı * Son Dişli * 1000)
        double speed = (rpm * PI * wheelDiameter * 60) / (gearRatio * finalDrive * 1000);
        return speed;
    }

    // Verileri MATLAB/Python için CSV formatında dışa aktarma
    void exportData(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Dosya yazma hatasi!");
        }

        file << "Gear,RPM,Speed_kmh" << std::endl;
        for (const auto& g : gears) {
            for (int rpm = 1000; rpm <= 7000; rpm += 100) {
                file << g.gearNumber << "," << rpm << "," 
                     << std::fixed << std::setprecision(2) << calculateSpeed(rpm, g.ratio) 
                     << std::endl;
            }
        }
        file.close();
        std::cout << "Veriler basariyla " << filename << " dosyasina aktarildi." << std::endl;
    }
};

int main() {
    try {
        // Örnek: Son dişli oranı 3.42, Lastik çapı 0.65 metre (65 cm)
        TransmissionAnalyzer myCar(3.42, 0.65); 

        // Vites oranlarını ekleyelim
        myCar.addGear(1, 3.50);
        myCar.addGear(2, 2.14);
        myCar.addGear(3, 1.39);
        myCar.addGear(4, 1.00);
        myCar.addGear(5, 0.71);

        // Hesaplamayı başlat ve CSV oluştur
        myCar.exportData("transmission_data.csv");

    } catch (const std::exception& e) {
        std::cerr << "Hata: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
