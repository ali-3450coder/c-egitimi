/* fd_dup.c - dup2 bir fd'yi bir digerinin takma adi yapar. Klasik kullanim
 * YONLENDIRMEDIR: stdout'u (fd 1) bir dosyaya yonlendir, normal sekilde yazan
 * kodu calistir, sonra stdout'u sakladigin bir kopyadan geri yukle. Bir shell,
 * '>' icin tam olarak bunu yapar. M09 Bolum 5. [PLATFORM: POSIX] */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define FNAME "m09_dup.tmp"

int main(void)
{
    fflush(stdout);                          /* fd 1'i calmadan once flush et */
    int saved = dup(STDOUT_FILENO);          /* gercek stdout'un kopyasini sakla */
    if (saved < 0) {
        perror("dup");
        return EXIT_FAILURE;
    }

    int fd = open(FNAME, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        close(saved);
        return EXIT_FAILURE;
    }
    if (dup2(fd, STDOUT_FILENO) < 0) {       /* stdout artik dosyayi gosteriyor */
        perror("dup2");
        close(fd);
        close(saved);
        return EXIT_FAILURE;
    }
    close(fd);

    printf("this line goes to the FILE, not the terminal\n");
    fflush(stdout);                          /* yonlendirilmisken flush et */

    if (dup2(saved, STDOUT_FILENO) < 0) {    /* gercek stdout'u geri yukle */
        perror("dup2 restore");
        close(saved);
        return EXIT_FAILURE;
    }
    close(saved);

    printf("stdout restored; the line above was captured in the file\n");

    /* dosyaya ne dustugunu goster */
    FILE *f = fopen(FNAME, "r");
    if (f != NULL) {
        char line[128];
        if (fgets(line, sizeof line, f) != NULL) {
            printf("file contains: %s", line);
        }
        fclose(f);
    }
    remove(FNAME);
    return 0;
}
