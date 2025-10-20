# test_button

A new Flutter project.

## Getting Started

# Test Button App

Простое iOS-приложение на Flutter с кнопкой и областью вывода текста.

## Описание

Приложение реализует следующий функционал:
1. По нажатию кнопки увеличивается счетчик N
2. Вызывается Swift-код через MethodChannel
3. Swift вызывает C++ библиотеку
4. C++ библиотека записывает строку "hello world N" в текстовый файл
5. Обновленное содержимое файла отображается в UI Flutter

## Архитектура

```
┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐
│   Flutter UI    │    │  MethodChannel  │    │   Swift Code    │    │   C++ Library   │
│                 │    │                 │    │                 │    │                 │
│  ┌───────────┐  │    │                 │    │  ┌───────────┐  │    │  ┌───────────┐  │
│  │   Button  │  │───▶│ test_button_    │───▶│  │AppDelegate│  │───▶│  │FileWriter │  │
│  │           │  │    │ channel         │    │  │           │  │    │  │           │  │
│  └───────────┘  │    │                 │    │  └───────────┘  │    │  └───────────┘  │
│                 │    │                 │    │        │        │    │        │        │
│  ┌───────────┐  │◀───│                 │◀───│  ┌───────────┐  │◀───│  ┌───────────┐  │
│  │Text Area  │  │    │                 │    │  │FileWriter │  │    │  │   File    │  │
│  │           │  │    │                 │    │  │           │  │    │  │   I/O     │  │
│  └───────────┘  │    │                 │    │  └───────────┘  │    │  └───────────┘  │
└─────────────────┘    └─────────────────┘    └─────────────────┘    └─────────────────┘
```

**Поток данных:**
1. Пользователь нажимает кнопку в Flutter UI
2. Flutter вызывает Swift через MethodChannel
3. Swift вызывает C++ библиотеку через bridging header
4. C++ записывает "hello world N" в файл
5. Swift читает файл и возвращает содержимое
6. Flutter отображает результат в UI

## Файловая структура

```
ios/
├── CppLib/
│   ├── FileWriter.h          # Заголовочный файл C++
│   ├── FileWriter.cpp        # Реализация C++ функции
│   └── FileWriterWrapper.cpp # C-обертка для Swift
├── Runner/
│   ├── AppDelegate.swift     # Настройка MethodChannel
│   ├── FileWriter.swift      # Swift код для вызова C++
│   └── FileWriter-Bridging-Header.h # Мост между Swift и C++
└── lib/
    └── main.dart            # Flutter UI
```

## Настройка Xcode проекта

Перед запуском приложения необходимо добавить C++ файлы в Xcode проект:

1. Откройте `ios/Runner.xcworkspace` в Xcode
2. Добавьте следующие файлы в проект:
   - `ios/CppLib/FileWriter.h`
   - `ios/CppLib/FileWriter.cpp`
   - `ios/CppLib/FileWriterWrapper.cpp`
3. Убедитесь, что в настройках проекта установлен bridging header: `Runner/FileWriter-Bridging-Header.h`

## Запуск

1. Убедитесь, что у вас установлен Flutter SDK
2. Перейдите в директорию проекта
3. Выполните команды:

```bash
flutter clean
flutter pub get
flutter run
```

## Примечания

- Файл создается в `/tmp/hello.txt`
- При каждом нажатии кнопки файл перезаписывается
- Содержимое файла отображается в UI приложения
