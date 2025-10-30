set(LIBRARY_NAME QtClipperApp)

file(GLOB_RECURSE HEADER_FILES "include/*.h*")
file(GLOB_RECURSE SOURCE_FILES "src/*.c*")

source_group(
   TREE "${CMAKE_CURRENT_SOURCE_DIR}/include" 
PREFIX "Header Files" 
FILES ${HEADER_FILES})
source_group(
   TREE "${CMAKE_CURRENT_SOURCE_DIR}/src"
    PREFIX "Source Files" 
    FILES ${SOURCE_FILES})

add_executable(${LIBRARY_NAME}
   ${SOURCE_FILES}
   ${HEADER_FILES}
)


# 6. 为你的程序链接库：Qt 组件和 Clipper2
target_link_libraries(${LIBRARY_NAME} Qt6::Core Qt6::Widgets Clipper2)

# 7. 包含必要的头文件目录
target_include_directories(${LIBRARY_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)