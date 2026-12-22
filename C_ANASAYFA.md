---
title: "C Sistem ve Güvenlik Programlama — Ana Sayfa"
type: home
tags:
  - anasayfa
  - c
  - sistem-programlama
  - guvenlik
---

# C Sistem ve Güvenlik Programlama — Sıfırdan Zirveye

> **44 modül · C17 taban (+ C23 sentezi) · 387 `.c` · 49 `.h` · 14 `.sh` · 1 `.S`**  
> Tüm kod çıktıları gerçek derleme ve çalıştırmadan (`gcc 13.3.0`, `clang 18.1.3`, `glibc 2.39`, `valgrind 3.22.0`, x86-64 Linux) alınmıştır.

**Başlamadan önce:** genel bakış için [README](README.md), kurulum ve derleme rehberi için [KULLANIM.md](KULLANIM.md), aşama geçme kapıları ve capstone rubriği için [DEGERLENDIRME_VE_CAPSTONE.md](DEGERLENDIRME_VE_CAPSTONE.md), terim araması için [glossary.md](glossary.md), tek-komut derleme kapıları için [Makefile](Makefile), sürüm geçmişi için [CHANGELOG.md](CHANGELOG.md).

---

## Öğrenme Katmanları

### Tier 0–1 — Temeller ve Araç Zinciri
- [M00 — Bilgisayar Mimarisi, İkili Sistem ve C'nin Sahnesi](modules/M00.md)
- [M01 — Toolchain, Derleme Süreci ve STARTER KIT](modules/M01.md)
- [M02 — Temel Söz Dizimi ve Veri Tipleri](modules/M02.md)
- [M03 — Operatörler, Kontrol Akışı, Döngüler](modules/M03.md)
- [M04 — Fonksiyonlar, Scope, Storage Class](modules/M04.md)

### Tier 2 — Bellek Omurgası *(kritik ön koşul: M05)*
- [M05 — Pointer Anatomisi](modules/M05.md)
- [M06 — Arrays, Strings, Bellek Layout](modules/M06.md)
- [M07.1 — Heap Mekaniği, Allocator API ve Bellek Hataları](modules/M07.1.md)
- [M07.2 — Custom Allocator Tasarımı](modules/M07.2.md)
- [M08 — Structs, Unions, Bitfields](modules/M08.md)

### Tier 3 — I/O ve Modüler Yapı
- [M09 — Dosya I/O ve Stream'ler](modules/M09.md)
- [M10 — Preprocessor, Macros, Multi-File](modules/M10.md)

### Tier 4 — Veri Yapıları ve Algoritmalar
- [M11.1 — Veri Yapıları: Lineer](modules/M11.1.md)
- [M11.2 — Hash Tabloları](modules/M11.2.md)
- [M11.3 — Ağaçlar (BST, AVL, Red-Black)](modules/M11.3.md)
- [M11.4a — Gelişmiş Yapılar: Olasılıksal & String](modules/M11.4a.md)
- [M11.4b — Gelişmiş Yapılar: Ölçekli & İlişkisel](modules/M11.4b.md)
- [M12.1 — Algoritma: Analiz + Sıralama/Arama](modules/M12.1.md)
- [M12.2 — Algoritma Paradigmaları](modules/M12.2.md)
- [M12.3a — Graph Algoritmaları](modules/M12.3a.md)
- [M12.3b — String Algoritmaları](modules/M12.3b.md)
- [M12.4 — Algoritma Üretim Metodolojisi + Otomata](modules/M12.4.md)

### Tier 5 — Sistem, Eşzamanlılık ve Ağ (Linux / POSIX)
- [M13.1 — Process Modeli ve Syscall Mekaniği](modules/M13.1.md)
- [M13.2 — Signals ve Non-local Jumps](modules/M13.2.md)
- [M14.1 — Threads ve Senkronizasyon](modules/M14.1.md)
- [M14.2 — Bellek Modeli, Atomics ve Lock-Free Temelleri](modules/M14.2.md)
- [M15.1 — Socket API, TCP/UDP ve Blocking Model](modules/M15.1.md)
- [M15.2 — Non-blocking I/O, Multiplexing ve HTTP/1.1](modules/M15.2.md)

### Tier 6 — Bellek Güvenliği, Exploitation ve Savunma *(yalnızca savunma amaçlı)*
- [M16.1 — Stack: Buffer Overflow, Format String, Stack Canary](modules/M16.1.md)
- [M16.2 — Heap: Overflow, Use-After-Free, Double-Free, tcache Poisoning](modules/M16.2.md)
- [M16.3 — Code Reuse: ret2win, ROP Zinciri, ret2plt/ret2libc](modules/M16.3.md)
- [M16.4 — Savunma: Mitigation Derinlik, Bypass Sınırları ve Sandbox](modules/M16.4.md)
- [M16.5 — Applied Cryptography in C & Constant-Time](modules/M16.5.md) *(opsiyonel)*
- [M16.6 — Malware Analysis & Defensive Reverse Engineering Temeli](modules/M16.6.md) *(opsiyonel)*

### Tier 7 — Hata Ayıklama, Analiz, Test ve CI
- [M17.1 — Dinamik Debugging & Analiz: GDB, Core Dump, Sanitizer'lar, Valgrind](modules/M17.1.md)
- [M17.2 — Profiling, Statik Analiz & Fuzzing](modules/M17.2.md)
- [M18 — Build, Testing & CI/CD](modules/M18.md)

### Tier 8 — Capstone Projeleri, Kariyer ve Modern C
- [M19.1 — Capstone: Custom Allocator Suite (`memkit`)](modules/M19.1.md)
- [M19.2 — Capstone: Heap Exploit-Lab + Mitigation](modules/M19.2.md)
- [M19.3a — Capstone: Custom Shell (`msh`) — Parser, Pipeline, Redirection, Builtins](modules/M19.3a.md)
- [M19.3b — Capstone: Custom Shell (`msh`) — Job Control, Signals, Background Jobs](modules/M19.3b.md)
- [M19.4 — Capstone: Concurrent epoll HTTP/1.1 Server (`ehttp`)](modules/M19.4.md)
- [M20 — Kariyer Roadmap: C Mühendisinden Senior Sistem Mühendisine](modules/M20.md)
- [M-C23 — Modern C Sentezi: C23 ve Derleyici-Destek Gerçekliği](modules/M-C23.md)

---

## Hızlı Bağlantılar ve Kaynaklar

| Öğe | Açıklama |
|-----|----------|
| [README.md](README.md) | Genel giriş, doğrulanan ortam ve modül bağımlılık grafiği |
| [KULLANIM.md](KULLANIM.md) | Sıfırdan kurulum, derleme komutları, troubleshooting ve etik çerçeve |
| [DEGERLENDIRME_VE_CAPSTONE.md](DEGERLENDIRME_VE_CAPSTONE.md) | `G0`–`G6` aşama geçme kontrol listesi, 4 capstone için 100 puanlık rubrik ve mülakat soruları |
| [glossary.md](glossary.md) | Kümülatif Türkçe/İngilizce sistem ve güvenlik terim sözlüğü |
| [Makefile](Makefile) | `verify`, `san`, `asan`, `ubsan`, `valgrind`, `analyze`, `asm`, `test` hedefleri |
| [CHANGELOG.md](CHANGELOG.md) | Modül sürüm ve doğrulama geçmişi |
| [LICENSE](LICENSE) · [LICENSE-CONTENT.md](LICENSE-CONTENT.md) | Kaynak kodları için MIT, ders metinleri için CC BY-SA 4.0 |

---

## Graf Renk Rehberi

- **Altın** → Ana Sayfa (`C_ANASAYFA.md`)
- **Yeşil** → Tier 0–2 (`M00`–`M09`)
- **Mavi** → Tier 3–4 (`M10`–`M12`)
- **Camgöbeği** → Tier 5 (`M13`–`M15`)
- **Kırmızı** → Tier 6 Güvenlik (`M16.1`–`M16.6`)
- **Turuncu** → Tier 7 Mühendislik (`M17`–`M18`)
- **Mor** → Tier 8 Capstone, Kariyer ve C23 (`M19`–`M20`, `M-C23`)
