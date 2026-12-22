/* modern_c.h — Sv4 COZUM: C23'u KADEMELI benimseme tasinabilirlik shim'i.
 *
 * Sorun: C23'un guzel sozdizimini (nullptr, bool keyword, static_assert tek-arg,
 * [[nodiscard]]) kullanmak istiyorsun AMA kodun C17-only derleyicilerde de
 * derlenmeli (eski gcc/clang, gomulu toolchain).
 *
 * Cozum: __STDC_VERSION__ ve __has_* ile ozellik SORGULA; yoksa geri-dus.
 * Kod her yerde tek bir modern gorunumle yazilir; header farki gizler.
 *
 * Kullanim: #include "modern_c.h"  -> sonra nullptr, MC_BOOL, MC_NODISCARD kullan.
 */
#ifndef MODERN_C_H
#define MODERN_C_H

/* ---- C23 var mi? (final 202311L; taslak c2x ~202000L de cogu ozelligi tasir) */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202000L
#  define MC_C23 1
#else
#  define MC_C23 0
#endif

/* ---- nullptr: C23 keyword; yoksa NULL'a geri-dus (tip guvenligi kaybolur ama derlenir) */
#if !MC_C23
#  include <stddef.h>
#  ifndef nullptr
#    define nullptr NULL
#  endif
#endif

/* ---- bool/true/false: C23'te keyword; C17'de <stdbool.h> gerekir */
#if MC_C23
   /* bool zaten keyword; header gereksiz */
#else
#  include <stdbool.h>
#endif
#define MC_BOOL bool   /* niyet belgesi; her iki dunyada 'bool' */

/* ---- static_assert: C23 tek-argumanli; C11 mesaj ister */
#if MC_C23
#  define MC_STATIC_ASSERT(cond) static_assert(cond)
#else
#  include <assert.h>
#  define MC_STATIC_ASSERT(cond) _Static_assert(cond, #cond)
#endif

/* ---- [[nodiscard]]: C23 standart; C17'de GCC/Clang eklentisine geri-dus */
#if MC_C23
#  define MC_NODISCARD [[nodiscard]]
#elif defined(__GNUC__)
#  define MC_NODISCARD __attribute__((warn_unused_result))
#else
#  define MC_NODISCARD /* destek yok: sessizce bos */
#endif

/* ---- [[maybe_unused]]: C23 standart; C17'de eklenti */
#if MC_C23
#  define MC_MAYBE_UNUSED [[maybe_unused]]
#elif defined(__GNUC__)
#  define MC_MAYBE_UNUSED __attribute__((unused))
#else
#  define MC_MAYBE_UNUSED
#endif

/* ---- typeof: C23 standart; C17'de GNU __typeof__ */
#if MC_C23
#  define MC_TYPEOF(x) typeof(x)
#elif defined(__GNUC__)
#  define MC_TYPEOF(x) __typeof__(x)
#endif

#endif /* MODERN_C_H */
