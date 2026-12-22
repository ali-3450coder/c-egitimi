# Katkı Rehberi

Hata düzeltmeleri, derleyici/sanitizer güncellemeleri, eksik uç-durum testleri ve dokümantasyon iyileştirmeleri için Issue veya Pull Request açabilirsiniz.

## Hızlı Kurallar

1. **Biçim:** Tüm metin ve kaynak dosyalarını **UTF-8 (BOM'suz)** ve **LF** satır sonuyla saklayın.
2. **Dil Standardı:** Ders metinleri Türkçedir; C kaynak kodu yorumları mümkün olduğunca saf ASCII Türkçe veya kısa İngilizce teknik yorum olmalıdır.
3. **Derleme ve Doğrulama:** `code/` veya `solutions/` altında yapılan değişiklikleri en az şu bayraklarla derleyin:
   ```bash
   make verify SRC=code/M__/dosya.c
   ```
   Mümkünse hem `gcc` hem `clang` ve Linux/WSL2 ortamında `ASan/UBSan` / `valgrind` ile doğrulayın.
4. **Çıktı Dürüstlüğü:** Modüllere eklenen derleyici, assembly veya çalışma-zamanı çıktılarını tahmin etmeyin; gerçek çalıştırmadan kopyalayın. Çalıştırılamayan ortam adımlarını açıkça `DOĞRULANMADI` olarak işaretleyin.
5. **Güvenlik ve Hijyen:** Derleme çıktısı (`.o`, `.exe`, `.out`, `.bin`, `build/`), yerel IDE ayarları (`.vscode/`) veya kişisel yollar eklemeyin.

## Lisans

Pull Request göndererek katkılarınızın **MIT** (kaynak kodu ve betikler — `LICENSE`) ve **CC BY-SA 4.0** (ders metinleri — `LICENSE-CONTENT.md`) lisanslarıyla paylaşılmasını kabul etmiş olursunuz.
