cmake_minimum_required(VERSION 3.14)

project(CUIDemo LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

include(FetchContent)

# cui framework
FetchContent_Declare(
				cui
				GIT_REPOSITORY https://github.com/yappologistic/CUI.git
				GIT_TAG v1.5.0
)

FetchContent_MakeAvailable(cui)

# project source
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.c)

add_executable(cuidemo ${SOURCES})

target_include_directories(cuidemo PRIVATE include)
target_link_libraries(cuidemo PRIVATE cui::cui)

cui_app_target(cuidemo)

install(TARGETS cuidemo DESTINATION bin)
