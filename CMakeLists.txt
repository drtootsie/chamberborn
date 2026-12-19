cmake_minimum_required(VERSION 3.16)
project(chamberborn VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 REQUIRED)

set(SOURCES
    src/main.cpp
)

if(CMAKE_SYSTEM_NAME STREQUAL "WindowsStore")
    add_executable(chamberborn WIN32 ${SOURCES})
    configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/uwp/Package.appxmanifest
        ${CMAKE_CURRENT_BINARY_DIR}/Package.appxmanifest
        COPYONLY
    )
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/uwp/Assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
else()
    add_executable(chamberborn ${SOURCES})
endif()

target_include_directories(chamberborn PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${SDL2_INCLUDE_DIRS}
)

if(TARGET SDL2::SDL2)
    target_link_libraries(chamberborn PRIVATE
        $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main>
        SDL2::SDL2
    )
else()
    target_link_libraries(chamberborn PRIVATE ${SDL2_LIBRARIES})
endif()

if(MSVC)
    target_compile_options(chamberborn PRIVATE /W4)
else()
    target_compile_options(chamberborn PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
if(BUILD_TESTING AND NOT CMAKE_SYSTEM_NAME STREQUAL "WindowsStore")
    add_executable(chamberborn_tests tests/smoke_test.cpp)
    target_include_directories(chamberborn_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    if(MSVC)
        target_compile_options(chamberborn_tests PRIVATE /W4)
    else()
        target_compile_options(chamberborn_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME chamberborn_smoke COMMAND chamberborn_tests)
endif()
