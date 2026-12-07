cmake_minimum_required(VERSION 3.15)
project(WF LANGUAGES C)

# Собираем все .c файлы из src, include и external/src
file(GLOB_RECURSE APP_SOURCES 
    "${CMAKE_SOURCE_DIR}/src/*.c"
    "${CMAKE_SOURCE_DIR}/include/*.c"
    "${CMAKE_SOURCE_DIR}/external/src/*.c"
)

add_executable(my_app ${APP_SOURCES})

# Указываем пути к заголовочным файлам (.h)
target_include_directories(my_app PRIVATE 
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/external/include
)

# Подключаем системные библиотеки Windows и OpenGL
target_link_libraries(my_app PRIVATE 
    opengl32 
    gdi32
    user32
)
