# domain：纯粹数据类，没有实现文件，因此是 INTERFACE 库；数据结构使用 Qt 类型，故依赖 QtCore
add_library(domain INTERFACE)

# INTERFACE 库的 PRIVATE 源不参与编译，仅用于让 IDE（Qt Creator）在工程树里列出这些头文件
target_sources(domain PRIVATE
    include/tags/domain/album.h
    include/tags/domain/image.h
    include/tags/domain/reference.h
    include/tags/domain/tag.h
)

target_include_directories(domain INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(domain INTERFACE Qt6::Core)
