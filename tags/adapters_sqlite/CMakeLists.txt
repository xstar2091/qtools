# adapters_sqlite：用 SQLite 实现 ports 中的接口，只被 apptags（组装处）依赖
add_library(adapters_sqlite STATIC
    include/tags/adapters/sqlitealbumrepository.h
    include/tags/adapters/sqlitetagrepository.h
    src/sqlitealbumrepository.cpp
    src/sqlitetagrepository.cpp
)

target_include_directories(adapters_sqlite PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(adapters_sqlite PUBLIC ports Qt6::Sql)
