cmake_minimum_required(VERSION 3.28)
project(QtClipperApp LANGUAGES CXX)

# 1. 设置 C++ 标准
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2. 启用 Qt 的自动处理功能（MOC, UIC, RCC）
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 3. 查找所需的 Qt 组件
find_package(Qt6 REQUIRED COMPONENTS Core Widgets) # 或用 Qt5


set(CLIPPER2_EXAMPLES OFF CACHE BOOL "Don't build Clipper2 examples" FORCE)
set(CLIPPER2_TESTS OFF CACHE BOOL "Don't build Clipper2 tests" FORCE)
set(CLIPPER2_USINGZ "OFF" CACHE STRING "Don't use the Z coordinate" FORCE)
# 4. 将 Clipper2 作为子目录添加，并使其库目标可用
add_subdirectory(3rdParty/clipper2/CPP)
add_subdirectory(sources)