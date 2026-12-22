# glossary.md — Kümülatif Terim Sözlüğü

Her modülde tanıtılan terimler buraya eklenir (TR — EN — kısa tanım). Müfredat boyunca notasyon sabit.

| Terim (EN) | Türkçe | Tanım | İlk modül |
|------------|--------|-------|-----------|
| bit | bit | İkili basamak; 0 veya 1. | M00 |
| byte | bayt | `CHAR_BIT` bitlik birim (genelde 8); $2^8=256$ kalıp. | M00 |
| word | sözcük | CPU'nun doğal işlem genişliği (x86-64: 64 bit). | M00 |
| Von Neumann architecture | Von Neumann mimarisi | Kod ve verinin aynı bellekte tutulduğu stored-program tasarımı. | M00 |
| hexadecimal | onaltılık | Taban-16; her sembol 4 biti kayıpsız kısaltır. | M00 |
| two's complement | ikiye tümleyen | Standart signed gösterim: bitleri ters çevir + 1; tek sıfır, tek toplayıcı. | M00 |
| signed / unsigned | işaretli / işaretsiz | Aynı bitlerin yorumu; depolama değil yorum farkı. | M00 |
| endianness | bayt sırası | Çok baytlı sayının bellekteki bayt sıralaması (little/big). | M00 |
| little-endian | küçük-uçlu | En az anlamlı bayt en düşük adreste (x86-64). | M00 |
| big-endian | büyük-uçlu | En anlamlı bayt en düşük adreste; "network byte order". | M00 |
| ASCII | ASCII | 0–127 arası 7-bit karakter kodlama tablosu. | M00 |
| UTF-8 | UTF-8 | ASCII-uyumlu, 1–4 baytlık değişken genişlikli kodlama. | M00 |
| IEEE-754 | IEEE-754 | Kayan nokta standardı: sign + biased exponent + mantissa. | M00 |
| mantissa | mantis | Float'ta anlamlı basamaklar (binary32: 23 bit). | M00 |
| undefined behavior (UB) | tanımsız davranış | Standardın hiçbir gereklilik koymadığı durum; derleyici "olmaz" varsayar. | M00 |
| implementation-defined | uygulama-tanımlı | Standardın seçime izin verip belgelemeyi zorunlu kıldığı davranış. | M00 |
| object representation | nesne gösterimi | Bir nesnenin ham baytları; `unsigned char*` ile güvenle okunur. | M00 |
| type punning | tip oyunu | Bir tipin bitlerini başka tip olarak okuma; UB'siz yolu `memcpy`. | M00 |
| as-if rule | sanki kuralı | Derleyici, gözlemlenebilir davranışı koruyarak kodu serbestçe dönüştürebilir. | M00 |
| abstract machine | soyut makine | C'nin davranışı tanımladığı kavramsal yürütme modeli. | M00 |
| preprocessor | önişlemci | Metin düzeyinde makro/`#include` genişleten ilk derleme aşaması. | M01 |
| translation unit (TU) | çeviri birimi | Önişlemden geçmiş tek `.c` kaynağı; bağımsız derlenir. | M01 |
| object file | nesne dosyası | Assemble çıktısı `.o`; çözülmemiş semboller içerebilir (ELF). | M01 |
| linker | bağlayıcı | `.o`/kütüphaneleri birleştirip sembolleri çözen son aşama. | M01 |
| symbol resolution | sembol çözümü | Undefined (`U`) sembolün tanımlı (`T`) sembole bağlanması. | M01 |
| separate compilation | ayrık derleme | Her TU'yu bağımsız `.o`'ya derleyip linkte birleştirme. | M01 |
| ELF | ELF | Linux'ta object/executable/shared formatı (`.text/.rodata/.data/.bss`). | M01 |
| static linking | statik bağlama | Kütüphane kodunu binary'ye kopyalama (`.a`). | M01 |
| dynamic linking | dinamik bağlama | Kütüphaneyi çalışma zamanında yükleme (`.so`). | M01 |
| driver (gcc) | sürücü | `gcc`; cpp/cc1/as/ld araçlarını sırayla çağıran üst program. | M01 |
| PIE | konum-bağımsız çalıştırılabilir | ASLR ile çalışmak için konumdan bağımsız executable (`Type: DYN`). | M01 |
| integer promotion | tamsayı yükseltme | `char/short/bool`'un aritmetikten önce `int`'e yükseltilmesi. | M02 |
| usual arithmetic conversions | olağan aritmetik dönüşümler | İki operandı ortak tipe çekme; signed+unsigned → unsigned. | M02 |
| fixed-width types | sabit-genişlikli tipler | `<stdint.h>` `int32_t/uint8_t` vb.; platformdan bağımsız genişlik. | M02 |
| size_t | size_t | `sizeof`/boyut/indeks için işaretsiz tip; underflow tuzaklı. | M02 |
| modular wraparound | modüler sarmalanma | Unsigned taşmasının tanımlı `mod 2^n` davranışı. | M02 |
| narrowing conversion | daraltıcı dönüşüm | Geniş tipi dar tipe atayıp değer kaybı (`(uint8_t)300=44`). | M02 |
| alignof | alignof | Bir tipin hizalama gereksinimi (`[C11]`). | M02 |
| precedence / associativity | öncelik / birleşme | Operatörlerin ayrıştırma sırası (`==` `&`'den önce vb.). | M03 |
| short-circuit evaluation | kısa-devre değerlendirme | `&&`/`||`'da gereksiz operandın hiç çalışmaması. | M03 |
| sequence point | sıra noktası | Yan etkilerin tamamlandığı tanımlı sınır; ihlali `[UB]`. | M03 |
| fallthrough | düşme | `switch`'te `break`siz case'in sonrakine akması. | M03 |
| jump table | atlama tablosu | Yoğun `switch`'in O(1) hesaplı sıçrama tablosu. | M03 |
| goto-cleanup | goto-temizlik | Tek-çıkışlı, ters sıralı kaynak serbestleme idiomu (kernel). | M03 |
| popcount | bit sayımı | Set bitlerin sayısı; `x & (x-1)` ile Kernighan yöntemi. | M03 |
| declaration vs definition | bildirim/tanım | İmza vs gövde/depolama; ODR (bir tam tanım). | M04 |
| pass-by-value | değerle geçiş | C'de argümanların kopya geçmesi; caller için pointer gerekir. | M04 |
| scope | kapsam | Bir ismin görünür olduğu bölge (block/file). | M04 |
| linkage | bağlama türü | İsmin TU'lar arası kimliği: none/internal(static)/external. | M04 |
| storage duration | ömür | Nesnenin yaşam süresi: automatic/static/allocated/thread. | M04 |
| storage class | depolama sınıfı | `auto/static/extern/register` anahtarları. | M04 |
| call stack / stack frame | çağrı yığını / çerçeve | Çağrı başına itilen frame; return address + local'ler. | M04 |
| prologue / epilogue | giriş/çıkış kodu | `push rbp;mov rbp,rsp` kur / `pop rbp;ret` yık. | M04 |
| calling convention (System V AMD64) | çağrı konvansiyonu | Arg rdi/rsi/...; dönüş rax; callee/caller-saved register'lar. | M04 |
| tail call / TCO | kuyruk çağrısı / optimizasyonu | Son işlem recursive çağrı → frame'siz döngüye dönüş (garanti değil). | M04 |
| function pointer | fonksiyon işaretçisi | Fonksiyon adresini tutan değer; callback/dispatch. | M04 |
| variadic function | değişken argümanlı fonksiyon | `<stdarg.h>` `va_list/va_start/va_arg/va_end`. | M04 |
| dangling pointer | sarkan işaretçi | Ömrü biten nesneye işaret eden pointer (`return &local` `[UB]`). | M04 |
| format string attack | format dizesi saldırısı | `printf(user)` → `%x` sızdırır, `%n` yazar; düzelt: `printf("%s",user)`. | M04 |
| reentrancy | yeniden girilebilirlik | `static`/global durum olmadan eşzamanlı güvenli çağrılabilirlik. | M04 |
| address-of / dereference | adres-of / referans çözme | `&x` adresi alır; `*p` gösterilen nesneye erişir. | M05 |
| pointer arithmetic | işaretçi aritmetiği | `p+1 = p + sizeof(*p)` bayt; `a[i]==*(a+i)`. | M05 |
| array decay | dizi çürümesi | Dizi adının çoğu ifadede ilk eleman adresine dönüşmesi (dizi≠pointer). | M05 |
| void pointer | tipsiz işaretçi | Her nesneyi adresleyebilen, tip taşımayan `void *`. | M05 |
| strict aliasing | katı örtüşme | Farklı tip pointer'ların aynı belleği göstermediği varsayımı; ihlali `[UB]`. | M05 |
| type punning | tip oyunu | Bitleri başka tip olarak yorumlama; UB'siz yol `memcpy`. | M05 |
| const-correctness | const doğruluğu | `const`'un dört pointer katmanı; sağdan-sola okuma. | M05 |
| multi-level indirection | çok seviyeli dolaylılık | `int**`; caller'ın pointer'ını out-param ile değiştirme. | M05 |
| dangling pointer | sarkan işaretçi | Ömrü biten belleğe (free/scope sonrası) işaret eden pointer. | M05 |
| wild pointer | başıboş işaretçi | Geçersiz/rastgele adres tutan başlatılmamış pointer. | M05 |
| use-after-free (UAF) | serbest-sonrası-kullanım | Free edilmiş belleği kullanma; exploit primitifi (CWE-416). | M05 |
| restrict | restrict | Pointer'ın aliaslanmadığı sözü `[C99]`; optimizasyon izni. | M05 |
| arbitrary read/write | keyfi okuma/yazma | Kontrollü pointer ile istenen adresi okuma/yazma exploit primitifi. | M05 |
| NUL terminator | NUL sonlandırıcı | C string'i bitiren `'\0'` (değer 0) baytı. | M06 |
| strlen vs sizeof | strlen/sizeof | İçerik uzunluğu (NUL'a kadar) vs kap boyutu (NUL dahil). | M06 |
| row-major order | satır-öncelikli düzen | Çok boyutlu dizinin satır satır bitişik yerleşimi; `base+(i*cols+j)`. | M06 |
| VLA (variable-length array) | değişken uzunluklu dizi | Runtime boyutlu stack dizisi `[C99]`; stack-clash riski. | M06 |
| buffer overflow | tampon taşması | Dizi sınırı dışına yazım; bitişik belleği/return address'i ezer (CWE-121). | M06 |
| off-by-one | bir-fazla hatası | `<=` yerine `<` gibi 1 elemanlık sınır taşması. | M06 |
| stack canary | yığın kanaryası | Return address öncesi koruyucu değer; taşmayı runtime'da yakalar. | M06 |
| FORTIFY_SOURCE | FORTIFY_SOURCE | Bilinen-boyutlu kopya fonksiyonlarına runtime sınır kontrolü ekleyen sertleştirme. | M06 |
| cache locality | önbellek yerelliği | Ardışık bellek erişiminin cache-dostu olması (row vs column-major). | M06 |
| snprintf | snprintf | Sınır alan + NUL-termine eden + truncation tespit ettiren güvenli format. | M06 |
| heap | yığın (heap) | Dinamik bellek bölgesi; malloc/free yönetir, ömrü manuel. | M07.1 |
| dynamic memory | dinamik bellek | Çalışma zamanında boyutu/ömrü belirlenen, manuel yönetilen bellek. | M07.1 |
| malloc / calloc / realloc / free | malloc ailesi | Heap ayır/sıfırlı-ayır/yeniden-boyutla/serbest-bırak primitifleri. | M07.1 |
| chunk | yığın bloğu | Allocator'ın muhasebe birimi: metadata (prev_size/size) + payload. | M07.1 |
| ptmalloc2 | ptmalloc2 | glibc'nin varsayılan allocator implementasyonu. | M07.1 |
| tcache | tcache | glibc thread-başına küçük serbest chunk LIFO listesi `[2.26+]`. | M07.1 |
| bin | bin | Allocator'ın boyut sınıfına göre serbest chunk listesi (fast/small/large). | M07.1 |
| top chunk | tepe blok | Heap ucundaki büyük serbest blok; istekler buradan kesilir. | M07.1 |
| arena | arena | Bir veya daha çok thread'in paylaştığı heap+bin kümesi. | M07.1 |
| memory leak | bellek sızıntısı | Free edilmeyen, erişilemeyen tahsis; sessiz, birikir (CWE-401). | M07.1 |
| double-free | çift-serbest | Aynı bloğu iki kez free; tcache poisoning primitifi (CWE-415). | M07.1 |
| heap overflow | yığın taşması | Heap bloğunun sınırı dışına yazım; komşu chunk metadata'sını bozar (CWE-787). | M07.1 |
| indeterminate value | belirsiz değer | malloc'ın yazılmamış baytları; okunması buggy (Valgrind "uninitialised"). | M07.1 |
| alignment | hizalama | Bir adresin tip gereksinimine uygun katı olması; malloc `max_align_t`-hizalı. | M07.1 |
| aligned_alloc | aligned_alloc | Belirtilen güçlü hizalamada tahsis `[C11]`; size, alignment'ın katı. | M07.1 |
| fragmentation | parçalanma | Heap'in delik deşik olması; toplam boş yeter ama bitişik blok yok. | M07.1 |
| AddressSanitizer (ASan) | adres sanitizer | Heap/stack OOB, UAF, double-free'yi runtime'da yakalayan derleyici aracı. | M07.1 |
| LeakSanitizer (LSan) | sızıntı sanitizer | Çıkışta bellek sızıntılarını raporlayan ASan bileşeni. | M07.1 |
| redzone | kırmızı bölge | Sanitizer/valgrind'in taşmayı yakalamak için blok etrafına koyduğu tampon. | M07.1 |
| custom allocator | özel ayırıcı | Programın kalıbına göre tasarlanmış, genel malloc'tan hızlı/öngörülebilir ayırıcı. | M07.2 |
| arena / bump allocator | arena / itme ayırıcı | Tek ofseti ileri iterek dağıtan, tek hamlede toptan reset edilen ayırıcı. | M07.2 |
| pool allocator | havuz ayırıcı | Eşit boyutlu blokları O(1) push/pop ile dağıtan, fragmentation'sız ayırıcı. | M07.2 |
| slab allocator | slab ayırıcı | Tek tip için nesne önbelleği; freed nesne tip-şeklinde kalır (kernel kmem_cache). | M07.2 |
| intrusive free list | içsel serbest liste | Boş bloğun kendi içinde "sonraki" pointer'ını tutan serbest liste. | M07.2 |
| align_up | yukarı hizalama | `(n+a-1) & ~(a-1)`; n'i 2'nin kuvveti a'nın katına yuvarlama. | M07.2 |
| mmap / munmap | mmap / munmap | Çekirdekten doğrudan sayfa-hizalı bölge alma/iade etme syscall'ları. | M07.2 |
| MAP_ANONYMOUS | MAP_ANONYMOUS | Dosyasız, sıfır-dolu bellek veren mmap bayrağı. | M07.2 |
| page size | sayfa boyutu | Sanal belleğin birim büyüklüğü (x86-64: 4096B); `sysconf(_SC_PAGESIZE)`. | M07.2 |
| reset (arena) | reset | Arena'nın `used`'ını sıfırlayıp tüm tahsisleri tek hamlede geçersizleştirmesi. | M07.2 |
| dead space | ölü alan | Arena büyümesinde terk edilen, reset'e kadar geri gelmeyen eski blok. | M07.2 |
| struct | yapı | Farklı tipteki üyeleri tek bir kayıtta (aggregate) gruplayan tip. | M08 |
| padding | dolgu | Üyeleri hizalamak için araya giren, değeri belirsiz baytlar. | M08 |
| alignment (struct) | hizalama | Bir tipin/üyenin yerleşmesi gereken adres katı; `_Alignof`. | M08 |
| offsetof | offsetof | Bir üyenin struct başına göre bayt ofsetini veren makro. | M08 |
| designated initializer | adlandırılmış başlatıcı | `{.x=1}` — alanı adıyla set etme; adsızlar sıfırlanır `[C99]`. | M08 |
| union | birleşim | Üyeleri aynı depolamada üst üste bindiren; sizeof = en büyük üye. | M08 |
| bitfield | bit alanı | Bir integer içine bit-genişlikli alanlar paketleyen üye (impl-defined sıra). | M08 |
| packed | packed | Tüm padding'i kaldıran GCC/Clang eklentisi; misaligned üye riski. | M08 |
| opaque type | opak tip | Alanları yalnızca .c'de görünen, header'da incomplete tip ile encapsulation. | M08 |
| vtable | sanal tablo | Function pointer tablosu; C'de polimorfik dispatch (virtual). | M08 |
| tagged union | etiketli birleşim | enum tag + union; aktif üyeyi taşıyarak type confusion'ı önler. | M08 |
| type confusion | tip karışıklığı | Bir tipi başka tip olarak yorumlama; exploit primitifi (CWE-843). | M08 |
| padding infoleak | dolgu sızıntısı | Init-edilmemiş struct padding'inin dışarı kopyalanması (CWE-908/CWE-200). | M08 |
| first-member trick | ilk-üye numarası | Base'i ilk üye yaparak C'de inheritance/upcast (adres aynı). | M08 |
| file descriptor (fd) | dosya tanımlayıcı | Çekirdek open-file tablosuna küçük tamsayı indeks (0/1/2=stdin/out/err). | M09 |
| stream (FILE*) | akım | stdio'nun fd üstüne tampon+durum saran taşınabilir nesnesi. | M09 |
| buffering | tamponlama | Yazımı bellekte biriktirip toplu flush etme (_IOFBF/_IOLBF/_IONBF). | M09 |
| fflush | fflush | stdio tamponunu çekirdeğe boşaltma. | M09 |
| short count | kısa sayım | read/write'ın istenenden az bayt aktarması; döngü gerektirir. | M09 |
| EINTR | EINTR | Sinyalin kestiği syscall hatası; işlem yeniden denenmeli. | M09 |
| errno | errno | Son başarısız çağrının hata kodunu tutan global; perror/strerror çevirir. | M09 |
| lseek | lseek | fd'nin okuma/yazma ofsetini değiştiren syscall (random access). | M09 |
| dup / dup2 | dup/dup2 | Bir fd'yi başka numaraya kopyalama; '>' yönlendirmesinin temeli. | M09 |
| pipe | boru | Çekirdekte tek-yönlü bayt kanalı; iki fd (oku/yaz). | M09 |
| mmap I/O | mmap G/Ç | Dosyayı belleğe eşleyip bayt dizisi gibi okuma/yazma. | M09 |
| fsync / msync | fsync/msync | Çekirdek/eşlenmiş tamponu diske zorlama (durability). | M09 |
| TOCTOU | TOCTOU | Kontrol-zamanı/kullanım-zamanı yarışı; symlink ile dosya saldırısı (CWE-367). | M09 |
| path traversal | yol aşımı | `../` ile izinli dizin dışına çıkma saldırısı (CWE-22). | M09 |
| preprocessor | önişlemci | Derlemeden önce metin düzeyinde çalışan, tipsiz değiştirme aşaması. | M10 |
| macro (function-like) | makro (fonksiyon-benzeri) | Parametreli metin değişimi; tip/scope bilmez, parantez şart. | M10 |
| multiple evaluation | çoklu değerlendirme | Makro argümanının birden çok kez açılması; yan etki tekrarı. | M10 |
| stringize (#) | dizgeleme | Makro argümanını string literaline çeviren `#` operatörü. | M10 |
| token paste (##) | token kaynaştırma | İki token'ı tek identifier'a birleştiren `##` operatörü. | M10 |
| do-while(0) idiom | do-while(0) deyimi | Çok-deyimli makroyu tek deyim yapan; if/else güvenli sarmalama. | M10 |
| include guard | include koruması | `#ifndef/#define/#endif` ile header'ın TU başına bir kez işlenmesi. | M10 |
| pragma once | pragma once | Include guard'ın kısa, standart-dışı ama yaygın muadili. | M10 |
| conditional compilation | koşullu derleme | `#if/#ifdef` ile derleme-zamanı kod seçimi/eleme. | M10 |
| feature-test macro | özellik-test makrosu | `_POSIX_C_SOURCE` gibi API açan koşullu-derleme bayrağı. | M10 |
| variadic macro | değişken-argümanlı makro | `__VA_ARGS__` ile değişken argüman alan makro `[C99]`. | M10 |
| X-Macro | X-Makro | Tek listeyi farklı X() ile replay ederek senkron kod üretme deseni. | M10 |
| reachable assertion | erişilebilir assert | Saldırgan girdisiyle tetiklenip abort eden assert; DoS (CWE-617). | M10 |
| linked list | bağlı liste | Düğümlerin pointer'la birbirine bağlandığı dinamik dizilim. | M11.1 |
| doubly-linked list | çift-bağlı liste | prev+next taşıyan; iki uçtan O(1); deque olarak da kullanılır. | M11.1 |
| stack (LIFO) | yığın | Son-giren-ilk-çıkar; push/pop tek uçtan O(1). | M11.1 |
| queue (FIFO) | kuyruk | İlk-giren-ilk-çıkar; ring-buffer ile O(1) enqueue/dequeue. | M11.1 |
| deque | çift-uçlu kuyruk | İki uçtan da ekle/çıkar; doubly-linked list ile doğal. | M11.1 |
| ring buffer | dairesel tampon | head+count ile saran (modulo) dizi; kaydırmasız FIFO. | M11.1 |
| priority queue | öncelik kuyruğu | En öncelikli elemanı O(1) veren; binary heap ile O(log n) ekle/çıkar. | M11.1 |
| binary heap | ikili yığın | parent<=children dizisi; çocuk 2i+1/2i+2; sift up/down O(log n). | M11.1 |
| amortized O(1) | amortize O(1) | Kapasite ikiye katlamayla N işlemin toplam O(N) olması. | M11.1 |
| intrusive list | içsel liste | Link node'u veri struct'ının içinde; liste malloc etmez (list_head). | M11.1 |
| container_of | container_of | Gömülü üye pointer'ından kapsayan struct'a dönen makro (offsetof). | M11.1 |
| iterator invalidation | yineleyici geçersizleşmesi | İterasyonda elemanı silip dangling pointer'la devam etme (UAF). | M11.1 |
| cache locality | önbellek yerelliği | Bitişik erişimin dağınık (pointer-chasing) erişimden hızlı olması. | M11.1 |
| unbounded growth (DoS) | sınırsız büyüme | Yapıya sınırsız ekleme → bellek tükenme servis dışı (CWE-770). | M11.1 |
| hash table | hash tablosu | Anahtarı dizi indeksine eşleyip beklenen O(1) erişim sağlayan yapı. | M11.2 |
| hash function | hash fonksiyonu | Anahtarı sabit-boyut sayıya indiren; iyi olanı uniform+avalanche. | M11.2 |
| FNV-1a | FNV-1a | xor-sonra-çarp ile karıştıran hızlı, kriptografik-olmayan hash. | M11.2 |
| avalanche | çığ etkisi | Girdideki tek bit değişiminin çıktının yarısını değiştirmesi. | M11.2 |
| bucket | kova | Hash tablosunda bir indeksin tuttuğu girdi(ler). | M11.2 |
| separate chaining | ayrı zincirleme | Çakışanları bucket'taki linked list'te tutma. | M11.2 |
| open addressing | açık adresleme | Çakışmada bir sonraki boş slota probe etme (tek dizi). | M11.2 |
| linear probing | doğrusal sondalama | Çakışmada ardışık slotları sırayla deneme. | M11.2 |
| tombstone | mezar taşı | Open addressing'de silinen slotun probe-zincirini korumak için işareti. | M11.2 |
| load factor | yük faktörü | len/cap; eşiği aşınca resize+rehash tetiklenir. | M11.2 |
| rehash | yeniden hash | Resize'da tüm anahtarların yeni bucket dizisine taşınması. | M11.2 |
| collision-DoS | çakışma-DoS | Saldırgan craft'lı çakışan anahtarlarla O(1)'i O(n)'e çökertir (hash flooding, CWE-407). | M11.2 |
| hash randomization | hash rastgeleleştirme | Per-process random seed ile çakışmanın önceden hesaplanmasını önleme. | M11.2 |
| SipHash | SipHash | DoS-dirençli keyed (anahtarlı) kriptografik PRF hash. | M11.2 |
| binary search tree (BST) | ikili arama ağacı | sol<kök<sağ; in-order=sıralı; arama O(height). | M11.3 |
| in-order traversal | orta-sıra dolaşma | sol→kök→sağ; BST'de sıralı çıktı verir. | M11.3 |
| degenerate tree | dejenere ağaç | Sıralı girdiyle listeye çöken BST (height=n, O(n)). | M11.3 |
| rotation | rotasyon | Sıralamayı bozmadan dengeyi O(1)'de restore eden ağaç dönüşümü. | M11.3 |
| AVL tree | AVL ağacı | Height-balanced BST (|bf|≤1); rotasyonla O(log n) garanti. | M11.3 |
| balance factor | denge faktörü | h(sol)-h(sağ); AVL'de {-1,0,+1} olmalı. | M11.3 |
| Red-Black tree | kırmızı-siyah ağaç | Renk-invariantlı dengeli BST; az rotasyon (std::map, rbtree). | M11.3 |
| black-height | siyah-yükseklik | RB'de kök→yaprak yolundaki siyah node sayısı (eşit olmalı). | M11.3 |
| in-order successor | ardıl | Bir node'dan büyük en küçük anahtar (sağ alt-ağacın min'i). | M11.3 |
| range query | aralık sorgusu | [lo,hi] arası anahtarlar; ağaçta O(log n+k), hash yapamaz. | M11.3 |
| tree sort | ağaç sıralaması | BST'ye ekle + in-order = sıralı (ort. O(n log n)). | M11.3 |
| uncontrolled recursion | kontrolsüz özyineleme | Derinliği sınırsız özyineleme; derin girdide stack overflow DoS (CWE-674). | M11.3 |
| trie (prefix tree) | önek ağacı | Anahtarı karakter-yolu olarak tutan; prefix sorgu O(uzunluk). | M11.4a |
| skip list | atlamalı liste | Sıralı liste + rastgele ekspres şeritler; beklenen O(log n), rotasyonsuz. | M11.4a |
| probabilistic data structure | olasılıksal yapı | Beklenen-değer garantili (rastgelelik/hata oranıyla) yapı. | M11.4a |
| bloom filter | bloom filtresi | Bit-array + k hash; false-negative yok, false-positive var; az bellek. | M11.4a |
| false positive / negative | yanlış pozitif/negatif | "Var" dediği halde yok / "yok" dediği halde var. | M11.4a |
| double hashing | çift hash | k bağımsız hash yerine h1+i·h2 ile k konum üretme. | M11.4a |
| longest-prefix match | en-uzun-önek eşleme | Girdinin sözlükteki en uzun önekini bulma (IP routing, trie). | M11.4a |
| resource exhaustion | kaynak tüketimi | Bellek/CPU'yu sınırsız tüketerek servis dışı bırakma (CWE-400). | M11.4a |
| memory amplification | bellek amplifikasyonu | Küçük girdiyle orantısız bellek tahsis ettirme (DoS). | M11.4a |
| B-tree | B-ağacı | Çok-yollu dengeli arama ağacı; node=disk bloğu, az I/O (DB/FS index). | M11.4b |
| B+ tree | B+ ağacı | B-tree varyantı: veri yapraklarda + yaprak zinciri (range scan). | M11.4b |
| node split | düğüm bölme | B-tree'de dolu node'u ortancayı yukarı çıkararak ikiye ayırma. | M11.4b |
| graph | çizge | Vertex + edge; ağacın genellemesi (döngü, çok-ebeveyn). | M11.4b |
| adjacency list/matrix | komşuluk listesi/matrisi | Graph temsili: O(V+E) seyrek vs O(V²) yoğun. | M11.4b |
| BFS | enine arama | Queue ile seviye-seviye gezme; ağırlıksız en-kısa yol. | M11.4b |
| DFS | derinine arama | Stack/recursion ile derinlik-ilk gezme; cycle/topo/bileşen. | M11.4b |
| visited set | ziyaret kümesi | Tekrar ziyareti önler; döngüde sonsuzu/üstel patlamayı engeller. | M11.4b |
| back edge | geri kenar | DFS'te gray (stack'teki) düğüme kenar; yönlü graph'ta cycle işareti. | M11.4b |
| topological sort | topolojik sıralama | DAG'ı bağımlılık sırasına dizme (cycle varsa reddet). | M11.4b |
| ReDoS | ReDoS | Regex NFA'da catastrophic backtracking → üstel CPU DoS (CWE-1333). | M11.4b |
| asymptotic analysis | asimptotik analiz | Girdi büyürken iş miktarının büyüme sınıfı (sabit çarpan/donanımdan bağımsız). | M12.1 |
| Big-O / Omega / Theta | O / Ω / Θ | Üst sınır / alt sınır / sıkı (ikisi birden) sınır. | M12.1 |
| worst/average/best case | en kötü/ortalama/en iyi durum | Girdi durumu ekseni; O/Ω/Θ'dan AYRI (her durum için ayrı Θ olabilir). | M12.1 |
| amortized analysis | amortize analiz | Bazen pahalı işlemin işlem-başı ortalama maliyeti (aggregate: toplam iş / sayı). | M12.1 |
| comparison sort lower bound | karşılaştırmalı sort alt sınırı | Yalnız karşılaştıran her sort ≥ Ω(n log n) (bilgi-teorik, log₂(n!)). | M12.1 |
| stable sort | kararlı sıralama | Eşit anahtarlar giriş sırasını korur (çok-anahtarlı sıralamada şart). | M12.1 |
| in-place | yerinde | O(1) ek bellekle çalışan algoritma (heap ✔, merge ✘). | M12.1 |
| adaptive sort | uyarlanır sıralama | Kısmen sıralı girdide hızlanan (insertion: sıralıda Θ(n)). | M12.1 |
| insertion sort | ekleme sıralaması | Stable, adaptif, O(n²); küçük/nearly-sorted için ideal. | M12.1 |
| merge sort | birleştirmeli sıralama | Stable, garantili Θ(n log n), O(n) aux; D&C. | M12.1 |
| quicksort | hızlı sıralama | Ortalama Θ(n log n), worst O(n²); median-of-three + partition. | M12.1 |
| median-of-three | üçün ortancası | Pivot = {ilk,orta,son} ortancası; sıralı-girdi O(n²) tuzağını azaltır. | M12.1 |
| heapsort | yığın sıralaması | Yerinde, garantili Θ(n log n); max-heap + sift-down (M11.1). | M12.1 |
| counting sort | sayma sıralaması | Karşılaştırmasız O(n+k); değeri indekse çevirir, O(k) bellek. | M12.1 |
| binary search | ikili arama | Sıralı dizide O(log n) arama; orta nokta lo+(hi-lo)/2. | M12.1 |
| lower_bound / upper_bound | alt/üst sınır | İlk (≥v) / ilk (>v) indeks; [lower,upper) = v'ye eşit aralık. | M12.1 |
| comparator (qsort) | karşılaştırıcı | <0/0/>0 dönen function pointer; (a>b)-(a<b), ASLA a-b (taşar). | M12.1 |
| introsort | introspektif sıralama | quicksort + derinlik-limitinde heapsort + küçükte insertion; O(n log n) garanti. | M12.1 |
| algorithmic complexity attack | algoritmik karmaşıklık saldırısı | Girdiyi worst-case'e zorlayıp CPU tüketme (CWE-407; quicksort O(n²)). | M12.1 |
| midpoint overflow bug | orta-nokta taşma hatası | (lo+hi)/2 signed overflow (UB); fix lo+(hi-lo)/2 (Bloch 2006, JDK). | M12.1 |
| algorithm paradigm | algoritma paradigması | Problem çözme kalıbı (recursion/D&C/DP/greedy/backtracking). | M12.2 |
| memoization | not-alma | Top-down DP: her alt-problemi bir kez hesapla, cache'le (üstel→polinom). | M12.2 |
| tabulation | tablolama | Bottom-up DP: taban durumdan iteratif doldur; recursion'sız, O(1) bellek mümkün. | M12.2 |
| dynamic programming | dinamik programlama | Optimal substructure + overlapping subproblems olan problemi tabloyla çöz. | M12.2 |
| optimal substructure | optimal alt-yapı | Optimal çözüm, alt-problemlerin optimal çözümlerinden kurulur. | M12.2 |
| overlapping subproblems | çakışan alt-problemler | Aynı alt-problem tekrar tekrar ortaya çıkar (DP'nin 2. ön koşulu). | M12.2 |
| divide and conquer | böl ve fethet | Bağımsız alt-problemlere böl, çöz, birleştir (merge sort, fast-pow). | M12.2 |
| Master theorem | Master teoremi | T(n)=a·T(n/b)+f(n) reküransını üç vakayla çözme. | M12.2 |
| greedy algorithm | açgözlü algoritma | Her adımda yerel-en-iyi seç; ancak greedy-choice property kanıtlanırsa optimal. | M12.2 |
| greedy-choice property | açgözlü-seçim özelliği | Yerel-en-iyi seçimin global optimalin parçası olması (exchange argument). | M12.2 |
| backtracking | geri-izleme | Kısmi çözümleri sistematik dene, olamayacak dalı erken kes (prune), durumu geri al. | M12.2 |
| pruning | budama | Backtracking'de olanaksız/kötü dalı keşfetmeden eleme (üsteli pratikleştirir). | M12.2 |
| edit distance (Levenshtein) | düzenleme mesafesi | İki string arası min insert/delete/replace; DP, diff/spellcheck motoru. | M12.2 |
| ReDoS | ReDoS | Regex catastrophic backtracking → üstel CPU (budamasız backtracking; CWE-1333). | M12.2 |
| uncontrolled recursion | denetimsiz özyineleme | Derinlik limiti olmayan recursion → stack overflow (CWE-674). | M12.2 |
| weighted graph | ağırlıklı çizge | Her kenarı bir maliyet/ağırlık taşıyan graph (shortest-path/MST için). | M12.3a |
| relaxation | gevşetme | dist[v]=min(dist[v], dist[u]+w(u,v)); tüm shortest-path algoritmalarının çekirdeği. | M12.3a |
| Dijkstra | Dijkstra | Greedy tek-kaynak en kısa yol (kenar≥0); min-heap, O((V+E)log V). | M12.3a |
| Bellman-Ford | Bellman-Ford | DP tek-kaynak en kısa yol; negatif kenar + negatif-cycle tespiti; O(V·E). | M12.3a |
| Floyd-Warshall | Floyd-Warshall | DP all-pairs en kısa yol; ara-düğüm k; O(V³). | M12.3a |
| negative cycle | negatif çevrim | Toplam ağırlığı negatif döngü; sonlu en kısa yolu bozar (Bellman-Ford tespit). | M12.3a |
| minimum spanning tree (MST) | minimum kapsayan ağaç | Tüm düğümleri minimum toplam ağırlıkla bağlayan V-1 kenarlı ağaç. | M12.3a |
| Kruskal | Kruskal | Greedy MST: kenarları sırala + union-find ile döngüsüz ekle; O(E log E). | M12.3a |
| Prim | Prim | Greedy MST: düğüm büyüt + min-heap; Kruskal ile aynı toplam ağırlık. | M12.3a |
| cut property | kesim özelliği | Herhangi bir kesimi geçen en hafif kenar bir MST'dedir (greedy ispatı). | M12.3a |
| union-find (DSU) | birleştir-bul | Ayrık küme partition'ı; path compression + union by rank → amortized α(n). | M12.3a |
| topological sort | topolojik sıralama | DAG'ı bağımlılık sırasına dizme (Kahn/indegree); emitted<V → cycle. | M12.3a |
| adjacency list/matrix | komşuluk listesi/matrisi | Seyrek O(V+E) list vs yoğun O(V²) matris graph temsili. | M12.3a |
| shortest-path tree | en-kısa-yol ağacı | parent[] ile kaydedilen, yol geri-izlemeye izin veren ağaç. | M12.3a |
| string matching | dizgi eşleme | Bir metinde bir deseni (substring) bulma problemi. | M12.3b |
| KMP | KMP | Knuth-Morris-Pratt; failure-function ile no-backtrack O(n+m) eşleme. | M12.3b |
| failure function (LPS) | hata fonksiyonu | LPS[i]=pat[0..i]'nin en uzun proper prefix=suffix uzunluğu (KMP kaydırması). | M12.3b |
| Rabin-Karp | Rabin-Karp | Rolling-hash eşleme; ortalama O(n+m), hash tutunca memcmp ile doğrula. | M12.3b |
| rolling hash | yuvarlanan hash | Pencere kayarken O(1) güncellenen polinom hash (öndekini çıkar, yeniyi ekle). | M12.3b |
| spurious hit | sahte eşleşme | Farklı dizgilerin aynı hash'e düşmesi; doğrulanmazsa yanlış pozitif. | M12.3b |
| Boyer-Moore | Boyer-Moore | Sağdan karşılaştırma + bad-character sıçraması; pratikte sublinear (grep). | M12.3b |
| bad-character rule | kötü-karakter kuralı | Mismatch'te kötü karakteri desendeki son konumuna hizalayarak atlama. | M12.3b |
| DFA (string matching) | DFA (eşleme) | KMP failure-function'ın açık hâli: durum×karakter→durum tablosu, backtrack-siz. | M12.3b |
| RE2 / non-backtracking engine | RE2 / backtrack-siz motor | Finite-automaton regex motoru; lineer zaman, ReDoS imkânsız. | M12.3b |
| algorithm design methodology | algoritma tasarım metodolojisi | 6 adım: spesifikasyon→paradigma→formalize→uygula+invariant→analiz→sertleştir. | M12.4 |
| automaton (DFA/NFA) | otomata | Sonlu durum makinesi; DFA tek-geçişli, NFA çok-durumlu (set-simülasyon lineer). | M12.4 |
| lexer / tokenizer | sözcüksel çözümleyici | Karakter akışını token'lara çeviren FSM (regular dil). | M12.4 |
| recursive descent parser | özyinelemeli inişli ayrıştırıcı | Her gramer kuralı → bir fonksiyon; CFG/nested yapı (LL(1)). | M12.4 |
| grammar (CFG) | dilbilgisi | Üretim kuralları; hem dil tanımı hem parser iskeleti; öncelik=katman. | M12.4 |
| left recursion | sol özyineleme | `A:=A x` — recursive descent'te sonsuz döngü; sağ-tekrara çevrilir. | M12.4 |
| table-driven FSM | tablo-tabanlı FSM | Geçiş = table[state][class] (tek indexed load, dalsız, denetlenebilir). | M12.4 |
| Thompson NFA | Thompson NFA | Regex → NFA; set-simülasyonu O(n·m) lineer; ReDoS-proof (RE2). | M12.4 |
| parser differential | ayrıştırıcı farkı | İki parser'ın aynı girdiyi farklı yorumlaması → smuggling (CWE-444). | M12.4 |
| request smuggling | istek kaçakçılığı | Tutarsız HTTP parse → gizli ikinci istek, güvenlik bypass (CWE-444). | M12.4 |
| overlong encoding | aşırı-uzun kodlama | Bir kod noktasını gereğinden uzun UTF-8 ile yazma; filtre bypass (CWE-176). | M12.4 |
| system call (syscall) | sistem çağrısı | User space → kernel'e tek kapı; numara rax'te, `syscall` opcode trap eder. | M13.1 |
| user space / kernel space | kullanıcı/çekirdek alanı | Ayrıcalıksız izole kod (ring 3) vs ayrıcalıklı paylaşılan çekirdek (ring 0). | M13.1 |
| errno | errno | Başarısız syscall'ın hata kodu (thread-local); hemen okunmalı. | M13.1 |
| fork | fork | Süreci COW kopyalar; iki kez döner (child 0, parent child-pid). | M13.1 |
| exec family | exec ailesi | Süreç image'ini yeni programla değiştirir; başarılıysa geri dönmez. | M13.1 |
| wait / waitpid | wait/waitpid | Çocuğun exit status'unu toplar (reaping); zombie'yi temizler. | M13.1 |
| exit status macros | çıkış durum makroları | WIFEXITED/WEXITSTATUS, WIFSIGNALED/WTERMSIG (ham kod değil). | M13.1 |
| zombie process | zombie süreç | Çıkmış ama wait edilmemiş çocuk (state Z, PID tutar; sızıntı). | M13.1 |
| orphan process | öksüz süreç | Ebeveyni ölen çocuk; init/PID 1 (subreaper) tarafından evlat edinilir. | M13.1 |
| copy-on-write (COW) | yazınca-kopyala | fork sonrası sayfalar paylaşılır+RO; yazınca kopyalanır (ucuz fork). | M13.1 |
| real vs effective uid | gerçek/etkin uid | Kim başlattı vs izin kontrolünde kullanılan; setuid → effective=owner. | M13.1 |
| setuid binary | setuid ikili | Effective-uid'i sahibine (root) yükselten program; privilege yüzeyi. | M13.1 |
| OS command injection | OS komut enjeksiyonu | system()/popen()'a shell metakarakteri → keyfi komut (CWE-78). | M13.1 |
| fork bomb | fork bombası | Sınırsız fork → süreç/PID tükenmesi DoS (CWE-400; setrlimit savunma). | M13.1 |
| /proc | /proc | Kernel'in virtual filesystem'i; süreç introspection (ps/top/strace kaynağı). | M13.1 |
| signal | sinyal | Kernel'in sürece asenkron olay bildirimi (SIGINT/SIGCHLD/SIGTERM...). | M13.2 |
| sigaction | sigaction | Taşınabilir signal handler kurulumu (SA_RESTART, mask, kalıcı disposition). | M13.2 |
| async-signal-safety | asenkron-sinyal-güvenliği | Handler'da yalnız AS-safe fonksiyon (write evet; printf/malloc HAYIR). | M13.2 |
| volatile sig_atomic_t | volatile sig_atomic_t | Handler↔main paylaşılan flag tipi (cache'lenmez + atomik tek erişim). | M13.2 |
| EINTR / SA_RESTART | EINTR / SA_RESTART | Kesilen syscall -1/EINTR döner; SA_RESTART ile kernel otomatik yeniden başlatır. | M13.2 |
| signal mask / pending | sinyal maskesi / bekleyen | sigprocmask ile bloklanan sinyal pending olur; unblock'ta teslim. | M13.2 |
| SIGCHLD reaping | SIGCHLD ile toplama | SIGCHLD handler'da waitpid(WNOHANG) döngüsü → otomatik zombie temizleme. | M13.2 |
| setjmp / longjmp | setjmp/longjmp | Non-local jump (C'nin throw/catch); frame'leri atlar (temizlik çalışmaz). | M13.2 |
| longjmp clobber | longjmp clobber | setjmp-longjmp arası değiştirilen non-volatile local → UB (volatile gerek). | M13.2 |
| self-pipe trick | self-pipe hilesi | Handler pipe'a byte yazar; select/epoll sinyali I/O gibi okur (yarışsız). | M13.2 |
| signal handler race | sinyal handler yarışı | Handler'ın AS-unsafe çağrısı ana kodu kesince reentrancy → RCE (CWE-364). | M13.2 |
| thread | iş parçacığı | Aynı adres uzayını paylaşan yürütme akışı; stack/regs/errno özel, heap/.data/fd paylaşılır. | M14.1 |
| data race | veri yarışı | İki thread'in senkronizasyonsuz çakışan erişimi (≥1 yazı) = UB (C11 Bolum 5.1.2.4). | M14.1 |
| mutex | karşılıklı dışlama kilidi | Kritik bölgeyi tek sahibe kilitler; lock/unlock happens-before kurar. | M14.1 |
| condition variable | koşul değişkeni | "Predicate sağlanana kadar uyu"; while-predicate + mutex-içi signal zorunlu. | M14.1 |
| spurious wakeup | sahte uyanma | cond_wait sebepsiz uyanabilir → predicate while ile yeniden kontrol edilir. | M14.1 |
| semaphore | semafor | Sayan kilit (N geçiş); eşzamanlılık tavanı, sahipsiz signalling (sem_wait/post). | M14.1 |
| rwlock | okur-yazar kilidi | Çok okur eşzamanlı / tek yazar dışlamalı; okuma-ağırlıklı state. | M14.1 |
| deadlock | kilitlenme | 4 Coffman koşulu (ABBA döngüsü); süresiz asılma = DoS; global kilit sırası ile kır. | M14.1 |
| TOCTOU | kontrol-kullanım yarışı | check-then-use double-fetch yarışı (CWE-367); kernel UAF/privesc kaynağı. | M14.1 |
| thread pool | iş parçacığı havuzu | Sabit worker + task kuyruğu; per-task thread yerine; sunucu worker modeli. | M14.1 |
| atomic / _Atomic | atomik | C11 bölünmez RMW; mutex'siz race-free; x86'da lock-prefix komut. | M14.2 |
| memory order | bellek sırası | relaxed/acquire-release/seq_cst; atomik etrafındaki erişimlerin görünürlük sırası. | M14.2 |
| acquire-release | edin-bırak | release-store öncesi yazılar, onu gören acquire-load sonrası görünür (publish/consume). | M14.2 |
| relaxed ordering | gevşek sıra | atomiklik var ama sıralama yok; saf sayaç doğru, flag/publish için yanlış. | M14.2 |
| CAS (compare-exchange) | karşılaştır-takas | yalnızca değer değişmediyse atomik yaz; lock-free yapıların temel taşı; weak döngüde. | M14.2 |
| ABA problem | ABA problemi | değer A→B→A → CAS kanar (değer aynı ama dünya değişti); UAF/bozulma kaynağı. | M14.2 |
| false sharing | yanlış paylaşım | farklı değişkenler aynı cache line'da → MESI bounce; alignas(64) ile çöz. | M14.2 |
| spinlock | dönen kilit | atomic_flag test-and-set; çekişmede uyumaz, busy-wait; çok-kısa kritik bölge. | M14.2 |
| Treiber stack | Treiber yığını | tek-CAS-döngülü lock-free stack (1986); ABA için hazard ptr/RCU gerekir. | M14.2 |
| socket | soket | Ağ yığınına açılan fd; AF_INET + SOCK_STREAM(TCP)/SOCK_DGRAM(UDP). | M15.1 |
| TCP (SOCK_STREAM) | TCP | Bağlantı-yönelimli, güvenilir, sıralı byte stream; mesaj sınırı yok. | M15.1 |
| UDP (SOCK_DGRAM) | UDP | Bağlantısız datagram; güvencesiz/sırasız ama mesaj sınırı korunur. | M15.1 |
| accept | accept | Dinleyen soketten o bağlantı için YENİ fd döndürür; dinleyici açık kalır. | M15.1 |
| network byte order | ağ byte sırası | Wire = big-endian; htons/htonl giderken, ntohs/ntohl gelirken; htonl→bswap. | M15.1 |
| framing | çerçeveleme | Byte stream'den mesaj kurtarma (uzunluk-öneki/sınırlayıcı); TCP'de zorunlu. | M15.1 |
| short read/write | kısa okuma/yazma | write/read istenenden az aktarabilir; write_all/read_n döngüsü gerekir. | M15.1 |
| getaddrinfo | getaddrinfo | Modern IPv4+IPv6 thread-safe isim çözümleme; gethostbyname deprecated. | M15.1 |
| head-of-line blocking | sıra-başı tıkanması | Tek-thread blocking sunucuda yavaş bağlantı diğerlerini bekletir. | M15.1 |
| Slowloris | Slowloris | Yavaş kısmi istekle bağlantı/thread havuzu tüketme (Layer-7 DoS, CWE-400). | M15.1 |
| SYN flood | SYN seli | Sahte SYN'lerle yarı-açık bağlantı backlog'unu tüketme; SYN cookie ile savun. | M15.1 |
| O_NONBLOCK / EAGAIN | bloklamayan I/O | Bloklayacak çağrı -1/EAGAIN döner (normal kontrol akışı); event-driven temeli. | M15.2 |
| epoll | epoll | Linux O(ready) olay bildirimi; epoll_create1/ctl/wait; C10K çözümü (nginx/Redis). | M15.2 |
| poll / select | poll/select | Taşınabilir multiplexing; poll O(n) tarama, select FD_SETSIZE 1024 limiti. | M15.2 |
| level vs edge triggered | LT/ET | LT veri kaldıkça raporlar; ET geçişte bir kez → non-blocking + drain-to-EAGAIN şart. | M15.2 |
| reactor pattern | reactor | Event loop + fd→callback tablosu; libevent/libuv/nginx yapısı. | M15.2 |
| C10K problem | C10K | 10K eşzamanlı bağlantıyı thread-per-conn ile tutamama; epoll event loop çözer. | M15.2 |
| HTTP framing | HTTP çerçeveleme | İstek başlık bloğu \r\n\r\n ile biter; yanıt Content-Length ile sınırlanır. | M15.2 |
| request smuggling | istek kaçırma | CL/TE belirsiz framing'i farklı yorumlama → ikinci istek kaçırma (CWE-444). | M15.2 |
| signalfd / self-pipe→epoll | sinyal-fd | Sinyali event loop'a fd olarak sokma; yarışsız sinyal işleme (M13.2 kapanışı). | M15.2 |
| buffer overflow | tampon taşması | Buffer sınırını aşan yazma bitişik veriyi/dönüş adresini ezer (CWE-121/787). | M16.1 |
| return address overwrite | dönüş adresi ezme | Stack overflow saved return address'i ezerek kontrol akışını çalar → RCE. | M16.1 |
| stack canary | yığın kanaryası | buffer↔ret arası gizli değer; dönüşte bozulmuşsa abort (__stack_chk_fail, exit 134). | M16.1 |
| format string bug | format string açığı | printf(user): %p stack okur (leak), %n yazar (ret/GOT) → RCE (CWE-134); fix %s. | M16.1 |
| NX / DEP | NX/DEP | Stack çalıştırılamaz (GNU_STACK RW) → enjekte shellcode çalışmaz → ROP'a zorlar. | M16.1 |
| ASLR / PIE | ASLR/PIE | Adresleri rastgeleleştir (ET_DYN); exploit adres sızdırma gerektirir. | M16.1 |
| RELRO | RELRO | GOT'u salt-okunur yap (BIND_NOW) → GOT-overwrite zorlaşır. | M16.1 |
| FORTIFY_SOURCE | FORTIFY | Bilinen-boyut strcpy/sprintf'i *_chk'e çevirir, %n engeller (-D_FORTIFY_SOURCE=2). | M16.1 |
| defense in depth | savunma derinliği | Tek mitigation'a güvenme; canary+NX+ASLR+RELRO+FORTIFY+bounded I/O katmanları. | M16.1 |
| malloc chunk | chunk | Tahsisatın allocator kaydı: [prev_size][size\|flags][user]; size 16-align, low3=flag. | M16.2 |
| chunk size flags | boyut flag'leri | PREV_INUSE(0x1)/IS_MMAPPED(0x2)/NON_MAIN_ARENA(0x4); size'ın alt 3 biti. | M16.2 |
| tcache | thread cache | Boyut-sınıfı LIFO singly-linked free listesi; free→head, malloc←head (deterministik). | M16.2 |
| heap overflow | heap taşması | Heap buffer sınırını aşma; ilk kurban bitişik chunk metadata (CWE-122/787). | M16.2 |
| use-after-free (UAF) | serbest-sonrası kullanım | free edilen pointer'ı kullanma; reclaim→kod pointer ez→hijack (CWE-416). | M16.2 |
| double-free | çift serbest | Aynı pointer'ı iki kez free; tcache-key abort eder (CWE-415). | M16.2 |
| tcache key | tcache anahtarı | glibc 2.29+: free chunk'ın 2. quadword'üne tcache adresi → double-free tespiti. | M16.2 |
| safe-linking | güvenli-bağlama | glibc 2.32+: fd = (pos>>12) ^ ptr maskesi; naif poison'ı misaligned yapar. | M16.2 |
| tcache poisoning | tcache zehirleme | free chunk fd'sini ez → malloc keyfi adres döndürür (write-what-where); leak gerektirir. | M16.2 |
| integer overflow chain | tamsayı taşma zinciri | count*size unsigned wrap (tanımlı) → küçük malloc + büyük yazma → heap overflow (CWE-190→122). | M16.2 |
| hardened allocator | sertleştirilmiş allocator | Canary+magic+guard ile overflow/UAF/double-free tespit eden tahsis katmanı. | M16.2 |
| poison-on-free | serbestte zehirleme | free'de belleği çöple doldur + magic'i çevir → UAF/double-free görünür olur. | M16.2 |
| code reuse attack | kod yeniden kullanım | NX shellcode'u öldürünce var olan kodu yeniden kullanma (ret2win/ROP/ret2libc). | M16.3 |
| gadget | gadget | `ret`/`jmp reg` ile biten kısa komut dizisi; ROP'un yapı taşı (pop rdi;ret=5f c3). | M16.3 |
| ROP | dönüş-yönelimli prog. | Gadget'ları stack'te dizip `ret`'lerle zincirleme; NX'i tamamen aşar (Shacham 2007). | M16.3 |
| ret2win | ret2win | Dönüş adresini normalde çağrılmayan bir fonksiyona çevirme (en basit kod reuse). | M16.3 |
| ret2plt | ret2plt | Import'lu fonksiyonu PLT stub'ından çağırma (sabit adres, libc leak gerekmez). | M16.3 |
| ret2libc | ret2libc | libc fonksiyonunun runtime adresini çağırma; ASLR'de leak şart (ret2plt'in leaklı hâli). | M16.3 |
| JOP | atlama-yönelimli prog. | `ret` yerine `jmp reg` gadget'ları; dispatcher gadget sürer (CET IBT hedefi). | M16.3 |
| System V AMD64 ABI | çağrı sözleşmesi | Arg sırası rdi,rsi,rdx,rcx,r8,r9; ROP'ta pop-gadget'la kurulur. | M16.3 |
| CET Shadow Stack | gölge yığın | Dönüş adresini ayrı korumalı stack'e de yazar; `ret`'te uyuşmazsa fault → ROP öldürür. | M16.3 |
| CET IBT | dolaylı-dal izleme | Dolaylı jmp/call hedefi `endbr64` olmalı; değilse fault → JOP öldürür. | M16.3 |
| 16-byte hizalama tuzağı | movaps hizalama | libc çağrısı 16-hizalı rsp ister; ROP'ta `ret` slaydıyla hizala. | M16.3 |
| leak (infoleak) | bilgi sızıntısı | Runtime adres sızdırma (format %p/OOB read); ASLR'li ROP'un ön koşulu. | M16.3 |
| defense-in-depth | katmanlı savunma | Birbirinin boşluğunu kapatan mitigation katmanları; güvenlik = katmanların çarpımı. | M16.4 |
| stack canary | yığın bekçisi | Buffer ile ret arası gizli rastgele değer (%fs:0x28 TLS); overflow ret'te yakalanır. | M16.4 |
| NX / DEP (W^X) | yürütülemez bellek | Sayfa ya yazılabilir ya yürütülebilir; data'dan komut getirme fault'lar (shellcode öldürür). | M16.4 |
| ASLR | adres uzayı rastgeleleme | Stack/heap/libc bazlarını her koşumda rastgeler; offset sabit, baz gizli. | M16.4 |
| PIE | konumdan-bağımsız exe | Executable'ı da rastgelelenebilir kılar (-fPIE -pie); ASLR'yi koda genişletir. | M16.4 |
| RELRO | salt-okunur relokasyon | GOT'u çözümden sonra read-only yapar; full=BIND_NOW (GOT-overwrite kapanır). | M16.4 |
| FORTIFY_SOURCE | libc çağrı sertleştirme | Boyut derleme-zamanı bilinirse memcpy→__memcpy_chk; overflow'da abort (=3 dinamik boyut). | M16.4 |
| __memcpy_chk / _chk | kontrollü libc varyantı | FORTIFY'ın enjekte ettiği boyut-kontrollü libc fonksiyonu; n>objsize ise kopyalamadan abort. | M16.4 |
| CFI | kontrol-akış bütünlüğü | İndirect call hedefinin tip imzasına uymasını doğrular (clang -fsanitize=cfi). | M16.4 |
| SafeStack | güvenli yığın ayrımı | Dönüş adresleri ile buffer'ları ayrı yığınlara koyar (Shadow Stack'in yazılımı). | M16.4 |
| CET IBT | dolaylı-dal izleme | İndirect-branch hedefi endbr64 landing-pad olmalı; değilse fault → JOP öldürür (Linux 5.18). | M16.4 |
| CET Shadow Stack | gölge yığın (donanım) | Ret adresini korumalı 2. yığınla doğrular; sır değil donanım → canary'nin leak zayıflığı yok (Linux 6.4). | M16.4 |
| endbr64 | dal-sonu işareti | f3 0f 1e fa; IBT altında meşru indirect-branch hedefinin başındaki landing-pad. | M16.4 |
| seccomp-bpf | syscall filtreleme | BPF allow-list ile syscall yüzeyini kısar; yasak syscall → SIGSYS (RCE'yi bile hapseder). | M16.4 |
| namespace | ad alanı izolasyonu | unshare(CLONE_NEW*) ile görülen sistemi daraltır (netns: sadece lo); container temeli. | M16.4 |
| containment | kapsama/hasar sınırlama | Forward/backward/data katmanları düşse bile RCE'nin yapabileceğini kısan son hat (seccomp/ns). | M16.4 |
| checksec | sertleştirme denetimi | Bir binary'nin canary/NX/PIE/RELRO/FORTIFY/CET durumunu readelf ile okuma. | M16.4 |
| debugging (hipotez-test) | hata ayıklama | Gözlem>tahmin: semptom→hipotez→tahmin→ÖLÇ→sonuç döngüsü; rastgele deneme değil. | M17.1 |
| gdb | GNU debugger | ptrace ile process'i durdurup register/bellek/stack okur; break/watch/bt/print. | M17.1 |
| breakpoint | kesme noktası | gdb hedefe int3 (0xCC) yazar; CPU gelince SIGTRAP → durur. | M17.1 |
| watchpoint (HW) | izleme noktası | CPU debug register'ıyla (DR0-7) bir adres yazılınca durur; single-step'siz, hızlı. | M17.1 |
| conditional breakpoint | koşullu kesme | `break f:L if <cond>` — yalnızca predikat tutunca durur (tek iterasyon bug'ı). | M17.1 |
| backtrace (bt) | çağrı yığını | Crash anındaki fonksiyon çağrı zinciri; kök nedene en hızlı yol. | M17.1 |
| core dump | çekirdek dökümü | Ölüm anındaki bellek+register ELF dökümü; offline post-mortem (WSL2: generate-core-file). | M17.1 |
| DWARF | debug bilgi formatı | -g ile gömülen adres↔satır, değişken adı/tip eşlemesi; gdb'nin "hangi satır" kaynağı. | M17.1 |
| AddressSanitizer (ASan) | adres sanitizer | Shadow memory + redzone ile heap/stack overflow/UAF'ı erişim anında + alloc stack ile yakalar (~2x). | M17.1 |
| UBSanitizer (UBSan) | UB sanitizer | Signed overflow/misalign gibi UB'yi çalışma anında ifade+değerle raporlar. | M17.1 |
| ThreadSanitizer (TSan) | thread sanitizer | Happens-before/vektör saat ile data race'i iki thread stack'iyle yakalar (~5-15x; WSL2 setarch -R). | M17.1 |
| MemorySanitizer (MSan) | bellek sanitizer | Bit-düzeyi tanımlılık izler, uninitialized kullanımı yakalar (clang-only). | M17.1 |
| Valgrind memcheck | bellek denetçisi | Sanal-CPU'da (derlemesiz) leak/uninit/invalid-free izler (A/V-bit, ~20-50x). | M17.1 |
| shadow memory | gölge bellek | Sanitizer'ın her uygulama byte'ının durumunu tuttuğu paralel bölge (ASan 1:8). | M17.1 |
| heisenbug | heisenbug | Gözleme/build/optimizasyona göre görünüp kaybolan (genelde UB-tabanlı) hata. | M17.1 |
| `<optimized out>` | optimize-edilmiş | -O2'de değişken register'a taşınıp/elenip gdb'de görünmez olması; -Og -g çözer. | M17.1 |
| ptrace | süreç izleme | Debugger/tracer motoru; PTRACE_TRACEME/SYSCALL; hem gdb/strace hem anti-debug temeli. | M17.1 |
| ptrace_scope (Yama) | ptrace kapsamı | /proc/.../yama/ptrace_scope: 0 serbest / 1 child-only / 2 admin / 3 kapalı (sertleştirme). | M17.1 |
| maliyet sırası | araç maliyet sırası | -Wall→clang-tidy→sanitizer→valgrind→gdb: en ucuz araç önce, insan zamanı en sona. | M17.1 |
| profiling | başarım profili | Çalışan koddan maliyet ölç (nerede yavaş); tahminle değil ölçerek optimize et. | M17.2 |
| cachegrind | cache profili | valgrind sanal-CPU'da cache simülasyonu; D1/LL isabet/ıskalama sayar (deterministik). | M17.2 |
| callgrind | çağrı profili | Çağrı grafiği + fonksiyon/satır instruction sayısı; hot fonksiyonu kesin bulur. | M17.2 |
| gprof | örnekleme profili | -pg ile PC örnekleme; düşük overhead ama gürültülü/timer-sınırlı (WSL2 'no time'). | M17.2 |
| statik analiz | statik analiz | Kaynağı çalıştırmadan path-sensitive akıl yürütüp bug bul (leak/NULL/UAF). | M17.2 |
| -fanalyzer | gcc statik analizör | GIMPLE üzerinde sembolik yürütme; -Wanalyzer-* + yol event'leri (CWE-401 vs). | M17.2 |
| CodeQL | variant analysis | Kodu sorgulanabilir grafik yapıp bir bug desenini tüm kodda arama (GitHub). | M17.2 |
| fuzzing | fuzz test | Otomatik/mutasyonlu girdiyle sanitizer'ı (oracle) tetikleyip bug bulma. | M17.2 |
| libFuzzer | in-process fuzzer | clang -fsanitize=fuzzer; LLVMFuzzerTestOneInput'u coverage-guided çağırır. | M17.2 |
| coverage-guided | kapsama-güdümlü | Yeni kod dalı açan girdiyi corpus'a saklayıp derinlere iten fuzzing stratejisi. | M17.2 |
| oracle (fuzzing) | oracle | "Bu girdi bozdu mu?" kararı; fuzzing'de sanitizer (ASan/UBSan). | M17.2 |
| coverage | kapsama | Testin değdiği satır/dal; pusula (nereyi fuzz'la), ölçüt değil (Goodhart). | M17.2 |
| gcov | kapsama aracı | --coverage sayaçlarıyla satır/dal execution; ##### = hiç çalışmayan. | M17.2 |
| OSS-Fuzz | sürekli fuzzing | Google'ın açık-kaynak sürekli-fuzzing altyapısı (13.000+ zafiyet, ClusterFuzz). | M17.2 |
| dead-store (fuzz) | ölü-kod tuzağı | Fuzz hedefinin sonucu kullanılmazsa optimizer bug'lı kodu eler → crash bulunmaz. | M17.2 |
| build otomasyonu | derleme otomasyonu | Build'i tek komuta indirip her makinede tekrarlanabilir kılma (make/cmake/meson). | M18 |
| Make | make | Bağımlılık grafiği + mtime ile incremental build; pattern rule + recipe. | M18 |
| incremental build | artımlı derleme | Yalnızca değişen dosyaları (ve bağımlılarını) yeniden derleme. | M18 |
| auto-dependency (-MMD) | otomatik bağımlılık | Derleyicinin header bağımlılıklarını .d dosyasına yazması; bayat-build önler. | M18 |
| .PHONY | sahte hedef | Dosya değil eylem olan make hedefi (all/clean/test); dosyayla karışmasın. | M18 |
| CMake | cmake | Generator-agnostik (Make/Ninja/IDE üreten) C/C++ build sistemi, de-facto standart. | M18 |
| Meson / Ninja | meson/ninja | Deklaratif build (Meson) + hızlı düşük-overhead backend (Ninja). | M18 |
| unit test | birim test | Bir birimi assertion'larla sınayan test; fail'de non-zero exit → CI kırar. | M18 |
| xUnit sözleşmesi | xUnit | assert-say + rapor + fail'de non-zero exit; CMocka/Unity/Check ortak çekirdek. | M18 |
| CI/CD | sürekli entegrasyon | Her push'ta kapıyı (build+test) otomatik koşma + merge engeli (GitHub Actions). | M18 |
| local CI (make ci) | yerel CI kapısı | verify→test→sanitizer→analyze zinciri; CI sunucusunun koştuğu aynı script. | M18 |
| coverage gate | kapsama kapısı | Coverage eşiğin altındaysa build'i fail'leyen (gcov + eşik) CI adımı. | M18 |
| semantic versioning | anlamsal sürümleme | MAJOR(kırar).MINOR(özellik).PATCH(fix); git tag ile işaretlenir. | M18 |
| supply-chain attack | tedarik zinciri saldırısı | Kaynağı değil build/bağımlılık/pipeline'ı hedefleme (xz CVE-2024-3094). | M18 |
| reproducible build | tekrarlanabilir derleme | Aynı kaynak → bit-bit aynı binary; sapma = tampering işareti (savunma). | M18 |
| arena marker / rewind | arena imi / geri-sarma | Cursor'ı kaydedip (mark) sonra o noktaya döndürerek (rewind) kapsamlı geçicileri O(1) bırakma. | M19.1 |
| validated free | doğrulayan serbest bırakma | Pointer'ı push'tan önce sınır+blok-hizası açısından denetleyip yabancı/hizasızı reddetme (free-list zehirlenmesi savunması). | M19.1 |
| guard allocator | koruyucu ayırıcı | malloc üstüne magic+canary+poison koyup overflow/UAF/double-free'yi tespit edip abort eden sertleştirilmiş katman. | M19.1 |
| free-list poisoning | serbest-liste zehirleme | Serbest bloğun içindeki next-pointer'ı ezip allocator'a saldırgan-seçili adres döndürtme (tcache-poisoning ailesi). | M19.2 |
| safe-linking | güvenli-bağlama | Free-list link'ini kendi slot adresiyle XOR-şifreleme (`(slot>>12)^ptr`); ham yazım decode'da çöp→tespit (glibc 2.32). | M19.2 |
| guard page | koruma sayfası | Kullanılabilir bölgenin hemen ardına konan PROT_NONE sayfa; sınır-ötesi erişim MMU tuzağıyla anında SIGSEGV. | M19.2 |
| write primitive | yazma primitifi | Saldırganın seçtiği adrese değer yazabilme yeteneği; exploit zincirinin temel taşı. | M19.2 |
| pipeline | boru hattı | `cmd1 | cmd2 | ...`; her aşama ayrı süreç, aşamalar arası pipe ile bağlı (shell). | M19.3a |
| builtin | yerleşik komut | Shell'in kendi sürecinde çalışan komut (cd/pwd/exit); fork'lu child'da etkisiz. | M19.3a |
| I/O redirection | G/Ç yönlendirme | `<`/`>`/`>>` ile bir sürecin stdin/stdout'unu dosyaya bağlama (dup2). | M19.3a |
| execvp-literal defense | execvp-literal savunması | Arg'ları shell'e re-inject etmeden execvp'ye literal geçmek; system() injection sınıfından kaçınır (CWE-78). | M19.3a |
| process group | süreç grubu | Sinyal/terminal kontrolü için birlikte yönetilen süreçler kümesi; shell'de bir pipeline = bir grup (pgid). | M19.3b |
| job control | iş denetimi | Shell'in job'ları foreground/background/stopped olarak yönetmesi (fg/bg/Ctrl-Z, tcsetpgrp, SIGCONT). | M19.3b |
| controlling terminal | denetleyen terminal | Bir oturuma bağlı tty; klavye sinyallerini foreground process group'a gönderir (tcsetpgrp devreder). | M19.3b |
| async-signal-safe | asenkron-sinyal-güvenli | Sinyal handler'ında güvenle çağrılabilen fonksiyon; handler yalnız flag yazmalı (CVE-2024-6387 dersi). | M19.3b |
| event loop | olay döngüsü | Tek thread'in epoll_wait ile hazır fd'leri toplayıp işlediği döngü; yüksek eşzamanlılığın çekirdeği. | M19.4 |
| non-blocking I/O | bloklamayan G/Ç | `O_NONBLOCK` fd'de bloklayacak çağrı EAGAIN döner; "sonra gel" demektir, hata değil. | M19.4 |
| keep-alive | kalıcı bağlantı | HTTP/1.1 varsayılan: tek TCP bağlantısında çok istek/yanıt (Connection: close ile kapatılır). | M19.4 |
| Slowloris | Slowloris | Bağlantıyı damla-damla açık tutup kaynak tüketen DoS; savunma = per-conn deadline. | M19.4 |
| memory-safe language | bellek-güvenli dil | Bellek hatalarını (UAF/overflow/null) tasarımla engelleyen dil (Rust/Go/Zig-safe); ONCD/CISA önerir. | M20 |
| ownership / borrow checker | sahiplik / ödünç denetçisi | Rust'ın derleme-zamanı bellek disiplini; C'de elle yapılan ömür/dangling kontrolünün otomatiği. | M20 |
| responsible disclosure | sorumlu açıklama | Zafiyeti önce üreticiye bildirip düzeltme süresi tanıma; güvenlik-kariyeri etiği. | M20 |
| feature-test macro | özellik-test makrosu | `__has_include`/`__has_embed`/`__STDC_VERSION__` ile bir özelliğin varlığını derleme-zamanında sorgulama; varsaymak yerine kontrol. | M-C23 |
| nullptr | boş-gösterici sabiti | [C23] tipli null sabiti (nullptr_t); NULL'ın int-belirsizliğini çözer, variadic ABI hatasını önler. | M-C23 |
| constexpr | derleme-zamanı sabiti | [C23] tipli, kapsamlı, gerçek sabit ifade (dizi boyutu olabilir); gcc13 var / clang18 yok. | M-C23 |
| _BitInt(N) | bit-hassas tamsayı | [C23] tam N-bit signed/unsigned tamsayı; clang18 var / gcc13 yok (gcc14+). | M-C23 |
| checked integer | denetimli tamsayı | [C23] `<stdckdint.h>` ckd_add/sub/mul; taşarsa true döner, int-overflow→heap-overflow panzehri (M16.2). | M-C23 |
| #embed | ikili gömme | [C23] derleme-zamanında ikili dosyayı diziye gömen direktif; clang19/gcc15 gerekir. | M-C23 |
| attribute [[...]] | öznitelik | [C23] standart öznitelik sözdizimi ([[nodiscard]]/[[fallthrough]]/[[deprecated]]); __attribute__ yerine taşınabilir. | M-C23 |
| portability shim | taşınabilirlik katmanı | C23'ü kademeli benimseten header; özellik yoksa C17 muadiline geri-düşer (nullptr→NULL). | M-C23 |
