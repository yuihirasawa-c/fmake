#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// флаг -h
void print_info(void) {
    printf(
        "fmake -- простая программа-аналог makefile.\nдоступные команды:\n\t[-h] (help) отображает "
        "информацию\n\t[-o] (output ) указывает имя выходного файла. по умолчанию: a.out\n\t[-f] (file) обязательно: "
        "устанавливает исходный файл для компиляции\n\t[-r] (read) вместо компиляции указанной программы выводит "
        "команды для компиляции с помощью clang\n");
}
// функция получения полной команды
char *getcommand(char *soursename, char *filename) {
    FILE *save = fopen("/etc/fmake.conf", "r");
    if (!save) {
        perror("fopen error");
        return NULL;
    }
    char *command = malloc(512); // буфер под команду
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
    if (count > 400) { // максимальный размер аргументов
        printf("слишком много параметров\n");
        fclose(save);

        return NULL;
    }
    // промежуточная команда: хранит флаги келанг без названия входного и выходного файла
    char icommand[128];
    rewind(save);
    fgets(icommand, 128, save);
    snprintf(command, 512, "clang %s -o %s %s", soursename, filename, icommand);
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
    int opt = 0;
    int read = 0;                // булево, хранит использовался ли флаг рид
    char *filename = "a.out";    // изначальное название выходного файла
    char *soursename = "main.c"; // изначальное название входного файла
    while ((opt = getopt(argc, argv, "f:o:hr")) != -1) {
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
        case 'r':
            read = 1;
            break;
        default:
            return 1;
        }
    }
    char *finalcomand = getcommand(soursename, filename); // получения команды
    if (!finalcomand) {
        return 1;
    }
    printf("%s\n", finalcomand);
    if (!read) { // если включен флаг рид, то пропускается
        system(finalcomand);
    }
    free(finalcomand);
    return 0;
}