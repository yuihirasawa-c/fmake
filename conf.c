#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// флаг -h
void print_info(void) {
    printf("fmake -- простая программа-аналог makefile.\nдоступные команды:\n\t[-h && -v] (help) отображает "
           "информацию\n\t[-o] (output ) указывает имя выходного файла. по умолчанию: a.out\n\t[-r] (read) вместо "
           "компиляции указанной программы выводит "
           "команды для компиляции с помощью clang\n");
}
// функция получения полной команды
char *getcommand(char *soursename, char *filename) {
    FILE *save = fopen("/etc/fmake.conf", "r");
    if (!save) {
        perror("fopen error");
        return NULL;
    }
    char *command = malloc(2048); // буфер под команду
    if (!command) {
        perror("malloc error");
        fclose(save);
        return NULL;
    }
    int ch = 0;
    int count = 0;
    while ((ch = fgetc(save)) != EOF) {
        count++;
    }
    if (count > 512) { // максимальный размер аргументов
        printf("слишком много параметров\n");
        fclose(save);

        return NULL;
    }
    // промежуточная команда: хранит флаги келанг без названия входного и выходного файла
    char icommand[512];
    rewind(save);
    fgets(icommand, 512, save);
    snprintf(command, 2048, "clang %s -o %s %s", soursename, filename, icommand);
    fclose(save);
    command[strcspn(command, "\r\n")] = '\0';
    return command;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("usage: %s file.c\n", argv[0]);
        return 1;
    }
    // проверка установленного келанг
    if (system("bash -c 'clang -v 2> /dev/null'") == 1) {
        printf("clang не устнаовлен!\n");
        return 1;
    }
    opterr = 0;
    int opt = 0;
    int read = 0;                  // булево, хранит использовался ли флаг рид
    char *filename = "a.out";      // изначальное название выходного файла
    char unknow_buffer[1024] = ""; // буфер для дополнительных флагов
    while ((opt = getopt(argc, argv, "o:vhr")) != -1) {
        switch (opt) {
        case 'o':
            filename = optarg;
            break;
        case 'v':
        case 'h':
            print_info();
            return 0;
        case 'r':
            read = 1;
            break;
        case '?':
            strncat(unknow_buffer, argv[optind - 1], sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
            strncat(unknow_buffer, " ", sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
            if (optind < argc && argv[optind][0] != '-') {
                strncat(unknow_buffer, argv[optind], sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
                strncat(unknow_buffer, " ", sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
                optind++;
            }
            break;
        default:
            return 1;
        }
    }
    if (optind >= argc) {
        printf("не указан исходный код!");
        return 1;
    }
    char *finalcomand = getcommand(argv[optind], filename); // получения команды
    if (!finalcomand) {
        return 1;
    }
    strncat(finalcomand, " ", 2048);
    strncat(finalcomand, unknow_buffer, 2048);
    printf("%s\n", finalcomand);
    if (!read) { // если включен флаг рид, то пропускается
        system(finalcomand);
    }
    free(finalcomand);
    return 0;
}