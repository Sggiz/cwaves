cmake_minimum_required(VERSION 3.23)

project(Cwaves)

find_package(ftxui REQUIRED)
add_subdirectory(portaudio)

add_subdirectory(Interface)
add_subdirectory(Audio)
add_subdirectory(Wave)

add_executable(main main.cpp)

target_link_libraries(main
    PRIVATE ftxui::screen
    PRIVATE ftxui::dom
    PRIVATE ftxui::component
    PRIVATE portaudio

    PRIVATE Interface
    PRIVATE Audio
)


