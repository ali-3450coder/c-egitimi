/* shape_demo.c — tek dongu, iki somut tip, polimorfik davranis.
 * shape_area(shapes[i]) cagrisi gercek bir sanal dispatch'tir: vptr'yi yukle,
 * 'area' slot'unu yukle, dolayli cagir (bir register uzerinden 'call'i
 * Dogrulama Kaydi'nda gor). M08 Bolum 5. */
#include <stdio.h>
#include "shape.h"

int main(void)
{
    struct shape *shapes[2];
    shapes[0] = circle_new(2.0);
    shapes[1] = rect_new(3.0, 4.0);
    if (shapes[0] == NULL || shapes[1] == NULL) {
        shape_free(shapes[0]);            /* free(NULL) guvenlidir */
        shape_free(shapes[1]);
        return 1;
    }

    for (int i = 0; i < 2; i++) {
        printf("%-6s area = %.4f\n", shape_name(shapes[i]), shape_area(shapes[i]));
    }

    shape_free(shapes[0]);
    shape_free(shapes[1]);
    return 0;
}
