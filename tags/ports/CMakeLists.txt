# ports：数据来源的抽象接口，依赖 QtCore，由 adapters 层实现
add_library(ports STATIC
    include/tags/ports/ialbumrepository.h
    include/tags/ports/itagrepository.h
    src/ialbumrepository.cpp
    src/itagrepository.cpp
)

target_include_directories(ports PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ports PUBLIC Qt6::Core domain)
