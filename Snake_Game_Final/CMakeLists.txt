# Указываем минимальную версию CMake, которая нужна для сборки
cmake_minimum_required(VERSION 3.10)

# Задаём имя проекта
project(Snake_Game_Final)

# Говорим, что будем использовать стандарт C++11
set(CMAKE_CXX_STANDARD 11)

# Включаем автоматическую обработку макросов Qt (например, Q_OBJECT)
set(CMAKE_AUTOMOC ON)

# Ищем библиотеку Qt5 с компонентом Widgets (это графические виджеты)
find_package(Qt5 REQUIRED COMPONENTS Widgets)

# Список всех исходных файлов (где лежит код)
set(SOURCES
    src/main.cpp
    src/snake.cpp
)

# Список заголовочных файлов (где описаны классы)
set(HEADERS
    src/snake.h
)

# Говорим, что хотим собрать исполняемый файл с именем snake
# из перечисленных исходников и заголовков
add_executable(snake ${SOURCES} ${HEADERS})

# Подключаем папки, где лежат заголовочные файлы Qt, чтобы компилятор их нашёл
target_include_directories(snake PRIVATE ${Qt5Widgets_INCLUDE_DIRS})

# Приказываем линковщику присоединить библиотеку Qt5Widgets к нашей программе
target_link_libraries(snake Qt5::Widgets)

# Копируем папку resources прямо в ту папку, где будет лежать готовая программа
# Это нужно, чтобы картинки были рядом с исполняемым файлом
add_custom_command(TARGET snake POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:snake>/resources)