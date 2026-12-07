add_library(text STATIC
    src/text.c
)

target_include_directories(text PUBLIC include)

target_link_libraries(text PRIVATE tuner_warnings)
