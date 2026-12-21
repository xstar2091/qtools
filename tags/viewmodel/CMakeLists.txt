# viewmodel：QML 与数据之间的适配器，只依赖 QtCore
add_library(viewmodel STATIC
    include/tags/viewmodel/taglistmodel.h
    src/taglistmodel.cpp
)

target_include_directories(viewmodel PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(viewmodel PUBLIC Qt6::Core ports domain)
