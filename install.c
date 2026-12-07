#include <endian.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
int main(void) {
    char *home;
    if ((home = getenv("HOME")) == NULL) {
        printf("не обнаружена домашняя директория\n");
        return 1;
    }
    if (getuid() != 0) {
        printf("используйте судо!\n");
        return 1;
    }
    FILE *bin = fopen("fmake", "rb");
    if (!bin) {
        printf("программа fmake не найдена!\n");
        return 1;
    }
    FILE *new_bin = fopen("/bin/fmake", "wb");
    if (!new_bin) {
        perror("fopen error");
        fclose(bin);
        return 1;
    }
    int ch = 0;
    while ((ch = fgetc(bin)) != EOF) {
        fputc(ch, new_bin);
    }
    fclose(bin);
    fclose(new_bin);
    remove("fmake");
    printf("программа успешно перемещенна\n");
    if (chmod("/usr/bin/fmake", 0755) != 0) {
        printf("ошибка установки прав\n");
    }
    else {
        printf("права на запуск выданы\n");
    }
    // FILE *conf = fopen("/etc/fmake.conf", "w");
    // if (!conf) {
    //     printf("возникла ошибак при создании файла\n");
    //     return 1;
    // }
    // printf("файл конфигурации успешно создан и очищен\n");
    // fclose(conf);
    return 0;
    //     char bashc[128];
    //     char zshc[128];
    //     snprintf(bashc, 128, "%s/.bashrc", home);
    //     snprintf(zshc, 128, "%s/.zshrc", home);
    //     FILE *bash = fopen(bashc, "a");
    //     if (!bash) {
    //         printf("ошибка при настрйоки алиаса баш\n");
    //         goto zsh;
    //     }
    //     fputs("alias fmake = '/bin/fmake'\n", bash);
    //     printf("алиас баш успешно добавлен\n");
    //     fclose(bash);
    // zsh:
    //     FILE *zshf = fopen(zshc, "a");
    //     if (!zshf) {
    //         printf("ошибка добавления zsh\n");
    //         return 1;
    //     }
    //     fputs("alias fmake = '/bin/fmake'\n", zshf);
    //     printf("алиас zsh успешно добавлен\n");
    //     fclose(zshf);
    // return 0;
}