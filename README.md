# LabSuite

**LabSuite** — десктопное приложение на Qt 6/QML для выполнения и визуализации 7 лабораторных работ по системному программированию.

## Возможности

- Единый интерфейс с боковым меню для ЛР1–ЛР7.
- Ввод данных, валидация и пресеты для лабораторных.
- Визуализация: графики (Qt Charts), таблицы, дерево Хаффмана (QuickQanava), блок-схема (cxx2flow + Graphviz).
- Страница настроек: пути к `cxx2flow`/`dot`, выбор темы (светлая/тёмная).
- Диалог «О программе» с версией и списком библиотек.

## Стек

- C++17
- Qt 6.6+ (Core, Gui, Widgets, Qml, Quick, QuickControls2, Charts, Concurrent)
- CMake 3.21+
- Conan 2 (Qt, muParser)
- Catch2 (unit-тесты core-слоя)
- QuickQanava (git submodule)
- cxx2flow + Graphviz (внешние утилиты для блок-схем)

## Сборка

> Важно: при сборке ограничивайте параллелизм, чтобы избежать нехватки памяти.

### 1. Зависимости через Conan

```bash
conan install . --build=missing -s build_type=Debug
```

### 2. Конфигурация CMake

```bash
cmake -B build \
  -DCMAKE_TOOLCHAIN_FILE=build/Debug/generators/conan_toolchain.cmake \
  -DCMAKE_BUILD_TYPE=Debug
```

### 3. Сборка

```bash
export CMAKE_BUILD_PARALLEL_LEVEL=3
cmake --build build
```

### 4. Запуск

```bash
./build/LabSuite
```

## Установка cxx2flow и Graphviz

Блок-схема в ЛР2 генерируется внешними утилитами:

- **cxx2flow** — строит DOT-граф из C++-кода.
- **Graphviz (`dot`)** — рендерит DOT в SVG/PNG.

Если утилиты недоступны, ЛР2 покажет упрощённую fallback-схему и сообщение об ошибке.

### Linux (Debian/Ubuntu)

```bash
sudo apt update
sudo apt install graphviz
```

`cxx2flow` можно установить из релизов проекта или собрать из исходников:  
https://github.com/Enter-tainer/cxx2flow

После установки убедитесь, что команды доступны:

```bash
cxx2flow --help
dot -V
```

### macOS (Homebrew)

```bash
brew install graphviz
# cxx2flow: установить из релиза/исходников проекта
```

### Windows

- Установите Graphviz: https://graphviz.org/download/
- Установите/соберите cxx2flow: https://github.com/Enter-tainer/cxx2flow
- Добавьте каталоги с `dot.exe` и `cxx2flow.exe` в `PATH`, либо укажите абсолютные пути в настройках приложения.

## Настройка путей в приложении

Откройте страницу **«Настройки»** в боковом меню:

- **Путь к cxx2flow** — команда или абсолютный путь (по умолчанию `cxx2flow`).
- **Путь к dot (Graphviz)** — команда или абсолютный путь (по умолчанию `dot`).
- **Тема** — светлая/тёмная (сохраняется в `QSettings`).

Настройки сохраняются через `QSettings` (`LabSuite/LabSuite`).

## Тесты

Unit-тесты покрывают core-слой (`tests/core`, Catch2).

Сборка и запуск:

```bash
export CMAKE_BUILD_PARALLEL_LEVEL=3
cmake --build build --target labsuite_core_tests
./build/labsuite_core_tests
```

## Структура проекта

```text
LabSuite/
├── src/
│   ├── core/        # алгоритмы, парсинг, валидация, пресеты
│   ├── bridges/     # QObject/QML-контроллеры и сервисы
│   └── external/    # обёртки над внешними процессами (cxx2flow)
├── ui/              # QML-страницы и компоненты
├── resources/       # presets.json, ресурсы
├── tests/core/      # unit-тесты Catch2
└── QuickQanava/     # submodule
```

## Примечания

- Пресеты по умолчанию хранятся в `resources/presets.json`.
- Пользовательские пресеты сохраняются в `QStandardPaths::AppDataLocation/presets.json`.
- Бизнес-логика находится в `core/`, QML используется только для представления и UI-логики.
