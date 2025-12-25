#cmake_minimum_required(VERSION 3.10)
#project(http_server C)
#set(CMAKE_C_STANDARD 11)
#add_compile_options(-Wall -Wextra -O2)
#add_executable(server server.c static_files.c)
#add_executable(tests test.c static_files.c)
#target_link_libraries(server pthread)
#target_link_libraries(tests pthread)
#message(STATUS "✅ Готово!")

# Работает везде: WSL, Linux, macOS, Windows

cmake_minimum_required(VERSION 3.10)

# Ключевое исправление: указываем что проект ТОЛЬКО на C
project(http_server LANGUAGES C)

# Используем современный стандарт C
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Опции компиляции
if(CMAKE_COMPILER_IS_GNUCC OR CMAKE_C_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -O2)
endif()

# 1. Главный сервер
add_executable(server server.c static_files.c)

# 2. Тесты
add_executable(tests test.c static_files.c)

# Библиотеки для разных систем
if(UNIX AND NOT APPLE)
    # Linux: нужна pthread
    find_package(Threads REQUIRED)
    target_link_libraries(server Threads::Threads)
    target_link_libraries(tests Threads::Threads)
elseif(WIN32)
    # Windows: нужна winsock
    target_link_libraries(server ws2_32)
    target_link_libraries(tests ws2_32)
elseif(APPLE)
    # macOS: обычно не нужно дополнительных библиотек
endif()

# Сообщение об успехе
message("")
message("🎉 ПРОЕКТ УСПЕШНО НАСТРОЕН!")
message("📁 Папка сборки: ${CMAKE_BINARY_DIR}")
message("")
message("👉 Следующие шаги:")
message("   1. make              - собрать проект")
message("   2. ./tests           - запустить тесты")
message("   3. ./server          - запустить сервер")
message("   4. Открыть браузер: http://localhost:8080")
message("")
