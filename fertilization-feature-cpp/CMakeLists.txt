cmake_minimum_required(VERSION 3.15)
project(FertilizationFeature VERSION 1.0.0 LANGUAGES CXX)

# C++17 Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0")

# Include directories
include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/include/fertilization
)

# Find required packages
# Note: RapidJSON is header-only, just need to include it
# For NEVONEX SDK, we'll link against provided libraries

# Source files
set(SOURCES
    src/models/GeoPoint.cpp
    src/models/GeoPolygon.cpp
    src/models/ProtectedZone.cpp
    src/models/Section.cpp
    src/models/ApplicationPoint.cpp
    src/managers/FieldDataManager.cpp
    src/engines/GeofencingEngine.cpp
    src/engines/GeometryUtils.cpp
    src/controllers/SectionController.cpp
    src/controllers/ApplicationLogger.cpp
    src/controllers/FertilizationController.cpp
    src/utils/JsonParser.cpp
    src/utils/Logger.cpp
    src/main.cpp
)

# Create executable
add_executable(fertilization_feature ${SOURCES})

# Link against NEVONEX SDK libraries
# Assuming SDK provides these libraries
# target_link_libraries(fertilization_feature
#     fcal_runtime
#     implement_provider
#     pthread
# )

# For development/testing without SDK
target_link_libraries(fertilization_feature pthread)

# Install targets
install(TARGETS fertilization_feature
    RUNTIME DESTINATION bin
)

# Copy config and data files
install(DIRECTORY config/ DESTINATION config)
install(DIRECTORY data/ DESTINATION data)

# Tests (optional)
option(BUILD_TESTS "Build test executables" ON)
if(BUILD_TESTS)
    add_subdirectory(test)
endif()
