#include <iostream>
#include <random>
#include <sstream>
#include <string>

using namespace std;

constexpr int MIN_SAYI = 1;
constexpr int MAX_SAYI = 100;
constexpr int TOPLAM_HAK = 10;

int rastgeleSayiUret(int minDeger, int maxDeger) {
    random_device rd;
    mt19937 motor(rd());
    uniform_int_distribution<int> dagilim(minDeger, maxDeger);
    return dagilim(motor);
}

int gecerliTahminAl(int kalanHak) {
    string satir;
    while (true) {
        cout << "Tahmininizi Girin (kalan hak " << kalanHak << "): ";
        if (!getline(cin, satir)) {
            return -1; // Akis beklenmedik sekilde kapanirsa sonsuz donguyu onler
        }

        istringstream iss(satir);
        int tahmin;
        char fazlalik;

        if ((iss >> tahmin) && !(iss >> fazlalik) &&
            tahmin >= MIN_SAYI && tahmin <= MAX_SAYI) {
            return tahmin;
        }

        cout << "Gecersiz giris! Lutfen " << MIN_SAYI << " ile " << MAX_SAYI
            << " arasinda bir tam sayi girin." << endl;
    }
}

string basariMesaji(int kalanHak) {
    if (kalanHak >= 8) {
        return "Akil Okuyucu";
    }
    if (kalanHak >= 5) {
        return "Ortalama Zeka";
    }
    return "Kendini Gelistirmen Gerek";
}

int main() {
    const int sayi = rastgeleSayiUret(MIN_SAYI, MAX_SAYI);

    for (int hak = TOPLAM_HAK; hak >= 1; --hak) {
        const int tahmin = gecerliTahminAl(hak);

        if (tahmin == -1) {
            cout << "\nOyun sonlandirildi." << endl;
            return 1;
        }

        if (tahmin == sayi) {
            cout << basariMesaji(hak) << endl;
            return 0;
        }

        if (hak > 1) {
            if (tahmin < sayi) {
                cout << "Daha Yuksek Dene" << endl;
            }
            else {
                cout << "Daha Dusuk Dene" << endl;
            }
        }
    }

    cout << "Bilemedin... Tutulan sayi: " << sayi << endl;
    return 0;
}
