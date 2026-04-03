file(GLOB LibHpp CMAKE_CONFIGURE_DEPENDS ./hpp/*.hpp)
file(GLOB LibCpp CMAKE_CONFIGURE_DEPENDS ./cpp/*.cpp)

message(NOTICE "Headers that will be use in the library ${LibHpp}")
message(NOTICE "CPP files that will be use in the library ${LibCpp}")
message(NOTICE "Generate library header location ${EXPORT_GENERATOR_HEADER_PATH}")

add_library( charger_lib SHARED)
target_compile_features(charger_lib PUBLIC cxx_std_20)

generate_export_header( charger_lib
    EXPORT_FILE_NAME "${EXPORT_GENERATOR_HEADER_PATH}/charger_lib/charger_lib.h"
)

if(BUILD_TEST)
    target_compile_definitions(charger_lib PRIVATE TESTING=1)
endif()

target_sources( charger_lib
    PUBLIC
        FILE_SET charger_lib_headers
        TYPE HEADERS
        BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/hpp"
        FILES 
            ${LibHpp}
    PUBLIC
        FILE_SET charger_lib_generated
        TYPE HEADERS
        BASE_DIRS "${EXPORT_GENERATOR_HEADER_PATH}"
        FILES
            "${EXPORT_GENERATOR_HEADER_PATH}/charger_lib/charger_lib.h"
    PRIVATE
        ${LibCpp}
)

install(
    TARGETS charger_lib
        EXPORT charger_lib_export
        FILE_SET charger_lib_headers 
            DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        FILE_SET charger_lib_generated 
            DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/charger_libConfigVersion.cmake"
    VERSION 1.0.0
    COMPATIBILITY AnyNewerVersion
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/ChargerConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/charger_libConfig.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/charger_lib"
)

install(
    FILES 
        "${CMAKE_CURRENT_BINARY_DIR}/charger_libConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/charger_libConfigVersion.cmake"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/charger_lib"
)

install(
    EXPORT charger_lib_export
    FILE charger_libTargets.cmake
    NAMESPACE charger_lib::
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/charger_lib"
)