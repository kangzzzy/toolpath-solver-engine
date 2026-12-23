# IDE grouping only. No binary or install target.
add_custom_target(Logging SOURCES
    include/Logger.h
    include/LogLevel.h
    include/LogCallback.h
    src/Logger.cpp
    src/LogFormatter.cpp
)
set_target_properties(Logging PROPERTIES FOLDER "Foundation")
