# Kullanım Kılavuzu — Sıfırdan (C Sistem ve Güvenlik Programlama Eğitimi)

Bu belge, projeyi **hiç bilmeyen** bir okuyucunun baştan sona nasıl kullanacağını adım adım anlatır. Amaç: ortamı kur → modülleri sırayla çalış → kodu kendin derleyip çalıştır → laboratuvarları yap → sınavla pekiştir.

> **Bu proje nedir?** Sıfırdan senior seviye **C sistem/güvenlik mühendisi** yetiştiren, **doğrulanmış** (her kod parçası gerçek `gcc`/`clang`/`valgrind` ile derlenip çalıştırılmış) açık kaynak bir eğitim müfredatıdır. 44 modül `.md` dersi + 387 `.c` dosyası (436 `.c+.h`). Kod yorumlarının büyük çoğunluğu **Türkçe**dir (saf ASCII); `printf` çıktıları ve standart tanımlayıcılar (`malloc`, `buf` vb.) İngilizce korunmuştur.

---

## 1. Ortam Kurulumu (sıfırdan)

Proje **Linux/POSIX** hedefler. Windows'taysan **WSL2 + Ubuntu** kur (birinci sınıf destek). Kalibre edildiği ortam: **Ubuntu 24.04 (WSL2 / Linux), x86-64.**

**Adım 1 — WSL2 (yalnız Windows):** PowerShell'i yönetici aç, çalıştır:
```powershell
wsl --install -d Ubuntu-24.04
```
Bilgisayarı yeniden başlat, Ubuntu'yu aç, kullanıcı adı/parola belirle.

**Adım 2 — Araçları kur** (Ubuntu/WSL terminalinde):
```bash
sudo apt update
sudo apt install -y build-essential gcc clang gdb valgrind binutils make
```

**Adım 3 — Doğrula** (aşağıdaki sürümler proje için yeterli; benzer olması yeter):
```bash
gcc --version      # 13.x  bekleniyor
clang --version    # 18.x
make --version     # GNU 4.x
valgrind --version # 3.2x
gdb --version      # 15.x
```
Bu araçlar varsa **tam yetenek** açıktır: strict derleme + ASan/UBSan (çalışma-anı) + valgrind + Intel assembly + ikinci derleyici (clang) kontrolü hepsi çalışır.

**Adım 4 — Projeye gir:**
```bash
cd /path/to/C_EGITIM   # kendi klonladigin dizin
```

---

## 2. Proje Haritası (hangi klasör ne)

```
C_ANASAYFA.md      Obsidian ana sayfa (katmanlar ve hizli baglantilar)
modules/           M00.md ... M20.md, M-C23.md   -> DERSLER (okunacak asil icerik)
code/              code/M__/*.c *.h *.S          -> her modulun ornek ve uretim kodlari
solutions/         solutions/M__/*.c *.sh        -> laboratuvar COZUMLERI (Sv4 mini-projeler)
Makefile           tek-komut derleme kapilari    -> make verify / san / valgrind ...
glossary.md        kumulatif terim sozlugu       -> takildigin terime bak
CHANGELOG.md       modul surum ve dogrulama gecmisi
README.md          genel giris + bagimlilik grafigi
LICENSE            MIT lisansi (kod ve betikler)
LICENSE-CONTENT.md CC BY-SA 4.0 lisansi (ders metinleri)
```

Her ders (`modules/M__.md`) 16 bölümlüdür: öğrenme hedefleri → neden var → kavramsal temel → teknik derinlik → **kod yürüyüşleri** → **laboratuvar** → tuzaklar/UB → **saldırgan gözüyle** → performans → gerçek dünya → **mini-proje** → **kontrol soruları** → öz-değerlendirme → özet kartı → ileri okuma → sonraki modül.

---

## 3. Öğrenme Yolu (hangi modül önce)

Modülleri **numara sırasıyla** çalış. Kritik omurga: **M05 (Pointer)** — M06/M07/M08/M11/M16'nın ön koşulu; atlamadan çalış.

| Tier | Modüller | Konu |
|------|----------|------|
| 0-1 | M00 → M04 | Mimari/ikili, toolchain, tipler, operatörler, fonksiyon/stack |
| 2 (belkemiği) | M05 → M08 | Pointer, array/string, dinamik bellek+allocator, struct/union |
| 3 | M09, M10 | Dosya I/O, preprocessor/çok-dosya |
| 4 | M11.1 → M12.4 | Veri yapıları + algoritma |
| 5 | M13 → M15 | POSIX/syscall, eşzamanlılık/atomics, ağ/epoll |
| 6 | M16.1 → M16.6 | Bellek bozulması, exploitation, savunma (exploit-lab) + opsiyonel M16.5 (kripto/constant-time), M16.6 (defansif RE) |
| 7 | M17, M18 | Debug/profiling/fuzzing, build/test/CI |
| 8 | M19.1 → M20 | Capstone'lar (allocator, heap-lab, shell, epoll HTTP), kariyer |
| Kapanış | M-C23 | Modern C (C23) sentezi |

Not: Büyük modüller alt-parçalıdır (M07.1/M07.2, M11.1..M11.4b, M12.1..M12.4, M13.1/M13.2, M14.1/M14.2, M15.1/M15.2, M19.3a/M19.3b). Onları da sırayla oku.

---

## 4. Bir Modülü Nasıl Çalışırsın (adım adım)

Örnek: **M05 (Pointer)**.

1. **Dersi oku:** `modules/M05.md`. (Terminalde `less modules/M05.md`, ya da bir editörde / Obsidian'da aç.)
2. **Kodları incele:** `code/M05/` içindeki `.c` dosyaları derste anlatılan örneklerdir.
3. **Derle + çalıştır** (Bölüm 5'e bak) ve **çıktıyı** derste yazan "gerçek çıktı" ile karşılaştır — bire bir aynı olmalı.
4. **Deney yap:** Bir değeri değiştir, tekrar derle, çıktının nasıl değiştiğini gözle (dersteki "Sv2 modifiye-hipotez" adımı).
5. **Laboratuvarı yap:** Dersin Bölüm 6'sındaki Sv3/Sv4 problemlerini **kendin** çöz; sonra `solutions/M05/` ile karşılaştır.
6. **Sınav:** Dersin sonundaki kontrol sorularını (çoktan seçmeli + açık uçlu + kod-debug) cevapla; kod-debug sorularını gerçekten derleyerek doğrula.
7. **Öz-değerlendirme:** Dersin checklist'iyle "bunu açıklayabiliyor muyum?" diye kontrol et; hayırsa ilgili bölüme dön.

---

## 5. Kodu Derleme ve Çalıştırma

### 5.1 En kolay: `make` (tek dosya)
Kök dizinde Makefile hazır. Tek bir dosyayı **strict** (katı) derle:
```bash
make verify SRC=code/M05/basics.c        # -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
```
`clang` ile denemek:
```bash
make verify SRC=code/M05/basics.c CC=clang
```
Derleme çıktıları `mktemp -d` ile geçici dizinde üretilir ve hedef bitince otomatik temizlenir (`code/` dizinini kirletmez); `make test` tek seferde strict derleyip çalıştırır; `make asm` çıktıları `build/asm/` altına yazılır (`ASM_DIR=...` ile değiştirilebilir).
Diğer hedefler: `make help` ile listelenir → `verify` (strict derleme), `san` (ASan+UBSan derle+çalıştır), `asan`, `ubsan`, `valgrind`, `analyze` (`gcc -fanalyzer`), `asm` (Intel assembly üret), `test`, `clean`.

### 5.2 Doğrudan `gcc` (tek dosya, kendi ellerinle)
Projenin standart katı bayrakları:
```bash
gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion \
    code/M00/bits_print.c -o /tmp/prog && /tmp/prog
```

### 5.3 Çok-dosyalı modüller (header + source ayrı)
Bazı modüller birden çok `.c` içerir; hepsini birlikte ver. Örnekler:
```bash
# Veri yapısı (M11.3 BST demo):
gcc -std=c17 -Wall -Wextra -Werror code/M11.3/bst.c code/M11.3/bst_demo.c -o /tmp/bst && /tmp/bst

# Graph (M12.3a Dijkstra):
gcc -std=c17 -Wall -Wextra -Werror \
    code/M12.3a/wgraph.c code/M12.3a/pqheap.c code/M12.3a/dijkstra.c -o /tmp/dij && /tmp/dij

# Capstone allocator (M19.1) testleri:
gcc -std=c17 -Wall -Wextra -Werror \
    code/M19.1/test_memkit.c code/M19.1/arena.c code/M19.1/pool.c code/M19.1/guard.c -o /tmp/mk && /tmp/mk

# Capstone shell (M19.3): arena M19.1'den include edilir
gcc -std=c17 -Wall -Wextra -Werror -Icode/M19.1 -Icode/M19.3 \
    code/M19.3/shell.c code/M19.3/parser.c code/M19.3/exec.c code/M19.3/builtins.c \
    code/M19.3/jobs.c code/M19.3/signals.c code/M19.1/arena.c -o /tmp/msh && /tmp/msh
```
Capstone modüllerinin (M18, M19.1, M19.3, M19.4) kendi **Makefile**'ları da vardır:
```bash
cd code/M19.4 && make        # ehttp HTTP sunucusunu derler; make test / make ci de var
```

### 5.4 Özel durumlar
- **POSIX/thread modülleri** (M13–M15, M19): bazı dosyalar `-pthread` ister:
  ```bash
  gcc -std=c17 -Wall -Wextra -Werror -pthread code/M14.2/atomic_counter.c -o /tmp/a && /tmp/a
  ```
- **C23 modülü** (M-C23): `-std=c2x` kullan (gcc13'te `-std=c23` yok). Bazı C23 örnekleri **kasıtlı** olarak yalnız gcc **ya da** yalnız clang'da derlenir (derleyici-destek matrisi dersin konusu):
  ```bash
  clang -std=gnu2x code/M-C23/bitint_demo.c -o /tmp/b && /tmp/b   # _BitInt clang'da var, gcc13'te yok
  ```
- **exploit-lab** (`code/exploit-lab/`): güvenlik dersleri (aşağıda Bölüm 8, etik). Yalnızca derle/incele — exploit ikililerini izole ortam dışında rastgele çalıştırma.

### 5.5 NAIF (kasıtlı bozuk) dosyalar — bu bir hata DEĞİL
Adında `_naive` geçen ya da yorumunda **NAIF** yazan dosyalar **bilerek hatalıdır**; bir bug'ı/UB'yi göstermek içindir. Bunlar:
- Bazıları **derlenmez** (ör. `const_violation_naive.c` = `const`'a yazma → derleyici reddeder; `guard_missing_naive.c` = header-guard yok). Bu, dersin göstermek istediği şeydir.
- Bazıları derlenir ama **çalışınca** ASan/valgrind/UBSan tarafından yakalanır:
  ```bash
  gcc -fsanitize=address -g code/M07/use_after_free.c -o /tmp/uaf -Wno-use-after-free && /tmp/uaf
  ```
Yani "derlenmedi" görürsen önce dosyanın NAIF olup olmadığına bak.

---

## 6. Hata-Ayıklama Araçları

Modül M17 bunları derinlemesine öğretir, ama baştan kullanabilirsin:
```bash
# AddressSanitizer (heap/stack overflow, use-after-free):
gcc -fsanitize=address -g DOSYA.c -o /tmp/p && /tmp/p

# UndefinedBehaviorSanitizer (imzalı taşma, hizasız erişim...):
gcc -fsanitize=undefined -fno-sanitize-recover=all -g DOSYA.c -o /tmp/p && /tmp/p

# Valgrind (sızıntı + tanımsız bellek; derlemesiz de çalışır):
gcc -g DOSYA.c -o /tmp/p && valgrind --leak-check=full /tmp/p

# GDB (adım adım hata ayıklama):
gcc -g DOSYA.c -o /tmp/p && gdb /tmp/p
```

---

## 7. Laboratuvar ve Çözümler
- Her modülün Bölüm 6'sında 4 seviye lab vardır: **Sv1** (çalıştır-gözle) → **Sv2** (değiştir-tahmin et) → **Sv3** (sıfırdan küçük problem) → **Sv4** (production mini-proje).
- **Önce kendin çöz.** Sonra `solutions/M__/` içindeki çözümle karşılaştır (Sv4 mini-projeleri buradadır).

---

## 8. Güvenlik (exploit-lab) — Etik Çerçeve
`code/exploit-lab/` altındaki M16 dersleri saldırı **tekniklerini savunma amacıyla** öğretir:
- Tüm örnekler **yerel, kontrollü, zararsız** (benign) — kendi tampon/fonksiyonlarını hedefler, gerçek zararlı üretmez.
- Amaç: kendi kodunu güvenli yazmak, zafiyet bulup **yama** yazmak (her modülde exploit→patch).
- Exploit ikililerini yalnızca izole ortamda/incelemek için kullan; başkasının sistemine karşı **asla**.
- Her güvenlik dersi kendi başında etik çerçeve notunu tekrarlar.

---

## 9. Sözlük ve Sürüm Geçmişi
- **Takıldığın terim?** `glossary.md`'ye bak (kümülatif Türkçe/İngilizce terim sözlüğü).
- **Sürüm ve doğrulama geçmişi:** `CHANGELOG.md`.
- **Bağımlılık grafiği:** `README.md` (hangi modül hangisini açar).

---

## 10. Sık Sorunlar (troubleshooting)
- **"undefined reference to ..."** → çok-dosyalı modül; eksik `.c`'yi de komut satırına ekle (Bölüm 5.3).
- **".../arena.h: No such file"** → `-Icode/M19.1` gibi include yolu ekle (Bölüm 5.3).
- **"'pthread_...' undefined"** → `-pthread` ekle.
- **C23 dosyası derlenmiyor** → `-std=c2x` kullan; gerekirse clang dene (Bölüm 5.4).
- **`_FORTIFY_SOURCE` uyarısı ASan'ı önceliyor** → `-U_FORTIFY_SOURCE` ekleyerek dene.
- **Dosya "derlenmedi"** → NAIF dosyası olabilir (Bölüm 5.5) — bu kasıtlıdır.
- **WSL'de valgrind/TSan tuhaflığı** → bazı sanitizer'lar için `setarch "$(uname -m)" -R ./prog` (ASLR kapatma) gerekebilir.

---

## 11. Sonraki Adımlar
- Zorunlu müfredat **M00–M20 + M-C23** ile tamamlanır. Bitirince **M20 (Kariyer)** yol haritasını uygula: açık kaynağa katkı, C→Rust/Zig köprüsü, portföy.
- Opsiyonel uzmanlık köprüleri olarak **M16.5** (kripto/constant-time) ve **M16.6** (malware/defansif RE) de bu pakette dahildir.

---

**Kısa özet komut:** `modules/M00.md`'yi oku → `make test SRC=code/M00/bits_print.c` → çıktıyı derstekiyle karşılaştır → sonraki modül. İyi çalışmalar.
