
add_library(Audio)

target_sources(Audio
    PRIVATE audio.cpp
    PUBLIC
        FILE_SET HEADERS
        FILES audio.h
)

target_link_libraries(Audio
    PRIVATE Wave
)


