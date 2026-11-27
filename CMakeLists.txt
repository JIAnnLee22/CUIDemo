cmake_minimum_required(VERSION 3.14)

project(CUIDemo LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

include(FetchContent)

set(CUI_PLATFORM "wayland" CACHE STRING "" FORCE)
set(CUI_VULKAN OFF CACHE BOOL "" FORCE)
set(CUI_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CUI_BUILD_TESTS OFF CACHE BOOL "" FORCE)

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

option(CUI_CTP_LIGHT "Use Catppuccin Latte instead of Mocha" OFF)
if(CUI_CTP_LIGHT)
	target_compile_definitions(cuidemo PRIVATE CUI_CTP_LIGHT)
endif()

cui_app_target(cuidemo)

install(TARGETS cuidemo DESTINATION bin)

# 本地开发便利：构建完立刻把 demo 跑起来。
# 打包（Nix 沙箱、CI）里没有显示服务，必须关掉，否则构建阶段就会失败。
option(CUIDEMO_RUN_AFTER_BUILD "Run the demo after building it" ON)

if(CUIDEMO_RUN_AFTER_BUILD)
	add_custom_target(run_after_build ALL
					COMMAND $<TARGET_FILE:cuidemo>
					DEPENDS cuidemo
					WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
					COMMENT "running cuidemo"
	)
endif()
