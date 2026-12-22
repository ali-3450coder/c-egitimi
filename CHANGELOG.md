# CHANGELOG

Modül sürümleri sürüm geçmişiyle hizalıdır.

## [Unreleased]
_(🎓 **M-C23 TAMAM → ZORUNLU MÜFREDAT RESMEN KAPANDI (M00–M20 + M-C23).** Opsiyonel `M16.5` ve `M16.6` eklendi.)_

## M16.6 v1.0 — 2026-07-21 — Malware Analysis & Defensive RE Temeli (opsiyonel Tier 6.5)
### Added
- `modules/M16.6.md` — Yalnızca savunma/analiz çerçevesinde statik ve dinamik RE temeli
  (UZMANLIK, Tier 6.5, opsiyonel).
- `code/M16.6/` (4): `specimen.c`, `strings_hidden.c`, `anti_debug.c`, `triage.sh`
  (hedef binary'yi asla çalıştırmayan salt-okunur statik triyaj betiği).
- `solutions/M16.6/elf_triage.c` — sabit ELF header okuyan güvenli triyaj çözümü.
### Verified
- `modules/M16.6.md` DOĞRULAMA KAYDI: `gcc 13.3.0` + `clang 18.1.3` strict PASS
  (`anti_debug.c`: `-D_GNU_SOURCE`), 4/4 C dosyası + 1 script; `elf_triage` ASan+UBSan
  ve valgrind 3.22.0 CLEAN; `file`/`readelf`/`nm -D`/`strings`/`objdump` ve `gdb` çıktıları
  doğrulandı (`strace`/`ltrace` ortamda yok).
### Notes
- MITRE ATT&CK referansları: T1622 / T1027 / T1497 (2026-07-21 web-doğrulandı). Commit `a4ec399`.

## M16.5 v1.0 — 2026-07-21 — Applied Cryptography in C & Constant-Time (opsiyonel Tier 6.5)
### Added
- `modules/M16.5.md` — Yan-kanal ve constant-time savunma temeli (UZMANLIK, Tier 6.5, opsiyonel).
- `code/M16.5/` (8): `compiler_breaks_ct.c`, `ct_auth.c`, `ct_compare.c`, `ct_select.c`,
  `naive_compare.c`, `secure_zero.c`, `sha256_edu.c`, `timing_measure.c`.
- `solutions/M16.5/ct_util.c` — sabit-zamanlı yardımcı çözüm.
### Verified
- `modules/M16.5.md` DOĞRULAMA KAYDI: `gcc 13.3.0` + `clang 18.1.3` strict PASS
  (`secure_zero.c` + `ct_auth.c`: `-D_DEFAULT_SOURCE`); `sha256_edu`, `ct_compare`, `ct_select`,
  `secure_zero`, `ct_auth`, `ct_util` ASan+UBSan CLEAN; `sha256_edu` ve `ct_auth` valgrind 3.22.0 CLEAN.
- SHA-256("abc") FIPS 180-4 PASS; HMAC-SHA256 RFC 4231 TC2 PASS; `timing_measure -O2`:
  naive `16.56x` / ct `0.96x`.
### Notes
- `modules/M16.5.md` DOĞRULAMA KAYDI satırında `code/M16.5/*.c (7) + ct_util.c (1) = 8/8` yazılıdır;
  commit `962f78c` ve diskte `code/M16.5/` altında **8** `.c` dosyası bulunur.
- CVE referansları: CVE-2013-0169 (Lucky Thirteen), CVE-2023-46809 / RUSTSEC-2023-0071 (Marvin Attack),
  CWE-208 / CWE-14 (2026-07-21 web-doğrulandı). Commit `962f78c`.

## M-C23 v1.0 — 2026-07-14 — Modern C Sentezi (RESMİ KAPANIŞ)
### Added
- `modules/M-C23.md` — C23 sentezi + **derleyici-destek matrisi** (ÇEKİRDEK/kapanış faz,
  [PLATFORM: nötr]). 23 modüle dağılmış [C23] notlarının birleştirilmesi. Kalp: Bolum 4 (özellik
  özellik) + Bolum 14 (matris = asıl teslim).
- `code/M-C23/` (8): version_probe, bool_nullptr, typeof_generic, attributes, ckdint_guard,
  overflow_naive (NAİF), constexpr_demo, bitint_demo.
- `solutions/M-C23/` (2): modern_c.h (kademeli C23 benimseme shim'i) + modern_c_demo.c.
### Verified
- **Both-pass (7 dosya):** gcc13.3+clang18.1 `-std=c2x` strict **PASS** (0 uyarı);
  ASan+UBSan **CLEAN**; valgrind (portable_modern, typeof_generic) **CLEAN**.
- **overflow_naive.c:** UBSan satır 17 signed-overflow **TRAP** (exit≠0), iki derleyicide.
- **MATRİS-IRAKSAMA (kasıtlı, tezin canlı kanıtı):** `constexpr_demo.c` → gcc **PASS** /
  clang **FAIL** (constexpr yok); `bitint_demo.c` → clang **PASS** / gcc **FAIL** (_BitInt yok).
  Hiçbir derleyici diğerinin üst-kümesi değil.
- **Çözüm shim:** `modern_c_demo.c` **4/4** kombinasyon (gcc/clang × c17/c2x) **PASS**+çalıştı.
- **Ölçülen gerçekler:** version_probe gcc → `__STDC_VERSION__ = 202000L` + `<stdckdint.h> YOK`;
  clang → `202311L` + `<stdckdint.h> VAR`.
### Web-Doğrulandı
- C23 `__STDC_VERSION__ = 202311L` (Wikipedia); GCC14 (_BitInt/`<stdckdint.h>`/`-std=c23`);
  GCC15 (C23 varsayılan + `#embed`); Clang19 `#embed` (Phoronix, Haz 2024) — cppreference/
  gcc.gnu.org/Wikipedia/Phoronix.
### Notes
- `memset_explicit` bu toolchain'de (C23-final değil) header'da yok → **DOĞRULANMADI —
  kavramsal** (Bolum 8.1). `#embed` gcc13/clang18'de yok → `__has_embed` dürüstçe "YOK" raporladı.
- Assembly Bolum 9 kavramsal (constexpr/ckd_mul codegen gcc13 header-yokluğu). Commit `4d25eba`.

## M20 v1.0 — 2026-07-14 — Kariyer Roadmap
### Added
- `modules/M20.md` — Müfredattan sektöre köprü (KARİYER/PROJE faz, Tier 8,
  [PLATFORM: nötr]). Strateji+referans ağırlıklı; kod minimal.
- `code/M20/` (1): mem_safety_bridge.c — elle C disiplini vs otomatik bellek-güvenliği.
### Verified
- **mem_safety_bridge.c:** safe C (free+NULL, M05/M07) → clang strict **PASS**,
  default EXIT 0, valgrind **0 error**. Naif UAF → gcc13 `-Wuse-after-free`
  **derlemede** işaretler (M05 dangling_wild paterni; clang işaretlemez) + **ASan
  runtime heap-use-after-free READ size 1** yakaladı. (Dürüst: UAF okuma
  enstrümante kodda `p[0]` olmalı; printf-içi libc okuması ASan'a görünmez —
  üretimde düzeltildi, M17.1 Bolum 7.)
- **Bolum 3/Bolum 4/Bolum 10 WEB-DOĞRULANDI:** Beyaz Saray **ONCD "Back to the Building Blocks"**
  (26 Şubat 2024, memory-safe dil çağrısı); **~%70 CVE bellek-güvenliği**
  (Microsoft MSRC 2006–2018 / Google Chromium; MS'te sonradan ~%50); CISA/NSA
  memory-safe roadmaps; **Rust Linux 6.1'e girdi** (Aralık 2022, ~12.5k satır,
  kernel'in 2. resmi dili).
### Notes
- İçerik: C nerede yaşıyor, bellek-güvenliği çağı, C↔Rust/Zig köprüsü (borrow
  checker = M05/M07/M16 disiplini compile-time), iş segmentleri, açık-kaynak
  katkı iş akışı, portföy haritası (4 capstone), "senior" checklist.
- **Rust/Zig muadili DOĞRULANMADI — kavramsal** (rustc/zig ortamda YOK; dil
  gerçekleri web-doğrulandı). Bolum 8/Bolum 9 uygulanmaz (gerekçeli). Commit `7da0a01`.

## M19.4 v1.0 — 2026-07-14 — Capstone: Concurrent epoll HTTP/1.1 Server (`ehttp`)
### Added
- `modules/M19.4.md` — M19'un son capstone'u (UZMANLIK/PROJE, Tier 8,
  [PLATFORM: Linux/epoll]). **🌐 M19 CAPSTONE SUITE'İ KAPATIR.** M15.2+M15.1+
  M12.4+M13.2 sentezi. Ana içgörü: yüksek eşzamanlılık = thread değil,
  non-blocking + epoll readiness + per-conn state machine (C10K).
- `code/M19.4/` (8): http.h/.c (incremental parser + response builder, saf/
  unit-testlenir), conn.h/.c (per-conn state + non-blocking rw, EAGAIN=0),
  server.c (epoll loop + routing + keep-alive + deadline + graceful shutdown),
  test_http.c + ctest.h, test_server.sh (gerçek curl), Makefile (`make ci`).
- `solutions/M19.4/` (1): slowloris_test.sh (Sv4 — deadline savunma kanıtı).
### Verified
- Strict **gcc13.3 + clang18.1 PASS**, 0 uyarı. test_http **23 passed** (8 test).
- **GERÇEK curl 8.5.0 interop:** 200(/hello)/404(/nope)/405(DELETE)/HEAD-0-body/
  keep-alive-2reqs(tek bağlantı)/5-paralel-200/graceful-shutdown. test_server.sh
  **8 passed, 0 failed**. Sv4 slowloris: normal 200 served, slow client dropped.
- `make ci` **"CI PASSED"**; ASan **canlı server akışı** (curl trafiği + graceful
  shutdown leak-check) + valgrind parser **CLEAN**.
- **Bolum 8 web-doğrulandı (M15/M12.4 çapaları):** slowloris **CVE-2007-6750** (Apache);
  request smuggling **CVE-2025-55315** (Kestrel, CWE-444). AS-safe self-pipe
  shutdown = CVE-2024-6387 disiplini (M13.2).
### Notes
- **🔴 ÇALIŞTIRMA TESTİNDE KRİTİK BUG YAKALANDI:** `struct conn pool[1024]`
  **stack'te ~16.8MB** (2×8KB buffer×1024) → 8MB stack aşımı → **başlangıçta
  SIGSEGV** (GCC stack-clash probe asm'inde manifest). **Derleme+sanitizer
  GÖRMEDİ, ÇALIŞTIRMA yakaladı** → havuz **heap'e** (`calloc`+`free`) taşındı.
- Assembly N/A (epoll syscall-yoğun; Bolum 7 stack-probe hariç). Commit `cf0e2e8`.

## M19.3b v1.0 — 2026-07-14 — Capstone: Custom Shell (`msh`) — Job Control, Signals, Background
### Added
- `modules/M19.3b.md` — Custom shell'in job-control yarısı (UZMANLIK/PROJE, Tier 8,
  [PLATFORM: POSIX]). **🐚 M19.3 (a+b) shell TAM.** M13.2+M13.1+M19.3a sentezi.
  Ana içgörü: her pipeline = bir process group = bir JOB.
- `code/M19.3/` yeni: jobs.h/.c (jobs tablosu: id/pgid/state, add/find/current/reap),
  signals.h/.c (shell IGNORE job-control sinyalleri + AS-safe SIGCHLD flag + child
  SIG_DFL), jobctl_demo.c (tty'siz SIGSTOP/SIGCONT/waitpid mekaniği), test_jobs.c.
  exec.c/builtins.c/shell.c genişletildi (setpgid/tcsetpgrp/fg/bg/reaper).
- `solutions/M19.3b/` (1): jobs_demo.sh (Sv4 — batch job control uçtan uca).
### Verified
- Strict **gcc13.3 + clang18.1 PASS**, 0 uyarı (WIFCONTINUED `_POSIX_C_SOURCE
  200809L` sorunsuz).
- **test_jobs 14/14**; **jobctl_demo** STOPPED(sig19)→SIGCONT→CONTINUED→EXITED(0)
  EXIT 0; **test_parser 27/27** (regresyon yok); **shell entegrasyon 11/11**
  (+bg-jobs-running +bg-reaped-done). `make ci` **"CI PASSED"**.
- ASan/UBSan test_jobs+msh(batch job akışı)+jobctl_demo **CLEAN**; valgrind
  test_jobs **0 lost, 0 errors**. Sv4 jobs_demo.sh EXIT 0.
- **Bolum 8 web-doğrulandı (M13.2 çapası): CVE-2024-6387 "regreSSHion"** — AS-unsafe
  SIGALRM handler (syslog→malloc) yarışı → unauth RCE. msh SIGCHLD handler AS-safe
  (sadece flag).
### Notes
- ⚠️ tty gerçeği: tcsetpgrp/Ctrl-Z(SIGTSTP)/canlı fg/bg tty ister →
  **DOĞRULANMADI-kavramsal** (isatty-guard'lı); bg/jobs/reap/stop-cont batch'te TAM.
- setpgid parent+child (yarış-güvenli). -fanalyzer FALSE-POSITIVE fd-leak (M19.3a
  devam, -Werror’suz). Assembly N/A. Commit `5293f0f`.

## M19.3a v1.0 — 2026-07-14 — Capstone: Custom Shell (`msh`) — Parser/Pipeline/Redirection/Builtins
### Added
- `modules/M19.3a.md` — Üçüncü capstone (UZMANLIK/PROJE, Tier 8, [PLATFORM: POSIX]).
  **M19 shell İKİYE BÖLÜNDÜ (M11.4a/b paterni): M19.3a parser/exec, M19.3b job
  control.** M13.1+M09+M12.4+M19.1 sentezi. Ana içgörü: shell = parser +
  fork/exec/wait + fd tablosu orkestrasyonu.
- `code/M19.3/` (10): shell.c (REPL), parser.c/.h (tokenize→pipeline, arena-backed),
  exec.c/.h (fork zinciri + pipe wiring + dup2 redir), builtins.c/.h (cd/pwd/exit
  parent'ta), test_parser.c + ctest.h, test_shell.sh, Makefile (`make ci`), README.md.
- `solutions/M19.3a/` (1): msh_demo.sh (Sv4 — tek batch oturumda tüm özellikler).
### Verified
- Strict **gcc13.3 + clang18.1 PASS**, 0 uyarı (shell/parser/exec/builtins/arena/test).
- Parser unit **27 passed, 0 failed**. Shell entegrasyon **9 passed, 0 failed**
  (echo/pipe2/pipe3/redir-io/append/cd-pwd/exit-code/builtin-exit/notfound).
- `make ci` verify→test→asan→analyze **"CI PASSED"** exit 0. ASan/UBSan test+msh
  CLEAN; valgrind parser **0 lost, 0 errors**. Sv4 msh_demo.sh EXIT 0.
- **Bolum 8 web-doğrulandı: Shellshock CVE-2014-6271** (Bash function-parsing RCE;
  feature=attack-surface dersi). msh `execvp`-literal → `system()` injection
  sınıfından yapısal kaçınır (CWE-78, M13.1 dersi).
- **DÜRÜST (M17.2 köprü):** `-fanalyzer` background yolunda **FALSE-POSITIVE**
  fd-leak uyarısı (`prev_read` son aşamada -1; valgrind/ASan temiz doğruladı);
  analyze -Werror'suz → CI kırılmaz.
### Notes
- ⚠️ tty gerçeği: pipeline/redir/builtin/exit-code batch'te TAM doğrulandı; tam
  job control (fg/bg/Ctrl-Z/tcsetpgrp) tty ister → M19.3b'de flagged.
- DÜZELTME: ilk turda test_shell pipe3 + msh_demo M19.3a'nın desteklemediği
  tırnağa dayanıyordu → tırnaksız `seq` ile düzeltildi; kod TAM temizdi.
- Assembly N/A (içerik process/fd orkestrasyonu). Commit `c6f74c7`.

## M19.2 v1.0 — 2026-07-14 — Capstone: Heap Exploit-Lab + Mitigation
### Added
- `modules/M19.2.md` — İkinci capstone (UZMANLIK/PROJE, Tier 8, [PLATFORM: Linux
  x86-64]). **⚠️ Etik çerçeve:** yerel+kontrollü+crash-safe+
  **benign** (write primitive kendi `secret_target`, shellcode YOK). **Ana tez:
  allocator tasarım kararları = güvenlik kararları.** M16.2/M16.4 saldırı-savunmasını
  **kendi memkit'imiz (M19.1)** üzerinde uygular.
- `code/exploit-lab/M19.2/` (7): hardened_pool.h/.c (safe-linking pool),
  pool_poison.c (naif saldırı), pool_poison_defended.c (safe-linking savunması),
  guard_detects.c (memkit guard tespit), arena_reset_uaf.c (reset-UAF),
  harden_report.sh (mini-proje harness).
- `solutions/M19.2/` (1): guard_pages.c (Sv4 — donanım guard-page, mmap PROT_NONE
  + sigaction/siglongjmp; M07.2+M13.2+M16.4).
### Verified
- Production strict **gcc13.3 + clang18.1 PASS** (hardened_pool.c, guard_pages.c).
- **pool_poison (naif memkit pool):** EXIT 0 — **POISON SUCCEEDED**,
  secret="PWNED-BY-POISON". **safe-linking savunması:** EXIT 0 — **POISON BROKEN**,
  secret="UNTOUCHED-SECRET".
- **DÜRÜST KİLİT BULGU:** aynı poison `-fsanitize=address` ile **YİNE SUCCEEDED,
  ASan hatası YOK** → custom allocator ASan'ı kör eder (backing tek canlı bölge).
- **DÜRÜST TEZ:** doğrulayan-free poisoning'i DURDURMAZ (free-doğrulama ≠ link
  bütünlüğü) → gerekli ama YETERSİZ; çözüm safe-linking.
- **guard_detects:** default EXIT 0 clean; overflow/double/uaf → **EXIT 134 abort**
  (canary/magic). **guard_pages (Sv4):** EXIT 0 — in-bounds OK, sınır-ötesi
  **SIGSEGV yakalandı+kurtarıldı**. arena_reset_uaf stale=0x41414141 (+ARENA_POISON).
- valgrind defended pool **0 errors, 0 leaks**. Gerçek -O2 asm: `xor_link`
  safe-linking `shr r9,12; xor rax,r9` (glibc PROTECT_PTR, M16.2 birebir).
- **Bolum 8 web-doğrulandı (M16.2 çapaları):** **CVE-2023-4911 "Looney Tunables"** +
  safe-linking (glibc 2.32). free-list-poisoning CVE↔teknik **isimsiz**
  (anti-halüsinasyon: doğrulanmamış CVE atfı yok).
### Notes
- Lab UAF-write dosyaları `-Werror`'suz derlenir (kasıtlı zafiyet, M16.2 paterni).
- Defense-in-depth: safe-linking(link) + canary(overflow/UAF) + guard-page(sınır);
  hiçbir tek katman yeterli değil (M16.4 tezi).
- Commit `6a251b1`.

## M19.1 v1.0 — 2026-07-13 — Capstone: Custom Allocator Suite (`memkit`)
### Added
- `modules/M19.1.md` — İlk capstone (UZMANLIK/PROJE, Tier 8, [PLATFORM: hosted C17]).
  **M07.1+M07.2+M16.2+M18 sentezi.** TIER 8 açılışı. Seçilen 4 capstone projesi:
  allocator + heap exploit-lab + custom shell + epoll HTTP server.
- `code/M19.1/` (12): **arena**.h/.c (bump + mark/rewind + calloc + introspection),
  **pool**.h/.c (fixed-block intrusive free-list + **doğrulayan free**: yabancı/hizasız
  pointer reddi), **guard**.h/.c (M16.2 hardened→modül: `[magic|size|canary][data][trailer]`),
  test_memkit.c + ctest.h (xUnit), demo.c, bench.c, Makefile (`make ci`), README.md
  (spec+mimari+threat model).
- `solutions/M19.1/` (1): arena_str.c (arena-tabanlı string builder, Sv4).
### Verified
- Strict **14/14 dosya gcc13.3 + clang18.1 PASS** (0 uyarı, /tmp kopyası kaynak temiz).
- `make test` **30 passed 0 failed** exit0 (arena align/exhaustion/mark-rewind/calloc-overflow;
  pool counts/exhaustion/foreign-reject; guard use/array-overflow). demo peak=56/rewind=16,
  pool sum=10 recycled=8/8, guard freed clean. Sv4 arena_str "memkit-arena-string-builder"
  111B **0 malloc**, reset used=0.
- **bench 5M ops, 32B blok:** malloc/free 0.031s vs **arena 0.008s (3.70x)** vs
  **pool 0.011s (2.92x)** — iş-yüküne-özgü kazanç.
- ASan+UBSan (test+demo) CLEAN; valgrind memcheck (test+demo) **0 lost, 0 errors**.
- **Gerçek -O2 asm:** arena_alloc hizalama `lea; neg; and` (dalsız, `~(align-1)==-align`).
- **Bolum 8 web-doğrulandı (M16.2 çapası):** allocator/loader metadata bozulması =
  **CVE-2023-4911 "Looney Tunables"** (glibc ld.so tunables heap-overflow→root). pool
  free-list = tcache-poisoning şekli → safe-linking savunma; guard ≠ ASan/hardened_malloc.
### Notes
- guard `abort` yolları default run'da tetiklenmez (env/ayrı sürücü) → default temiz.
- M19.2 köprüsü: `memkit` artık hem hedef hem naif-vs-hardened karşılaştırma.
- Commit `253660b`.

## M18 v1.0 — 2026-07-13 — Build, Testing & CI/CD
### Added
- `modules/M18.md` — Build/test/otomasyon araç ustalığı (ÇEKİRDEK, Tier 7,
  [PLATFORM: Linux/POSIX; CI bulut]). **M01 starter-kit olgunlaştı; M17 araçları
  `make ci` kapısında birleşti.** Ana içgörü: **CI sihir değil, script'tir** —
  `make ci` yerelde ne yaparsa CI sunucusu aynısını yapar.
- `code/M18/` (8): strutil.h/.c (SUT), ctest.h (handrolled xUnit), test_strutil.c,
  Makefile (incremental + auto-dep + `make ci`), CMakeLists.txt / meson.build /
  ci.yml (kavramsal — kurulu değil).
- `solutions/M18/` (2): coverage_gate.sh (eşik kapısı) + README.md (mini-proje:
  release-ready strutil, semver + release checklist).
### Verified
- make/gcc13.3/clang18.1/gcov13.3/git doğrudan koşum. Incremental (header→recompile,
  test→no-recompile), `make test` 14 passed exit0, `-DSHOW_FAIL` exit1, `make ci`
  (+CC=clang matrix) "CI PASSED", `make coverage` %100, coverage_gate PASS, git tag
  v1.0.0. make clean temiz.
- **Anti-halüsinasyon:** kurulu DEĞİL (çıktı iddia edilmedi) → CMake/Meson/Ninja/
  CMocka/Unity/Check/lcov/gcovr/act/cross; kavramsal artefakt + muadil (make/ctest.h/
  gcov/local-ci). pip install meson PEP668 blok. Üretimde çözülen: gcov `.gcno` isim
  uyumsuzluğu (Bolum 4.4), `CC ?=` built-in cc tuzağı (Bolum 7.1).
- **Bolum 8 web-doğrulandı:** xz-utils backdoor **CVE-2024-3094** (CVSS 10.0, build-sistemi
  M4 makro tarball'da/git'te yok, sshd RSA_public_decrypt hijack, ~2yıl sosyal
  mühendislik; thesamesam/Qualys/OpenSSF).

## M17.2 v1.0 — 2026-07-13 — Profiling, Statik Analiz & Fuzzing
### Added
- `modules/M17.2.md` — Kalite/başarım araç ustalığı (ÇEKİRDEK, Tier 7,
  [PLATFORM: Linux]). **🔧 M17 (M17.1 dinamik + M17.2 statik/profiling) BÜTÜNÜYLE
  TAMAM.** Tez: bug'ı **çalıştırmadan** (statik) / **otomatik girdiyle** (fuzzing)
  bul + **nerede yavaş** (profiling) ölç. Üç eksen + coverage; Bolum 5 = gerçek araç
  oturumları.
- `code/M17.2/` (5): cache_profile (cachegrind), hotpath (callgrind/gprof),
  analyzer_leak (`-fanalyzer`), fuzz_target (libFuzzer, ★), coverage_demo (gcov).
- `solutions/M17.2/` (3): qg_target.c + quality_gate.sh (mini-proje: statik→fuzz→
  fix kalite kapısı) + fuzz_harness.c (Sv4: güven-fuzzing, robustluk kanıtı).
### Verified
- gcc 13.3 + clang 18.1 strict PASS (7/7). cachegrind row %6.2 vs col %52.9 D1
  miss (8.5×, M06 köprü); callgrind slow_path %98.23 (Amdahl); `-fanalyzer` leak
  CWE-401 çalıştırmadan; libFuzzer #2 cov:2 → heap-buffer-overflow READ +
  reproducer; gcov %92.31 + `#####`; quality_gate static→fuzz→FIXED-clean;
  fuzz_harness 500k run crash-yok.
- **Anti-halüsinasyon:** **KRİTİK DÜZELTME** — fuzz_target/qg_target ilk sürüm
  10M/2M run **crash bulamadı** (`cov:1`) çünkü `LLVMFuzzerTestOneInput` hedef
  dönüşünü kullanmadı → OOB kodu **ölü-kod elendi** (M16.4 fortify / M17.1
  heisenbug ailesi); `volatile g_sink` ile düzeltildi → `cov:2` → crash. Bolum 7.6 ders.
  `-fanalyzer` qg bug'ını kaçırdı (false negative, dinamik gerekli).
  **Kurulu değil** (çıktı iddia edilmedi): perf/flamegraph/clang-tidy/cppcheck/
  CodeQL/AFL++/lcov → muadille (callgrind/`-fanalyzer`/libFuzzer/gcov). gprof WSL2
  timer sınırı. libFuzzer symbolizer WSL2 hang → `ASAN_OPTIONS=symbolize=0`.
- **Bolum 8 web-doğrulandı:** OSS-Fuzz 13.000+ zafiyet/50.000 bug (1000 proje);
  CVE-2022-3602/3786 (OpenSSL SpookySSL punycode); CVE-2024-9143 (OpenSSL OOB, AI
  OSS-Fuzz).

## M17.1 v1.0 — 2026-07-13 — Dinamik Debugging & Analiz: GDB, Core Dump, Sanitizer'lar, Valgrind
### Added
- `modules/M17.1.md` — Dinamik hata-avı araç ustalığı (ÇEKİRDEK, **Tier 7 AÇILIŞ**,
  [PLATFORM: Linux/POSIX]). M17 ikiye bölündü: **M17.1 dinamik debugging** / M17.2
  profiling+statik+fuzzing. Debugging yasası: **gözlem > tahmin** (hipotez-test).
  Üç araç ailesi (gdb/sanitizer/valgrind) + **maliyet sırası** (en ucuz araç önce).
  Bolum 5 "kod yürüyüşü" yerine **gerçek araç oturumu transcript'leri**.
- `code/M17.1/` (9): segfault_hunt (gdb bt+core), watchpoint_demo (HW watchpoint),
  conditional_bp (break-if), asan/tsan/ubsan/msan/valgrind_demo (sanitizer suite),
  heisenbug (UB + gözlem etkisi).
- `solutions/M17.1/` (3): debug_workflow.c + hunt.gdb (mini-proje: cost-order hunt +
  batch gdb script) + ptrace_mini.c (Sv4: fork+PTRACE_TRACEME tracer, strace çekirdeği).
### Verified
- gcc 13.3 + clang 18.1 strict PASS (production dosyalar). gdb 15.1 oturumları:
  SIGSEGV bt+core (generate-core-file WSL2 workaround), HW watchpoint 100→7,
  conditional-bp i==5 divisor=0→SIGFPE. Sanitizer: ASan heap-buffer-overflow+alloc
  stack, UBSan signed-overflow, TSan data race (setarch -R), MSan uninitialized,
  valgrind leak+uninit. ptrace_mini 219 syscall-stop.
- **Anti-halüsinasyon / dürüst düzeltmeler:** (1) heisenbug -O0/-O2 çıktı **AYNI**
  çıktı, gdb `acc` görünür (`<optimized out>` DEĞİL) → metin gerçeğe düzeltildi
  (UB iyi huylu göründü ama garantisiz; güvenilir sinyal = derleyici uyarısı).
  (2) mini-proje ASan'da Ubuntu default FORTIFY ASan'ı ön-aldı (M16.4 tekrarı);
  `-U_FORTIFY_SOURCE` ile temiz ASan. (3) conditional_bp `-Wunused-but-set` fix.
- **Bolum 8 web-doğrulandı:** core dump sır sızıntısı **CVE-2025-5054 (Apport)** +
  **CVE-2025-4598 (systemd-coredump)** — SUID unix_chkpwd core → /etc/shadow hash
  (Qualys TRU 2025); mitig `suid_dumpable=0`. ptrace anti-debug + Yama ptrace_scope.

## M16.4 v1.0 — 2026-07-13 — Savunma: Mitigation Derinlik, Bypass Sınırları ve Sandbox
### Added
- `modules/M16.4.md` — Savunma sistematizasyonu (UZMANLIK, Tier 6, [PLATFORM: Linux
  x86-64, glibc 2.39, kernel 6.6]). **🎓 M16 KAPANDI (stack→heap→code-reuse→savunma).
  🎓 TIER 6 (Siber Güvenlik Derinliği) KAPANDI.** Ana mesaj: hiçbir tek mitigation
  yeterli değil → defense-in-depth (katmanların ÇARPIMI). Exploit zinciri → kıran
  mitigation eşleşmesi; forward/backward/data/containment taksonomisi.
- **ETİK ÇERÇEVE Bolum 12:** tüm kod yerel+kontrollü+crash-safe+BENIGN; `code/exploit-lab/M16.4/`
  + `solutions/M16.4/`; izole ortam çerçevesi; weaponize YOK.
- `code/exploit-lab/M16.4/` (9 .c + checksec.sh): canary_mechanics (fs:0x28 asm),
  relro_demo (partial vs full readelf), fortify_demo (off/=2/=3 runtime), aslr_demo
  (PIE 3-run baz), nx_demo (W^X + JIT), cet_demo (endbr64 + GNU property),
  seccomp_demo (SIGSYS), namespace_demo (netns izolasyon), mitigation_off_naive
  (NAİF baseline), checksec.sh (readelf tabanlı denetim).
- `solutions/M16.4/` (3): harden_target.c + harden_contract.sh (mini-proje: aynı
  zafiyet 5 sertleştirme 5 sonuç — VULN segv / +CANARY / +FORTIFY / +RELRO/PIE/CET /
  SAFE exit0) + sandbox_runner.c (Sv4: seccomp allow-list runner).
### Verified
- gcc 13.3 + clang 18.1 strict PASS. canary asm `mov rax,fs:40` + `__stack_chk_fail@PLT`;
  RELRO partial/full BIND_NOW farkı (**Ubuntu 24.04 default=full**); FORTIFY off n=16
  sessiz vs F2/F3 abort 134 (`__memcpy_chk` emit); ASLR 3-run 3 baz; NX W^X signal 11 +
  JIT 42; CET 11× endbr64 + `IBT,SHSTK` property; seccomp getpid→SIGSYS 31; namespace
  7→1 iface; harden_contract matris 5 sonuç; sandbox bad→SIGSYS.
- **Anti-halüsinasyon:** CET Shadow Stack **runtime DOĞRULANMADI** (WSL2 auxv'de SHSTK
  yok, HW yok) — endbr64+property gerçek, canlı fault gösterilemedi (açık etiket).
  Bolum 8 bypass'lar kavramsal (exploit yok); spesifik CVE↔bypass-teknik bağı doğrulanamadı→
  numara verilmedi. Web-doğrulandı: CET sürümleri (IBT 5.18/SHSTK 6.4 kernel.org+
  Phoronix), FORTIFY_SOURCE=3 (glibc 2.34+/gcc 12+, Red Hat).
- **Dürüst düzeltme:** ilk fortify_demo `dst`'i okumuyordu → dead-store elimination
  `memcpy`'yi sildi → abort gelmedi (test sırasında yakalandı) → `printf("%s",dst)` ile canlı
  yapıldı, `__memcpy_chk` emit oldu ve abort geldi.

## M16.3 v1.0 — 2026-07-03 — Code Reuse: ret2win, ROP Zinciri, ret2plt/ret2libc
### Added
- `modules/M16.3.md` — Code-reuse exploitation (UZMANLIK, Tier 6, [PLATFORM: Linux
  x86-64, System V ABI]). **Ana mesaj: NX shellcode'u öldürünce saldırgan kod enjekte
  etmez, var olanı yeniden kullanır.** Çalışan ama BENIGN exploit'ler.
- **ETİK ÇERÇEVE Bolum 12 (en sıkı):** hijack programın kendi win()/print_secret()/benign
  puts'una; shell YOK (`system("/bin/sh")` sadece kavramsal); NX AÇIK kalır (ROP'un
  sebebi); `code/exploit-lab/M16.3/`; yalnızca izole lab ortamında incelenir.
- `code/exploit-lab/M16.3/` (6 + 3 .py + .sh): ret2win.c (dönüş→win()), rop_chain.c +
  gadget.S (planted `pop rdi;ret`=5f c3 → print_secret(0xdeadbeef) çok-gadget zinciri),
  ret2plt.c (import'lu puts@plt yeniden kullan), ret2win/rop_chain/ret2plt_exploit.py
  (payload sürücüleri, nm/objdump'tan adres okur, setarch -R), gadget_hunt.sh (objdump
  gadget avı).
- `solutions/M16.3/` (3): harden_target.c + harden_rop.sh (mini-proje, aynı payload 4
  sonuç: VULN hijack / CANARY "stack smashing detected" / HARDENED FORTIFY "buffer
  overflow detected" / FIXED bounded temiz) + leak_note.c (Sv4, ASLR base randomizasyon).
### Verified
- gcc 13.3 + clang 18.1 PASS. 3 exploit deterministik+benign (exit 0, doğru çıktı).
  Naif lab -w (kasıtlı zafiyet, NX RW korundu); leak_note.c PRODUCTION tam strict
  gcc+clang. Mini-proje 4 sonuç (0/134/134/0) + checksec matrisi. İzolasyon ilkesi
  uygulandı. Assembly: vuln() offset 88 (`[rbp-0x50]`+8), gadget 5f c3.
- **Bolum 8 web-doğrulandı:** Solar Designer 1997 ret2libc (Bugtraq), Hovav Shacham 2007
  "Geometry of Innocent Flesh on the Bone" CCS (ROP formalizasyonu), Intel CET Shadow
  Stack (Linux 6.4) + IBT/endbr64 (Linux 5.18). Belirli CVE↔ROP-teknik bağı
  doğrulanamadığı için uydurulmadı (anti-halüsinasyon).

## M16.2 v1.0 — 2026-07-02 — Heap: Overflow, UAF, Double-Free, tcache Poisoning
### Added
- `modules/M16.2.md` — Heap exploitation (UZMANLIK, Tier 6, [PLATFORM: Linux x86-64,
  glibc 2.39]). **Ana mesaj: modern glibc (2.29 tcache-key, 2.32 safe-linking) naif heap
  tekniklerini kırar** — her primitif gerçek çıktıyla abort ediyor.
- **ETİK ÇERÇEVE Bolum 12:** yerel+kontrollü+crash-safe+savunma; kod `code/exploit-lab/M16.2/`;
  İzole ortam çerçevesi; weaponize YOK (hijack programın kendi `pwned()`'ine).
- `code/exploit-lab/M16.2/` (7): chunk_anatomy.c (chunk header canlı: stride 32B,
  size 0x21, overhead 8B), heap_overflow.c (NAİF: ilk kurban komşu veri değil chunk
  metadata → free "double free or corruption" abort; ASan WRITE 41B), uaf_hijack.c
  (NAİF: tcache LIFO reclaim==obj → fonksiyon pointer ez → pwned() hijack; ASan UAF),
  double_free_key.c (NAİF: glibc 2.29 tcache-key → "double free detected in tcache 2"),
  tcache_poison.c (LAB: ham fd yazımı → glibc 2.32 safe-linking → "unaligned tcache
  chunk detected"; naif poison KIRILDI), int_overflow_chain.c (NAİF: 2^62+3 * 4 = 12
  wrapped → ASan overflow), safe_linking_demo.c (PROTECT_PTR (pos>>12)^ptr; asm shr+xor).
- `solutions/M16.2/` (2): hardened_alloc.c (mini-proje, exploit→patch: magic+size+canary+
  trailing canary tek malloc → 4 saldırıyı tespit, abort-on-corruption; default ASan+
  valgrind temiz) + safe_free.c (Sv4: FREE(p) free+NULL makro + safe_calloc checked-mul;
  gcc13 `<stdckdint.h>` yok → manuel guard).
### Verified
- 9/9 PASS gcc 13.3 + clang 18.1 (glibc 2.39). Production/çözüm 2/2 TAM strict +
  ASan/UBSan/valgrind CLEAN. Naif 7/7 derlendi (`-Wno-use-after-free`/`-Wno-maybe-uninitialized`
  kasıtlı, M07.1/M05 paterni). Tüm çıktı/asm iddiaları gerçek çalıştırma ham çıktısından.
- **CVE (web-doğrulandı):** CVE-2023-4911 Looney Tunables (glibc ld.so heap BOF→root,
  CVSS 7.8), CVE-2021-3156 Baron Samedit (sudo, M07.1 köprü), CVE-2025-49844 RediShell
  (Redis UAF→RCE, CVSS 10.0, ilk kritik Redis CVE), CVE-2026-45447 (OpenSSL PKCS7 UAF→RCE,
  CVSS 9.8); tcache-key(2.29)/safe-linking(2.32) sürüm atıfları doğrulandı.

## M16.1 v1.0 — 2026-06-29 — 🛡️ TIER 6 AÇILDI (commit `e583901`) — Stack: Overflow, Format String, Canary
### Added
- `modules/M16.1.md` — Stack: Buffer Overflow, Format String, Stack Canary (UZMANLIK, Tier 6 AÇILIŞ,
  [PLATFORM: Linux x86-64]). M16 dörde bölündü: M16.1 stack, M16.2 heap, M16.3 ROP, M16.4 savunma.
- **ETİK ÇERÇEVE Bolum 12:** tüm gösterimler yerel+kontrollü+crash-safe+savunma-amaçlı; kod
  `code/exploit-lab/M16.1/` altında; yalnızca izole lab ortamında incelenmeli;
  weaponize/uzak exploit YOK (hijack programın kendi secret()'ine, shellcode yok).
- `code/exploit-lab/M16.1/` (7): stack_layout.c (gdb frame anatomisi), overflow_anatomy.c (NAİF:
  flag flip 0x41414141 → yanlış parolayla ACCESS GRANTED), ptr_hijack.c (fonksiyon pointer ez →
  secret() hijack), canary_defense.c (stack-protector → abort 134), format_read.c (NAİF: %p stack
  leak), format_write.c (%n yazma primitifi), checksec_demo.c (readelf mitigation matrisi).
- `solutions/M16.1/` (2): patch_safe.c (exploit→patch: bounded snprintf + over-length reddi +
  hardening flags, mini-proje) + format_fixed.c (Sv4: printf("%s",user) tek-karakter fix).
### Verified
- production+çözüm 5/5 strict gcc+clang; NAİF 4/4 (-fno-stack-protector, -Werror yok kasıtlı).
- overflow_anatomy authenticated=1094795585 + ASan stack-buffer-overflow; ptr_hijack secret() hijack;
  canary *** stack smashing detected *** exit 134; format_read stack leak + -Wformat-security REJECT;
  format_write %n=5; checksec VULN(canary OFF) vs HARDENED(canary+FORTIFY+RELRO+PIE). ASan 4/4 CLEAN.
- gdb prologue push rbp/sub rsp/leave/ret. ⚠️ Etik çerçeve: yalnızca yerel/kontrollü lab.
### Security (Bolum 8 — modülün omurgası)
- Morris Worm 1988 (fingerd gets 536B → execve, ~6000 sistem); **CVE-2025-32756** (Fortinet unauth
  HTTP stack BOF → root RCE, in-wild); **CVE-2026-9632** (UTT strcpy, overflow_anatomy ile birebir);
  **CVE-2025-20352** (Cisco IOS SNMP). Hepsi web-doğrulandı. Format-string: sınıf anatomisi (CWE-134).
- **🛡️ TIER 6 (SİBER GÜVENLİK DERİNLİĞİ) AÇILDI.**

## M15.2 v1.0 — 2026-06-28 — 🎓 TIER 5 KAPANDI (commit `e93e3f5`) — Non-blocking I/O, epoll, HTTP/1.1
### Added
- `modules/M15.2.md` — Non-blocking I/O, Multiplexing ve HTTP/1.1 (ÇEKİRDEK, Tier 5 KAPANIŞI,
  [PLATFORM: Linux/POSIX; epoll Linux-özgü]). M15 = M15.1 socket/blocking + M15.2 epoll/HTTP.
- `code/M15.2/` (7): nonblocking.c (O_NONBLOCK/EAGAIN), level_vs_edge.c (LT 3 / ET 1 ölçüm),
  poll_echo.c (poll multiplexing), epoll_echo.c (FAST 0.02s/SLOW 0.30s, head-of-line yok),
  self_pipe_epoll.c (sinyal→epoll, M13.2 kapanışı), http_server.c (HTTP/1.1 parse+200, curl-doğrulandı),
  timeout_defense.c (per-conn deadline, slowloris guard served=1/dropped=1).
- `solutions/M15.2/` (2): epoll_http.c (eşzamanlı epoll HTTP/1.1 server, per-conn state+deadline,
  curl-testable, mini-proje) + reactor.c (Sv4: fd→callback dispatch tablosu, libevent yapısı).
### Verified
- 9/9 strict gcc+clang PASS; GERÇEK loopback + **GERÇEK curl 8.5.0 HTTP interop** (exit 0);
  ASan/UBSan 9/9 CLEAN; valgrind 3/3 CLEAN (--trace-children). Assembly N/A (epoll syscall-yoğun).
- Bolum 7 CANLI: http_server/epoll_http child fork+buffered-stdio (M13.1) → `fflush(stdout)` fork öncesi
  + child `_exit` öncesi (banner çiftlenmesi/çıktı kaybı düzeltildi).
### Security (Bolum 8)
- Slowloris epoll'da da geçerli → per-conn timeout (timeout_defense); CVE-2007-6750/CVE-2026-27630
  (M15.1 web-verified). Request smuggling CWE-444: CVE-2025-55315 (Kestrel CVSS 9.9)/CVE-2025-43859
  (h11)/CVE-2025-69225 (aiohttp) (M12.4 web-verified). Kaynak tükenme CWE-400/770.
- **🎓 TIER 5 (SİSTEM PROGRAMLAMA: M13 process+signal, M14 concurrency, M15 network) BÜTÜNÜYLE KAPANDI.**

## M15.1 v1.0 — 2026-06-28 — Socket API, TCP/UDP ve Blocking Model (commit `e9596f1`, TIER 5 son modülü başladı)
### Added
- `modules/M15.1.md` — Socket API, TCP/UDP ve Blocking Model (ÇEKİRDEK, Tier 5, [PLATFORM: POSIX;
  Winsock notlandı]). M15 ikiye bölündü (M11.4a/b paterni): M15.1 socket/blocking, M15.2 epoll/HTTP.
- `code/M15.1/` (8): byte_order.c (htons/htonl + bswap asm), write_all.c (kısa rw + read_n/EINTR),
  tcp_echo.c (tam TCP yaşam döngüsü, fork self-test), udp_echo.c (bağlantısız datagram),
  getaddrinfo_demo.c (modern çözümleme), stream_boundaries.c (TCP mesaj-sınırsız: 9 byte COALESCED),
  connect_refused.c (ECONNREFUSED + SIGPIPE), blocking_naive.c (NAİF: head-of-line blocking).
- `solutions/M15.1/` (2): concurrent_server.c (thread-per-conn, head-of-line'ı çözer, mini-proje,
  M14.1 köprüsü) + line_proto.c (Sv4: newline framing, partial-read robust + max-line DoS guard).
### Verified
- 10/10 strict gcc+clang PASS; GERÇEK loopback ağ doğrulaması; ASan/UBSan 7/7 CLEAN; valgrind 3/3
  CLEAN (--trace-children). tcp_echo 127.0.0.1:45893 echo; stream_boundaries "AAABBBCCC" coalesced;
  blocking_naive SLOW+FAST 0.30s (head-of-line) vs concurrent_server FAST 0.02s/SLOW 0.30s.
- ASM: to_wire (htonl) -O2 = `mov eax,edi; bswap eax` (tek byte-swap, çağrı yok).
### Security (Bolum 8)
- Slowloris (blocking_naive ile birebir): **CVE-2007-6750** (Apache) + **CVE-2026-27630** (TinyWeb
  thread-exhaustion); SYN flood → SYN cookie (kavramsal); **CVE-2025-26466** (OpenSSH pre-auth ping
  flood DoS) web-doğrulandı. CWE-400/444/248.
- **TIER 5 son modülü M15 başladı (M15.1 ✓, M15.2 sıradaki → Tier 5 kapanışı).**

## M14.2 v1.0 — 2026-06-28 — M14 (EŞZAMANLILIK) BİTTİ (commit `59bbe16`) — Bellek Modeli + Atomics + Lock-Free
### Added
- `modules/M14.2.md` — Bellek Modeli, Atomics ve Lock-Free Temelleri (ÇEKİRDEK, Tier 5,
  [PLATFORM: ISO C11 stdatomic — POSIX değil]). M14 = M14.1 thread+kilit + M14.2 atomik+lock-free.
- `code/M14.2/` (8): atomic_counter.c (`_Atomic` → race_naive'in lock-free çözümü, exact 800000),
  atomic_asm.c (lock add/xadd asm), acq_rel.c (acquire-release publish, payload 42 stale değil),
  relaxed_counter.c (relaxed = atomik ama sırasız, saf sayaç), cas_loop.c (compare-exchange atomic
  max), spsc_ring.c (lock-free SPSC ring, sum 500000500000), aba_demo.c (ABA bug deterministik),
  false_sharing.c (alignas(64) → 3.90x gerçek ölçüm).
- `solutions/M14.2/` (2): treiber_stack.c (lock-free CAS stack, mini-proje, ABA-dürüst preallocated,
  sum 800020000) + spinlock.c (Sv4, atomic_flag test-and-set, 800000 exact).
### Verified
- 10/10 strict gcc+clang (-O2) PASS; TSan 7/7 CLEAN; valgrind 3/3 CLEAN; ASan/UBSan 3/3 CLEAN.
- ASM: inc_relaxed == inc_seqcst = `lock add QWORD PTR g[rip],1` (x86 aynı; M14.1 plain `add`
  LOCK YOK = atomik değil); store_rel = `mov` (x86 store doğal release).
- false_sharing GERÇEK: false 0.684s / padded 0.176s = 3.90x.
### Security (Bolum 8)
- bellek-sıra hatası = mimariye-bağlı sessiz bozulma (x86 geçer/ARM bozulur, CWE-362); ABA → UAF
  (CWE-416); M14.1 Bolum 8 Dirty COW (CVE-2016-5195) + CVE-2025-38352/38617 pekiştirme (web-doğrulandı).
- **M14 (M14.1 thread+kilit + M14.2 atomik+lock-free) BÜTÜNÜYLE TAMAMLANDI.**

## M14.1 v1.0 — 2026-06-28 — Threads ve Senkronizasyon (commit `845a5da`, TIER 5 sürüyor)
### Added
- `modules/M14.1.md` — Threads ve Senkronizasyon (ÇEKİRDEK, Tier 5, [PLATFORM: POSIX]).
  M14 ikiye bölündü (M11.4a/b paterni): M14.1 threads+senkronizasyon, M14.2 memory-model+atomics+lock-free.
- `code/M14.1/` (8): thread_basic.c (pthread_create/join, paylaşılan adres uzayı), race_naive.c
  (NAİF data race — 800000 beklenirken 236746, 563254 kayıp + TSan DATA RACE), mutex_fix.c (mutex
  → exact 800000, TSan 0 yarış), condvar.c (while-predicate, lost-wakeup yok), semaphore.c
  (sem_t sayaç, eşzamanlılık tavanı 3), rwlock.c (çok-okur/tek-yazar), deadlock_naive.c (ABBA
  → timeout exit 124), asm_probe.c (counter++ RMW: -O0 3-adım / -O2 tek add ama lock yok).
- `solutions/M14.1/` (2): prodcons.c (bounded-buffer producer/consumer, 1 mutex + 2 condvar,
  produced=consumed=checksum=3000, TSan temiz) + threadpool.c (fixed-size worker havuzu + task
  kuyruğu, 40 task/4 worker, M15 worker köprüsü).
### Verified
- 10/10 strict gcc+clang PASS; valgrind memcheck 7/7 CLEAN; TSan race_naive yarışı yakaladı,
  mutex_fix/prodcons/threadpool 0 yarış. ASM inc_plain -O0/-O2 gerçek.
- TSan ortam notu: WSL2'de "unexpected memory mapping" FATAL → `setarch $(uname -m) -R` (ASLR off).
- rwlock.c başta FAIL (pthread_rwlock_t feature-test) → `_POSIX_C_SOURCE 200809L`.
### Security (Bolum 8)
- data race → privesc: **CVE-2016-5195 Dirty COW** (COW race, kernel 2.6.22–4.8.2); TOCTOU:
  **CVE-2025-38352** (POSIX timer UAF, CISA KEV) + **CVE-2025-38617** (packet socket UAF race,
  6.16 fix); deadlock = DoS (CWE-833 → CWE-400). Hepsi web-doğrulandı.

## M13.2 v1.0 — 2026-06-14 — M13 (PROCESS+SIGNALS) BİTTİ (commit `b51ccae`)
### Added
- `modules/M13.2.md` — Signals ve Non-local Jumps (ÇEKİRDEK, Tier 5, [PLATFORM: POSIX]).
  M13 ikiye bölündü (M11.4a/b paterni): M13.1 process+syscall, M13.2 signals.
- `code/M13.2/` (8): signal_basic.c (flag deseni), eintr_restart.c (EINTR/SA_RESTART),
  sigchld_reaper.c (SIGCHLD reaping), async_safety.c (write AS-safe handler),
  sig_unsafe_naive.c (NAİF/güvenlik — printf/malloc handler'da), sigmask.c
  (mask/pending), setjmp_longjmp.c (non-local jump), setjmp_clobber_naive.c
  (NAİF/UB — clobber).
- `solutions/M13.2/` (2): graceful_shutdown.c (mini-proje — SIGTERM+SIGCHLD),
  self_pipe.c (Sv4 — self-pipe trick → select, M15 köprüsü).
- Doğrulama: strict 10/10 gcc+clang + ASan/UBSan 10/10 CLEAN + valgrind 0 leak.
  signal flag stop; **eintr SA_RESTART=0 errno=4 EINTR vs =1 resume**; sigchld
  3 reaped (no zombies); async_safety write-handler; sigmask **blocked→pending→
  deliver**; setjmp 42 recovered; **setjmp_clobber -O0 plain=99 vs -O2 plain=1
  (CLOBBER UB)** safe=99 (-Wclobbered gcc13 -O2 tetiklenmedi=sessiz); graceful
  3 reaped clean; self_pipe select woke.
- Bolum 8 ZİRVE: **async-signal-unsafe handler RACE → RCE** — **CVE-2024-6387
  "regreSSHion"** (OpenSSH SIGALRM→syslog, CVSS 8.1 unauth root RCE, CVE-2006-5051
  regresyonu) + CWE-364/479 web-doğrulandı; setjmp clobber bypass; signal DoS.
- async-signal-safety (write evet / printf-malloc-syslog HAYIR); flag deseni
  volatile sig_atomic_t; handler errno koru; sigaction (signal değil).
- Assembly N/A (sinyal async/kernel; syscall asm M13.1 Bolum 5.6).
- **M13 (M13.1 process+syscall + M13.2 signals) BÜTÜNÜYLE TAMAMLANDI.**

## M13.1 v1.0 — 2026-06-14 — TIER 5 (SİSTEM PROGRAMLAMA) AÇILIŞI (commit `94fb75c`)
### Added
- `modules/M13.1.md` — Process Modeli ve Syscall Mekaniği (ÇEKİRDEK, Tier 5,
  [PLATFORM: Linux/POSIX]). M13 ikiye bölündü (M11.4a/b paterni): M13.1
  process+syscall, M13.2 signals.
- `code/M13.1/` (9): syscall_raw.c (wrapper vs ham syscall + errno), fork_basic.c
  (iki-kez-dönüş), fork_exec_wait.c (program çalıştır), exit_status.c (status
  makroları), zombie_orphan_naive.c (NAİF/güvenlik — /proc state Z + reparent),
  env_args.c (argv/environ), creds.c (real vs effective uid), proc_inspect.c
  (/proc/self), asm_probe.c (syscall opcode).
- `solutions/M13.1/` (2): minish.c (mini-proje — minimal shell, M12.4 tokenize
  köprüsü), spawn.c (Sv4 — sağlam spawner, execvp shell-injection'sız).
- Doğrulama: strict 11/11 gcc+clang + ASan/UBSan 10/10 CLEAN + valgrind 0 leak.
  syscall wrapper==raw + errno=2; fork child ppid==parent; exec 'hello' status=0;
  exit 0/42/sig9; **zombie /proc state 'Z' → reap**; orphan reparent ppid=565;
  env argc/PATH/MYVAR=42; creds 1000; /proc Name/Pid/PPid/VmRSS; minish tam shell;
  spawn injection-arg literal.
- **Gerçek -O2 asm:** raw_getpid (inline-asm) → `mov eax, 39; syscall` (x86-64 ABI).
- Bolum 8: **command injection** system()/popen() (CWE-78: CVE-2025-55048 RCE,
  CVE-2025-64155 FortiSIEM) → execvp savunması; fork bomb (CWE-400); PATH/env
  hijack + setuid (CWE-271, sudo CVE-2021-3156) web-doğrulandı.
- **Bolum 7 canlı kanıt:** fork öncesi + child `_exit` öncesi `fflush(stdout)`
  (tamponlu-stdio fork tuzağı; ilk turda çıktı kayıp/çift → düzeltildi). strace
  ortamda yok → syscall mekaniği gerçek asm ile.
- **TIER 5 (Sistem Programlama) BAŞLADI.**

## M12.4 v1.0 — 2026-06-14 — 🎓 TIER 4 KAPANIŞI (commit `d935d30`)
### Added
- `modules/M12.4.md` — Algoritma Tasarım Metodolojisi + Otomata (ÇEKİRDEK, Tier 4 KAPANIŞI).
- `code/M12.4/` (7): lexer.{h,c} (FSM tokenizer), calc.c (recursive-descent
  parser+eval, gramer→kod), fsm_utf8.c (tablo-tabanlı UTF-8 DFA, Höhrmann),
  regex_nfa.c (lineer set-NFA), regex_backtrack_naive.c (NAİF/güvenlik — ReDoS
  üstel), asm_probe.c (FSM indexed-load asm).
- `solutions/M12.4/` (2): json_min.c (mini-proje — recursive-descent validator +
  derinlik limiti), vending_fsm.c (Sv4 — tablo-tabanlı protokol FSM).
- Doğrulama: strict 7/7 gcc+clang + ASan/UBSan 6/6 CLEAN + valgrind 0 leak.
  calc `2+3*4-(1+1)=12`/`-(3+4)*2=-14` (öncelik gramerden), `2++3`/`1/0` reddi.
  UTF-8 DFA: ASCII/é/€ VALID, **overlong/lone/truncated REJECT**. **backtracking
  a^16 k=1..6 steps 34→323→2108→10829→46682→175559 (ÜSTEL) vs set-NFA work=210
  (LİNEER)** — ReDoS kapanışı. json deep-nesting (100×`[`) **depth-limit ile
  reddedildi, stack taşmadan**. vending FSM 3 trace.
- **Gerçek -O2 asm:** fsm_step → tek `movzx [rdi+rsi]` indexed-load (tablo-FSM dalsız).
- 6-adım tasarım metodolojisi; DFA/NFA/CFG hiyerarşisi; recursive descent ↔ gramer.
- Bolum 8: parser DoS derin-nesting (CWE-674) + **ReDoS** (CVE-2025-69873) +
  **parser-differential/smuggling CWE-444** (CVE-2025-55315 Kestrel CVSS 9.9,
  CVE-2025-43859 h11, CVE-2025-69225 aiohttp) + overlong UTF-8 (CWE-176) web-doğrulandı.
- **🎓 TIER 4 (Veri Yapıları M11.1→M11.4b + Algoritma M12.1→M12.4) BÜTÜNÜYLE KAPANDI.**
  Sıradaki: TIER 5 (Sistem Programlama, M13 POSIX).

## M12.3b v1.0 — 2026-06-13 — M12.3 (GRAPH+STRING) BİTTİ (commit `b144021`)
### Added
- `modules/M12.3b.md` — String Eşleme Algoritmaları (ÇEKİRDEK, Tier 4).
- `code/M12.3b/` (6): naive_match.c (NAİF O(nm)), kmp.c (failure-function/LPS,
  no-backtrack), rabin_karp.c (rolling hash + memcmp doğrulama),
  rabin_karp_collision_naive.c (NAİF/güvenlik — zayıf modülüs, false positive),
  boyer_moore.c (bad-character, sublinear), asm_probe.c (rolling-hash asm).
- `solutions/M12.3b/` (2): grep_lite.c (mini-proje — KMP satır grep),
  kmp_dfa.c (Sv4 — failure-function'dan tam DFA, M12.4 lexer/FSM köprüsü).
- Doğrulama: strict 7/7 gcc+clang + ASan/UBSan 7/7 CLEAN + valgrind 0 leak.
  **adversarial a^40/a^10b: naif 330 vs KMP 70 cmps**. LPS('ababaca')=0 0 1 2 3 0 1.
  rabin_karp brown@10/cad@4/xyz absent. **collision_naive: "cat" REAL @4 +
  "bba" FALSE POSITIVE @12** (hash 12 mod 13). BM 33-char'da **13 cmps** (sublinear).
  grep_lite 3 satır. **kmp_dfa 2 örtüşen match** saf durum-geçişiyle.
- **Gerçek -O2 asm:** rk_roll → `% MOD` magic-multiply + shr (DIV instruction YOK).
- Bolum 8: Rabin-Karp **hash-collision DoS** (M11.2 hash-flooding string hâli, CWE-407)
  + naif over-read (CWE-125) + **pozitif: KMP/DFA = ReDoS panzehri** (RE2
  finite-automaton, web-doğrulandı; CVE-2025-69873 / M12.2 bağı).
- char tablo indeksi → (unsigned char) cast (negatif indeks UB). KMP no-backtrack
  = text pointer geri almaz. kmp_dfa = M12.4 otomata açılışı.
- **M12.3 (graph M12.3a + string M12.3b) BÜTÜNÜYLE TAMAMLANDI.**

## M12.3a v1.0 — 2026-06-13 (commit `7029e05`)
### Added
- `modules/M12.3a.md` — Graph Algoritmaları (ÇEKİRDEK, Tier 4). M12.3 ikiye
  bölündü (M11.4a/b paterni): M12.3a graph, M12.3b string.
- `code/M12.3a/` (15): wgraph.{h,c} (ağırlıklı adjacency list), pqheap.{h,c}
  ((key,vertex) min-heap = M11.1), uf.{h,c} (union-find, path-compression+rank),
  dijkstra.c (greedy), dijkstra_negative_naive.c (NAİF — settled-set sessiz
  yanlış), bellman_ford.c (DP + negatif-cycle), floyd_warshall.c (DP all-pairs),
  union_find.c (DSU demo), kruskal.c (MST greedy+uf), prim.c (MST greedy+heap),
  toposort.c (Kahn), toposort_cycle_naive.c (NAİF/güvenlik — cycle kontrolsüz).
- `solutions/M12.3a/` (2): route_planner.c (mini-proje — Dijkstra + yol
  geri-izleme), dep_resolver.c (Sv4 — topolojik bağımlılık çözücü, cycle reddi).
- Doğrulama: strict 11/11 gcc+clang + ASan/UBSan 11/11 CLEAN + valgrind 8 heap
  demo 0 leak. dijkstra 0,8,9,5,7. **dijkstra_negative_naive dist[0→2]=1 (YANLIŞ)
  vs bellman_ford 0 (DOĞRU) + negatif-cycle DETECTED**. floyd all-pairs matris.
  union_find 5 bileşen. **Kruskal=Prim=13** (iki greedy, cut property). topo
  "4 5 0 2 3 1" + cyclic emitted 0/3. route A→E=20 "A C F E". dep_resolver cycle
  REJECTED 0/6.
- Bolum 8: **graph complexity DoS** (dense O(V³) + memoize-siz alt-graph tekrarı) CWE-407
  + **CVE-2025-31496** (Apollo GraphQL üstel fragment) + CVE-2025-8014/CVE-2025-3922
  (GitLab GraphQL DoS) + dependency-cycle DoS CWE-674 — web'den doğrulandı.
- Relaxation = tüm shortest-path çekirdeği; Dijkstra greedy (negatifte çöker);
  Bellman-Ford/Floyd-Warshall DP; MST cut property; topo-sort emitted==V cycle reddi.
- **Assembly N/A** (içgörü algoritmik/yapısal düzeyde; M12.1 Bolum 5.9 branchless verildi).
- Tier 4 algoritma ayağı: M12.1→M12.2→M12.3a (graph) tamam, M12.3b (string) sıradaki.

## M12.2 v1.0 — 2026-06-13 (commit `f97e441`)
### Added
- `modules/M12.2.md` — Algoritma Paradigmaları (ÇEKİRDEK, Tier 4).
- `code/M12.2/` (10): fib_naive(NAİF/üstel), fib_memo(top-down DP), fib_tab
  (bottom-up O(1) rolling), power(D&C fast-exp), coin_dp(DP min-coin),
  coin_greedy_naive(NAİF/contrast — sessiz suboptimal), activity(greedy
  interval scheduling, ispatlı optimal), lcs(2D DP + backtrace), nqueens
  (backtracking + pruning), nqueens_naive(NAİF/güvenlik — budamasız üstel).
- `solutions/M12.2/` (2): edit_distance(mini-proje — Levenshtein DP + operasyon
  geri-izleme), subset_sum(Sv4 — backtracking + budama).
- Doğrulama: strict 12/12 gcc+clang PASS + ASan/UBSan/valgrind temiz.
  **fib(35) naif 29.860.703 vs memo 69 çağrı (~433.000×)**; fib(90) memo 179.
  power 2^20 D&C 7 muls vs naif 20. coin_dp {1,3,4}/6=**2** vs coin_greedy=**3**
  (yanlış). activity=4 ([1,4][5,7][8,11][12,16]). LCS 2/4. **nqueens N=8 budama
  92sol/2057 düğüm vs budamasız 92sol/19.173.961 düğüm (~9300×)**. edit_distance
  kitten→sitting=3 + op backtrace. subset_sum target 9 YES '3 4 2', 10 düğüm.
- Master teoremi 3 vaka (merge sort 2T(n/2)+O(n)=Θ(n log n)). DP iki ön koşul:
  optimal substructure + overlapping subproblems. DP iki biçim (memoization /
  tabulation). Greedy correctness = greedy-choice property (KANIT gerektirir).
- Bolum 8: **exponential-blowup DoS** = budamasız backtracking / memoize-edilmemiş
  recursion; **ReDoS = budamasız backtracking**. CWE-407/674/1333 + **CVE-2025-69873**
  (ajv ReDoS `^(a|a)*$` 31char→44s, her char süreyi 2×) + CVE-2025-5889
  (brace-expansion) web'den doğrulandı.
- **Assembly N/A** (içgörü algoritmik yapı düzeyinde; M12.1 Bolum 5.9 branchless verildi).
- Tier 4 algoritma ayağı 2/4 (M12.1→M12.2).

## M12.1 v1.0 — 2026-06-13 — TIER 4 ALGORİTMA AYAĞI BAŞLADI (commit `e9174ae`)
### Added
- `modules/M12.1.md` — Algoritma: Analiz + Sıralama/Arama (ÇEKİRDEK, Tier 4).
- `code/M12.1/` (14): sort_iface.{h,c} (ortak helper + reproducible LCG),
  growth.c (ampirik O(n)/O(log n)/O(n²)), insertion.c (adaptif/stable),
  bubble_naive.c (NAİF), mergesort.c (stable, O(n) aux), quicksort.c
  (median-of-three + tail-recursion O(log n) stack), quicksort_killer.c
  (NAİF/güvenlik — O(n²) complexity attack), heapsort.c (yerinde garantili,
  M11.1 heap), counting.c (karşılaştırmasız O(n+k)), binsearch.c (+ lower/
  upper_bound), binsearch_overflow_naive.c (NAİF/UB — (lo+hi)/2 taşma),
  stdlib_qsort.c (qsort/bsearch + comparator), asm_probe.c (branchless asm).
- `solutions/M12.1/` (2): introsort.c (mini-proje — quick+heap+insertion,
  worst-case savunması), generic_sort.c (Sv4 — void*+comparator, stable).
- Doğrulama: strict 13/13 gcc+clang PASS + ASan/UBSan/valgrind temiz.
  growth: n 256× → O(n²) 65536×, O(log n) yalnız 3×. insertion **adaptif**
  (sıralı 7 cmps) vs bubble (sıralıda DA 56 cmps). quicksort n=10→20 cmps,
  heapsort 39. binsearch lower(7)=3/upper(7)=6/count=3. stdlib_qsort
  INT_MIN..INT_MAX doğru ((a>b)-(a<b)). **binsearch_overflow_naive: UBSan trap**
  "signed integer overflow: 2147483645 + 2147483647"; broken mid=-2.
- **quicksort_killer N=2000: sorted 1.999.000 (=n²/2) vs random 24.657 = 81.1x**
  (algorithmic-complexity DoS). introsort aynı saldırı girdisini **15.498 cmps**
  ile (n·log₂n=20000) bitirdi = ~129× savunma.
- **Gerçek -O2 Intel asm:** select_min→`cmovle`, cmp3→`setl/setg/sub`,
  mid_step→`sub;shr;add` (taşma-güvenli lo+(hi-lo)/2, lo+hi YOK).
- Bolum 8: **CWE-407** algorithmic complexity + **CVE-2026-42245** (Ruby Net::IMAP
  quadratic) + Bloch 2006 (binary search overflow, JDK ~20 yıl) + de Gouw 2015
  (TimSort kırık invariant, ArrayIndexOutOfBounds) — web'den doğrulandı.
- Güvenli idiomlar: `lo + (hi-lo)/2` ve `(a>b)-(a<b)`. Ω(n log n) alt sınırı +
  counting sort'un onu delişi. amortized aggregate (M11.1 push ispatı).
- **TIER 4 algoritma ayağı başladı (M12.1).**

## M11.4b v1.0 — 2026-06-13 — TIER 4 KAPANIŞI (commit `1d0797a`)
### Added
- `modules/M11.4b.md` — Gelişmiş Yapılar: B-tree, Graph (ÇEKİRDEK, Tier 4 KAPANIŞI).
- `code/M11.4b/`: btree.{h,c}+demo (min-degree t=3, insert+node split, opaque;
  delete kavramsal), graph.{h,c}+demo (adjacency list, BFS queue + DFS visited,
  struct exposed) + NAİF: graph_revisit_naive (visited'sız üstel patlama).
- `solutions/M11.4b/`: bfs_path (mini-proje — ağırlıksız en-kısa yol, parent izi),
  cycle_detect (Sv4 — 3-renk DFS, topo-sort köprüsü).
- Doğrulama: production 5/5 PASS + ASan/UBSan/valgrind; btree 1..20 sıralı →
  **height=3** (BST 20 olurdu), inorder 1..20, search 13yes/21no; graph BFS
  0 1 2 3 4 5 / DFS 0 1 3 2 4 5; bfs_path 0→5: 0 1 3 4 5 (4 edge); cycle_detect
  g1(cycle)=yes/g2(DAG)=no; **graph_revisit_naive K=12: NAIVE 16381 vs CORRECT 37**
  (visited'sız üstel revisit kanıtı).
- Bolum 8: visited'sız/derin DFS → stack-overflow/sonsuz döngü (CWE-674,
  CVE-2023-1370/CVE-2025-59789) + **ReDoS CVE-2024-21490** (regex NFA catastrophic
  backtracking = üstel graph traversal) + dense-graph memory DoS, web'den doğrulandı.
- B-tree disk/cache motivasyonu (M11.3 BST pointer-chasing çözümü); BFS/DFS =
  M12 graph algoritmalarının zemini. Assembly N/A.
- **TIER 4 (Veri Yapıları) TAMAMLANDI: M11.1 → M11.4b.**

## M11.4a v1.0 — 2026-06-12
### Added
- `modules/M11.4a.md` — Gelişmiş Yapılar: Trie, Skip List, Bloom Filter
  (ÇEKİRDEK, Tier 4). M11.4 ikiye bölündü (M11.4a olasılıksal/string +
  M11.4b ölçekli/ilişkisel).
- `code/M11.4a/`: trie.{h,c}+demo (prefix tree, opaque), skiplist.{h,c}+demo
  (olasılıksal seviye, det. LCG), bloom.{h,c}+demo (bit-array + double-hash) +
  NAİF/güvenlik: skiplist_degenerate.
- `solutions/M11.4a/`: autocomplete (mini-proje — trie prefix walk),
  spellcheck (Sv4 — bloom pre-filter).
- Doğrulama: production 6/6 PASS + ASan/UBSan/valgrind; trie prefix te=3/t=5/to=2;
  skiplist sabit-seed max level=5, inorder sıralı; **bloom false-negative=0
  (garanti), FP=28/1000 (~2.8%)**, bits 264/1024; autocomplete car→4/do→3;
  spellcheck typo'lar MISSPELLED; skiplist_degenerate level-1 search(1000)=1000
  nodes (O(n), RNG bozulunca degenerate).
- Bolum 8: predictable-randomness degenerate DoS (M11.2/M11.3 ailesi) + memory
  amplification — **CVE-2025-21605** (Redis unbounded buffer) + **CVE-2026-44250**
  (Netty deeply-nested) web'den doğrulandı (CWE-400); bloom FP abuse.
- Assembly N/A. skiplist deterministik (LCG seed 0x12345); bloom double-hash
  (FNV-1a + DJB2). spellcheck non-ASCII typo düzeltildi.

## M11.3 v1.0 — 2026-06-12
### Added
- `modules/M11.3.md` — Ağaçlar (BST, AVL, Red-Black; ÇEKİRDEK, Tier 4).
- `code/M11.3/`: bst.{h,c}+demo (3-vaka delete), avl.{h,c}+demo (insert+delete+
  4 rotasyon+range, ordered map), rbtree.{h,c}+demo (insert+fixup+invariant
  validator; delete kavramsal) + NAİF/güvenlik: bst_degenerate.
- `solutions/M11.3/`: omap (mini-proje — range-query'li ordered map, avl link),
  treesort (Sv4 — insert+inorder=sıralı, bst link).
- Doğrulama: production 6/6 (gcc+clang) PASS + ASan/UBSan/valgrind; bst inorder
  20..80 height=3, 3-vaka delete; avl sorted 1..7 height=3 (BST 7 olurdu),
  range[3,5], delete4; rbtree 10 sorted valid=yes black-height=4. **Yıldız
  ölçüm:** bst_degenerate 1000 sorted → **BST height=1000 vs AVL height=10**
  (degenerate vs dengeli). omap range[25,60]=4 entries (hash yapamaz); treesort
  5 2 8.. → 1..9.
- Bolum 8: dengesiz-BST complexity attack (sıralı girdi O(n)→DoS) + **recursion
  stack-overflow** (CWE-674) — **CVE-2023-1370** (json-smart deep-nesting),
  **CVE-2025-59789** (Apache bRPC, fix=depth limit 100) web'den doğrulandı;
  savunma dengeli ağaç + depth limit/iteratif. M11.2 Bolum 8.3 Java HashMap
  RB-fallback kapandı.
- RB delete kavramsal (AVL'de tam delete+rebalance var; production Linux
  lib/rbtree.c). Assembly N/A (pointer-chasing; değer Bolum 5.4 degenerate ölçümünde).

## M11.2 v1.0 — 2026-06-12
### Added
- `modules/M11.2.md` — Hash Tabloları (ÇEKİRDEK, Tier 4; Bolum 8 ZİRVE collision-DoS).
- `code/M11.2/`: hashfn (FNV-1a vs naive-sum dağılım), htable.{h,c}+demo
  (chaining, opaque, load-factor resize+rehash), htable_oa.{h,c}+demo (open
  addressing, linear probing + tombstone) + NAİF/güvenlik: collision_dos_naive.
- `solutions/M11.2/`: wordcount (mini-proje — kelime frekansı, htable link),
  seeded_hash (Sv4 — seed randomization DoS savunması).
- Doğrulama: production 5/5 (gcc+clang) PASS + ASan/UBSan/valgrind; hashfn
  fnv1a "0 2 1 2 1 2 0 0" vs sum "0 2 0 0 0 0 6 0" (6 anagram tek bucket);
  htable bob 25/26, remove len=2, 10-insert resize len=12 retrievable yes;
  htable_oa tombstone (green sil → diğerleri reachable, reinsert 99); wordcount
  the3/fox2/distinct7. **Collision-DoS benchmark -O2:** adversarial 0.0049s vs
  spread 0.0001s = **94x** (O(n) vs O(1)). seeded_hash seed0 max=64 → seed max=21.
- Bolum 8 ZİRVE: **hash flooding / collision-DoS** (CWE-407) — **2011 hashDoS dalgası**
  (oCERT-2011-003; CVE-2011-4815 Ruby, CVE-2012-1150 Python, CVE-2011-3414
  ASP.NET) web'den doğrulandı; çözüm hash randomization → SipHash.
- **Dürüst bulgu:** seeded_hash FNV-XOR-seed zayıf (max 21 hâlâ üniform değil)
  → gerçek çözüm SipHash; çıktı "O(1) restored" overclaim'i düzeltildi.
- Opaque tip (M08), `str_dup` key ownership (strdup C23/POSIX, makro'suz).
  Assembly N/A (hash/pointer-chasing; değer Bolum 8 ölçümünde).

## M11.1 v1.0 — 2026-06-12
### Added
- `modules/M11.1.md` — Veri Yapıları: Lineer (ÇEKİRDEK, Tier 4 başlangıcı).
- `code/M11.1/`: list.{h,c}+demo (doubly-linked = deque), stack.{h,c}+demo
  (dinamik-array), queue.{h,c}+demo (ring-buffer), pqueue.{h,c}+demo (binary
  min-heap), cache_list_vs_array (benchmark) + NAİF: list_iter_uaf_naive.
- `solutions/M11.1/`: scheduler.c (mini-proje — pqueue event scheduler),
  ilist.{h}+demo (Sv4 — intrusive list_head + container_of, M08+M10 köprüsü).
- Doğrulama: production 6/6 çok-dosyalı link PASS + ASan/UBSan/valgrind;
  list [len=3]1 2 3/remove(4):2 5; stack cap=8 LIFO; queue FIFO wrap+grow;
  pqueue pop_min 1 2 3 5 8 9; scheduler t=5/10/20/30; ilist hiç-malloc-yok.
  **Cache benchmark -O2:** array 0.003s vs list 0.033s = **12.16x** (aynı O(n),
  toplam 52500000 eşit — cache locality belirler, M06 Bolum 9 köprüsü).
  NAİF list_iter_uaf: gcc13 `-Werror=use-after-free` STATİK + ASan runtime UAF.
- Bolum 8: **linked-list UAF** (prev/next unlink primitive) — **CVE-2025-68260**
  (Linux Rust Binder, mainline ilk Rust CVE) + **unbounded growth DoS**
  **CVE-2024-22189** (quic-go) web'den doğrulandı; algorithmic complexity
  (M11.2 collision-DoS köprüsü).
- Assembly N/A (pointer-chasing; öğretici değer Bolum 9 cache ölçümünde). Deque
  doubly-linked list'e katlandı.

## M10 v1.0 — 2026-06-12
### Added
- `modules/M10.md` — Preprocessor, Macros, Multi-File (ÇEKİRDEK, Tier 3).
- `code/M10/`: macro_safe (paren+do/while(0)), stringize_paste (#/##),
  conditional_compile (-DDEBUG), xmacro, inline_vs_macro (+asm), builtin_macros,
  header_guard.h+demo (guard) + NAİF: macro_unsafe_naive (paren/double-eval bug),
  guard_missing_naive (redefinition COMPILE FAIL).
- `solutions/M10/`: log.h+log_demo (mini-proje — variadic + __FILE__/__LINE__ +
  do/while(0) + seviye #if, pedantic-temiz), vec.h+vec_demo (Sv4 — makro-template
  tip-güvenli vector, poor-man's generics, M11 köprüsü).
- Doğrulama: production 9/9 PASS + ASan/UBSan/valgrind; macro_safe SQ(1+1)=4,
  next_val calls=2 (double-eval), square_fn calls=1; xmacro RED0/GREEN1/BLUE2;
  log_demo stderr 3 satır (DEBUG elendi) stdout temiz; vec_demo len=5 cap=8.
  **Gerçek -O2 asm:** inline_vs_macro sabit-argümanda hem makro hem inline
  `mov edx,20` (birebir; max_inline O2'de inlined=yok), runtime'da dalsız `cmovge`.
  NAİF macro_unsafe SQ(1+1)=3; guard_missing "redefinition of struct gadget".
- **Düzeltme:** macro_safe `SQUARE(next_val())` ile `calls`'ı aynı printf'e
  koyuyordu → argüman değerlendirme sırası unspecified (M02) → calls=0
  gizleniyordu; değişkene alınıp gerçek double-eval (calls=2) gösterildi.
- Bolum 8: `assert`/`NDEBUG` güvenlik kontrolünü siler (CERT EXP06/MSC11, CWE-617→
  CWE-120) + reachable assertion DoS **CVE-2025-11232** (ISC) web'den doğrulandı;
  makro side-effect bypass; koşullu-derleme backdoor; #include path injection.

## M09 v1.0 — 2026-06-12
### Added
- `modules/M09.md` — Dosya I/O ve Stream'ler (ÇEKİRDEK, Tier 3 — sisteme
  açılış). [PLATFORM: POSIX].
- `code/M09/`: stdio_roundtrip, fseek_ftell (random access + M08 Bolum 8.1 padding
  köprüsü), errno_perror, buffering (setvbuf + stat kanıtı), posix_lowlevel
  (open/read/write/lseek), fd_dup (dup2 yönlendirme), pipe_demo, mmap_io +
  NAİF: feof_misuse (`while(!feof)` klasiği).
- `solutions/M09/`: safecp (mini-proje — short-count + EINTR döngü, robust
  kopyalama), record_store (Sv4 — struct binary store, taşınabilirlik uyarısı).
- Doğrulama: production 10/10 PASS + ASan/UBSan/valgrind (gcc + clang ikincil);
  stdio roundtrip 11B; fseek offset=32 record[2] sizeof=16; **buffering
  fflush öncesi 0 / sonrası 13** (tampon deneysel kanıt, stat ile); pipe 16B;
  mmap map[0]='H' diske yansıdı; safecp src=dst=8890 match=yes; record size=24.
  NAİF feof_misuse "NAIVE 10 20 30 30 / CORRECT 10 20 30".
- **Düzeltme:** fseek_ftell başta `struct rec` padding'ini diske yazıyordu
  (valgrind "uninitialised" = M08 Bolum 8.1 infoleak); `memset` ile sıfırlanıp hem
  valgrind-temiz hem köprü gösterildi.
- Bolum 8: **TOCTOU/symlink** dosya yarışı (`access`→`open` penceresi) — **CVE-2026-43619**
  (rsync<3.4.3 symlink race → arbitrary write/privesc) + CVE-2026-22701/2026-4878
  sınıfı web'den doğrulandı; path traversal; untrusted boyut → overflow (M13 köprüsü).
- Assembly N/A (stdio/syscall kütüphane+kernel; tampon etkisi stat ile gösterildi);
  strace ortamda yok. POSIX dosyaları `_POSIX_C_SOURCE 200809L`.

## M08 v1.0 — 2026-06-12
### Added
- `modules/M08.md` — Structs, Unions, Bitfields (ÇEKİRDEK, Tier 2). Java
  OOP→C köprüsü: opaque=private, first-member=inheritance, vtable=virtual.
- `code/M08/`: struct_layout (padding/offsetof), designated_init [C99],
  struct_access (`.`/`->`+asm), packed_danger (GCC ext, byte-copy parse),
  union_typepun (memcpy vs union), bitfield_register, opaque.{h,c}+demo
  (encapsulation), shape.{h,c}+demo (vtable OOP) + NAİF/UB: padding_infoleak.
- `solutions/M08/`: value (mini-proje — tagged union, type-confusion-safe),
  intrusive_list (Sv4 — self-referential node, M11 köprüsü).
- Doğrulama: production 10/10 çok-dosyalı link PASS + ASan/UBSan/valgrind;
  struct_layout mixed=12(0,4,8) reordered=8 saved 4; packed normal8/wire5
  offsetof(b)=1; union 0x3F800000 (her iki yöntem); bitfield sizeof=4; shape
  circle=12.5664 rect=12.0000; intrusive_list 50 40 30 20 10; opaque=12.
  **Gerçek -O2 asm:** `get_y` → `mov eax,4[rdi]` (sabit-ofset load); shape_demo
  **VTABLE indirect dispatch** `call [rax]` / `call [rax+8]`.
- Bolum 8: **struct padding infoleak** (kernel→userspace) — **CVE-2026-31671**
  (xfrm_user, proto sonrası 3 bayt kernel stack sızıntısı) web'den doğrulandı
  + CVE-2025-40279 / CVE-2026-31664 sınıfı; type confusion; vtable hijack
  (M16 köprüsü). NAİF padding_infoleak valgrind "uninitialised @ bcmp".

## M07.2 v1.0 — 2026-06-12
### Added
- `modules/M07.2.md` — Custom Allocator Tasarımı (ÇEKİRDEK, Tier 2). M07
  tamamlandı (M07.1 + M07.2).
- `code/M07/`: arena.{h,c} (bump/region), arena_demo, arena_align (hizalama
  matematiği), pool.{h,c} (sabit-boyut intrusive freelist), pool_demo,
  mmap_region (POSIX, MAP_ANONYMOUS), slab_note (iskelet/kavramsal) +
  NAİF/UB: arena_overflow.
- `solutions/M07/`: arena_safebuf (mini-proje — arena-backed büyüyebilen
  buffer; M07.1 safebuf'ın arena versiyonu, trade-off açık).
- Doğrulama: production 5/5 çok-dosyalı link PASS + ASan/UBSan/valgrind;
  arena_demo used=32, int/double hizalı, reset used=4 y==base; pool reuse +
  exhaust→NULL; mmap page 4096 zero-filled aligned; slab tip-reuse.
  **Gerçek -O2 asm:** align_up `lea;neg;and` (`~(align-1)==-align`
  özdeşliği), arena_alloc dalsız bounds-check. arena_safebuf len=24 cap=32
  arena_used=48 (dead space) → reset used=0. NAİF arena_overflow strict
  PASS + ASan heap-buffer-overflow (WRITE size 8, 0 bytes after 16B).
- Bolum 8: custom freelist = kendi metadata'n → overflow/double-free ile ev-yapımı
  tcache poisoning; kernel SLUB freelist hardening (M16.2 köprüsü).
- Bolum 4: misaligned access UB (x86 tolere, ARM SIGBUS); mmap -D_DEFAULT_SOURCE.

## M07.1 v1.0 — 2026-06-12
### Added
- `modules/M07.1.md` — Heap Mekaniği, Allocator API ve Bellek Hataları
  (ÇEKİRDEK, Tier 2). M07, M07.1 (API+hatalar) + M07.2 (custom allocator)
  olarak bölündü.
- `code/M07/`: malloc_basic, calloc_vs_malloc, realloc_pitfall (temp-pointer),
  heap_addresses, alignment + NAİF/UB: leak_demo, double_free, use_after_free,
  off_by_one.
- `solutions/M07/`: xmalloc/xcalloc (OOM-abort + overflow-checked),
  safebuf (mini-proje: büyüyebilen, leak-free, taşma-güvenli buffer).
- Doğrulama: production 7/7 PASS + ASan/UBSan/valgrind; heap_addresses delta
  32B (glibc) vs 80B (valgrind redzone) gerçek; malloc 16-hizalı +
  aligned_alloc(64) gerçek; calloc çarpım-taşması → NULL. NAİF/UB beklenenler:
  leak_demo valgrind+LSan "40 bytes lost"; double_free gcc13
  `-Werror=use-after-free` (statik) + glibc "double free detected in tcache 2"
  exit134 + ASan double-free; use_after_free gcc13 statik + ASan
  heap-use-after-free; off_by_one ASan heap-buffer-overflow (WRITE size 1).
- Bolum 8: heap corruption → exploit primitive (tcache poisoning, off-by-one →
  metadata); CVE-2021-3156 "Baron Samedit" web'den doğrulandı (sudo heap
  off-by-one, commit 8255ed69 2011 → fix 1.9.5p2). M16.2 köprüsü.
- Assembly N/A: malloc kütüphane kodu; chunk davranışı gerçek adres
  deltalarıyla (Bolum 5.4) gösterildi.

## M06 v1.0 — 2026-06-12 (commit c28483d)
### Added
- `modules/M06.md` — Arrays, Strings, Bellek Layout (ÇEKİRDEK, Tier 2).
- `code/M06/`: array_layout, string_basics, multidim, string_copy_safe,
  vla_danger, cache_rowmajor + NAİF/UB: strncpy_trap, stack_overflow_demo.
- `solutions/M06/`: str_append (Sv3), strbuilder (Sv4 bounded builder).
- Doğrulama: production PASS + ASan/UBSan; multidim row-major asm gerçek
  (imul;add;[base+idx*4]); cache col/row 12.56x @-O2 gerçek ölçüm; Bolum 8 ZİRVE
  stack buffer overflow — stack_overflow_demo 3 katman (-fanalyzer CWE-121 +
  stack-protector exit 134 + ASan stack-buffer-overflow); strncpy NUL tuzağı;
  VLA -Wvla; strlcpy -std=c17'de yok (snprintf birincil).
- Düzeltmeler: string_copy_safe (literal -Wformat-truncation'ı derlemede
  yakalayınca runtime-src'ye çevrildi); cache_rowmajor (sabit-katlamayı
  runtime-init ile engellendi → gerçek cache farkı ölçüldü).

## M05 v1.0 — 2026-06-11
### Added
- `modules/M05.md` — Pointer Anatomisi (ÇEKİRDEK, Tier 2 — en kritik tier).
- `code/M05/`: basics, pointer_arith, array_decay, void_ptr, type_pun,
  const_levels, multi_indirection + NAİF/UB: array_param_naive,
  const_violation_naive, dangling_wild.
- `solutions/M05/`: generic_reverse (Sv3), span (Sv4 sınır-kontrollü erişim).
- Doğrulama: production 7/7 PASS + ASan/UBSan/valgrind; advance -O2
  `lea [rdi+rsi*4]` asm gerçek; array-decay miti çürütüldü (sizeof 40/8,
  &a+1 delta 40); const ihlalleri derlemede reddedildi; dangling_wild gcc13
  `-Wuse-after-free` (derleme) + ASan heap-use-after-free (runtime).
- Bolum 8: UAF/dangling → arbitrary R/W exploit zemini (M16.2 köprüsü).

## M04 v1.0 — 2026-06-11
### Added
- `modules/M04.md` — Fonksiyonlar, Scope, Storage Class (ÇEKİRDEK).
- `code/M04/`: pass_by_value, stack_frame, storage_class, recursion_tail,
  func_pointer, variadic_format + NAİF/UB: dangling_return, format_string_naive.
- `solutions/M04/`: apply_op (Sv3), dispatch (mini-proje, fp tablosu).
- Doğrulama: production 6/6 PASS + ASan/UBSan; stack frame -O0 prologue/epilogue
  asm gerçek; recursion_tail TCO -O2 döngü asm gerçek; dangling_return UB
  (return-local-addr + ASan); format_string_naive -Wformat-security.
- Düzeltme: tail-call iddiası ilk doğrulama turunda doğrulanamadı (sabit-katlama);
  dosya harici-linkage + runtime-argüman ile yeniden yazılıp gerçek TCO gösterildi.

## M03 v1.0 — 2026-06-11
### Added
- `modules/M03.md` — Operatörler, Kontrol Akışı, Döngüler (ÇEKİRDEK).
- `code/M03/`: bitwise_ops, bit_hacks, switch_jump, goto_cleanup, short_circuit, loop_compare.
- `solutions/M03/`: reverse_bits (Sv3), num_fsm (Sv4 FSM), bitflow (mini-proje).
- Doğrulama: 6/6 PASS; ASan/UBSan temiz; goto_cleanup leak-yok;
  switch jump-table (CSWTCH .rodata) ve loop eşdeğerliği gerçek assembly.

## M02 v1.0 — 2026-06-11
### Added
- `modules/M02.md` — Temel Söz Dizimi ve Veri Tipleri (ÇEKİRDEK).
- `code/M02/`: types_sizes, integer_promotion, sign_compare_naive (NAİF),
  overflow_ub (UBSan trap), conversion_traps, c23_types (gcc -std=c2x).
- `solutions/M02/`: safe_mul, parse_u32, safeint.{h,c} + safeint_demo (mini-proje).
- Doğrulama: tümü PASS; signed overflow UBSan trap (beklenen); -Werror sign-compare
  FAIL (beklenen); clang `constexpr` desteklemiyor (gerçek matris bulgusu).
- Not: çözümlerdeki `printf(fn(&r), r)` sequence-point kusuru düzeltildi.

## M01 v1.0 — 2026-06-11
### Added
- `modules/M01.md` — Toolchain, Derleme Süreci ve STARTER KIT (TEMEL).
- `code/M01/`: hello + ayrık derleme (add.*) + kütüphane (greet.*, main_lib).
- `solutions/M01/`: mul.*, main_mul, pipeline.sh.
- Doğrulama: 13 adımlı pipeline PASS (4 aşama, nm/readelf/size/ldd, static+dynamic).

## M00 v1.0 — 2026-06-11
### Added
- `modules/M00.md` — Bilgisayar Mimarisi, İkili Sistem ve C'nin Sahnesi (TEMEL faz).
- `code/M00/`: bits_print, twos_complement, endianness, float_bits,
  int_overflow_preview (NAİF/UBSan demo), asm_demo (Intel assembly).
- `solutions/M00/`: endian16 (Sv3), memory_inspector (mini-proje).
- Doğrulama: 6/6 PASS; ASan+UBSan PASS; valgrind CLEAN; asm gerçek.
- Diyagram/etiket konvansiyonu kilitlendi.

### Changed — Ortam tam yeteneğe yükseltildi (WSL2 Ubuntu 24.04)
- `Makefile`: san/asan/ubsan/valgrind hedefleri artık gerçekten çalışıyor;
  `make` (mingw32-make değil), `CC=clang` ile ikinci derleyici desteği.
- Ortam yapılandırması ve araç zinciri notları güncellendi:
  eski UCRT64/Windows kısıtı kaldırıldı → ASan/UBSan/valgrind/clang VAR.

## İlk iskelet kurulumu
- `Makefile` starter-kit, `README.md`, `glossary.md`
- Klasör iskeleti: `modules/`, `code/`, `solutions/`
