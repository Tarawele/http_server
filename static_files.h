#ifndef STATIC_FILES_H
#define STATIC_FILES_H

// Подключаем библиотеку для работы с размерами
#include <stddef.h>

// ========== ЧТО ТАКОЕ ENUM? ==========
// Enum (перечисление) - это способ дать имена числам.
// Вместо того чтобы запоминать, что 0=HTML, 1=CSS,
// мы используем понятные имена.

// Типы файлов, которые поддерживает наш сервер
typedef enum {
    TYPE_HTML,   // 0 - HTML страница
    TYPE_CSS,    // 1 - CSS стили
    TYPE_JS,     // 2 - JavaScript
    TYPE_TEXT    // 3 - Простой текст
} FileType;

// ========== ЧТО ТАКОЕ STRUCT? ==========
// Struct (структура) - это способ объединить несколько
// переменных в одну. Как папка с документами.

// Структура для одного файла
typedef struct {
    const char *path;    // Путь, например "/index.html"
    const char *data;    // Содержимое файла
    size_t size;         // Размер в байтах
    FileType type;       // Тип файла
} StaticFile;

// ========== ФУНКЦИИ, КОТОРЫЕ МЫ СОЗДАДИМ ==========

// Найти файл по пути
const StaticFile* find_file(const char *path);

// Получить тип контента в виде строки для HTTP
const char* get_content_type(FileType type);

#endif