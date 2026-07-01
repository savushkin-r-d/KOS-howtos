# Инструкция по работе с KasperskyOS Community Edition
## 1. Установка расширения и создание C++ проекта

### 1.1. Подключение к WSL и установка расширения

1. Открыть VS Code
2. Нажать на зелёную иконку в левом нижнем углу и выбрать `Connect to WSL`
3. Дождаться надписи `WSL: Ubuntu-24.04` в левом нижнем углу

> ![Подключение к WSL](pic?/1.png)

**Установка расширения KasperskyOS SDK (VSIX):**

4. Нажать `Ctrl+Shift+P` или `F1`
5. Ввести `Extensions: Install from VSIX...` и выбрать команду
6. Перейти в папку: `/opt/KasperskyOS-Community-Edition-Qemu-1.4.0.102/dev_tools/ide_integration/vscode/`
7. Выбрать файл `kos-extension-1.4.0.102.vsix`
8. Нажать `Install`, затем `Reload` (если попросит)

### 1.2. Создание проекта

1. `Ctrl+Shift+P` или `F1`, затем ввести `KOS: New project` и выбрать
2. Выбрать SDK: `/opt/KasperskyOS-Community-Edition-Qemu-1.4.0.102`
3. Выбрать шаблон: `hello`
4. Указать папку: `/home/toritos/hello/...`
5. Нажать `Enter` и дождаться создания

> ![Создание нового проекта.](pic/2.png)

### 1.3. Настройка проекта под C++

1. В папке `src` переименовать `hello.c` на `Hello.cpp`
2. Открыть `CMakeLists.txt` в корне проекта
3. Найти строчку `add_executable(Hello src/hello.c)`
4. Заменить `hello.c` на `Hello.cpp`
5. Сохранить (`Ctrl+S`)

## 2. Сборка и запуск проекта

### 2.1. Сборка проекта

**Способ 1 (через команду KOS):**

1. `Ctrl+Shift+P` или `F1`
2. Ввести `KOS: Build project`
3. Нажать `Enter`
4. Дождаться завершения сборки (в терминале появится `[100%] Built target Hello`)

**Способ 2 (через терминал):**

```bash
cd /home/.../hello/имя проекта
cmake --build .build/aarch64-kos-debug
```

### 2.2. Запуск в эмуляторе

**Запуск через терминал:**

```bash
make -C /home/.../hello/имя проекта/.build/aarch64-kos-debug/einit sim
```
**Остановка эмулятора:** нажать `Ctrl + C`

## 3. Примечание для C++

В KasperskyOS Community Edition стандартный вывод `cout` может не отображаться в консоли эмулятора из-за буферизации.

**Правило:** для вывода всегда использовать `cerr` (стандартный поток ошибок).

```cpp
```cpp
cerr << "Текст" << endl;   //работает
cout << "Текст" << endl;   //может не работать
```