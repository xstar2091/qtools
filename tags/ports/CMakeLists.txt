# ports：数据来源的抽象接口，不依赖 Qt，由 adapters 层实现
add_library(ports STATIC
    include/tags/ports/itagrepository.h
    src/itagrepository.cpp
)

target_include_directories(ports PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ports PUBLIC domain)
