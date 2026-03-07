cmake_minimum_required(VERSION 3.23)

project(rawr)

add_subdirectory(Interface)
add_subdirectory(Wave)

add_executable(main main.cpp)

target_link_libraries(main
    PRIVATE ftxui::screen
    PRIVATE ftxui::dom
    PRIVATE ftxui::component

    PRIVATE Wave
    PRIVATE Interface
)


