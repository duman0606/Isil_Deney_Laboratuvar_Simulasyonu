

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0

/* ==========================================
   1. YARDIMCI FONKSIYONLAR
   ========================================== */

/* Sayisal girdi kontrolu */
double sayiOku(const char *mesaj)
{
    char satir[256];
    char *son;
    double deger;

    while (1)
    {
        printf("%s", mesaj);

        if (fgets(satir, sizeof(satir), stdin) == NULL)
        {
            printf("\nGirdi sona erdi.\n");
            exit(EXIT_SUCCESS);
        }

        deger = strtod(satir, &son);

        if (son != satir)
        {
            while (isspace((unsigned char)*son))
                son++;

            if (*son == '\0' && isfinite(deger))
                return deger;
        }

        printf("HATA: Gecerli bir sayi giriniz.\n");
    }
}


double pozitifOku(const char *mesaj)
{
    double deger = sayiOku(mesaj);

    if (deger < 0)
        printf("UYARI: Negatif deger pozitife cevrildi.\n");

    return (deger < 0) ? -deger : deger;
}

/* Sifira bolme kontrolu */
double sifirOlmayanOku(const char *mesaj)
{
    double deger;

    do
    {
        deger = pozitifOku(mesaj);

        if (deger == 0)
            printf("HATA: Deger sifir olamaz. Tekrar giriniz.\n");

    } while (deger == 0);

    return deger;
}

/* Dinamik sonuc dizisi olusturma */
double *sonucDizisiOlustur(void)
{
    double *sonuclar;

    sonuclar = malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuclar == NULL)
        printf("HATA: Bellek ayrilamadi.\n");

    return sonuclar;
}


void enBuyukEnKucuk(const double *sonuclar,
                    int n,
                    int *maxIndis,
                    int *minIndis)
{
    int i;

    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++)
    {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis))
            *maxIndis = i;

        if (*(sonuclar + i) < *(sonuclar + *minIndis))
            *minIndis = i;
    }
}

/* Deney tutanagi basligi */
void tutanakBasligi(const char *ad,
                    const char *sicil,
                    const char *deney)
{
    printf("\n============================================\n");
    printf("              DENEY TUTANAGI\n");
    printf("============================================\n");
    printf("Muhendis : %s\n", ad);
    printf("Sicil No : %s\n", sicil);
    printf("Deney    : %s\n", deney);
    printf("--------------------------------------------\n");
}

/* En yuksek ve en dusuk sonuclari yazdirma */
void karsilastirmaYazdir(const char **malzemeler,
                       const double *sonuclar,
                       const char *birim)
{
    int maxIndis, minIndis;

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI,
                  &maxIndis, &minIndis);

    printf("--------------------------------------------\n");

    printf("En yuksek : %s (%.2f %s)\n",
           *(malzemeler + maxIndis),
           *(sonuclar + maxIndis), birim);

    printf("En dusuk  : %s (%.2f %s)\n",
           *(malzemeler + minIndis),
           *(sonuclar + minIndis), birim);

    printf("============================================\n");
}

/* Standart deney sonuclarini yazdirma */
void sonuclariYazdir(const char **malzemeler,
                     const double *sonuclar,
                     const char *sembol,
                     const char *birim)
{
    int i;

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        printf("%-12s : %s = %.2f %s\n",
               *(malzemeler + i),
               sembol,
               *(sonuclar + i),
               birim);
    }
}

/* ==========================================
   2. DENEY FONKSIYONLARI
   ========================================== */

/* DENEY 1 - Isi Miktari */
int isiMiktari(const char **malzemeler,
               const double *c,
               const double *m,
               const double *deltaT,
               const char *ad,
               const char *sicil)
{
    int i;
    double *sonuclar = sonucDizisiOlustur();

    if (sonuclar == NULL)
        return 0;

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        *(sonuclar + i) = (*m) * (*(c + i)) * (*deltaT);
    }

    tutanakBasligi(ad, sicil, "1 - Isi Miktari");

    printf("Kutle: %.2f kg\n", *m);
    printf("Sicaklik degisimi: %.2f C\n\n", *deltaT);

    sonuclariYazdir(malzemeler, sonuclar, "Q", "J");

    if (*deltaT < 0)
        printf("\nYorum: Cisim isi verdi.\n");
    else if (*deltaT > 0)
        printf("\nYorum: Cisim isi aldi.\n");
    else
        printf("\nYorum: Isi alisverisi olmadi.\n");

    karsilastirmaYazdir(malzemeler, sonuclar, "J");

    free(sonuclar);
    return 1;
}

/* DENEY 2 - Sicaklik Degisimi */
int sicaklikDegisimi(const char **malzemeler,
                     const double *c,
                     const double *Q,
                     const double *m,
                     const char *ad,
                     const char *sicil)
{
    int i;
    double *sonuclar = sonucDizisiOlustur();

    if (sonuclar == NULL)
        return 0;

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        *(sonuclar + i) = (*Q) / ((*m) * (*(c + i)));
    }

    tutanakBasligi(ad, sicil, "2 - Sicaklik Degisimi");

    printf("Isi: %.2f J\n", *Q);
    printf("Kutle: %.2f kg\n\n", *m);

    sonuclariYazdir(malzemeler, sonuclar, "dT", "C");

    if (*Q > 0)
        printf("\nYorum: Malzemelerin sicakligi artti.\n");
    else if (*Q < 0)
        printf("\nYorum: Malzemelerin sicakligi azaldi.\n");
    else
        printf("\nYorum: Sicaklik degismedi.\n");

    karsilastirmaYazdir(malzemeler, sonuclar, "C");

    free(sonuclar);
    return 1;
}

/* DENEY 3 - Kutle Olcumu */
int kutleOlcumu(const char **malzemeler,
                const double *rho,
                const double *V,
                const char *ad,
                const char *sicil)
{
    int i;
    double *sonuclar = sonucDizisiOlustur();

    if (sonuclar == NULL)
        return 0;

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        *(sonuclar + i) = (*(rho + i)) * (*V);
    }

    tutanakBasligi(ad, sicil, "3 - Kutle Olcumu");

    printf("Hacim: %.2f m^3\n\n", *V);

    sonuclariYazdir(malzemeler, sonuclar, "m", "kg");

    printf("\nYorum: Esit hacimde ozkutlesi buyuk olan\n");
    printf("malzemenin kutlesi daha buyuktur.\n");

    karsilastirmaYazdir(malzemeler, sonuclar, "kg");

    free(sonuclar);
    return 1;
}

/* DENEY 4 - Isi Sigasi */
int isiSigasi(const char **malzemeler,
              const double *rho,
              const double *c,
              const double *V,
              const char *ad,
              const char *sicil)
{
    int i;
    double kutle;
    double *sonuclar = sonucDizisiOlustur();

    if (sonuclar == NULL)
        return 0;

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        kutle = (*(rho + i)) * (*V);

        *(sonuclar + i) = kutle * (*(c + i));
    }

    tutanakBasligi(ad, sicil, "4 - Isi Sigasi");

    printf("Hacim: %.2f m^3\n\n", *V);

    sonuclariYazdir(malzemeler, sonuclar, "C", "J/K");

    printf("\nYorum: Isi sigasi buyuk olan cismin\n");
    printf("sicakligini 1 K artirmak icin daha fazla\n");
    printf("isi enerjisi gerekir.\n");

    karsilastirmaYazdir(malzemeler, sonuclar, "J/K");

    free(sonuclar);
    return 1;
}

/* DENEY 5 - Boyca Uzama */
int boycaUzama(const char **malzemeler,
               const double *alfa,
               const double *L0,
               const double *deltaT,
               const char *ad,
               const char *sicil)
{
    int i;
    double deltaL, sonBoy;
    double *sonuclar = sonucDizisiOlustur();

    if (sonuclar == NULL)
        return 0;

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        deltaL = (*L0) * (*(alfa + i)) * (*deltaT);

        /* Metreden milimetreye donusum */
        *(sonuclar + i) = deltaL * 1000.0;
    }

    tutanakBasligi(ad, sicil, "5 - Boyca Uzama");

    printf("Ilk boy: %.2f m\n", *L0);
    printf("Sicaklik degisimi: %.2f C\n\n", *deltaT);

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        sonBoy = (*L0) + (*(sonuclar + i) / 1000.0);

        printf("%-12s : dL = %.2f mm | L = %.6f m\n",
               *(malzemeler + i),
               *(sonuclar + i),
               sonBoy);
    }

    if (*deltaT > 0)
        printf("\nYorum: Malzemeler uzadi.\n");
    else if (*deltaT < 0)
        printf("\nYorum: Malzemeler kisaldi.\n");
    else
        printf("\nYorum: Boy degisimi olmadi.\n");

    karsilastirmaYazdir(malzemeler, sonuclar, "mm");

    free(sonuclar);
    return 1;
}

/* DENEY 6 - Hacimce Genlesme */
int hacimceGenlesme(const char **malzemeler,
                    const double *alfa,
                    const double *V0,
                    const double *deltaT,
                    const char *ad,
                    const char *sicil)
{
    int i;
    double deltaV;
    double *sonuclar = sonucDizisiOlustur();

    if (sonuclar == NULL)
        return 0;

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        deltaV = (*V0) * (3.0 * (*(alfa + i))) * (*deltaT);

        /* Metrekup degerini santimetrekupe cevir */
        *(sonuclar + i) = deltaV * 1000000.0;
    }

    tutanakBasligi(ad, sicil, "6 - Hacimce Genlesme");

    printf("Ilk hacim: %.2f m^3\n", *V0);
    printf("Sicaklik degisimi: %.2f C\n\n", *deltaT);

    sonuclariYazdir(malzemeler, sonuclar, "dV", "cm^3");

    if (*deltaT > 0)
        printf("\nYorum: Malzemelerin hacmi artti.\n");
    else if (*deltaT < 0)
        printf("\nYorum: Malzemelerin hacmi azaldi.\n");
    else
        printf("\nYorum: Hacim degisimi olmadi.\n");

    karsilastirmaYazdir(malzemeler, sonuclar, "cm^3");

    free(sonuclar);
    return 1;
}

/* DENEY 7 - Isi Iletimi */
int isiIletimi(const char **malzemeler,
               const double *k,
               const double *A,
               const double *d,
               const double *T1,
               const double *T2,
               const char *ad,
               const char *sicil)
{
    int i;
    double *sonuclar = sonucDizisiOlustur();

    if (sonuclar == NULL)
        return 0;

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        *(sonuclar + i) =
            (*(k + i)) * (*A) * ((*T1) - (*T2)) / (*d);
    }

    tutanakBasligi(ad, sicil, "7 - Isi Iletimi");

    printf("Alan: %.2f m^2\n", *A);
    printf("Kalinlik: %.2f m\n", *d);
    printf("T1: %.2f C\n", *T1);
    printf("T2: %.2f C\n\n", *T2);

    sonuclariYazdir(malzemeler, sonuclar, "P", "W");

    if (*T1 > *T2)
        printf("\nYorum: Isi birinci ortamdan ikinci ortama gecer.\n");
    else if (*T1 < *T2)
        printf("\nYorum: Isi ikinci ortamdan birinci ortama gecer.\n");
    else
        printf("\nYorum: Isi iletimi olmadi.\n");

    karsilastirmaYazdir(malzemeler, sonuclar, "W");

    free(sonuclar);
    return 1;
}

/* DENEY 8 - Isitici Suresi */
int isiticiSuresi(const char **malzemeler,
                  const double *c,
                  const double *m,
                  const double *deltaT,
                  const double *P,
                  const char *ad,
                  const char *sicil)
{
    int i;
    double dakika, saniye;
    double *sonuclar = sonucDizisiOlustur();

    if (sonuclar == NULL)
        return 0;

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        *(sonuclar + i) =
            (*m) * (*(c + i)) * (*deltaT) / (*P);
    }

    tutanakBasligi(ad, sicil, "8 - Isitici Suresi");

    printf("Kutle: %.2f kg\n", *m);
    printf("Sicaklik artisi: %.2f C\n", *deltaT);
    printf("Isitici gucu: %.2f W\n\n", *P);

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        dakika = floor(*(sonuclar + i) / 60.0);
        saniye = fmod(*(sonuclar + i), 60.0);

        printf("%-12s : t = %.2f s | %.0f : %05.2f\n",
               *(malzemeler + i),
               *(sonuclar + i),
               dakika,
               saniye);
    }

    printf("\nYorum: Esit kutle ve sicaklik artisinda\n");
    printf("ozgul isisi buyuk malzeme daha gec isinir.\n");

    karsilastirmaYazdir(malzemeler, sonuclar, "s");

    free(sonuclar);
    return 1;
}

/* DENEY 9 - Isil Denge */
int isilDenge(const char **malzemeler,
              const double *c,
              const double *m1,
              const double *T1,
              const double *m2,
              const double *T2,
              const char *ad,
              const char *sicil)
{
    int i;
    double pay, payda;
    double *sonuclar = sonucDizisiOlustur();

    if (sonuclar == NULL)
        return 0;

    for (i = 0; i < MALZEME_SAYISI; i++)
    {
        pay = (*m1) * (*(c + i)) * (*T1)
              + (*m2) * C_SU * (*T2);

        payda = (*m1) * (*(c + i))
                + (*m2) * C_SU;

        *(sonuclar + i) = pay / payda;
    }

    tutanakBasligi(ad, sicil, "9 - Isil Denge");

    printf("Malzeme kutlesi: %.2f kg\n", *m1);
    printf("Malzeme sicakligi: %.2f C\n", *T1);
    printf("Su kutlesi: %.2f kg\n", *m2);
    printf("Su sicakligi: %.2f C\n\n", *T2);

    sonuclariYazdir(malzemeler, sonuclar, "T_son", "C");

    if (*m1 == 0 || *m2 == 0)
        printf("\nYorum: Bir bilesenin kutlesi sifir; isi alisverisi yok.\n");
    else if (*T1 > *T2)
        printf("\nYorum: Malzeme isi verdi, su isi aldi.\n");
    else if (*T1 < *T2)
        printf("\nYorum: Su isi verdi, malzeme isi aldi.\n");
    else
        printf("\nYorum: Isi alisverisi olmadi.\n");

    karsilastirmaYazdir(malzemeler, sonuclar, "C");

    free(sonuclar);
    return 1;
}

/* ==========================================
   3. ANA MENU
   ========================================== */

void menuYazdir(void)
{
    printf("\n============================================\n");
    printf("      ISIL DENEY LABORATUVAR SIMULASYONU\n");
    printf("============================================\n");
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
    printf("============================================\n");
}

/* ==========================================
   4. ANA PROGRAM
   ========================================== */

int main(void)
{
    /* Paralel malzeme dizileri */
    const char *malzemeler[8] = {
        "Aluminyum", "Bakir", "Demir", "Gumus",
        "Altin", "Kursun", "Titanyum", "Cam"
    };

    double c[8] = {
        900, 385, 450, 235, 129, 128, 523, 840
    };

    double rho[8] = {
        2700, 8960, 7870, 10490,
        19300, 11340, 4510, 2500
    };

    double alfa[8] = {
        23e-6, 17e-6, 12e-6, 19e-6,
        14e-6, 29e-6, 8.6e-6, 9e-6
    };

    double k[8] = {
        237, 401, 80, 429, 318, 35, 22, 1.0
    };

    char ad[100];
    char sicil[50];

    int secim;
    int deneySayisi = 0;
    int basarili;
    double menuDegeri;

    double m, deltaT, Q, V;
    double L0, V0, A, d;
    double T1, T2, P, m1, m2;

    printf("============================================\n");
    printf("         BURSA TEKNIK UNIVERSITESI\n");
    printf("          BILGISAYAR MUHENDISLIGI\n");
    printf("      ISIL DENEY LABORATUVAR SIMULASYONU\n");
    printf("============================================\n");

    printf("Muhendis adi ve soyadi: ");

    if (fgets(ad, sizeof(ad), stdin) == NULL)
        return 0;

    *(ad + strcspn(ad, "\n")) = '\0';

    printf("Laboratuvar sicil numarasi: ");

    if (fgets(sicil, sizeof(sicil), stdin) == NULL)
        return 0;

    *(sicil + strcspn(sicil, "\n")) = '\0';

    printf("\nHos geldiniz, %s!\n", ad);

    do
    {
        menuYazdir();

        menuDegeri = sayiOku("Deney seciminiz: ");

        if (menuDegeri < 0 || menuDegeri > 9 ||
            menuDegeri != floor(menuDegeri))
        {
            printf("HATA: 0 ile 9 arasinda secim yapiniz.\n");
            secim = -1;
            continue;
        }

        secim = (int)menuDegeri;
        basarili = 0;

        switch (secim)
        {
            case 1:
                m = pozitifOku("Kutle (kg): ");
                deltaT = sayiOku("Sicaklik degisimi (C): ");

                basarili = isiMiktari(
                    malzemeler, c, &m, &deltaT, ad, sicil);
                break;

            case 2:
                Q = sayiOku("Verilen isi (J): ");
                m = sifirOlmayanOku("Kutle (kg): ");

                basarili = sicaklikDegisimi(
                    malzemeler, c, &Q, &m, ad, sicil);
                break;

            case 3:
                V = pozitifOku("Hacim (m^3): ");

                basarili = kutleOlcumu(
                    malzemeler, rho, &V, ad, sicil);
                break;

            case 4:
                V = pozitifOku("Hacim (m^3): ");

                basarili = isiSigasi(
                    malzemeler, rho, c, &V, ad, sicil);
                break;

            case 5:
                L0 = pozitifOku("Ilk boy (m): ");
                deltaT = sayiOku("Sicaklik degisimi (C): ");

                basarili = boycaUzama(
                    malzemeler, alfa, &L0, &deltaT, ad, sicil);
                break;

            case 6:
                V0 = pozitifOku("Ilk hacim (m^3): ");
                deltaT = sayiOku("Sicaklik degisimi (C): ");

                basarili = hacimceGenlesme(
                    malzemeler, alfa, &V0, &deltaT, ad, sicil);
                break;

            case 7:
                A = pozitifOku("Levha alani (m^2): ");
                d = sifirOlmayanOku("Levha kalinligi (m): ");
                T1 = sayiOku("Birinci ortam sicakligi (C): ");
                T2 = sayiOku("Ikinci ortam sicakligi (C): ");

                basarili = isiIletimi(
                    malzemeler, k, &A, &d, &T1, &T2, ad, sicil);
                break;

            case 8:
                m = pozitifOku("Kutle (kg): ");

                do
                {
                    deltaT = sayiOku("Sicaklik artisi (C): ");

                    if (deltaT < 0)
                        printf("HATA: Isitici sogutma yapamaz.\n");

                } while (deltaT < 0);

                P = sifirOlmayanOku("Isitici gucu (W): ");

                basarili = isiticiSuresi(
                    malzemeler, c, &m, &deltaT, &P, ad, sicil);
                break;

            case 9:
                do
                {
                    m1 = pozitifOku("Malzeme kutlesi (kg): ");
                    m2 = pozitifOku("Su kutlesi (kg): ");

                    if (m1 == 0 && m2 == 0)
                    {
                        printf("HATA: Iki kutle birlikte sifir olamaz.\n");
                        printf("Kutleleri yeniden giriniz.\n");
                    }

                } while (m1 == 0 && m2 == 0);

                T1 = sayiOku("Malzeme sicakligi (C): ");
                T2 = sayiOku("Su sicakligi (C): ");

                basarili = isilDenge(
                    malzemeler, c, &m1, &T1, &m2, &T2, ad, sicil);
                break;

            case 0:
                printf("\n============================================\n");
                printf("              OTURUM OZETI\n");
                printf("============================================\n");
                printf("Muhendis : %s\n", ad);
                printf("Sicil No : %s\n", sicil);
                printf("Tamamlanan deney sayisi: %d\n", deneySayisi);
                printf("Laboratuvar oturumu sona erdi.\n");
                printf("============================================\n");
                break;
        }

        if (basarili)
            deneySayisi++;

    } while (secim != 0);

    return 0;
}
