# hunt.gdb - toplu (batch) bir gdb betigi: bir hedefi calistirir ve olumcul
# herhangi bir sinyalde tum baglami otomatik doker. "gdb arkeolojisini"
# tekrarlanabilir tek bir komuta cevirir.
#
# Kullanim: gdb -q -batch -x hunt.gdb ./target [args...]
#   (veya:  gdb -q -batch -x hunt.gdb --args ./target arg1 arg2)
#
# Betiklestirme, gelisiguzel karistirmayi tekrarlanabilir bir is akisindan
# ayiran seydir: ayni betik CI'da, bir hata raporunda, bir takim
# arkadasinin makinesinde birebir calisir.

set pagination off
set confirm off

# Tamamlanana ya da bir sinyal bizi durdurana kadar calistir.
run

# Bir durustan sonra buradaysak, bir olay raporunun ihtiyac duydugu her seyi goster:
echo \n===== BACKTRACE (full, with locals) =====\n
bt full

echo \n===== FAULTING INSTRUCTION POINTER =====\n
info registers rip

echo \n===== SOURCE AT THE FAULT =====\n
list

quit
