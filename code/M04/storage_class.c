/* storage_class.c - depolama omru (storage duration) ile kapsam (scope).
 * 'static' bir yerel degerini cagrilar arasi korur (omur = tum program) ama
 * yalnizca fonksiyon icinde gorunur; 'auto' bir yerel her cagrida yeniden
 * olusturulur. M04 Bolum 3/Bolum 5. */
#include <stdio.h>

/* Dosya-kapsamli static: internal linkage, static storage duration. */
static int global_counter = 0;

/* 'static' yerel: BIR KEZ ilklendirilir, degerini cagrilar arasi korur. */
static int next_id(void)
{
    static int id = 0;
    return ++id;
}

/* 'auto' yerel (varsayilan): her cagrida taze ve yeniden ilklendirilmis. */
static int auto_demo(void)
{
    int x = 0;
    x++;
    return x;
}

int main(void)
{
    /* next_id() ve auto_demo() bagimsiz duruma dokunur, bu yuzden belirsiz
     * (unspecified) arguman-degerlendirme sirasi dogrulugu etkilemez. */
    for (int i = 0; i < 3; i++) {
        int id = next_id();
        int a  = auto_demo();
        printf("next_id=%d  auto_demo=%d\n", id, a);
    }
    global_counter += 5;
    printf("global_counter=%d\n", global_counter);
    return 0;
}
