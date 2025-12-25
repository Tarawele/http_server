@echo off
echo ========================================
echo 🚀 Сборка HTTP сервера для Windows
echo ========================================

REM Проверяем, установлен ли CMake
where cmake >nul 2>nul
if errorlevel 1 (
    echo ❌ CMake не установлен!
    echo Скачайте с: https://cmake.org/download/
    pause
    exit /b 1
)

REM Проверяем, есть ли компилятор
where gcc >nul 2>nul
if errorlevel 1 (
    echo ❌ Компилятор gcc не найден!
    echo Установите MinGW-w64
    echo Или добавьте путь к gcc в переменную PATH
    pause
    exit /b 1
)

echo ✅ CMake и компилятор найдены
echo.

REM Создаем папку для сборки
if not exist build mkdir build
cd build

echo 🔧 Генерирую файлы сборки...
cmake -G "MinGW Makefiles" ..

if errorlevel 1 (
    echo ❌ Ошибка CMake!
    echo Попробуйте другой генератор:
    echo cmake -G "Unix Makefiles" ..
    pause
    exit /b 1
)

echo.
echo 🛠️  Компилирую проект...
mingw32-make

if errorlevel 1 (
    echo ❌ Ошибка компиляции!
    pause
    exit /b 1
)

echo.
echo ✅ Сборка завершена!
echo.
echo 📁 Файлы созданы в папке build:
echo    • server.exe  - HTTP сервер
echo    • tests.exe   - тесты
echo.
echo 🎯 КАК ЗАПУСТИТЬ:
echo    1. Откройте cmd в этой папке
echo    2. Запустите тесты: tests.exe
echo    3. Запустите сервер: server.exe
echo    4. Откройте браузер: http://localhost:8080
echo.
pause