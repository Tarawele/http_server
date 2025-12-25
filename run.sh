#!/bin/bash
echo "🛠️  Компиляция без CMake..."
gcc -Wall -Wextra -O2 server.c static_files.c -o server -lpthread
gcc -Wall -Wextra -O2 test.c static_files.c -o tests
echo "✅ Готово!"
echo "Запуск тестов: ./tests"
echo "Запуск сервера: ./server"