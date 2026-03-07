
add_library(Wave)

target_sources(Wave
    PRIVATE
        wave.cpp
    PUBLIC
        FILE_SET HEADERS
        FILES
            wave.h
)
