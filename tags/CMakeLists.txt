cmake_minimum_required(VERSION 3.16)

project(tags VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 所有 Qt 组件在顶层一次找齐：子目录里再次 find_package 会让 Qt 的依赖遍历在
# finalize 阶段报 “The Sql target is mentioned as a dependency ... but not declared”
find_package(Qt6 REQUIRED COMPONENTS Core Concurrent Sql Quick)

qt_standard_project_setup(REQUIRES 6.10)

# Content of downloaded design from Figma to Qt or similar
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

# 分层工程，自底向上：domain <- ports <- adapters_sqlite / viewmodel <- apptags
add_subdirectory(domain)
add_subdirectory(ports)
add_subdirectory(adapters_sqlite)
add_subdirectory(viewmodel)
add_subdirectory(apptags)
