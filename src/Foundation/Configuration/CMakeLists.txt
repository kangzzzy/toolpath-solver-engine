# IDE grouping only. No binary or install target.
add_custom_target(Configuration SOURCES
    include/Configuration.h
    include/ConfigLoader.h
    include/ConfigValidator.h
    src/Configuration.cpp
    src/JsonLoader.cpp
    src/XmlLoader.cpp
)
set_target_properties(Configuration PROPERTIES FOLDER "Foundation")
