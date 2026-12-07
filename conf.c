#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("usage: %s file.c\n", argv[0]);
        return 1;
    }
    if (system("bash -c 'clang -v 2> /dev/null'") == 1) {
        printf("clang не устнаовлен!\n");
        return 1;
    }
    FILE *save = fopen("/etc/fmake.conf", "r");
    if (!save) {
        perror("fopen save");
        return 1;
    }
    char finalcomand[512];
    int ch = 0;
    int size = 0;
    while ((ch = fgetc(save)) != EOF) {
        size++;
    }
    if (size > 512) {
        printf("файл сохранения слишком боьлшой\n");
        fclose(save);
        return 1;
    }
    rewind(save);
    char comand[512];
    fgets(comand, 512, save);
    snprintf(finalcomand, 512, "clang %s %s", argv[1], comand);
    comand[strcspn(comand, "\r\n")] = '\0';
    printf("%s\n", finalcomand);
    system(finalcomand);
    fclose(save);
    return 0;
}