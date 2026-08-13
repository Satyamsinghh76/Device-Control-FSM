cmake_minimum_required(VERSION 3.16)

project(DeviceFSM
    VERSION 1.0.0
    LANGUAGES CXX
)

# Enforce modern C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# =========================
# Main application
# =========================

set(SOURCES
    src/main.cpp
    src/fsm/StateMachine.cpp
    src/fsm/Transition.cpp
    src/controller/DeviceController.cpp
    src/infra/Logger.cpp
    src/infra/Timer.cpp
)

add_executable(device_fsm ${SOURCES})

target_include_directories(device_fsm PRIVATE include)

# Medical-grade warnings
if (MSVC)
    target_compile_options(device_fsm PRIVATE /W4 /WX)
else()
    target_compile_options(device_fsm PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

# =========================
# Unit test executable
# =========================

add_executable(unit_tests
    tests/test_main.cpp
    src/fsm/StateMachine.cpp
    src/fsm/Transition.cpp
)

target_include_directories(unit_tests PRIVATE include)

if (MSVC)
    target_compile_options(unit_tests PRIVATE /W4 /WX)
else()
    target_compile_options(unit_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
