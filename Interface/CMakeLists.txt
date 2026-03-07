
add_library(Interface)

target_sources(Interface
    PRIVATE interface.cpp
    PUBLIC
        FILE_SET HEADERS
        FILES interface.h
)


