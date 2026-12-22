# meson.build — the SAME library + tests, built with Meson + Ninja.
#
# [DOĞRULANMADI — kurulu değil] Meson/Ninja are not installed here (pip install
# blocked by PEP 668 / no python3-venv), so this is a correct artifact shown but
# NOT executed. Meson is declarative and fast (Ninja backend); `meson test`
# integrates the test runner directly.
#
# Configure + build + test (on a machine with meson):
#   meson setup build
#   meson compile -C build
#   meson test -C build

project('strutil', 'c',
  version : '1.0.0',
  default_options : ['c_std=c17', 'warning_level=3', 'werror=true'])

strutil_lib = static_library('strutil', 'strutil.c')

test_exe = executable('test_strutil', 'test_strutil.c',
  link_with : strutil_lib)

test('unit', test_exe)

# Sanitizer variant:
#   meson setup build-asan -Db_sanitize=address,undefined
