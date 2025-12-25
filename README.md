# 📚 Полное руководство: от Git до работающего HTTP-сервера на C

## 🎯 Что это за проект?

Это учебный проект - простой HTTP сервер, который:
- Работает на любом компьютере (Windows, Linux, macOS)
- Может работать на микроконтроллерах (ESP32)
- Прост для понимания (всего 3 файла с кодом!)
- Идеален для изучения основ сетевого программирования

---

## 📋 Шаг 1: Настройка рабочего окружения

### Для Windows (с использованием WSL - рекомендуется)

```bash
# 1. Откройте терминал WSL и перейдите в домашнюю папку
cd ~

# 2. Создайте папку для проектов
mkdir -p projects
cd projects

# 3. Клонируйте репозиторий (если он есть)
# git clone https://github.com/ваш_репозиторий/http_server.git
# cd http_server

# 4. ИЛИ создайте проект с нуля
mkdir http_server
cd http_server
```

### Для Linux/macOS
```bash
# Откройте терминал
mkdir -p ~/projects/http_server
cd ~/projects/http_server
```

---

## 📁 Структура проекта

```
simple_server/
├── server.c           # Главная программа 
├── static_files.c     # Хранит HTML, CSS, JS файлы
├── static_files.h     # Описание структур и функций
├── test.c             # Простые тесты
├── CMakeLists.txt     # Файл для сборки
└── run.sh             # Скрипт запуска (для Linux/macOS)
```

---

## 🚀 Шаг 3: Сборка и запуск проекта

### Вариант A: Используя скрипт (Linux/macOS)
```bash
# Дайте права на выполнение скрипта
chmod +x run.sh

# Запустите скрипт
./run.sh
```

### Вариант B: Вручную
```bash
# 1. Создаем папку для сборки
mkdir build
cd build

# 2. Собираем проект
cmake ..
make

# 3. Запускаем тесты
./tests

# Если видите "ВСЕ ТЕСТЫ ПРОЙДЕНЫ" - всё готово!

# 4. Запускаем сервер
./server
```

---

## 🎮 Что можно делать после запуска?

1. **Откройте в браузере:** http://localhost:8080
   - Увидите главную страницу с приветствием

2. **Посмотрите CSS:** http://localhost:8080/style.css
   - Увидите стили сервера

3. **Посмотрите JavaScript:** http://localhost:8080/script.js
   - Увидите код JavaScript

4. **Посмотрите текстовый файл:** http://localhost:8080/info.txt
   - Увидите текстовую информацию о сервере

5. **Проверьте ошибку 404:** http://localhost:8080/notfound
   - Увидите страницу с ошибкой 404

---

## 🔧 Установка зависимостей

### Для Ubuntu/Debian:
```bash
sudo apt update
sudo apt install build-essential cmake git
```

### Для CentOS/RHEL:
```bash
sudo yum groupinstall "Development Tools"
sudo yum install cmake git
```

### Для macOS:
```bash
# Установите Homebrew (если еще не установлен)
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Установите инструменты
brew install cmake git
```

### Для Windows (WSL):
```bash
sudo apt update
sudo apt install build-essential cmake git
```

---

## 🐛 Поиск и устранение неисправностей

### Если порт занят:
```bash
# Найдите процесс, использующий порт 8080
sudo lsof -i :8080

# Или убейте все процессы на порту
sudo kill $(sudo lsof -t -i:8080)
```

### Если не компилируется:
```bash
# Проверьте версию CMake
cmake --version

# Проверьте компилятор
gcc --version

# Очистите и пересоберите
rm -rf build/
mkdir build && cd build
cmake ..
make
```

### Если не запускается:
```bash
# Проверьте права доступа
chmod +x server

# Запустите от root (если порт ниже 1024)
sudo ./server

# Или измените порт в server.c на 8080 (порт выше 1024)
```

## 📞 Получение помощи

Если у вас возникли проблемы:

1. Проверьте, все ли зависимости установлены
2. Убедитесь, что порт 8080 свободен
3. Проверьте файлы на наличие опечаток
4. Запустите тесты для проверки компонентов

Удачи в изучении сетевого программирования на C! 🚀
