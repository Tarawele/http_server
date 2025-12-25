#include <stdio.h>
#include <string.h>
#include "static_files.h"

// Простые тесты для проверки работы
int main() {
    printf("\n🧪 ЗАПУСК ТЕСТОВ\n\n");
    
    int passed = 0;
    int total = 0;
    
    // ТЕСТ 1: Поиск существующих файлов
    printf("1. Поиск файлов:\n");
    
    const char* test_paths[] = {"/", "/index.html", "/style.css", 
                               "/script.js", "/info.txt"};
    const char* test_names[] = {"Главная страница", "index.html", 
                               "CSS файл", "JavaScript файл", 
                               "Текстовый файл"};
    
    for (int i = 0; i < 5; i++) {
        total++;
        const StaticFile* file = find_file(test_paths[i]);
        if (file != NULL) {
            printf("   ✅ %s найден\n", test_names[i]);
            passed++;
        } else {
            printf("   ❌ %s не найден\n", test_names[i]);
        }
    }
    
    // ТЕСТ 2: Проверка типов контента
    printf("\n2. Проверка типов контента:\n");
    
    total++;
    const char* html_type = get_content_type(TYPE_HTML);
    if (strstr(html_type, "text/html") != NULL) {
        printf("   ✅ HTML тип правильный: %s\n", html_type);
        passed++;
    } else {
        printf("   ❌ HTML тип неправильный: %s\n", html_type);
    }
    
    total++;
    const char* css_type = get_content_type(TYPE_CSS);
    if (strstr(css_type, "text/css") != NULL) {
        printf("   ✅ CSS тип правильный: %s\n", css_type);
        passed++;
    } else {
        printf("   ❌ CSS тип неправильный: %s\n", css_type);
    }
    
    // ТЕСТ 3: Поиск несуществующего файла
    printf("\n3. Проверка ошибки 404:\n");
    
    total++;
    const StaticFile* not_found = find_file("/not-exist.html");
    if (not_found == NULL) {
        printf("   ✅ Несуществующий файл правильно не найден\n");
        passed++;
    } else {
        printf("   ❌ Несуществующий файл найден\n");
    }
    
    // ТЕСТ 4: Проверка размера файлов
    printf("\n4. Проверка размеров файлов:\n");
    
    const StaticFile* html_file = find_file("/");
    if (html_file != NULL && html_file->size > 0) {
        total++;
        printf("   ✅ HTML файл имеет размер: %zu байт\n", html_file->size);
        passed++;
    }
    
    const StaticFile* css_file = find_file("/style.css");
    if (css_file != NULL && css_file->size > 0) {
        total++;
        printf("   ✅ CSS файл имеет размер: %zu байт\n", css_file->size);
        passed++;
    }
    
    // ИТОГИ
    printf("\n📊 ИТОГИ:\n");
    printf("   Пройдено: %d/%d тестов\n", passed, total);
    
    if (passed == total) {
        printf("\n🎉 ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО!\n");
        printf("   Сервер готов к работе! 🚀\n\n");
    } else {
        printf("\n⚠️  Некоторые тесты не пройдены\n");
        printf("   Проверьте код!\n\n");
    }
    
    return 0;
}