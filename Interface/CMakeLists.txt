
include(FetchContent)
FetchContent_Declare(ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
    GIT_TAG v6.1.9
)
FetchContent_MakeAvailable(ftxui)


add_library(Interface)

target_sources(Interface
    PRIVATE interface.cpp
    PUBLIC
        FILE_SET HEADERS
        FILES interface.h
)

target_link_libraries(Interface
    PRIVATE ftxui::screen
    PRIVATE ftxui::dom
    PRIVATE ftxui::component
)

