# apptags：组装处，生成可执行文件 tags
qt_add_executable(apptags
    main.cpp
    databasecontroller.h
    databasecontroller.cpp
    filehelper.h
    filehelper.cpp
)

qt_add_qml_module(apptags
    URI tags
    VERSION 1.0
    QML_FILES
    Main.qml
)

# 模板库内嵌进可执行文件，首次启动时复制到用户目录作为初始数据
qt_add_resources(apptags "templatedb"
    PREFIX "/"
    BASE ${CMAKE_SOURCE_DIR}
    FILES ${CMAKE_SOURCE_DIR}/template.db.tags
)

set_target_properties(apptags PROPERTIES
    OUTPUT_NAME tags
    # QML 模块会占用 ${CMAKE_CURRENT_BINARY_DIR}/tags 目录，可执行文件改放 bin/ 避免同名冲突
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    #    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.apptags
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# 只有组装处能看到具体实现（adapters_sqlite），其余层只见抽象
target_link_libraries(apptags
    PRIVATE
        Qt6::Quick
        viewmodel
        adapters_sqlite
        ports
        domain
)

install(TARGETS apptags
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
