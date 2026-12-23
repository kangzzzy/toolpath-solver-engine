# IDE grouping only. No binary or install target.
add_custom_target(UpdateManager SOURCES
    include/UpdateManager.h
    include/UpdateManifest.h
    include/UpdateInfo.h
    src/UpdateManager.cpp
    src/UpdateChecker.cpp
    src/PackageVerifier.cpp
)
set_target_properties(UpdateManager PROPERTIES FOLDER "Foundation")
