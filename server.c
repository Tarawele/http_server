/*******************************************************
 * ПРОСТОЙ HTTP СЕРВЕР ДЛЯ НАЧИНАЮЩИХ
 * 
 * Как работает:
 * 1. Создаем "слушающий сокет" (как телефон)
 * 2. Ждем звонков (подключений)
 * 3. Читаем, что просит браузер
 * 4. Отправляем ответ
 * 5. Закрываем соединение
 * 6. Повторяем с шага 2
 *******************************************************/

// Библиотеки для стандартных функций
#include <stdio.h>    // Для printf, fprintf
#include <stdlib.h>   // Для exit
#include <string.h>   // Для strcmp, memset
#include <unistd.h>   // Для close, read, write

// Библиотеки для сети
#include <sys/socket.h>  // socket(), bind(), listen(), accept()
#include <netinet/in.h>  // struct sockaddr_in
#include <arpa/inet.h>   // inet_ntoa()

// Наши файлы
#include "static_files.h"

// ========== НАСТРОЙКИ ==========
#define PORT 8080          // Порт сервера
#define BUFFER_SIZE 1024   // Размер буфера для запросов

// ========== ФУНКЦИЯ: ОТПРАВКА ОТВЕТА ==========
void send_response(int client_socket, int code, const char* message, 
                   const char* content_type, const char* content, size_t length) {
    
    char headers[512];  // Место для HTTP заголовков
    
    // Формируем заголовки HTTP
    // snprintf безопасно записывает в буфер
    int headers_len = snprintf(headers, sizeof(headers),
        "HTTP/1.1 %d %s\r\n"        // Версия HTTP и статус
        "Content-Type: %s\r\n"      // Тип контента
        "Content-Length: %zu\r\n"   // Размер данных
        "Connection: close\r\n"     // Закрыть после ответа
        "Server: Mini-HTTP/1.0\r\n" // Название сервера
        "\r\n",                     // Конец заголовков
        code, message, content_type, length);
    
    // Отправляем заголовки клиенту
    send(client_socket, headers, headers_len, 0);
    
    // Если есть содержимое - отправляем его
    if (content != NULL && length > 0) {
        send(client_socket, content, length, 0);
    }
}

// ========== ФУНКЦИЯ: ОБРАБОТКА ОДНОГО КЛИЕНТА ==========
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];  // Буфер для запроса
    ssize_t bytes_read;        // Сколько байт прочитано
    
    // 1. ЧИТАЕМ ЗАПРОС ОТ БРАУЗЕРА
    bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
    
    if (bytes_read <= 0) {
        close(client_socket);  // Закрываем если ошибка
        return;
    }
    
    buffer[bytes_read] = '\0';  // Делаем строку
    
    // Выводим что получили (первые 100 символов)
    printf("📨 Получен запрос:\n%.100s\n", buffer);
    
    // 2. ПАРСИМ ЗАПРОС
    // Пример запроса: "GET /index.html HTTP/1.1"
    char method[16] = {0};  // GET, POST и т.д.
    char path[256] = {0};   // /index.html
    
    // sscanf читает из строки
    // %s читает слово до пробела
    if (sscanf(buffer, "%s %s", method, path) != 2) {
        printf("❌ Ошибка парсинга запроса\n");
        send_response(client_socket, 400, "Bad Request",
                     "text/plain", "Bad Request", 11);
        close(client_socket);
        return;
    }
    
    printf("📋 Метод: %s, Путь: %s\n", method, path);
    
    // 3. ПРОВЕРЯЕМ МЕТОД (поддерживаем только GET)
    if (strcmp(method, "GET") != 0) {
        printf("⚠️  Неподдерживаемый метод: %s\n", method);
        send_response(client_socket, 405, "Method Not Allowed",
                     "text/plain", "Only GET is supported", 22);
        close(client_socket);
        return;
    }
    
    // 4. ИЩЕМ ФАЙЛ
    const StaticFile* file = find_file(path);
    
    if (file == NULL) {
        // Файл не найден - ошибка 404
        printf("🔍 Файл не найден: %s\n", path);
        
        const char* error_page = 
            "<html><body><h1>404 Not Found</h1>"
            "<p>Файл не найден: %s</p>"
            "<a href='/'>На главную</a></body></html>";
        
        char error_msg[512];
        snprintf(error_msg, sizeof(error_msg), error_page, path);
        
        send_response(client_socket, 404, "Not Found",
                     "text/html", error_msg, strlen(error_msg));
    } else {
        // Файл найден - отправляем его
        printf("✅ Отправляем: %s (%zu байт)\n", path, file->size);
        
        send_response(client_socket, 200, "OK",
                     get_content_type(file->type),
                     file->data, file->size);
    }
    
    // 5. ЗАКРЫВАЕМ СОЕДИНЕНИЕ
    close(client_socket);
    printf("🔌 Соединение закрыто\n\n");
}

// ========== ГЛАВНАЯ ФУНКЦИЯ ==========
int main() {
    int server_socket;           // Сокет сервера
    int client_socket;           // Сокет клиента
    struct sockaddr_in address;  // Адрес сервера
    int addrlen = sizeof(address);
    
    printf("\n");
    printf("=========================================\n");
    printf("🚀 ЗАПУСК ПРОСТОГО HTTP СЕРВЕРА\n");
    printf("=========================================\n\n");
    
    // ШАГ 1: СОЗДАЕМ СОКЕТ
    // socket() создает endpoint для связи
    // AF_INET = IPv4, SOCK_STREAM = TCP, 0 = протокол по умолчанию
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    
    if (server_socket < 0) {
        perror("❌ Ошибка создания сокета");
        return 1;
    }
    printf("✅ Сокет создан\n");
    
    // ШАГ 2: НАСТРАИВАЕМ АДРЕС
    memset(&address, 0, sizeof(address));  // Обнуляем структуру
    address.sin_family = AF_INET;          // IPv4
    address.sin_addr.s_addr = INADDR_ANY;  // Принимать со всех IP
    address.sin_port = htons(PORT);        // Порт 8080
    
    // Разрешаем повторное использование порта
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    // ШАГ 3: ПРИВЯЗЫВАЕМ СОКЕТ К АДРЕСУ
    if (bind(server_socket, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("❌ Ошибка привязки сокета");
        close(server_socket);
        return 1;
    }
    printf("✅ Сокет привязан к порту %d\n", PORT);
    
    // ШАГ 4: НАЧИНАЕМ СЛУШАТЬ
    // 5 - максимальная очередь ожидающих соединений
    if (listen(server_socket, 5) < 0) {
        perror("❌ Ошибка прослушивания");
        close(server_socket);
        return 1;
    }
    printf("✅ Сервер слушает порт %d\n", PORT);
    
    printf("\n🌐 Сервер запущен!\n");
    printf("📱 Откройте браузер и перейдите по адресу:\n");
    printf("   http://localhost:%d\n", PORT);
    printf("\n🛑 Для остановки нажмите Ctrl+C\n\n");
    printf("=========================================\n\n");
    
    // ШАГ 5: БЕСКОНЕЧНЫЙ ЦИКЛ ОБРАБОТКИ КЛИЕНТОВ
    while (1) {
        // accept() ждет нового подключения
        client_socket = accept(server_socket, 
                             (struct sockaddr*)&address, 
                             (socklen_t*)&addrlen);
        
        if (client_socket < 0) {
            perror("❌ Ошибка принятия соединения");
            continue;  // Продолжаем работать
        }
        
        // Печатаем IP клиента
        printf("🔗 Новое подключение от: %s\n",
               inet_ntoa(address.sin_addr));
        
        // Обрабатываем клиента
        handle_client(client_socket);
    }
    
    // Этот код никогда не выполнится в бесконечном цикле
    close(server_socket);
    return 0;
}