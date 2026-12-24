# viewmodel：QML 与数据之间的适配器，依赖 QtCore，异步读取依赖 QtConcurrent
add_library(viewmodel STATIC
    include/tags/viewmodel/albumlistmodel.h
    include/tags/viewmodel/taglistmodel.h
    src/albumlistmodel.cpp
    src/taglistmodel.cpp
)

target_include_directories(viewmodel PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(viewmodel PUBLIC Qt6::Core Qt6::Concurrent ports domain)
