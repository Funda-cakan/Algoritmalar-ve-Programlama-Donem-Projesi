#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0

// En Buyuk ve En kucuk Degerin Bulundugu Bolum
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

// Tutanak Başlık Yazdırma Bölümü
void tutanakBaslik(const char *ad_soyad, long long int sicil_no, int deneyNo, const char *deneyAdi) {
    printf("\n~~~~~~~~~~DENEY TUTANAGI~~~~~~~~~~\n");
    printf("Muhendis : %s\n", ad_soyad);
    printf("Sicil No : %lld\n", sicil_no);
    printf("Deney %d  : %s\n\n", deneyNo, deneyAdi);
    printf("-------------------------------------\n");
}

// sonuclarin tutulduğu bolum
void tutanakSonuc(const char **malzemeler, const double *sonuclar, const char *birim, int ondalik) {
    int maxIdx, minIdx;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIdx, &minIdx);

    if (ondalik == 6) {
        printf("\nEn yuksek : %s (%.6lf %s)\n", *(malzemeler + maxIdx), *(sonuclar + maxIdx), birim);
        printf("En dusuk  : %s (%.6lf %s)\n", *(malzemeler + minIdx), *(sonuclar + minIdx), birim);
    } else {
        printf("\nEn yuksek : %s (%.2lf %s)\n", *(malzemeler + maxIdx), *(sonuclar + maxIdx), birim);
        printf("En dusuk  : %s (%.2lf %s)\n", *(malzemeler + minIdx), *(sonuclar + minIdx), birim);
    }
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
}

// 1. Isı Miktarı Deneyi: Q = m * c * deltaT
void deney1(const char **malzemeler, const double *c, const char *ad_soyad, long long int sicil_no) {
    double m, deltaT;
    printf("Kutle (kg) giriniz: ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;

    printf("Sicaklik degisimi (C) giriniz: ");
    scanf("%lf", &deltaT);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("Malloc hatasi!\n"); return; }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = m * (*(c + i)) * deltaT;
    }

    tutanakBaslik(ad_soyad, sicil_no, 1, "Isi Miktari Deneyi");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s : Q = %.2lf J", *(malzemeler + i), *(sonuclar + i));
        if (deltaT < 0) printf(" (cisim isi verdi)");
        printf("\n");
    }
    tutanakSonuc(malzemeler, sonuclar, "J", 2);
    free(sonuclar);
}

// 2. Sıcaklık Değişimi Deneyi: deltaT = Q / (m * c)
void deney2(const char **malzemeler, const double *c, const char *ad_soyad, long long int sicil_no) {
    double Q, m;
    printf("Verilen isi (J) giriniz: ");
    scanf("%lf", &Q);

    do {
        printf("Kutle (kg) giriniz: ");
        scanf("%lf", &m);
        m = (m < 0) ? -m : m;
        if (m == 0) printf("Uyari: Kutle sifir olamaz!\n");
    } while (m == 0);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("Malloc hatasi!\n"); return; }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = Q / (m * (*(c + i)));
    }

    tutanakBaslik(ad_soyad, sicil_no, 2, "Sicaklik Degisimi Deneyi");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s : dT = %.2lf C\n", *(malzemeler + i), *(sonuclar + i));
    }
    tutanakSonuc(malzemeler, sonuclar, "C", 2);
    free(sonuclar);
}

// 3. Kütle Ölçüm Deneyi: m = rho * V
void deney3(const char **malzemeler, const double *rho, const char *ad_soyad, long long int sicil_no) {
    double V;
    printf("Hacim (m^3) giriniz: ");
    scanf("%lf", &V);
    V = (V < 0) ? -V : V;

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("Malloc hatasi!\n"); return; }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(rho + i)) * V;
    }

    tutanakBaslik(ad_soyad, sicil_no, 3, "Kutle Olcum Deneyi");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s : m = %.2lf kg\n", *(malzemeler + i), *(sonuclar + i));
    }
    tutanakSonuc(malzemeler, sonuclar, "kg", 2);
    free(sonuclar);
}

// 4. Isı Sığası Deneyi: C = m * c
void deney4(const char **malzemeler, const double *c, const char *ad_soyad, long long int sicil_no) {
    double m;
    printf("Kutle (kg) giriniz: ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("Malloc hatasi!\n"); return; }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = m * (*(c + i));
    }

    tutanakBaslik(ad_soyad, sicil_no, 4, "Isi Sigasi Deneyi");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s : C = %.2lf J/K\n", *(malzemeler + i), *(sonuclar + i));
    }
    tutanakSonuc(malzemeler, sonuclar, "J/K", 2);
    free(sonuclar);
}

// 5. Boyca Uzama Deneyi: deltaL = L0 * alpha * deltaT
void deney5(const char **malzemeler, const double *alpha, const char *ad_soyad, long long int sicil_no) {
    double L0, deltaT;
    printf("Ilk uzunluk (m) giriniz: ");
    scanf("%lf", &L0);
    L0 = (L0 < 0) ? -L0 : L0;

    printf("Sicaklik degisimi (C) giriniz: ");
    scanf("%lf", &deltaT);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("Malloc hatasi!\n"); return; }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = L0 * (*(alpha + i)) * deltaT;
    }

    tutanakBaslik(ad_soyad, sicil_no, 5, "Boyca Uzama Deneyi");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s : dL = %.6lf m (%.3lf mm)\n", *(malzemeler + i), *(sonuclar + i), *(sonuclar + i) * 1000.0);
    }
    tutanakSonuc(malzemeler, sonuclar, "m", 6);
    free(sonuclar);
}

// 6. Hacimce Genleşme Deneyi: deltaV = V0 * (3 * alpha) * deltaT
void deney6(const char **malzemeler, const double *alpha, const char *ad_soyad, long long int sicil_no) {
    double V0, deltaT;
    printf("Ilk hacim (m^3) giriniz: ");
    scanf("%lf", &V0);
    V0 = (V0 < 0) ? -V0 : V0;

    printf("Sicaklik degisimi (C) giriniz: ");
    scanf("%lf", &deltaT);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("Malloc hatasi!\n"); return; }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = V0 * (3.0 * (*(alpha + i))) * deltaT;
    }

    tutanakBaslik(ad_soyad, sicil_no, 6, "Hacimce Genlesme Deneyi");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s : dV = %.6lf m^3\n", *(malzemeler + i), *(sonuclar + i));
    }
    tutanakSonuc(malzemeler, sonuclar, "m^3", 6);
    free(sonuclar);
}

// 7. Isı iletimi Deneyi: P = k * A * deltaT / d
void deney7(const char **malzemeler, const double *k, const char *ad_soyad, long long int sicil_no) {
    double A, deltaT, d;
    printf("Yuzey alani (m^2) giriniz: ");
    scanf("%lf", &A);
    A = (A < 0) ? -A : A;

    printf("Sicaklik farki (C) giriniz: ");
    scanf("%lf", &deltaT);

    do {
        printf("Kalinlik (m) giriniz: ");
        scanf("%lf", &d);
        d = (d < 0) ? -d : d;
        if (d == 0) printf("Uyari: Kalinlik sifir olamaz!\n");
    } while (d == 0);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("Malloc hatasi!\n"); return; }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*(k + i)) * A * deltaT) / d;
    }

    tutanakBaslik(ad_soyad, sicil_no, 7, "Isi Iletimi Deneyi");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s : H = %.2lf W\n", *(malzemeler + i), *(sonuclar + i));
    }
    tutanakSonuc(malzemeler, sonuclar, "W", 2);
    free(sonuclar);
}

// 8. Isıtıcı Süresi Deneyi: t = (m * c * deltaT) / P
void deney8(const char **malzemeler, const double *c, const char *ad_soyad, long long int sicil_no) {
    double m, deltaT, P;
    printf("Kutle (kg) giriniz: ");
    scanf("%lf", &m);
    m = (m < 0) ? -m : m;

    do {
        printf("Sicaklik artisi (C) giriniz: ");
        scanf("%lf", &deltaT);
        if (deltaT < 0) printf("Uyari: Isitici suresi icin sicaklik farki negatif olamaz!\n");
    } while (deltaT < 0);

    do {
        printf("Isitici gucu (W) giriniz: ");
        scanf("%lf", &P);
        P = (P < 0) ? -P : P;
        if (P == 0) printf("Uyari: Guc sifir olamaz!\n");
    } while (P == 0);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("Malloc hatasi!\n"); return; }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (m * (*(c + i)) * deltaT) / P;
    }

    tutanakBaslik(ad_soyad, sicil_no, 8, "Isitici Suresi Deneyi");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s : t = %.2lf s\n", *(malzemeler + i), *(sonuclar + i));
    }
    tutanakSonuc(malzemeler, sonuclar, "s", 2);
    free(sonuclar);
}
// 9. Isıl Denge (Kalorimetre) Deneyi
void deney9(const char **malzemeler, const double *c, const char *ad_soyad, long long int sicil_no) {
    double m1, T1, m2, T2;
    do {
        printf("Malzeme kutlesi (kg) giriniz: ");
        scanf("%lf", &m1);
        m1 = (m1 < 0) ? -m1 : m1;
        if (m1 == 0) printf("Uyari: Kutle sifir olamaz!\n");
    } while (m1 == 0);

    printf("Malzeme ilk sicakligi (C) giriniz: ");
    scanf("%lf", &T1);

    do {
        printf("Su kutlesi (kg) giriniz: ");
        scanf("%lf", &m2);
        m2 = (m2 < 0) ? -m2 : m2;
        if (m2 == 0) printf("Uyari: Su kutlesi sifir olamaz!\n");
    } while (m2 == 0);

    printf("Su ilk sicakligi (C) giriniz: ");
    scanf("%lf", &T2);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) { printf("Malloc Hatasi!\n"); return; }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (m1 * (*(c + i)) * T1 + m2 * C_SU * T2) / (m1 * (*(c + i)) + m2 * C_SU);
    }

    tutanakBaslik(ad_soyad, sicil_no, 9, "Isil Denge (Kalorimetre) Deneyi");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s : isil_denge = %.2lf C\n", *(malzemeler + i), *(sonuclar + i));
    }
    tutanakSonuc(malzemeler, sonuclar, "C", 2);
    free(sonuclar);
}

// ANA FONKSÝYON (MAIN)
int main() {
    const char *malzemeler[MALZEME_SAYISI] = {
        "Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"
    };
    double ozgul_isi[MALZEME_SAYISI]       = {900, 385, 450, 235, 129, 128, 523, 840};
    double ozkutle[MALZEME_SAYISI]         = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    double uzama_katsayisi[MALZEME_SAYISI] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double isi_iletkenligi[MALZEME_SAYISI] = {237, 401, 80, 429, 318, 35, 22, 1.0};

    char ad_soyad[50];
    long long int sicil_no;
    int secim, deney_sayisi = 0;

    printf("******** ISIL DENEYLER SIMILASYONU ********\n\n");
    printf("Sayin muhendis similasyondasiniz, lutfen ad ve soyad giriniz: ");
    fgets(ad_soyad, sizeof(ad_soyad), stdin);
    ad_soyad[strcspn(ad_soyad, "\n")] = '\0';

    printf("Laboratuvar sicil numaranizi giriniz: ");
    scanf("%lld", &sicil_no);

    do {
        printf("\n--- DENEY MENUSU ---\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);

        if (secim < 0 || secim > 9) {
            printf("Gecersiz secim! Lutfen 0-9 arasinda bir deger giriniz.\n");
            continue;
        }
        if (secim >= 1 && secim <= 9) {
            switch (secim) {
                case 1: deney1(malzemeler, ozgul_isi, ad_soyad, sicil_no); break;
                case 2: deney2(malzemeler, ozgul_isi, ad_soyad, sicil_no); break;
                case 3: deney3(malzemeler, ozkutle, ad_soyad, sicil_no); break;
                case 4: deney4(malzemeler, ozgul_isi, ad_soyad, sicil_no); break;
                case 5: deney5(malzemeler, uzama_katsayisi, ad_soyad, sicil_no); break;
                case 6: deney6(malzemeler, uzama_katsayisi, ad_soyad, sicil_no); break;
                case 7: deney7(malzemeler, isi_iletkenligi, ad_soyad, sicil_no); break;
                case 8: deney8(malzemeler, ozgul_isi, ad_soyad, sicil_no); break;
                case 9: deney9(malzemeler, ozgul_isi, ad_soyad, sicil_no); break;
            }
            deney_sayisi++;
        }

    } while (secim != 0);

    printf("Toplam yapilan deney sayisi: %d\n", deney_sayisi);
    printf("S I M U L A S Y O N D A N   C I K I L I Y O R . . .");

    return 0;
}

