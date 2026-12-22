/* elf_triage.c — M16.6 Bolum 6 Sv4: savunma amacli ELF triyaj araci (production).
 *
 * ETIK CERCEVE (Bolum 12): YALNIZCA savunma/analiz. Bir analistin supheli bir binary'yi
 * hizlica siniflandirmak (triage) icin ilk baktigi seyleri OKUYAN kucuk bir aractir:
 * ELF olup olmadigi, 32/64-bit, endianness, tur (EXEC/DYN/...), makine, giris noktasi,
 * bolum sayisi. Hicbir sey CALISTIRMAZ — sadece dosyayi okur (M09 dosya I/O + M08 struct).
 * Boylece potansiyel zararli ornek bile guvenle incelenir (kod asla yurutulmez).
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            elf_triage.c -o elf_triage
 * Kullanim: ./elf_triage <dosya>
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <elf.h>

static const char *elf_type_name(uint16_t t) {
    switch (t) {
        case ET_NONE: return "NONE";
        case ET_REL:  return "REL (nesne dosyasi)";
        case ET_EXEC: return "EXEC (sabit-adres calistirilabilir)";
        case ET_DYN:  return "DYN (PIE / paylasimli obje)";
        case ET_CORE: return "CORE (dump)";
        default:      return "bilinmiyor";
    }
}

static const char *machine_name(uint16_t m) {
    switch (m) {
        case EM_X86_64: return "x86-64";
        case EM_386:    return "x86 (32-bit)";
        case EM_AARCH64:return "AArch64";
        case EM_ARM:    return "ARM";
        default:        return "diger";
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "kullanim: %s <dosya>\n", argv[0]);
        return 2;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        perror("fopen");
        return 1;
    }

    unsigned char ident[EI_NIDENT];
    size_t n = fread(ident, 1, sizeof ident, f);
    if (n < sizeof ident) {
        fclose(f);
        fprintf(stderr, "hata: dosya ELF kimlik basligindan kucuk (%zu byte)\n", n);
        return 1;
    }

    /* Sihirli sayi kontrolu: 0x7F 'E' 'L' 'F'. */
    if (memcmp(ident, ELFMAG, SELFMAG) != 0) {
        fclose(f);
        printf("SONUC: ELF DEGIL (sihirli sayi uyusmadi) -> baska format/paketlenmis olabilir\n");
        return 0;
    }

    const char *cls = (ident[EI_CLASS] == ELFCLASS64) ? "64-bit"
                    : (ident[EI_CLASS] == ELFCLASS32) ? "32-bit" : "bilinmiyor";
    const char *end = (ident[EI_DATA] == ELFDATA2LSB) ? "little-endian"
                    : (ident[EI_DATA] == ELFDATA2MSB) ? "big-endian" : "bilinmiyor";

    printf("=== ELF TRIYAJ: %s ===\n", argv[1]);
    printf("sinif        : %s\n", cls);
    printf("endianness   : %s\n", end);

    /* Elf64_Ehdr alanlarini yalnizca 64-bit little-endian ELF icin coz. */
    if (ident[EI_CLASS] != ELFCLASS64 || ident[EI_DATA] != ELFDATA2LSB) {
        fclose(f);
        printf("NOT: ayrintili baslik cozumu yalnizca ELF64 little-endian destekler.\n");
        return 0;
    }

    Elf64_Ehdr eh;
    memcpy(eh.e_ident, ident, EI_NIDENT);
    size_t rest = sizeof eh - EI_NIDENT;
    size_t m = fread((unsigned char *)&eh + EI_NIDENT, 1, rest, f);
    fclose(f);
    if (m < rest) {
        fprintf(stderr, "hata: dosya ELF64 basligindan kucuk (%zu byte)\n", n + m);
        return 1;
    }

    printf("tur          : %s\n", elf_type_name(eh.e_type));
    printf("makine       : %s\n", machine_name(eh.e_machine));
    printf("giris noktasi: 0x%lx\n", (unsigned long)eh.e_entry);
    printf("bolum sayisi : %u\n", (unsigned)eh.e_shnum);
    printf("prog header  : %u adet\n", (unsigned)eh.e_phnum);
    printf("NOT: hicbir kod calistirilmadi; yalnizca baslik okundu (guvenli triyaj).\n");
    return 0;
}
