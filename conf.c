#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void print_info(void) {
    printf("fmake -- простая программа-аналог makefile.\nдоступные команды:\n\t[-h] (help) отображает "
           "информацию\n\t[-o] (output) указывает имя выходного файла. по умолчанию: a.out\n\t[-f] (file) обязательно: "
           "устанавливает исходный файл для компиляции\n");
    return;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("usage: %s file.c\n", argv[0]);
        return 1;
    }
    if (system("bash -c 'clang -v 2> /dev/null'") == 1) {
        printf("clang не устнаовлен!\n");
        return 1;
    }
    int opt = 0;
    char *filename = "a.out";
    char *soursename = "main.c";
    while ((opt = getopt(argc, argv, "f:o:h")) != -1) {
        switch (opt) {
        case 'o':
            filename = optarg;
            break;
        case 'h':
            print_info();
            return 0;
        case 'f':
            soursename = optarg;
            break;
        default:
            printf("неизвестный флаг %c\n", opt);
            return 1;
        }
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
    comand[strcspn(comand, "\r\n")] = '\0';
    snprintf(finalcomand, 512, "clang %s %s -o %s", soursename, comand, filename);
    printf("%s\n", finalcomand);
    system(finalcomand);
    fclose(save);
    return 0;
}