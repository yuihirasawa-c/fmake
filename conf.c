// https://github.com/yuihirasawa-c/fmake.git
// https://gitflic.ru/project/xtmic/fmake.git
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// флаг -h
void print_info(void) {
    printf("fmake -- простая программа-аналог makefile.\nдоступные команды:\n\t[-h && -v] (help) отображает "
           "информацию\n\t[-o] (output) указывает имя выходного файла. по умолчанию: a.out\n\t[-r] (read) вместо "
           "компиляции указанной программы выводит "
           "команды для компиляции с помощью clang\n\t[c] (config) опционалбьно, указывается нужный вам конфиг\n");
}
// функция получения полной команды
char *getcommand(char *soursename, char *filename, int config) {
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
    if (count > 511) { // максимальный размер аргументов
        printf("слишком много параметров\n");
        free(command);
        fclose(save);
        return NULL;
    }
    // промежуточная команда: хранит флаги келанг без названия входного и выходного файла
    char icommand[512];
    rewind(save);
    do {
        fgets(icommand, 512, save);
    } while (config--);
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
    if (system("bash -c 'clang -v 2> /dev/null'") != 0) {
        printf("clang не устнаовлен!\n");
        return 1;
    }
    int read = 0;                  // булево, хранит использовался ли флаг рид
    char *filename = "a.out";      // изначальное название выходного файла
    char unknow_buffer[1024] = ""; // буфер для дополнительных флагов
    int cur_index = 1;
    int loptind = 1;
    int config = 0;
    int izm = 0; // первое слово, не имеющее флага попадает в оптинд
    while (cur_index < argc) {
        if (argv[cur_index][0] == '-') { // встретился флаг
            // проверяем короткий или длинный, читаем второй символ флага, если он не равен '-', то это ллвм
            // стиль или короткий флаг, иначе это гну флаг
            if (strlen(argv[cur_index][1] == '-' ? argv[cur_index] + 2 : argv[cur_index] + 1) == 1) {
                // КОРОТКИЙ ФЛАГ

                // ЧИТАЕМ НУЖНЫЙ НАМ СИМВОЛ В ЗАВИСИМОСТИ ОТ СТИЛЯ ФЛАГА
                switch (argv[cur_index][1] == '-' ? argv[cur_index][2] : argv[cur_index][1]) {
                case 'o':
                    if (argc - cur_index != 1) {
                        filename = argv[++cur_index];
                    }
                    else {
                        // ЗАЩИТА ОТ ЧТЕНИЯ НЕИНИЦИЛИЗИРОВАННОЙ ПАМЯТИ
                        printf("не указано название выходного файла!\n");
                        exit(1);
                    }
                    break;
                case 'h':
                case 'v':
                    print_info();
                    exit(0);
                case 'r':
                    read = 1;
                    break;
                case 'c':
                    if (argc - cur_index != 1)
                        config = atoi(argv[++cur_index]);
                    break;
                // НЕИЗВЕСТНЫЙ ФЛАГ: ПОМЕЩАЕМ В БУФЕР И СОХРАНЯЕМ ЕГО ФЛАГ, ЕСЛИ ЕСТЬ
                default:
                    strncat(unknow_buffer, "-", sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
                    strncat(unknow_buffer, argv[cur_index][1] == '-' ? argv[cur_index] + 2 : argv[cur_index] + 1,
                            sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
                    strncat(unknow_buffer, " ", sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
                    if (argc - cur_index >= 2 && argv[cur_index + 1][0] != '-') {
                        strncat(unknow_buffer, argv[cur_index + 1], sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
                        cur_index++;
                    }
                    break;
                }
            }
            // ДЛИННЫЙ ФЛАГ
            else {
                // НЕИЗВЕСТНЫЙ ФЛАГ: ПОМЕЩАЕМ В БУФЕР И СОХРАНЯЕМ ЕГО ФЛАГ, ЕСЛИ ЕСТЬ
                strncat(unknow_buffer, "-", sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
                strncat(unknow_buffer, argv[cur_index][1] == '-' ? argv[cur_index] + 2 : argv[cur_index] + 1,
                        sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
                strncat(unknow_buffer, " ", sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
                if (argc - cur_index >= 2 && argv[cur_index + 1][0] != '-') {
                    strncat(unknow_buffer, argv[cur_index + 1], sizeof(unknow_buffer) - strlen(unknow_buffer) - 1);
                    cur_index++;
                }
            }
        } // ЭТО НЕ ФЛАГ И НЕ АРГУМЕНТ, ПОПАДАЕТ В ОПТИНД КАК ИМЯ ФАЙЛА
        else {
            if (!izm) {
                loptind = cur_index;
                izm = 1;
            }
        }
        cur_index++;
    }
    // оптинд ниразу использовался
    if (!izm) {
        printf("не указан исходный код!");
        return 1;
    }
    char *finalcomand = getcommand(argv[loptind], filename, config); // получения команды
    if (!finalcomand) {
        return 1;
    }
    strncat(finalcomand, unknow_buffer, 2048 - strlen(finalcomand) - 1);
    printf("%s\n", finalcomand);
    if (!read) { // если включен флаг рид, то пропускается
        system(finalcomand);
    }
    free(finalcomand);
    return 0;
}