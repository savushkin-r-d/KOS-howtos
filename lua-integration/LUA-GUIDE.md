# Инструкция по работе с KasperskyOS Community Edition (C++ + Lua)

## 1. Установка расширения и создание проекта

### 1.1. Подключение к WSL и установка расширения

1. Открыть VS Code.
2. Нажать на зелёную иконку в левом нижнем углу и выбрать `Connect to WSL`.
3. Дождаться появления надписи `WSL: Ubuntu-24.04` в левом нижнем углу.

> ![Подключение к WSL](pic/1.png)

**Установка расширения KasperskyOS SDK (VSIX):**

4. Нажать `Ctrl+Shift+P` или `F1`.
5. Ввести `Extensions: Install from VSIX...` и выбрать команду.
6. Перейти в папку:

```text
/opt/KasperskyOS-Community-Edition-Qemu-1.4.0.102/dev_tools/ide_integration/vscode/
```

7. Выбрать файл `kos-extension-1.4.0.102.vsix`.
8. Нажать `Install`, затем `Reload` (если потребуется).


---

### 1.2. Создание проекта

1. Нажать `Ctrl+Shift+P` или `F1`.
2. Ввести команду `KOS: New project`.
3. Выбрать SDK:

```text
/opt/KasperskyOS-Community-Edition-Qemu-1.4.0.102
```

4. Выбрать шаблон `hello`.
5. Указать папку для создания проекта.
6. Нажать `Enter` и дождаться завершения создания проекта.

> ![Создание нового проекта.](pic/2.png)

---

### 1.3. Подготовка проекта

#### Переименование исходного файла

В папке `src` переименовать файл

```text
hello.c
```

в

```text
hello.cpp
```

#### Загрузка Lua

Перейти в каталог проекта.

```bash
cd /home/toritos/hello/имя_проекта
```

Скачать архив Lua.

```bash
wget https://www.lua.org/ftp/lua-5.4.6.tar.gz
```

Распаковать архив.

```bash
tar -xzf lua-5.4.6.tar.gz
```

Переименовать папку.

```bash
mv lua-5.4.6 lua
```

Удалить архив.

```bash
rm lua-5.4.6.tar.gz
```

После выполнения команд в проекте должна появиться папка `lua`.

> ![Каталог проекта после загрузки Lua.](pic/3.png)

#### Создание Makefile.kos

В каталоге `lua` создать файл

```text
Makefile.kos
```

Содержимое файла приведено в **Приложении А**.

#### Сборка библиотеки Lua

Перейти в каталог `lua`.

```bash
cd lua
```

Очистить предыдущие результаты сборки.

```bash
make -f Makefile.kos clean
```

Собрать библиотеку.

```bash
make -f Makefile.kos -j4
```

После успешной сборки должна появиться библиотека

```text
liblua.a
```

Вернуться в каталог проекта.

```bash
cd ..
```

#### Настройка CMakeLists.txt

Открыть файл `CMakeLists.txt`.

Добавить подключение библиотеки Lua и каталога заголовочных файлов.

Полное содержимое файла приведено в **Приложении Б**.

#### Добавление исходного кода

Открыть файл

```text
src/hello.cpp
```

Заменить его содержимое программой, приведённой в **Приложении В**.

---


## 2. Сборка проекта

### 2.1. Подготовка к сборке

Перейти в каталог проекта.

```bash
cd /home/toritos/hello/имя_прпоекта
```

Удалить предыдущие результаты сборки (ели такие есть).

```bash
rm -rf .build
```

Загрузить переменные окружения KasperskyOS Community Edition.

```bash
source /opt/KasperskyOS-Community-Edition-Qemu-1.4.0.102/common/set_env.sh
```

---

### 2.2. Конфигурирование проекта

Выполнить команду:

```bash
cmake -B .build/aarch64-kos-debug \
  -D CMAKE_TOOLCHAIN_FILE="/opt/KasperskyOS-Community-Edition-Qemu-1.4.0.102/toolchain/share/toolchain-aarch64-kos.cmake" \
  -D CMAKE_BUILD_TYPE=Debug .
```

После успешного выполнения будет создан каталог `.build`.

> ![Конфигурирование проекта.](pic/4.png)

---

### 2.3. Сборка проекта

Выполнить команду

```bash
cmake --build .build/aarch64-kos-debug
```

После успешной сборки в терминале должно появиться сообщение об успешном завершении сборки

---

## Приложения

### example.kos

Содержимое файла `Makefile.kos`.

### config.txt

Содержимое файла `CMakeLists.txt`.

### example.cpp

Исходный код программы `hello.cpp`.