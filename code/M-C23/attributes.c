/* attributes.c — [C23] standart [[attribute]] sozdizimi.
 *
 * Derleme: -std=c2x (gcc13 OK, clang18 OK).
 *
 * C17'de derleyiciye-ozgu __attribute__((...)) (GCC/Clang) veya
 * __declspec (MSVC) kullanilirdi -> tasinabilir degildi.
 * C23 [[...]] cift-parantez sozdizimini standartlastirdi.
 *
 * Bu dosya -Werror ile TEMIZ derlenecek sekilde yazildi: her nodiscard
 * donusu tuketilir. "nodiscard ihmal edilirse uyari" davranisi Bolum 5'te
 * ayri, kasitli-uyari komutuyla gosterilir (burada tetiklenmez).
 */
#include <stdio.h>
#include <stdlib.h>   /* exit */

/* [[nodiscard]] [C23]: donus degeri yok sayilirsa derleyici UYARIR.
 * Hata kodu donduren fonksiyonlar icin kritik (M07/M09 error-path disiplini). */
[[nodiscard]] static int kaynak_ac(int id) {
    return id > 0 ? id : -1;   /* <0 = hata */
}

/* [[deprecated]] [C23]: kullanimda (cagri VEYA adres alma) uyari uretir; mesaj
 * eklenebilir. [[maybe_unused]] ile birlikte: fonksiyon var ama cagrilmadigi
 * icin -Wunused-function susar; cagirsak -Werror=deprecated tetiklenirdi (Bolum 5). */
[[deprecated("yerine kaynak_ac() kullan")]] [[maybe_unused]]
static int eski_ac(void) {
    return 0;
}

/* [[maybe_unused]] [C23]: kullanilmayabilecek parametre/degisken; -Wunused susar.
 * Kosullu derlemede (M10) sadece bazi build'lerde kullanilan degiskenler icin. */
static int islem(int deger, [[maybe_unused]] int hata_ayikla_bayragi) {
    return deger * 2;
}

/* [[noreturn]] [C23]: fonksiyon geri donmez (M04). C11'de _Noreturn'du. */
[[noreturn]] static void olumcul(const char *msg) {
    fprintf(stderr, "OLUMCUL: %s\n", msg);
    exit(1);
}

/* [[fallthrough]] [C23]: switch'te kasitli dusmeyi ISARETLER (M03/M12.4 FSM).
 * -Wimplicit-fallthrough uyarisini susturur; niyeti belgeler. */
static const char *sinif(int n) {
    switch (n) {
        case 3:
        case 2:
            /* 2 ve 3 ayni davranisa duser: bu KASITLI, dusme isaretli degil
               cunku case'ler arasi bos (arada kod yok) -> fallthrough gerekmez */
            return "kucuk";
        case 1: {
            printf("bir goruldu; sifira dusuluyor... ");
            [[fallthrough]];   /* KASITLI: 1, 0 ile ayni sonucu paylasir */
        }
        case 0:
            return "sifir/bir";
        default:
            return "buyuk";
    }
}

int main(void) {
    int fd = kaynak_ac(5);           /* nodiscard donusu TUKETILDI */
    if (fd < 0) olumcul("acilamadi");
    printf("fd=%d islem=%d\n", fd, islem(fd, 0));

    printf("sinif(2)=%s sinif(1)=%s sinif(9)=%s\n",
           sinif(2), sinif(1), sinif(9));
    /* eski_ac() KASITLI cagrilmiyor: [[deprecated]] cagride derleme-hatasi verir
       (Bolum 5'te -Werror=deprecated ciktisi ayrica gosterilir). */
    return 0;
}
