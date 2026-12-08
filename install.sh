#!/usr/bin/env bash

# Проверяем, запущен ли скрипт от root (нужно для /usr/local/bin и /etc)
if [[ $EUID -ne 0 ]]; then
   echo "Запусти скрипт с sudo: sudo $0 <флаг>"
   exit 1
fi

# Проверка количества аргументов
if [[ $# -lt 1 ]]; then
    echo "Использование: $0 [ФЛАГ]"
    echo "  --i     полная установка (с очисткой конфига)"
    echo "  --inac  установка без очищения конфига"
    exit 1
fi

# Проверка наличия скомпилированного бинарника
if [[ ! -f "fmake" ]]; then
    echo "Ошибка: файл 'fmake' не найден. Сначала скомпилируй его!"
    exit 1
fi

# 1. Установка бинарника (кладем в /usr/local/bin, алиасы не нужны!)
install -m 755 fmake /usr/local/bin/fmake
echo "[+] Бинарник установлен в /usr/local/bin/fmake"

# 2. Обработка флагов через case
case "$1" in
    --i)
        # Очищаем или создаем пустой конфиг
        > /etc/fmake.conf
        chmod 644 /etc/fmake.conf
        echo "[+] Конфиг /etc/fmake.conf очищен/создан"
        ;;
    --inac)
        # Создаем конфиг только если его нет, старый не трогаем
        if [[ ! -f /etc/fmake.conf ]]; then
            touch /etc/fmake.conf
            chmod 644 /etc/fmake.conf
            echo "[+] Создан новый конфиг /etc/fmake.conf"
        else
            echo "[*] Конфиг /etc/fmake.conf сохранен без изменений"
        fi
        ;;
    *)
        echo "Неизвестный флаг: $1"
        exit 1
        ;;
esac

echo "[✓] Установка успешно завершена!"