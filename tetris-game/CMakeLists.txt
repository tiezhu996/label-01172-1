cmake_minimum_required(VERSION 3.16)
project(Tetris VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 选项配置
option(USE_SDL_TTF "Use SDL_ttf for font rendering" OFF)
option(BUILD_DEBUG "Build with debug information" OFF)

# 源文件
set(SOURCES
    src/main.cpp
    src/game.cpp
    src/board.cpp
    src/tetromino.cpp
    src/renderer.cpp
)

set(HEADERS
    src/constants.h
    src/config.h
    src/logger.h
    src/game.h
    src/board.h
    src/tetromino.h
    src/renderer.h
)

# 创建可执行文件
add_executable(tetris ${SOURCES} ${HEADERS})

# 编译选项
if(BUILD_DEBUG)
    target_compile_definitions(tetris PRIVATE DEBUG_BUILD)
    target_compile_options(tetris PRIVATE -g -O0)
else()
    target_compile_options(tetris PRIVATE -O2)
endif()

if(EMSCRIPTEN)
    # ============================================
    # Emscripten 编译设置 (WebAssembly)
    # ============================================
    message(STATUS "Building for WebAssembly with Emscripten")
    
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
    
    # 使用 USE_SDL 端口
    target_compile_options(tetris PRIVATE "SHELL:-s USE_SDL=2")
    
    # 链接选项
    set(EM_LINK_FLAGS "-s USE_SDL=2 -s WASM=1 -s ALLOW_MEMORY_GROWTH=1 -s NO_EXIT_RUNTIME=1")
    
    # SDL_ttf 支持 (Emscripten)
    if(USE_SDL_TTF)
        message(STATUS "SDL_ttf support enabled")
        target_compile_options(tetris PRIVATE "SHELL:-s USE_SDL_TTF=2")
        set(EM_LINK_FLAGS "${EM_LINK_FLAGS} -s USE_SDL_TTF=2")
        target_compile_definitions(tetris PRIVATE USE_SDL_TTF)
    endif()
    
    # Shell 模板
    set(EM_LINK_FLAGS "${EM_LINK_FLAGS} --shell-file ${CMAKE_SOURCE_DIR}/shell.html")
    
    # 优化级别
    if(NOT BUILD_DEBUG)
        set(EM_LINK_FLAGS "${EM_LINK_FLAGS} -O2")
    endif()
    
    set_target_properties(tetris PROPERTIES
        LINK_FLAGS "${EM_LINK_FLAGS}"
    )
    
else()
    # ============================================
    # 原生编译设置 (Desktop)
    # ============================================
    message(STATUS "Building for native desktop")
    
    # 警告选项
    target_compile_options(tetris PRIVATE -Wall -Wextra -Wpedantic)
    
    # 查找 SDL2
    find_package(SDL2 REQUIRED)
    target_include_directories(tetris PRIVATE ${SDL2_INCLUDE_DIRS})
    target_link_libraries(tetris PRIVATE ${SDL2_LIBRARIES})
    
    # SDL_ttf 支持 (Native)
    if(USE_SDL_TTF)
        find_package(SDL2_ttf)
        if(SDL2_ttf_FOUND)
            message(STATUS "SDL_ttf found and enabled")
            target_include_directories(tetris PRIVATE ${SDL2_TTF_INCLUDE_DIRS})
            target_link_libraries(tetris PRIVATE ${SDL2_TTF_LIBRARIES})
            target_compile_definitions(tetris PRIVATE USE_SDL_TTF)
        else()
            message(WARNING "SDL_ttf not found, using pixel font fallback")
        endif()
    endif()
    
    # macOS 特定设置
    if(APPLE)
        find_library(COCOA_LIBRARY Cocoa)
        target_link_libraries(tetris PRIVATE ${COCOA_LIBRARY})
    endif()
    
    # Linux 特定设置
    if(UNIX AND NOT APPLE)
        target_link_libraries(tetris PRIVATE pthread)
    endif()
endif()

# 安装规则
install(TARGETS tetris DESTINATION bin)

if(EMSCRIPTEN)
    install(FILES 
        ${CMAKE_BINARY_DIR}/tetris.wasm
        ${CMAKE_BINARY_DIR}/tetris.js
        DESTINATION bin
    )
endif()

# 打印配置摘要
message(STATUS "")
message(STATUS "=== Tetris Build Configuration ===")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  SDL_ttf: ${USE_SDL_TTF}")
message(STATUS "  Debug: ${BUILD_DEBUG}")
message(STATUS "  Emscripten: ${EMSCRIPTEN}")
message(STATUS "==================================")
message(STATUS "")
