# Сборка

Общая конфигурация лежит в корне: `CMakeLists.txt` и `CMakePresets.json`. Каталоги конфигурации и бинарники CMake создаёт сам и их не коммитят:

- Windows: `build/windows-clang`
- Ubuntu: `build/ubuntu-clang`

Пресет выбирается по ОС. На Windows виден только `windows-clang`, на Linux — только `ubuntu-clang`. Компиляторы в обоих пресетах — `clang` и `clang++` из `PATH`.

## Windows

Нужны clang 15 или новее, CMake 3.27 или новее и Ninja. Clang в этом пресете — это clang из Visual Studio с таргетом `x86_64-pc-windows-msvc`, поэтому рядом должны стоять MSVC и Windows SDK: линкер берёт их библиотеки.

1. Поставить Visual Studio 2022 или новее с нагрузкой **Desktop development with C++** и компонентом **C++ Clang tools for Windows**.
2. Поставить CMake и Ninja:

```powershell
winget install --id Kitware.CMake -e --source winget --accept-package-agreements --accept-source-agreements
winget install --id Ninja-build.Ninja -e --source winget --accept-package-agreements --accept-source-agreements
```

3. Добавить в пользовательский `PATH` каталог clang. Для Visual Studio 2026 Community это:

`C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\Llvm\x64\bin`

Для Visual Studio 2022 Community каталог тот же, но под `...\2022\Community\...`. В каталоге должны быть `clang++.exe` и `clangd.exe`.

4. Открыть новый терминал и проверить, что команды находятся:

```powershell
clang++ --version
cmake --version
ninja --version
```

5. Из корня репозитория:

```powershell
cmake --preset windows-clang
cmake --build --preset windows-clang
.\build\windows-clang\sw_battle_test.exe .\commands_example.txt
```

В Cursor уже настроены CMake Tools и clangd (`.vscode/settings.json`, `.vscode/launch.json`, `.vscode/tasks.json`). После изменения `PATH` Cursor нужно перезапустить. Сборка по умолчанию и отладка **Debug sw_battle_test** запускают `cmake --workflow --preset windows-clang` и кладут результат в `build/windows-clang`. Отладчик — CodeLLDB (`type: lldb`), он уже стоит в Cursor. Отдельный компонент `cppvsdbg` не нужен.

Кнопка CMake Tools **CMake: build** начинает работать после выбора пресета `windows-clang` в строке состояния. Без выбранного пресета она вызывает `cmake --build` с пустым каталогом.

## Ubuntu

Требования задания: Ubuntu, clang 15 или новее, CMake, C++17 или новее. В проекте стандарт задан как C++20.

```bash
sudo apt update
sudo apt install clang cmake ninja-build
cmake --preset ubuntu-clang
cmake --build --preset ubuntu-clang
./build/ubuntu-clang/sw_battle_test commands_example.txt
```

На Ubuntu 22.04 пакетный CMake старее 3.27, его нужно поставить отдельно. Пресет `ubuntu-clang` уже описан в `CMakePresets.json`, отдельной копии проекта под Linux нет.
