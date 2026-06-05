cmake_minimum_required(VERSION 3.19.0)

project(scopetrace VERSION 1.0.0)

set(This scopetracelib)

set(Headers
    include/scopetrace/scopetrace.h
    include/scopetrace/measurement_point.h
)

set(Sources
    src/scopetrace.cpp
    src/performance_summary.cpp
)

add_library(${This} STATIC ${Headers} ${Sources})

target_include_directories(${This}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(${This} PUBLIC cxx_std_17)

add_library(scopetracelib::scopetracelib ALIAS scopetracelib)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# install library
install(TARGETS ${This}
    EXPORT scopetraceTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# install headers
install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# export targets
install(EXPORT scopetraceTargets
    FILE scopetraceTargets.cmake
    NAMESPACE scopetracelib::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/scopetrace
)

# create Config.cmake
configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/scopetraceConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/scopetraceConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/scopetrace
)

# create ConfigVersion.cmake
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/scopetraceConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

# install config files
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/scopetraceConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/scopetraceConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/scopetrace
)

# add subdirectories
add_subdirectory(examples/basic)
add_subdirectory(tests)