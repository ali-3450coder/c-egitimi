/* main_multi.c - cagiran TU. Yalnizca add.h'yi gorur; 'add' sembolu linker
 * onu add.o'ya baglayana kadar main_multi.o icinde TANIMSIZ kalir.
 * M01 Bolum 5 (calistir: nm main_multi.o 'U add' gosterir). */
#include <stdio.h>
#include "add.h"

int main(void)
{
    printf("add(2, 3) = %d\n", add(2, 3));
    return 0;
}
