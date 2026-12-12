# Algoritmalar-ve-Programlama-Donem-Projesi
[main.c](https://github.com/user-attachments/files/36256429/main.c)
# Isil Deneyler Similasyonu

Bu proje, C programlama dili kullanalarak gelistirilmis konsol tabanli bir **Isil Deneyler Simulasyonu** uygulamasidir. Program; farkli malzemelerin fiziksel ozelliklerini kullanarak 8 malzeme uzerinden isi ve genlesme hesaplamalari yapar, sonuclari tutanak biciminde sunar ve en yuksek/en dusuk degerleri raporlar.

## Proje ve Hazirlayan Bilgileri
* **Hazirlayan:** Funda CAKAN (`25360859081`)
* **Hazirlama sekli:** Bireysel
* **Ders / donem:** [Algoritmalar ve Programlama] - Aralik 2026

## Desteklenen Malzemeler
Simulasyonda asagidaki 8 malzemenin fiziksel sabitleri (`ozgul isi`, `ozkutle`, `uzama katsayisi`, `isil iletkenlik`) kullanilmaktadir:
1. (`Aluminyum`)
2. (`Bakir`)
3. (`Demir`)
4. (`Gumus`)
5. (`Altin`)
6. (`Kursun`)
7. (`Titanyum`)
8. (`Cam`)

## Menu ve Deneyler
Program acildiginda muhendis adi/soyadi ve sicil numarasi alindiktan sonra 0-9 arasi secim yapilan menu goruntulenir:
* **1. Isi Miktari Deneyi:**
* **2. Sicaklik Degisimi Deneyi**
* **3. Kutle olcum Deneyi**
* **4. Isi Sigasi Deneyi**
* **5. Boyca Uzama Deneyi**
* **6. Hacimce Genlesme Deneyi**
* **7. Isi Iletimi Deneyi**
* **8. Isitici Suresi Deneyi**
* **9. Isil Denge (Kalorimetre) Deneyi**
* **0. cikis yap:** Toplam yapilan deney sayisini gostererek simulasyonu sonlandirir.

## Teknik Olarak Kullanilan Ozellikler
* Dinamik bellek yonetimi (`malloc` ve `free`)
* Pointer aritmetigi ve kosullu atama (`ternary` operator) kullanimi.
* Menu ve girdi dogrulama / hata kontrolu

## Derleme ve calistirma

### GCC ile Terminalden
```bash
gcc -Wall -Wextra main.c -o isil_deneyler
./isil_deneyler
```
*(Windows'ta cikti dosyasi `isil_deneyler.exe` olarak olusur.)*

### Code::Blocks ile
1. Proje dosyasini (`.cbp`) veya `main.c` dosyasini Code::Blocks icinde acin.
2. **Build and Run (F9)** ile derleyip calistirin.

## Yapay Zeka ve Kaynak Kullanimi
Bu projenin gelistirilmesi, hata ayiklanmasi ve dokumantasyonu sirasinda e-Kampus uzerinden paylasilan ders notlari, Gemini, Berk Akademi (https://berkakademi.com/blog/c-pointer-nasil-kullanilir-adres-ve-operatorleri) ve W3Schools (https://www.w3schools.com/c/c_pointers.php) kullanilmistir.
