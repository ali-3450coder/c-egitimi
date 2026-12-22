/* htable_oa_demo.c — acik-adresleme is basinda, mezar tasi degismezligine
 * (invariant) odakli: bir anahtari sildikten sonra, onun uzerinden yoklama
 * yapmis DIGER anahtarlar hala bulunabilmeli. Birkac tane ekleriz, birini
 * sileriz, geri kalanin erisilebilir oldugunu dogrulariz, sonra geri kazanilan
 * mezar tasi slot'una yeniden ekleriz. M11.2 Bolum 5/Bolum 7. */
#include <stdio.h>
#include "htable_oa.h"

int main(void)
{
    struct oht *t = oht_new();
    if (t == NULL) {
        return 1;
    }

    const char *keys[] = { "red", "green", "blue", "cyan", "magenta" };
    for (int i = 0; i < 5; i++) {
        oht_set(t, keys[i], i);
    }
    printf("inserted 5, len=%zu\n", oht_len(t));

    int v;
    oht_remove(t, "green");                          /* bir mezar tasi birakir */
    printf("after remove(green): len=%zu, green %s\n",
           oht_len(t), oht_get(t, "green", &v) ? "found" : "absent");

    int ok = 1;
    const char *rest[] = { "red", "blue", "cyan", "magenta" };
    for (int i = 0; i < 4; i++) {
        if (!oht_get(t, rest[i], &v)) {
            ok = 0;
        }
    }
    printf("others still reachable past tombstone: %s\n", ok ? "yes" : "no");

    oht_set(t, "green", 99);                         /* mezar tasini yeniden kullanabilir */
    if (oht_get(t, "green", &v)) {
        printf("reinserted green = %d (len=%zu)\n", v, oht_len(t));
    }

    oht_free(t);
    return 0;
}
