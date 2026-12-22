# Güvenlik Politikası

## Eğitim ve Etik Sınır

Bu depodaki `code/exploit-lab/` ve `*_naive.c` / güvenlik demoları **yalnızca savunma eğitimi** için yerel, kontrollü ve kendi tampon/fonksiyonlarını hedefleyen zararsız örneklerdir. Gerçek sistemlerde, yetkisiz hedeflerde veya üretim ortamlarında kullanılmamalıdır.

Detaylı etik çerçeve için [KULLANIM.md](KULLANIM.md) belgesini inceleyin.

## Bildirim

- Savunma amaçlı örneklerde veya `code/M16.5/`, `code/M19.x/` gibi sertleştirilmiş kodlarda **kasıtsız** bir bellek güvenliği, tamsayı taşması, kriptografi veya parser açığı bulursanız lütfen **GitHub Security Advisories** veya bir Issue üzerinden:
  - Dosya yolu ve satır numarası
  - Yeniden üretme adımları (GCC/Clang bayrakları + giriş)
  - Önerilen en küçük düzeltme
  bilgileriyle bildirin.

## Güvenli Çalıştırma

- Özellikle bellek bozulması ve sanitizer laboratuvarlarını izole bir Linux/WSL2 ortamında veya konteynerde çalıştırın.
- Kasıtlı zafiyetli eğitim örneklerini asla ağa açık bir servise bağlamayın.
