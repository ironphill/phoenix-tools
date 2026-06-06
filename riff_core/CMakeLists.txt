cmake_minimum_required(VERSION 3.14)

set(This riff_core)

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
    EXPORT riff_coreTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# install headers
install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# export targets
install(EXPORT riff_coreTargets
    FILE riff_coreTargets.cmake
    NAMESPACE riff_core::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/riff_core
)

# create Config.cmake
configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/riff_coreConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/riff_coreConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/riff_core
)

# create ConfigVersion.cmake
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/riff_coreConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

# install config files
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/riff_coreConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/riff_coreConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/riff_core
)

add_subdirectory(tests)