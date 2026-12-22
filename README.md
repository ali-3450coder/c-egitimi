<p align="center">
  <img src="assets/hero-3d.svg" alt="C Sistem ve Güvenlik Programlama Eğitimi — 3D Bellek ve Çekirdek Mimarisi" width="100%" />
</p>

<p align="center">
  <strong>Sıfırdan Senior Systems / Security Engineer Seviyesine — Gerçek Derleyici ve Çalışma-Zamanı Çıktılı C17 Eğitimi</strong>
</p>

<p align="center">
  <a href="C_ANASAYFA.md"><strong>🏠 Ana Sayfa</strong></a> ·
  <a href="KULLANIM.md"><strong>⚙️ Kurulum & Kullanım</strong></a> ·
  <a href="DEGERLENDIRME_VE_CAPSTONE.md"><strong>🎯 Değerlendirme & Capstone</strong></a> ·
  <a href="modules/M00.md"><strong>🚀 İlk Ders (M00)</strong></a> ·
  <a href="glossary.md"><strong>📖 Sözlük</strong></a> ·
  <a href="CHANGELOG.md"><strong>📜 Sürüm Geçmişi</strong></a>
</p>

<p align="center"><img src="assets/divider.svg" alt="" width="100%" /></p>

## Hızlı Bakış

| Metrik | Değer |
|---|---|
| **İçerik** | **44 modül** (`M00`–`M20`, `M16.5`, `M16.6`, `M-C23`) · **387 `.c` + 49 `.h`** · **14 `.sh`** · **1 `.S`** |
| **Doğrulanan Ortam** | Linux / WSL2 Ubuntu 24.04 x86-64 · `gcc` 13.3.0 · `clang` 18.1.3 · `glibc` 2.39 |
| **Kalite Araçları** | `ASan/UBSan` · `valgrind` 3.22.0 · `gdb` 15.1 · `objdump`/`readelf` 2.42 · `-Werror -Wpedantic` |
| **Klasörler** | [`modules/`](modules/) · [`code/`](code/) · [`solutions/`](solutions/) · `Makefile` |
| **Lisans** | Kod: [MIT](LICENSE) · Ders Metinleri: [CC BY-SA 4.0](LICENSE-CONTENT.md) · **© 2026 ali-3450coder** |

## Nasıl Başlanır?

1. [KULLANIM.md](KULLANIM.md) üzerinden Linux/WSL2 araç zincirini kur ve doğrula.
2. Obsidian kullanıyorsan bu klasörü kasa olarak açıp [C_ANASAYFA.md](C_ANASAYFA.md) dosyasından başla.
3. İlk ders: [modules/M00.md](modules/M00.md). Modülleri numara sırasıyla oku, `code/M__/` örneklerini derleyip çalıştır, ardından `solutions/M__/` çözümleriyle karşılaştır.
4. Aşama kapıları (`G0`–`G6`), 100 puanlık capstone rubriği ve mülakat soruları için [DEGERLENDIRME_VE_CAPSTONE.md](DEGERLENDIRME_VE_CAPSTONE.md) dosyasına başvur.

```bash
make verify SRC=code/M02/integer_promotion.c
make verify SRC=code/M02/integer_promotion.c CC=clang
```

> Çalıştırılamayan donanım/araç iddiaları açıkça `DOĞRULANMADI` etiketiyle belirtilir. Kod yorumları Türkçe (saf ASCII) veya İngilizce teknik yorumlardır; standart `printf` çıktıları ve tanımlayıcılar korunmuştur.

<p align="center"><img src="assets/divider.svg" alt="" width="100%" /></p>

## Müfredat Bağımlılık Grafiği

```mermaid
graph TD
    M00["M00 Mimari/İkili"] --> M01["M01 Toolchain+StarterKit"]
    M01 --> M02["M02 Tipler"]
    M02 --> M03["M03 Operatör/Akış"]
    M03 --> M04["M04 Fonksiyon/Stack"]
    M04 --> M05["M05 Pointer"]
    M05 --> M06["M06 Array/String"]
    M05 --> M07["M07 Dinamik Bellek"]
    M05 --> M08["M08 Struct/Union"]
    M06 --> M08
    M07 --> M08
    M05 --> M11["M11 Veri Yapıları"]
    M07 --> M11
    M08 --> M11
    M11 --> M12["M12 Algoritma"]
    M04 --> M09["M09 Dosya I/O"]
    M02 --> M10["M10 Preprocessor"]
    M09 --> M13["M13 POSIX/Syscall"]
    M13 --> M14["M14 Eşzamanlılık"]
    M13 --> M15["M15 Ağ"]
    M07 --> M16["M16 Memory Corruption"]
    M06 --> M16
    M04 --> M16
    M16 --> M165["M16.5 Crypto/Const-Time"]
    M16 --> M166["M16.6 Malware/RE"]
    M14 --> M17["M17 Debug/Profiling"]
    M01 --> M18["M18 Build/Test/CI"]
    M12 --> M19["M19 Capstone"]
    M16 --> M19
    M15 --> M19
    M19 --> M20["M20 Kariyer"]
    M02 --> MC23["M-C23 Modern C Sentezi"]
```

> **Kritik düğüm:** **M05 (Pointer)** → M06/M07/M08/M11/M16'nın zorunlu ön koşuludur. Bellek katmanı (`M05`–`M08`) müfredatın belkemiğidir.

<p align="center"><img src="assets/divider.svg" alt="" width="100%" /></p>

## Etik Not ve Lisans

`code/exploit-lab/` altındaki tüm güvenlik örnekleri **yalnızca savunma eğitimi** için yerel, kontrollü ve zararsız olarak tasarlanmıştır; yalnızca kendi tampon ve fonksiyonlarını hedefler. Detaylar için [KULLANIM.md](KULLANIM.md#8-güvenlik-exploit-lab--etik-çerçeve).

Telif hakkı © 2026 **ali-3450coder**.

- Kaynak kodları (`code/`, `solutions/`), `Makefile` ve yardımcı betikler: **MIT Lisansı** ([LICENSE](LICENSE)).
- Ders metinleri ve dokümantasyon: **CC BY-SA 4.0** ([LICENSE-CONTENT.md](LICENSE-CONTENT.md)).
