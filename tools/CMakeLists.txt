add_executable(mdb mdb.cpp)
target_link_libraries(mdb PRIVATE mdb::libmdb PkgConfig::libedit)
# target_link_libraries(mdb PRIVATE mdb::libmdb libedit)

include(GNUInstallDirs)
install(
    TARGETS mdb
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)