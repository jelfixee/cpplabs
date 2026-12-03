# LabSuite

**LabSuite** — десктопное приложение на Qt 6 / QML для выполнения и визуализации семи лабораторных работ по системному программированию.

## Возможности

- Единый интерфейс с боковым меню для ЛР1–ЛР7.
- Ввод данных, валидация и пресеты для каждой лабораторной.
- Графики (Qt Charts), таблицы, дерево кодов (QuickQanava), блок-схемы.
- Страница настроек: тема (светлая/тёмная), пути к внешним утилитам.

## Стек

- C++17, CMake 3.23+
- Qt 6.6.2 (Core, Gui, Widgets, Qml, Quick, QuickControls2, Charts, Concurrent)
- Conan 2: muParser, Catch2
- QuickQanava (git submodule)
- Catch2 для unit-тестов core-слоя

## Быстрый старт

Сборка одной командой. Скрипт `build.py` сам создаёт виртуальное окружение, ставит Conan и Qt, скачивает зависимости, собирает проект и запускает тесты.

### Что нужно установить заранее

| | Linux | Windows |
|---|---|---|
| Git | да | да |
| Python 3.9+ | да (`python3`, `python3-venv`) | да (с галочкой «Add to PATH») |
| CMake 3.23+ | да | да |
| Компилятор | GCC или Clang с поддержкой C++17 | Visual Studio 2022 Build Tools (рабочая нагрузка «Разработка классических приложений на C++») |

Для Debian/Ubuntu:

```bash
sudo apt update
sudo apt install git python3 python3-venv cmake build-essential \
    libgl1-mesa-dev libxkbcommon-dev libxcb-cursor0
```

### Linux

```bash
git clone --recurse-submodules <URL репозитория>
cd CPPLabs
python3 build.py --run
```

### Windows (PowerShell)

```powershell
git clone --recurse-submodules <URL репозитория>
cd CPPLabs
python build.py --run
```

Если команда `python` не найдена, используйте `py -3 build.py --run`.

### Параметры build.py

| Параметр | Что делает |
|---|---|
| `--build-type Release\|Debug` | Тип сборки (по умолчанию `Release`) |
| `--jobs N` | Число параллельных задач компиляции (по умолчанию 3) |
| `--clean` | Удалить `build/` перед сборкой |
| `--no-tests` | Не запускать тесты |
| `--run` | Запустить приложение после сборки |

Первый запуск скачивает Qt (около 1–2 ГБ) и может идти 10–15 минут. Повторные запуски пропускают уже выполненные шаги.

## Что делает build.py

1. Обновляет submodule QuickQanava (`git submodule update --init --recursive`).
2. Создаёт виртуальное окружение `.deps/venv` и ставит в него Conan 2 и `aqtinstall`.
3. Скачивает Qt 6.6.2 с модулем `qtcharts` в `.deps/Qt`.
4. Выполняет `conan install` (muParser, Catch2).
5. Конфигурирует и собирает проект через CMake presets.
6. Запускает тесты (`ctest`).

Всё лежит внутри проекта: в `.deps/` (в `.gitignore`) и `build/`. Единственное исключение — общий кэш пакетов Conan в `~/.conan2`.

## Ручная сборка

Используйте её, если нужен контроль над каждым шагом.

### 1. Окружение и Qt

```bash
python3 -m venv .deps/venv
.deps/venv/bin/pip install "conan>=2,<3" aqtinstall
.deps/venv/bin/aqt install-qt linux desktop 6.6.2 gcc_64 -m qtcharts -O .deps/Qt
```

На Windows: `.deps\venv\Scripts\...` и архитектура `win64_msvc2019_64` вместо `gcc_64`. Список доступных архитектур: `aqt list-qt windows desktop --arch 6.6.2`.

### 2. Профиль и зависимости Conan

```bash
.deps/venv/bin/conan profile detect --exist-ok
.deps/venv/bin/conan install . --output-folder=build --build=missing -s build_type=Release
```

### 3. Конфигурация и сборка

Linux:

```bash
cmake --preset conan-release -DCMAKE_PREFIX_PATH=$PWD/.deps/Qt/6.6.2/gcc_64
cmake --build --preset conan-release --parallel 3
```

Windows (Visual Studio — мультиконфигурационный генератор):

```powershell
cmake --preset conan-default -DCMAKE_PREFIX_PATH="$PWD\.deps\Qt\6.6.2\msvc2019_64"
cmake --build --preset conan-release --parallel 3
```

### 4. Тесты и запуск

```bash
ctest --test-dir build --output-on-failure      # Windows: добавьте -C Release
./build/LabSuite                                # Windows: build\Release\LabSuite.exe
```

На Windows перед запуском добавьте каталог `bin` Qt в `PATH`:

```powershell
$env:PATH = "$PWD\.deps\Qt\6.6.2\msvc2019_64\bin;$env:PATH"
```

## Опциональные утилиты (блок-схемы)

Если в вашей версии проекта блок-схемы строятся внешними утилитами, они нужны отдельно. Если утилит нет, приложение показывает упрощённую схему и сообщение об ошибке.

- **Graphviz (`dot`)**: Linux — `sudo apt install graphviz`; Windows — установщик с [graphviz.org](https://graphviz.org/download/).
- **cxx2flow**: релизы и исходники на [GitHub](https://github.com/Enter-tainer/cxx2flow).

Добавьте их в `PATH` или укажите пути на странице «Настройки».

## Настройки приложения

Страница **«Настройки»** в боковом меню:

- тема: светлая или тёмная;
- пути к `cxx2flow` и `dot` (по умолчанию имена команд из `PATH`).

Настройки хранятся через `QSettings` (`LabSuite/LabSuite`).

## Структура проекта

```text
.
├── build.py          # сборка одной командой
├── conanfile.py      # зависимости Conan (muParser, Catch2)
├── CMakeLists.txt
├── src/
│   ├── core/         # алгоритмы, парсинг, валидация, пресеты
│   ├── bridges/      # QObject/QML-контроллеры и сервисы
│   └── external/     # обёртки над внешними процессами
├── ui/               # QML-страницы и компоненты
├── resources/        # presets.json и ресурсы
├── tests/core/       # unit-тесты Catch2
├── QuickQanava/      # git submodule
├── .deps/            # Qt и venv, создаётся build.py (не в git)
└── build/            # результаты сборки (не в git)
```

## Частые проблемы

- **Папка `QuickQanava/` пуста или сборка падает на линковке QuickQanava.** Выполните `git submodule update --init --recursive`.
- **CMake не находит Qt.** Проверьте, что `CMAKE_PREFIX_PATH` указывает на `.deps/Qt/6.6.2/gcc_64` (Windows: `msvc2019_64`). Либо задайте `-DQt6_DIR=<путь>/lib/cmake/Qt6`.
- **CMake находит не тот Qt или странные ошибки после смены настроек.** Выполните `python build.py --clean`: в `build/` могли остаться файлы от прошлой конфигурации.
- **Приложение не запускается на Linux, ошибка про плагин `xcb`.** Установите `libxcb-cursor0` (Debian/Ubuntu).
- **На Windows приложение падает из-за отсутствующих DLL.** Добавьте `bin` Qt в `PATH` (см. выше).
- **Компилятор вылетает по нехватке памяти.** Уменьшите параллелизм: `python build.py --jobs 1`.
- **`conan` или `cmake` не найдены.** Убедитесь, что CMake установлен и доступен в `PATH`. Conan ставится скриптом в `.deps/venv`.

## Заметки

- Пресеты по умолчанию лежат в `resources/presets.json`, пользовательские — в `QStandardPaths::AppDataLocation/presets.json`.
- Бизнес-логика находится в `core/`, QML отвечает только за представление и UI-логику.
