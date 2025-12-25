// Подключаем наш заголовочный файл
#include "static_files.h"

// Подключаем библиотеку для сравнения строк
#include <string.h>

// ========== ХРАНИМ ФАЙЛЫ ПРЯМО В ПРОГРАММЕ ==========

// Файл 1: HTML страница (самый большой)
static const char html_content[] = 
"<!DOCTYPE html>\n"
"<html>\n"
"<head>\n"
"    <title>Мини сервер</title>\n"
"    <link rel='stylesheet' href='/style.css'>\n"
"</head>\n"
"<body>\n"
"    <h1>Привет! 👋</h1>\n"
"    <p>Это работает на микроконтроллере!</p>\n"
"    <p>Попробуйте:</p>\n"
"    <ul>\n"
"        <li><a href='/'>Главная</a></li>\n"
"        <li><a href='/style.css'>Стили CSS</a></li>\n"
"        <li><a href='/script.js'>JavaScript</a></li>\n"
"        <li><a href='/info.txt'>Текстовый файл</a></li>\n"
"    </ul>\n"
"    <div id='demo'></div>\n"
"    <script src='/script.js'></script>\n"
"</body>\n"
"</html>";

// Файл 2: CSS стили (средний)
static const char css_content[] = 
"/* Простые стили */\n"
"body {\n"
"    font-family: Arial, sans-serif;\n"
"    margin: 40px;\n"
"    background: #f0f8ff;\n"
"}\n"
"h1 {\n"
"    color: #2c3e50;\n"
"}\n"
"ul {\n"
"    background: white;\n"
"    padding: 20px;\n"
"    border-radius: 8px;\n"
"    width: 250px;\n"
"    box-shadow: 0 2px 5px rgba(0,0,0,0.1);\n"
"}\n"
"a {\n"
"    color: #3498db;\n"
"    text-decoration: none;\n"
"}\n"
"a:hover {\n"
"    text-decoration: underline;\n"
"}";

// Файл 3: JavaScript (маленький)
static const char js_content[] = 
"// Простой скрипт\n"
"document.getElementById('demo').innerHTML = \n"
"    'Текущее время: ' + new Date().toLocaleTimeString();\n"
"console.log('Страница загружена!');";

// Файл 4: Текстовый файл (разный тип контента)
static const char text_content[] = 
"=== ИНФОРМАЦИЯ ===\n"
"Сервер: Mini HTTP Server\n"
"Автор: Для начинающих\n"
"Цель: Обучение C\n"
"Порт: 8080\n"
"=================\n"
"Это текстовый файл.\n"
"Браузер показывает его как есть.";

// ========== СПИСОК ВСЕХ ФАЙЛОВ ==========
// Создаем массив структур

static const StaticFile all_files[] = {
    // Главная страница
    {
        .path = "/",                 // Путь
        .data = html_content,        // Данные
        .size = sizeof(html_content) - 1,  // Размер без '\0'
        .type = TYPE_HTML            // Тип
    },
    // Дублируем главную как index.html
    {
        .path = "/index.html",
        .data = html_content,
        .size = sizeof(html_content) - 1,
        .type = TYPE_HTML
    },
    // CSS файл
    {
        .path = "/style.css",
        .data = css_content,
        .size = sizeof(css_content) - 1,
        .type = TYPE_CSS
    },
    // JavaScript файл
    {
        .path = "/script.js",
        .data = js_content,
        .size = sizeof(js_content) - 1,
        .type = TYPE_JS
    },
    // Текстовый файл
    {
        .path = "/info.txt",
        .data = text_content,
        .size = sizeof(text_content) - 1,
        .type = TYPE_TEXT
    }
};

// Количество файлов
static const size_t file_count = sizeof(all_files) / sizeof(all_files[0]);

// ========== ФУНКЦИЯ ПОИСКА ФАЙЛА ==========

const StaticFile* find_file(const char *path) {
    // Просто перебираем все файлы
    for (size_t i = 0; i < file_count; i++) {
        // strcmp сравнивает строки, возвращает 0 если равны
        if (strcmp(all_files[i].path, path) == 0) {
            return &all_files[i];  // Возвращаем адрес найденного файла
        }
    }
    return NULL;  // Файл не найден
}

// ========== ФУНКЦИЯ ПОЛУЧЕНИЯ ТИПА КОНТЕНТА ==========

const char* get_content_type(FileType type) {
    // switch - это как много if-else
    switch (type) {
        case TYPE_HTML: return "text/html; charset=utf-8";
        case TYPE_CSS:  return "text/css; charset=utf-8";
        case TYPE_JS:   return "application/javascript; charset=utf-8";
        case TYPE_TEXT: return "text/plain; charset=utf-8";
        default:        return "text/plain; charset=utf-8";
    }
}