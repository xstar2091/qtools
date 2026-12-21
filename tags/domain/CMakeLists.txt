# domain：纯粹数据类，不依赖 Qt，也没有实现文件，因此是 INTERFACE 库
add_library(domain INTERFACE)

target_include_directories(domain INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
