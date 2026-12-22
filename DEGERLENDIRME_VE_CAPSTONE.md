---
title: "Değerlendirme, Aşama Geçme Kapıları ve Capstone Rubriği"
type: assessment
tags:
  - degerlendirme
  - capstone
  - rubrik
  - mulakat
---

# Değerlendirme, Aşama Geçme Kapıları ve Capstone Rubriği

Bu belge, **C Sistem ve Güvenlik Programlama** eğitimi boyunca öğrencinin kendi ilerlemesini ölçmesi için nesnel aşama geçme kapılarını (`G0`–`G6`), 4 capstone projenin (`M19.1`–`M19.4`) gereksinim ve doğrulama komutlarını, **100 puanlık rubriği** ve kısa **mülakat / öz-değerlendirme sorularını** bir araya getirir.

> **Standart doğrulama tabanı (kök `Makefile`):** Tüm C17 modülleri `gcc` ve `clang` ile `-std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion` bayraklarıyla uyarısız derlenmeli; uygun olduğunda `ASan/UBSan`, `TSan` ve `valgrind` temiz geçmelidir. Kasıtlı naif/zafiyet demoları yalnızca eğitim amaçlı olarak bu kuralın dışında etiketlenir.

---

## 1. Aşama Geçme Kontrol Listesi (Tier 0 → Tier 8 · `G0`–`G6`)

Bir sonraki aşamaya geçmeden önce ilgili kapının **tüm maddelerini** kendi yazdığın veya değiştirdiğin kodlarla doğrula.

### G0 — Tier 0–1: Temeller ve Araç Zinciri (`M00`–`M04`)
- [ ] İkili gösterim, two's complement, endianness ve taşma farkını (unsigned sarma vs signed UB) açıklayabiliyorum.
- [ ] `make verify SRC=code/M02/integer_promotion.c` komutunu hem `gcc` hem `clang` ile 0 uyarıyla çalıştırabiliyorum.
- [ ] Integer promotion, short-circuit evaluation, scope/storage class ve call stack çerçevesini örneklerle gösterebiliyorum.
- [ ] `static`, `extern` ve otomatik değişkenlerin ömür/görünürlük farklarını doğru kullanabiliyorum.

### G1 — Tier 2: Bellek Omurgası (`M05`–`M08`)
- [ ] Pointer aritmetiği, `const` konumlandırması, fonksiyon işaretçileri ve `restrict` sözleşmesini güvenle okuyup yazabiliyorum.
- [ ] Sınır-kontrollü string işlemleri (`snprintf`/`vsnprintf`, NUL-sonlandırma) ile taşmasız builder kurabiliyorum.
- [ ] `malloc`/`calloc`/`realloc`/`free` sahiplik kurallarını, `count > SIZE_MAX / size` taşma kontrolünü ve arena/pool mantığını uygulayabiliyorum.
- [ ] `struct` padding, hizalama (`alignof`/`alignas`), `union` ve bitfield tuzaklarını `sizeof`/`offsetof` ile doğrulayabiliyorum.

### G2 — Tier 3: I/O ve Modüler Yapı (`M09`–`M10`)
- [ ] `fopen`/`fread`/`fwrite`/`fclose` ve POSIX fd I/O'da kısa okuma/yazma ile `EINTR` yeniden deneme döngüsünü doğru yazabiliyorum.
- [ ] `ferror`/`feof` ayrımını yapıyor, hata ve temizlik yollarında kaynak sızıntısı bırakmıyorum.
- [ ] Header guard, opaque pointer, çoklu-dosya derleme ve güvenli makro tasarımını (parantezleme, yan-etki kaçınma) uygulayabiliyorum.

### G3 — Tier 4: Veri Yapıları ve Algoritmalar (`M11.1`–`M12.4`)
- [ ] Lineer yapılar, hash tablosu (chaining + open addressing + collision-DoS bilinci), dengeli ağaçlar ve olasılıksal/string yapılar (trie, skip list, Bloom filter) arasında doğru seçimi gerekçelendirebiliyorum.
- [ ] Karmaşıklık analizi, DP/greedy/D&C/backtracking, graph ve string algoritmalarını (ör. KMP) gerçek girdi boyutlarıyla karşılaştırabiliyorum.
- [ ] Bir lexer, derinlik-limitli recursive-descent parser ve tablo-tabanlı FSM kurabiliyorum; parser differential ve ReDoS risklerini tanıyorum.

### G4 — Tier 5: Sistem, Eşzamanlılık ve Ağ (`M13.1`–`M15.2`)
- [ ] `fork`/`execvp`/`waitpid`, `pipe`/`dup2` ve `SIGCHLD`/async-signal-safety (`self-pipe` deseni) kurallarını yarışsız uygulayabiliyorum.
- [ ] `pthread` mutex, condvar (`while` predicate döngüsü), semaphore, rwlock ve `<stdatomic.h>` (`relaxed` vs `acquire`/`release` vs `seq_cst`) örneklerini `TSan` temiz doğrulayabiliyorum.
- [ ] TCP/UDP socket API, `htons`/`htonl`, `write_all`/`read_n` framing, `O_NONBLOCK` + `EAGAIN` ve `epoll` (LT vs ET) ile eşzamanlı sunucu çalıştırabiliyorum.

### G5 — Tier 6: Bellek Güvenliği, Exploitation ve Savunma (`M16.1`–`M16.6`)
- [ ] Yalnızca yerel/izole lab ortamında stack overflow, format string, heap UAF/double-free/tcache poisoning ve ROP mekaniğini savunma amacıyla açıklayabiliyorum.
- [ ] `readelf`/`nm` ile PIE, NX, Stack Canary, RELRO ve FORTIFY durumunu (`checksec`) okuyabiliyorum.
- [ ] Savunma-derinlikli yama (`solutions/M16.1/patch_safe.c`, `format_fixed.c`, `seccomp`/sandbox sınırları) üretebiliyorum.
- [ ] *(Opsiyonel)* `M16.5` sabit-zamanlı karşılaştırma ve `M16.6` statik/dinamik ELF triyaj disiplinini özetleyebiliyorum.

### G6 — Tier 7–8: Analiz, CI, Capstone ve Kapanış (`M17.1`–`M-C23`)
- [ ] GDB, core dump, ASan/UBSan/TSan, Valgrind, `-fanalyzer`, gcov/gprof ve libFuzzer araçlarını hata avı için kullanabiliyorum.
- [ ] Tek-komut `make ci` (verify → test → asan → analyze) hattı kurup `gcc` + `clang` matrisiyle doğrulayabiliyorum.
- [ ] Aşağıdaki **4 capstone projeyi** 100 puanlık rubrikte **en az 75 puanla** tamamladım.
- [ ] `M20` kariyer/bellek-güvenliği köprüsünü ve `M-C23` derleyici destek matrisini kendi ortamımda sorguladım.

---

## 2. Capstone Projeleri Özeti ve Doğrulama Komutları

### 2.1 `M19.1` — Custom Allocator Suite (`memkit`)
- **Modül ve kaynak:** [`modules/M19.1.md`](modules/M19.1.md) · `code/M19.1/` · [`solutions/M19.1/arena_str.c`](solutions/M19.1/arena_str.c)
- **Özet gereksinimler:**
  - `arena.[ch]`: O(1) bump tahsis, dalsız hizalama (`~(align-1) == -align`), `mark`/`rewind`/`reset`, taşma-güvenli `calloc`.
  - `pool.[ch]`: O(1) sabit-boy blok tahsis/iade, intrusive free-list, sınır + hiza doğrulamalı `pool_free`.
  - `guard.[ch]`: tek-`malloc` inline metadata + baş/son canary + magic ile overflow/UAF/double-free tespiti (`abort`).
- **Doğrulama komutları:**
  ```bash
  make -C code/M19.1 ci
  make -C code/M19.1 CC=clang ci
  make -C code/M19.1 demo
  make -C code/M19.1 bench
  make valgrind SRC=solutions/M19.1/arena_str.c
  ```

### 2.2 `M19.2` — Heap Exploit-Lab + Mitigation
- **Modül ve kaynak:** [`modules/M19.2.md`](modules/M19.2.md) · `code/exploit-lab/M19.2/` · [`solutions/M19.2/guard_pages.c`](solutions/M19.2/guard_pages.c)
- **Özet gereksinimler:**
  - `memkit` pool üzerinde free-list poisoning'i kontrollü ve zararsız biçimde (`secret_target`) göster; ASan'ın custom allocator backing'i nedeniyle kör kaldığını raporla.
  - `hardened_pool.[ch]` ile XOR safe-linking (`(slot >> 12) ^ ptr`) + decode sonrası sınır/hiza denetimi kur ve saldırının kırıldığını kanıtla.
  - `guard_detects.c` (env-gated: overflow/double/uaf → abort) ve `guard_pages.c` (`PROT_NONE` donanım guard-page) ile defense-in-depth katmanlarını karşılaştır.
- **Doğrulama komutları:**
  ```bash
  bash code/exploit-lab/M19.2/harden_report.sh
  make verify SRC=code/exploit-lab/M19.2/hardened_pool.c
  make verify SRC=solutions/M19.2/guard_pages.c
  make verify SRC=solutions/M19.2/guard_pages.c CC=clang
  ```

### 2.3 `M19.3a/b` — Custom Shell (`msh`)
- **Modül ve kaynak:** [`modules/M19.3a.md`](modules/M19.3a.md) · [`modules/M19.3b.md`](modules/M19.3b.md) · `code/M19.3/` · [`solutions/M19.3a/msh_demo.sh`](solutions/M19.3a/msh_demo.sh) · [`solutions/M19.3b/jobs_demo.sh`](solutions/M19.3b/jobs_demo.sh)
- **Özet gereksinimler:**
  - **M19.3a:** Token/pipeline parser (per-line arena), keyfi uzunlukta `|`, `<`/`>`/`>>` redirection, parent'ta çalışan builtin'ler (`cd`, `pwd`, `exit`), `execvp` (injection-safe) ve doğru çıkış kodu propagasyonu (126/127).
  - **M19.3b:** Process group (`setpgid` parent+child), jobs tablosu, background `&`, async-signal-safe `SIGCHLD` flag + prompt'ta `waitpid(-1, WNOHANG|WUNTRACED|WCONTINUED)` reaping, `jobs`/`fg`/`bg` ve `isatty` korumalı terminal devri (`tcsetpgrp`).
- **Doğrulama komutları:**
  ```bash
  make -C code/M19.3 ci
  make -C code/M19.3 CC=clang ci
  bash code/M19.3/test_shell.sh
  bash solutions/M19.3a/msh_demo.sh
  bash solutions/M19.3b/jobs_demo.sh
  ```
- **Platform/ortam notu:** Non-interactive ortamda controlling terminal yoktur; batch pipeline, `&`, `jobs`, reaping ve `jobctl_demo` (`SIGSTOP`/`SIGCONT`) tam doğrulanır, canlı `tcsetpgrp`/Ctrl-Z etkileşimi tty ile ayrıca denenmelidir.

### 2.4 `M19.4` — Concurrent `epoll` HTTP/1.1 Server (`ehttp`)
- **Modül ve kaynak:** [`modules/M19.4.md`](modules/M19.4.md) · `code/M19.4/` · [`solutions/M19.4/slowloris_test.sh`](solutions/M19.4/slowloris_test.sh)
- **Özet gereksinimler:**
  - Tek-thread non-blocking `epoll` event loop, `enum ev_kind` ile listener/signal/conn ayrımı, heap'te bağlantı havuzu (büyük stack frame SIGSEGV tuzağından kaçın).
  - Incremental HTTP/1.1 parser (`\r\n\r\n` framing, `Content-Length`, `Connection: close`/keep-alive), 200/400/404/405 yönlendirmesi ve `HEAD` gövdesiz yanıt.
  - Per-connection deadline sweep (slowloris savunması), `SIGPIPE` yoksayma ve self-pipe ile graceful shutdown (`SIGTERM`/`SIGINT`).
- **Doğrulama komutları:**
  ```bash
  make -C code/M19.4 ci
  make -C code/M19.4 CC=clang ci
  bash code/M19.4/test_server.sh
  bash solutions/M19.4/slowloris_test.sh
  ```

---

## 3. 100 Puanlık Nesnel Capstone Rubriği

Her capstone proje aşağıdaki 5 boyutta toplam **100 puan** üzerinden değerlendirilir.

| Boyut | Puan | Tam Puan Ölçütü | Puan Kırılma Örnekleri |
|---|---:|---|---|
| **Doğruluk / Standart** | **25** | Tüm fonksiyonel gereksinimler çalışır; `gcc` ve `clang` ile `-std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion` 0 uyarı. | Eksik kenar durum (−5 ila −10), derleyici uyarısı veya GNU uzantısına gizli bağımlılık (−5), çekirdek özelliğin çalışmaması (−15+). |
| **Bellek Güvenliği / ASan / Valgrind** | **25** | ASan + UBSan temiz; Valgrind 0 hata / 0 kesin sızıntı; `M19.2`/`M19.4` gibi güvenlik-kritik kısımlarda taşma, UAF ve fd sızıntısı yok (`M19.2` kasıtlı demo hariç). | Kesin bellek sızıntısı (−5 ila −10), UAF/buffer overflow/uninitialized read (−15 ila −25), kapatılmamış fd (−5). |
| **Tasarım / Hata Yönetimi** | **20** | Temiz modüler ayrım (`.h`/`.c`), her sistem/tahsis çağrısının dönüş kontrolü, anlamlı kaynak temizliği ve açık tehdit modeli. | `malloc`/`open`/`fork`/`epoll_ctl` dönüşü kontrolsüz (−5 ila −10), tek monolitik dosya (−5), `system()` veya kaba global durum (−10). |
| **Performans / Sınır Koşulları** | **15** | Beklenen asimptotik/I/O davranışı (`O(1)` alloc, `O(ready)` epoll, heap pool, bounded buffer), taşma-güvenli boyut hesabı (`SIZE_MAX`), `EAGAIN`/`EINTR` ve slowloris/deadline sınırları. | Kısa okuma/yazma veya `EAGAIN` hatası (−5 ila −8), stack patlaması/sınırsız tampon (−8 ila −10), bariz gereksiz kopya/O(n²) (−5). |
| **Test / Dokümantasyon** | **15** | Birim test + entegrasyon betiği geçer, `make ci` tekrarlanabilir, `README.md` mimari/sınırlar/etik notu ve doğrulanamayan (tty vb.) maddeleri dürüstçe yazar. | Birim test veya entegrasyon yok (−5 ila −10), kurulum/çalıştırma komutu eksik (−3), doğrulanmamış iddiayı doğrulanmış göstermek (−5). |
| **TOPLAM** | **100** | | |

**Başarı eşikleri:**
- **90–100:** Üstün — portföye doğrudan koyulabilir, üretim disiplinine yakın.
- **75–89:** Başarılı — aşama tamamlandı; ufak kenar durumlar cilalanabilir.
- **60–74:** Koşullu geçer — eksik güvenlik/test maddeleri kapatılıp yeniden doğrulanmalı.
- **0–59:** Tekrar — ilgili ön koşul modüllerine (`M05`–`M18`) dön ve çekirdek hatayı düzelt.

---

## 4. Kısa Mülakat / Öz-Değerlendirme Soruları (Cevap Özetiyle)

1. **`unsigned` çarpım taşması neden UBSan'da yakalanmaz?**
   *Cevap:* ISO C'de işaretsiz taşma tanımsız davranış değil, modulo-$2^N$ sarmadır. Bu yüzden tahsis boyutlarında `count > SIZE_MAX / size` kontrolü elle yazılmalıdır (`M07.1`, `M19.1`).
2. **Custom pool allocator kullanırken ASan neden bloklar-arası UAF/overflow'u kaçırabilir?**
   *Cevap:* Backing bellek ASan açısından tek bir canlı `malloc` bölgesidir; pool içi slot sınırlarını bilmez. Bu yüzden link bütünlüğü (safe-linking), canary ve guard-page gibi allocator-içi savunmalar gerekir (`M19.2`).
3. **`volatile` neden thread senkronizasyonu sağlamaz?**
   *Cevap:* `volatile` yalnızca derleyicinin bellek erişimini optimize etmesini engeller; atomiklik, çapraz-çekirdek görünürlük ve bellek sıralaması (`happens-before`) vermez. Bunun için `<stdatomic.h>` veya mutex gerekir (`M13.2`, `M14.1`, `M14.2`).
4. **Lock-free CAS döngüsünde ABA problemi nedir ve nasıl azaltılır?**
   *Cevap:* Bir değer `A → B → A` değiştiğinde CAS yalnızca güncel değeri (`A`) gördüğü için arada mutasyon olduğunu kaçırır ve bayat pointer kullanabilir. Sürüm etiketi (tagged pointer), hazard pointer veya epoch/RCU ile azaltılır (`M14.2`).
5. **`epoll` edge-triggered (`EPOLLET`) modunda neden `O_NONBLOCK` ve `EAGAIN`'e kadar okuma zorunludur?**
   *Cevap:* ET yalnızca durum geçişinde tek bildirim üretir; tamponda veri bırakılırsa yeniden uyanmaz (takılma). Tekrarlı okumanın son çağrısında bloklanmamak için fd `O_NONBLOCK` olmalıdır (`M15.2`).
6. **`SIGCHLD` işleyicisinde neden doğrudan `printf`/`malloc`/`waitpid` yerine flag + main loop tercih edilir?**
   *Cevap:* Sinyal ana akışı rastgele noktada keser; async-signal-safe olmayan çağrılar (kilitli stdio/heap) deadlock veya bellek bozulması üretir (`M13.2`, `M19.3b`).
7. **Shell'de `cd` komutu neden `fork` edilmiş child içinde değil parent'ta çalıştırılır?**
   *Cevap:* `chdir()` yalnızca çağrılan sürecin çalışma dizinini değiştirir; child çıkınca değişiklik parent shell'e geri yansımaz (`M13.1`, `M19.3a`).
8. **Bir binary'de stack canary + NX + ASLR/PIE + FULL RELRO varken neden kaynak kodunda sınır kontrolü yine şarttır?**
   *Cevap:* Mitigation'lar belirli exploit yollarını zorlaştırır veya güvenli çökmeye çevirir; fakat mantıksal veri bozulmasını, info leak'i veya DoS'u ortadan kaldırmaz. Savunma derinliği hem kaynak kodda hem derleyici/OS katmanında kurulmalıdır (`M16.1`, `M16.4`).
9. **Bir HTTP/1.1 sunucusunda slowloris saldırısına karşı tek-thread `epoll` neden tek başına yeterli değildir?**
   *Cevap:* `epoll` bloklanmayı engeller ama bağlantıyı yavaşça açık tutarak slot ve fd tüketen istemciyi kendiliğinden kapatmaz; bağlantı başına `deadline` taraması ve bağlantı limiti gerekir (`M15.2`, `M19.4`).
10. **C23'te bir özelliğin standartta bulunması neden doğrudan kullanılabilir olduğu anlamına gelmez?**
    *Cevap:* Derleyici sürümleri farklı alt kümeleri uygular (ör. `gcc 13` vs `clang 18`); özellik kullanımından önce `__STDC_VERSION__`, `__has_include` gibi kontrollerle gerçek derleyicide doğrulanmalıdır (`M-C23`).

---

## Hızlı Bağlantılar

- [Ana Sayfa (`C_ANASAYFA.md`)](C_ANASAYFA.md) · [Genel Bakış (`README.md`)](README.md) · [Kurulum & Derleme (`KULLANIM.md`)](KULLANIM.md) · [Sözlük (`glossary.md`)](glossary.md)
