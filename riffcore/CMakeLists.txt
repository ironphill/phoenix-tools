cmake_minimum_required(VERSION 3.14)

set(This riffcore)

project(${This} VERSION 1.0.0 LANGUAGES CXX)

add_library(${This} INTERFACE)

target_include_directories(${This}
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>

)

target_compile_features(${This}
    INTERFACE
        cxx_std_17
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# install library
install(TARGETS ${This}
    EXPORT riffcoreTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# install headers
install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# export targets
install(EXPORT riffcoreTargets
    FILE riffcoreTargets.cmake
    NAMESPACE riffcore::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/riffcore
)

# create Config.cmake
configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/riffcoreConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/riffcoreConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/riffcore
)

# create ConfigVersion.cmake
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/riffcoreConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

# install config files
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/riffcoreConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/riffcoreConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/riffcore
)

add_subdirectory(tests)