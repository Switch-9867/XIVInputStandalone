cmake_minimum_required(VERSION 3.16)
project(XIVInputStandalone VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optionally set a default build type
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

add_definitions(-DUNICODE -D_UNICODE)

# find qt
# Manually set the Qt path if it's not in a standard location
set(CMAKE_PREFIX_PATH "F:/Qt/6.9.0/msvc2022_64")
find_package(Qt6 COMPONENTS Core Widgets OpenGL OpenGLWidgets Network Svg Test REQUIRED)

# Tell CMake to use MOC
set(CMAKE_AUTOMOC ON)

# Enable folder grouping in supported IDEs (like Visual Studio)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

file(GLOB APP_SOURCES "src/*.cpp")
add_executable(XInputStandalone ${APP_SOURCES})

# Include client-specific include directories if needed
target_include_directories(XInputStandalone PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Link against the engine library (and any other required libraries)
target_link_libraries(XInputStandalone PRIVATE 
    Qt6::Core 
    Qt6::Gui 
    Qt6::Widgets
    psapi.lib
)

# === POST-BUILD: Deploy Qt DLLs using windeployqt ===
if (WIN32)
    add_custom_command(TARGET XInputStandalone POST_BUILD
        COMMAND "${Qt6_DIR}/../../../bin/windeployqt.exe" "$<TARGET_FILE:XInputStandalone>"
        COMMENT "Running windeployqt to bundle Qt DLLs"
    )
endif()
