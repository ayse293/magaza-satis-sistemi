// Ogrenci Bilgileri:
// Ad: Ayse
// Soyad: Duran
// Ogrenci No: B251204023
// Odev No: Programlamaya Giris - Magaza Satis Kayit Programi
// Program Aciklamasi: Bu program en fazla 200 adet satis kaydini bellekte tutarak yeni satis ekleme,
// tum satislari listeleme, urun adina gore arama, satis bilgisi guncelleme ve pointer aritmetigi
// kullanarak gunluk satis raporu (toplam adet ve toplam ciro) alma islemlerini gerceklestirir.

#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include <climits>

using namespace std;

// Struct Yapisi
struct Satis {
    int urunKodu;
    string urunAdi;
    int adet;
    float birimFiyat;
    float toplamTutar;
};

// Global Degiskenler
const int MAX_SATIS = 200;
Satis satislar[MAX_SATIS];
int satisSayisi = 0;

// --- YARDIMCI FONKSIYONLAR ---

string kucukHarfCevir(const string& metin) {
    string sonuc = metin;
    for (size_t i = 0; i < sonuc.length(); i++) {
        sonuc[i] = static_cast<char>(tolower(static_cast<unsigned char>(sonuc[i])));
    }
    return sonuc;
}

// 1. Tam Sayi Kontrolu (Sadece pozitif tam sayi kabul eder, 0 ve int tasmasi engellenir)
int tamsayiKontrol(string mesaj) {
    string giris;
    long long sonuc = 0;
    bool hatali = true;

    while (hatali) {
        cout << mesaj;
        if (!(cin >> giris)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "HATALI GIRIS! Lutfen 0'dan buyuk gecerli bir tam sayi giriniz." << endl;
            continue;
        }

        hatali = giris.empty();
        bool tasma = false;
        int i = 0;

        if (!hatali) {
            while (giris[i] != '\0') {
                if (giris[i] < '0' || giris[i] > '9') {
                    hatali = true;
                    break;
                }
                i++;
            }
        }

        if (!hatali) {
            sonuc = 0;
            for (int k = 0; k < i; k++) {
                int basamak = giris[k] - '0';
                // INT_MAX (2147483647) tasmasi kontrolu
                if (sonuc > (INT_MAX - basamak) / 10) {
                    tasma = true;
                    hatali = true;
                    break;
                }
                sonuc = sonuc * 10 + basamak;
            }
            if (!tasma && sonuc <= 0) {
                hatali = true;
            }
        }

        if (tasma) {
            cout << "HATALI GIRIS! Girilen sayi cok buyuk (En fazla " << INT_MAX << " girilebilir)." << endl;
        } else if (hatali) {
            cout << "HATALI GIRIS! Lutfen 0'dan buyuk bir tam sayi giriniz." << endl;
        }
    }
    return static_cast<int>(sonuc);
}

// 2. Ondalikli Fiyat Kontrolu (Tek nokta, rakam kontrolu, 0 ve guvenli uzunluk kontrolu)
float ondalikKontrol(string mesaj) {
    string giris;
    float sonuc = 0.0f;
    bool hatali = true;

    while (hatali) {
        cout << mesaj;
        if (!(cin >> giris)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "HATALI GIRIS! Lutfen 0'dan buyuk gecerli bir fiyat giriniz (Orn: 12.5 veya 20): " << endl;
            continue;
        }

        hatali = giris.empty();
        int i = 0;
        int noktaSayisi = 0;
        int rakamSayisi = 0;

        if (!hatali) {
            while (giris[i] != '\0') {
                if (giris[i] == '.') {
                    noktaSayisi++;
                } else if (giris[i] >= '0' && giris[i] <= '9') {
                    rakamSayisi++;
                } else {
                    hatali = true;
                    break;
                }
                i++;
            }
        }

        int uzunluk = i;

        if (uzunluk == 0 || noktaSayisi > 1 || rakamSayisi == 0 ||
            giris[0] == '.' || giris[uzunluk - 1] == '.') {
            hatali = true;
        }

        if (!hatali) {
            sonuc = 0.0f;
            int noktaYeri = -1;
            for (int k = 0; k < uzunluk; k++) {
                if (giris[k] == '.') {
                    noktaYeri = k;
                    break;
                }
            }

            if (noktaYeri == -1) {
                float carpan = 1.0f;
                for (int k = uzunluk - 1; k >= 0; k--) {
                    sonuc = sonuc + (giris[k] - '0') * carpan;
                    carpan = carpan * 10.0f;
                }
            } else {
                float carpan = 1.0f;
                for (int k = noktaYeri - 1; k >= 0; k--) {
                    sonuc = sonuc + (giris[k] - '0') * carpan;
                    carpan = carpan * 10.0f;
                }
                float bolen = 10.0f;
                for (int k = noktaYeri + 1; k < uzunluk; k++) {
                    sonuc = sonuc + (giris[k] - '0') / bolen;
                    bolen = bolen * 10.0f;
                }
            }

            if (sonuc <= 0.0f) {
                hatali = true;
            }
        }

        if (hatali) {
            cout << "HATALI GIRIS! Lutfen 0'dan buyuk gecerli bir fiyat giriniz (Orn: 12.5 veya 20): " << endl;
        }
    }
    return sonuc;
}

// 3. Urun Adi Kontrolu (Bosluk destekler, bos birakilamaz, sayisal adlara izin verir)
string isimKontrol(string mesaj) {
    string giris;
    bool hatali = true;

    while (hatali) {
        cout << mesaj;
        getline(cin >> ws, giris);

        bool sadeceBosluk = giris.empty();

        for (size_t i = 0; i < giris.length(); i++) {
            if (giris[i] != ' ' && giris[i] != '\t') {
                sadeceBosluk = false;
                break;
            }
        }

        if (sadeceBosluk) {
            cout << "HATALI GIRIS! Urun adi bos birakilamaz (Orn: Kirmizi Elma veya 2026)." << endl;
            hatali = true;
        } else {
            hatali = false;
        }
    }
    return giris;
}

// Fonksiyon Prototipleri
void yeniSatisEkle();
void satisleriListele();
void urunAra();
void satisGuncelle();
void gunlukRapor(Satis* ptr);

// --- ANA PROGRAM ---
int main() {
    string secim;
    cout << fixed << setprecision(2);

    do {
        cout << "\n--- MAGAZA SATIS SISTEMI ---" << endl;
        cout << "1. Yeni Satis Ekle" << endl;
        cout << "2. Tum Satislari Listele" << endl;
        cout << "3. Urun Adina Gore Ara" << endl;
        cout << "4. Satis Bilgisi Guncelle" << endl;
        cout << "5. Gunluk Satis Raporu" << endl;
        cout << "6. Cikis" << endl;
        cout << "Seciminiz [1-6]: ";

        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(10000, '\n');
            secim = "";
        }

        // Menu kontrolu: Tek karakter olmali ve 1-6 arasinda olmali
        while (secim.length() != 1 || secim[0] < '1' || secim[0] > '6') {
            cout << "HATALI GIRIS! Lutfen 1-6 arasinda TEK BASAMAKLI sayi girin: ";
            if (!(cin >> secim)) {
                cin.clear();
                cin.ignore(10000, '\n');
                secim = "";
            }
        }

        switch (secim[0]) {
            case '1': yeniSatisEkle(); break;
            case '2': satisleriListele(); break;
            case '3': urunAra(); break;
            case '4': satisGuncelle(); break;
            case '5': gunlukRapor(satislar); break;
            case '6': cout << "Program sonlandiriliyor..." << endl; break;
        }

    } while (secim[0] != '6');

    return 0;
}

// Ayni urun gun icinde birden fazla kez satilabilecegi icin ayni urun koduna izin verilir.
void yeniSatisEkle() {
    if (satisSayisi < MAX_SATIS) {
        satislar[satisSayisi].urunKodu = tamsayiKontrol("Urun Kodu: ");
        satislar[satisSayisi].urunAdi = isimKontrol("Urun Adi: ");
        satislar[satisSayisi].adet = tamsayiKontrol("Adet: ");
        satislar[satisSayisi].birimFiyat = ondalikKontrol("Birim Fiyat (TL): ");

        // Toplam tutar hesaplama
        satislar[satisSayisi].toplamTutar = satislar[satisSayisi].adet * satislar[satisSayisi].birimFiyat;

        satisSayisi++;
        cout << "Satis basariyla eklendi." << endl;
    } else {
        cout << "Hata: Maksimum satis kapasitesine (200) ulasildi! Yeni satis eklenemez." << endl;
    }
}

void satisleriListele() {
    if (satisSayisi == 0) {
        cout << "Kayitli satis bulunmamaktadir." << endl;
        return;
    }

    cout << "\n--- TUM SATISLAR LISTESI ---" << endl;
    for (int i = 0; i < satisSayisi; i++) {
        cout << i + 1 << ". Kod: " << satislar[i].urunKodu
             << " | Ad: " << satislar[i].urunAdi
             << " | Adet: " << satislar[i].adet
             << " | Birim Fiyat: " << satislar[i].birimFiyat << " TL"
             << " | Toplam Tutar: " << satislar[i].toplamTutar << " TL" << endl;
    }
}

void urunAra() {
    if (satisSayisi == 0) {
        cout << "Arama yapilacak kayit bulunmamaktadir." << endl;
        return;
    }

    string aranan;
    cout << "Aranacak Urun Adi: ";
    getline(cin >> ws, aranan);
    string arananKucuk = kucukHarfCevir(aranan);

    bool bulundu = false;
    for (int i = 0; i < satisSayisi; i++) {
        if (kucukHarfCevir(satislar[i].urunAdi) == arananKucuk) {
            cout << "BULUNDU -> Kod: " << satislar[i].urunKodu
                 << " | Ad: " << satislar[i].urunAdi
                 << " | Adet: " << satislar[i].adet
                 << " | Birim Fiyat: " << satislar[i].birimFiyat << " TL"
                 << " | Toplam Tutar: " << satislar[i].toplamTutar << " TL" << endl;
            bulundu = true;
        }
    }
    if (!bulundu) {
        cout << "Bu ada sahip urun bulunamadi." << endl;
    }
}

void satisGuncelle() {
    if (satisSayisi == 0) {
        cout << "Guncellenecek kayit bulunmamaktadir." << endl;
        return;
    }

    int kod = tamsayiKontrol("Guncellenecek Urun Kodu: ");

    int bulunanIndeksler[MAX_SATIS];
    int bulunanSayisi = 0;

    for (int i = 0; i < satisSayisi; i++) {
        if (satislar[i].urunKodu == kod) {
            bulunanIndeksler[bulunanSayisi++] = i;
        }
    }

    if (bulunanSayisi == 0) {
        cout << "Bu koda ait urun bulunamadi." << endl;
        return;
    }

    int hedefIndex = bulunanIndeksler[0];
    if (bulunanSayisi > 1) {
        cout << "\nBu urun koduna ait birden fazla satis kaydi bulundu:" << endl;
        for (int i = 0; i < bulunanSayisi; i++) {
            int idx = bulunanIndeksler[i];
            cout << i + 1 << ") Ad: " << satislar[idx].urunAdi
                 << " | Adet: " << satislar[idx].adet
                 << " | Birim Fiyat: " << satislar[idx].birimFiyat << " TL"
                 << " | Toplam: " << satislar[idx].toplamTutar << " TL" << endl;
        }
        int kayitSecim = tamsayiKontrol("Guncellemek istediginiz kayit numarasi: ");
        while (kayitSecim < 1 || kayitSecim > bulunanSayisi) {
            cout << "HATALI GIRIS! 1-" << bulunanSayisi << " arasinda bir numara giriniz." << endl;
            kayitSecim = tamsayiKontrol("Guncellemek istediginiz kayit numarasi: ");
        }
        hedefIndex = bulunanIndeksler[kayitSecim - 1];
    }

    cout << "Secilen Urun: " << satislar[hedefIndex].urunAdi
         << " | Mevcut Adet: " << satislar[hedefIndex].adet
         << " | Mevcut Fiyat: " << satislar[hedefIndex].birimFiyat << " TL" << endl;

    cout << "Ne guncellemek istiyorsunuz?" << endl;
    cout << "1) Adet" << endl;
    cout << "2) Birim Fiyat" << endl;
    cout << "3) Her ikisi" << endl;

    string altSecim;
    cout << "Seciminiz [1-3]: ";
    if (!(cin >> altSecim)) {
        cin.clear();
        cin.ignore(10000, '\n');
        altSecim = "";
    }
    while (altSecim.length() != 1 || altSecim[0] < '1' || altSecim[0] > '3') {
        cout << "HATALI GIRIS! Lutfen 1-3 arasinda bir secim yapiniz: ";
        if (!(cin >> altSecim)) {
            cin.clear();
            cin.ignore(10000, '\n');
            altSecim = "";
        }
    }

    if (altSecim[0] == '1') {
        satislar[hedefIndex].adet = tamsayiKontrol("Yeni Adet: ");
    } else if (altSecim[0] == '2') {
        satislar[hedefIndex].birimFiyat = ondalikKontrol("Yeni Birim Fiyat (TL): ");
    } else {
        satislar[hedefIndex].adet = tamsayiKontrol("Yeni Adet: ");
        satislar[hedefIndex].birimFiyat = ondalikKontrol("Yeni Birim Fiyat (TL): ");
    }

    satislar[hedefIndex].toplamTutar = satislar[hedefIndex].adet * satislar[hedefIndex].birimFiyat;
    cout << "Satis bilgisi basariyla guncellendi." << endl;
}

// Pointer Aritmetigi Kullanilan Fonksiyon
void gunlukRapor(Satis* ptr) {
    if (satisSayisi == 0) {
        cout << "Raporlanacak satis bulunmamaktadir." << endl;
        return;
    }

    int tAdet = 0;
    float tCiro = 0.0f;

    for (int i = 0; i < satisSayisi; i++) {
        tAdet = tAdet + (ptr + i)->adet;
        tCiro = tCiro + (ptr + i)->toplamTutar;
    }

    cout << "\n--- GUNLUK SATIS RAPORU ---" << endl;
    cout << "Toplam Satilan Urun Adedi: " << tAdet << endl;
    cout << "Toplam Ciro: " << tCiro << " TL" << endl;
}
