# IDE grouping only. No binary or install target.
add_custom_target(LicenseManager SOURCES
    include/LicenseManager.h
    include/LicenseInfo.h
    include/LicenseStatus.h
    include/FeatureId.h
    src/LicenseManager.cpp
    src/LicenseValidator.cpp
    src/LicenseProvider.cpp
)
set_target_properties(LicenseManager PROPERTIES FOLDER "Foundation")
