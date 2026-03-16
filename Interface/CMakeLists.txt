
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

    PRIVATE Wave
)

