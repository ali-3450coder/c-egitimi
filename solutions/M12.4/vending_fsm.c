/* vending_fsm.c — M12.4 Bolum 6 Sv4: TABLO-TABANLI bir protokol durum makinesi.
 *
 * Bir otomat (vending machine) durumlar x olaylar -> sonraki durum seklinde, bir
 * switch yigini yerine bir gecis TABLOSU olarak kodlanir. Tablo-tabanli FSM'ler
 * denetlemesi (tum davranis tek bir matristir), genisletmesi (satir/sutun ekle)
 * ve dogrulamasi kolaydir - protokol parser'lari, TCP durumu ve UI akislarinin
 * arkasindaki desen. Birkac olay dizisi calistirir ve durum yolunu izleriz.
 *
 * Build: gcc -std=c17 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
 *            vending_fsm.c -o vending_fsm
 */
#include <stdio.h>
#include <stddef.h>

enum state { IDLE, PAID, DISPENSED, NSTATE };
enum event { COIN, SELECT, REFUND, NEVENT };

/* trans[state][event] = sonraki durum */
static const enum state trans[NSTATE][NEVENT] = {
    /*            COIN        SELECT      REFUND */
    /* IDLE */      { PAID,      IDLE,       IDLE },
    /* PAID */      { PAID,      DISPENSED,  IDLE },
    /* DISPENSED */ { PAID,      DISPENSED,  IDLE },
};

static const char *state_name[] = { "IDLE", "PAID", "DISPENSED" };
static const char *event_name[] = { "COIN", "SELECT", "REFUND" };

static void run(const char *label, const enum event *seq, size_t n) {
    enum state s = IDLE;
    printf("  %-22s IDLE", label);
    for (size_t i = 0; i < n; i++) {
        s = trans[s][seq[i]];
        printf(" --%s--> %s", event_name[seq[i]], state_name[s]);
    }
    printf("   [%s]\n", s == DISPENSED ? "item dispensed" : "no item");
}

int main(void) {
    enum event pay_select[] = { COIN, SELECT };   /* ode sonra sec -> dispense */
    enum event select_only[] = { SELECT };        /* odemeden sec                */
    enum event pay_refund[] = { COIN, REFUND };   /* ode sonra iade -> idle      */

    run("pay then select:", pay_select, sizeof pay_select / sizeof pay_select[0]);
    run("select only:",     select_only, sizeof select_only / sizeof select_only[0]);
    run("pay then refund:", pay_refund, sizeof pay_refund / sizeof pay_refund[0]);
    return 0;
}
