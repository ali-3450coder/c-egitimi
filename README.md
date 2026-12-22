<p align="center">
  <img src="assets/hero-3d.svg" alt="C Programlama Eğitimi — Sıfırdan İleri Seviyeye 3D Bellek ve Derleyici Mimarisi" width="100%" />
</p>

<p align="center">
  <a href="C_ANASAYFA.md"><strong>🏠 Ana Sayfa</strong></a> &nbsp;•&nbsp;
  <a href="KULLANIM.md"><strong>⚙️ Kurulum</strong></a> &nbsp;•&nbsp;
  <a href="modules/M00.md"><strong>🚀 İlk Ders (M00)</strong></a> &nbsp;•&nbsp;
  <a href="DEGERLENDIRME_VE_CAPSTONE.md"><strong>🏆 Capstone &amp; Rubrik</strong></a> &nbsp;•&nbsp;
  <a href="glossary.md"><strong>📖 Sözlük</strong></a> &nbsp;•&nbsp;
  <a href="CHANGELOG.md"><strong>📜 Sürüm</strong></a>
</p>

<p align="center">
  <img src="assets/terminal-demo.svg" alt="C17 Derleme, Statik Analiz ve Sanitizer Doğrulama Terminali" width="100%" />
</p>

## Tier İlerleme Haritası (`M00` → `M20` + `M-C23`)

| Tier | Modüller | İlerleme | Ana Konular |
|---|---|---|---|
| **0–1 · Temel** | `M00`–`M04` | `██░░░░░░░░` | İkili sistem, toolchain, tipler, operatörler, fonksiyon & stack |
| **2 · Bellek Omurgası** | `M05`–`M08` | `████░░░░░░` | **Pointer**, array/string, dinamik bellek (`malloc`/`free`), struct/union |
| **3–4 · Sistem & Yapılar** | `M09`–`M12` | `██████░░░░` | Dosya I/O, preprocessor, veri yapıları, sıralama/arama/string algoritmaları |
| **5 · POSIX & Ağ** | `M13`–`M15` | `████████░░` | Process/syscall, thread/atomics, TCP/UDP & `epoll` sunucu |
| **6–7 · Güvenlik & Kalite** | `M16.1`–`M18` | `█████████░` | Bellek güvenliği, const-time kripto, statik RE, `gdb`/`valgrind`/fuzz, CI |
| **8 · Capstone & Kariyer** | `M19.1`–`M20`, `M-C23` | `██████████` | 4 gerçek proje, modern C23 sentezi, kariyer yol haritası |

<p align="center"><img src="assets/divider.svg" alt="" width="100%" /></p>

## 4 Gerçek Capstone Projesi

<table>
  <tr>
    <td width="25%" valign="top"><h4><code>M19.1</code> memkit</h4><p>Özel <code>arena</code>, <code>pool</code> ve canary korumalı bellek ayırıcılar.</p></td>
    <td width="25%" valign="top"><h4><code>M19.2</code> heap-defense</h4><p>Allocator saldırı yüzeyleri ve savunma katmanları (yerel/etik).</p></td>
    <td width="25%" valign="top"><h4><code>M19.3a/b</code> msh</h4><p>Pipeline, sinyal ve job-control destekli POSIX minishell.</p></td>
    <td width="25%" valign="top"><h4><code>M19.4</code> ehttp</h4><p>Non-blocking <code>epoll</code> tabanlı sertleştirilmiş HTTP/1.1 sunucusu.</p></td>
  </tr>
</table>

> **Değerlendirme:** Tüm `G0`–`G6` aşama kapıları, 100 puanlık rubrik ve 10 cevaplı mülakat sorusu → [DEGERLENDIRME_VE_CAPSTONE.md](DEGERLENDIRME_VE_CAPSTONE.md)

## Hızlı Başlangıç

1. [KULLANIM.md](KULLANIM.md) üzerinden Linux/WSL2 araç zincirini kur (`gcc` 13.3.0 · `clang` 18.1.3 · `gdb` 15.1 · `valgrind` 3.22.0 · `glibc` 2.39).
2. Obsidian kullanıyorsan klasörü kasa olarak açıp [C_ANASAYFA.md](C_ANASAYFA.md) dosyasından başla.
3. İlk ders: [modules/M00.md](modules/M00.md) · `code/M__/` örneklerini çalıştır · `solutions/M__/` ile karşılaştır.

```bash
make verify SRC=code/M02/integer_promotion.c
make verify SRC=code/M02/integer_promotion.c CC=clang
```

<details>
<summary><strong>🧭 Müfredat Bağımlılık Grafiğini Göster (Mermaid)</strong></summary>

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
    M07 --> M16["M16 Bellek Güvenliği"]
    M06 --> M16
    M04 --> M16
    M16 --> M165["M16.5 Kripto/Const-Time"]
    M16 --> M166["M16.6 Defansif RE"]
    M14 --> M17["M17 Debug/Profiling"]
    M01 --> M18["M18 Build/Test/CI"]
    M12 --> M19["M19 Capstone"]
    M16 --> M19
    M15 --> M19
    M19 --> M20["M20 Kariyer"]
    M02 --> MC23["M-C23 Modern C23"]
```

> **Kritik düğüm:** **M05 (Pointer)** → `M06`/`M07`/`M08`/`M11`/`M16`'nın zorunlu ön koşuludur. Çalıştırılamayan donanım/araç iddiaları açıkça `DOĞRULANMADI` etiketlidir.

</details>

<p align="center"><img src="assets/divider.svg" alt="" width="100%" /></p>

## Etik Not, Lisans ve İletişim

`code/exploit-lab/` altındaki örnekler **yalnızca savunma eğitimi** için yerel, kontrollü ve zararsız olarak tasarlanmıştır ([KULLANIM.md](KULLANIM.md#8-güvenlik-exploit-lab--etik-çerçeve)).

Telif hakkı © 2026 **ali-3450coder** · Kod (`code/`, `solutions/`, `Makefile`, betikler): [MIT](LICENSE) · Ders metinleri: [CC BY-SA 4.0](LICENSE-CONTENT.md) · [CONTRIBUTING.md](CONTRIBUTING.md) · [SECURITY.md](SECURITY.md) · Soru ve katkılar için **GitHub Issues / Discussions**.
