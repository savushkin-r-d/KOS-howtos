# Инструкция по работе с KasperskyOS Community Edition

## 1. Установка расширения и создание Rust проекта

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
8. Нажать `Install`, затем `Reload` (если потребуется)

### 1.2. Создание проекта

1. `Ctrl+Shift+P` или `F1`, затем ввести `KOS: New project`
2. Выбрать SDK: `/opt/KasperskyOS-Community-Edition-Qemu-1.4.0.102`
3. Выбрать шаблон: `hello`
4. Указать папку: `/home/username/rust_project/...`
5. Нажать `Enter` и дождаться завершения создания проекта

> ![Создание нового проекта.](pic/2.png)

### 1.3. Настройка проекта под Rust

1. В папке `src` удалить файл `hello.c`
2. Создать файл `src/main.rs`
3. В корне проекта создать файл `Cargo.toml`
4. Открыть файл `CMakeLists.txt`
5. Заменить его содержимое на следующий код:

```cmake
find_package(Corrosion REQUIRED)

corrosion_import_crate(MANIFEST_PATH ${CMAKE_CURRENT_SOURCE_DIR}/Cargo.toml)

add_executable(Hello IMPORTED)
set_target_properties(Hello PROPERTIES IMPORTED_LOCATION $<TARGET_FILE:hello>)

add_dependencies(Hello hello)
```

### Пример файла `Cargo.toml`

```toml
[package]
name = "hello"
version = "0.1.0"
edition = "2021"

[dependencies]
base64 = "0.13"
```

### Пример файла `src/main.rs`

```rust
extern crate base64;
use base64::encode;

fn main() {
    let text = "FFFF";
    eprintln!("{}", encode(text));
    eprintln!("{}", text);
}
```

## 2. Сборка и запуск проекта

### 2.1. Сборка проекта

**Способ 1 (через команду KOS):**

1. `Ctrl+Shift+P` или `F1`
2. Ввести `KOS: Build project`
3. Нажать `Enter`
4. Дождаться завершения сборки (в терминале появится `[100%] Built target Hello`)

**Способ 2 (через терминал):**

```bash
cd /home/username/rust_project

rm -rf .build

cmake -G "Unix Makefiles" -B.build/aarch64-kos-debug \
  -D CMAKE_TOOLCHAIN_FILE=/opt/KasperskyOS-Community-Edition-Qemu-1.4.0.102/toolchain/share/toolchain-aarch64-kos.cmake .

cmake --build .build/aarch64-kos-debug --target all -j16
```

### 2.2. Запуск в эмуляторе

**Запуск через терминал:**

```bash
make -C /home/username/rust_project/.build/aarch64-kos-debug/einit sim
```

### Просмотр только вывода программы:

```bash
make -C .build/aarch64-kos-debug/einit sim 2>&1 | grep -E "RkZGRg|FFFF"
```

**Остановка эмулятора:** нажать `Ctrl + C`

## 3. Примечание для Rust

В KasperskyOS Community Edition стандартный вывод `println!` может не отображаться в консоли эмулятора из-за буферизации.

**Правило:** для вывода всегда использовать `eprintln!` (стандартный поток ошибок).

```rust
eprintln!("Текст");   // работает
println!("Текст");    // может не работать
```

## 4. Пример вывода работающей программы

```text
RkZGRg==
FFFF
```

Где:

- `RkZGRg==` — строка `"FFFF"` в кодировке Base64
- `FFFF` — исходная строка

