cmake_minimum_required(VERSION 3.10)
PROJECT(qucs-suite CXX)

set(QUCS_NAME "qux")

# Prohibit in-source builds
if("${CMAKE_BINARY_DIR}" STREQUAL "${CMAKE_SOURCE_DIR}")
  message(
    FATAL_ERROR
      "QUCS-S: You cannot build in a source directory (or any directory with "
      "CMakeLists.txt file). Please make a build subdirectory. Feel free to "
      "remove CMakeCache.txt and CMakeFiles.")
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file (STRINGS "${qucs-suite_SOURCE_DIR}/VERSION" QUCS_VERSION)

if(DEFINED CI_VERSION)
    set(PROJECT_VERSION "${CI_VERSION}")
else()
    set(PROJECT_VERSION "${QUCS_VERSION}")
endif()

message(STATUS "Configuring Qucs: VERSION ${PROJECT_VERSION}")

set(GIT "")
if(EXISTS ${CMAKE_SOURCE_DIR}/.git )
  find_package(Git)
  # Get the latest abbreviated commit hash of the working branch
  execute_process(
    COMMAND ${GIT_EXECUTABLE} log --pretty=format:%h -n 1
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_COMMIT_HASH
  )
  set(GIT ${GIT_COMMIT_HASH})
  message(STATUS "Found Git repository, last commit hash: ${GIT}")
endif()

message(STATUS "${PROJECT_NAME} ${CMAKE_INSTALL_PREFIX} ${qucs-suite_BINARY_DIR}" )

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets LinguistTools)
set(QT_VERSION ${Qt6Core_VERSION})

message(STATUS "Qt Version: " ${QT_VERSION})

add_definitions(${QT_DEFINITIONS})
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    include(CheckCXXCompilerFlag)
    check_cxx_compiler_flag("-march=native" COMPILER_SUPPORTS_MARCH_NATIVE)
    if(COMPILER_SUPPORTS_MARCH_NATIVE)
        add_compile_options(-march=native)
    endif()
    check_cxx_compiler_flag("-mtune=native" COMPILER_SUPPORTS_MTUNE_NATIVE)
    if(COMPILER_SUPPORTS_MTUNE_NATIVE)
        add_compile_options(-mtune=native)
    endif()
endif()

if(NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_definitions(QT_NO_DEBUG_OUTPUT)
endif()

enable_testing()

add_subdirectory( qucs )
if(WITH_QUCS_TOOLS)
add_subdirectory( library )
#add_subdirectory( converter )
add_subdirectory( qucs-activefilter )
add_subdirectory( qucs-attenuator )
#add_subdirectory( qucs-doc )
add_subdirectory( qucs-filter )
add_subdirectory( qucs-transcalc )
add_subdirectory( qucs-powercombining )
endif(WITH_QUCS_TOOLS)

if(WITH_RF_EXTENSIONS)

add_compile_definitions(RF)

if(EXISTS ${CMAKE_SOURCE_DIR}/qucs-s-spar-viewer/CMakeLists.txt)
    add_subdirectory( qucs-s-spar-viewer )
else()
    message("qucs-s-spar-viewer submodule not found. Please update submodules")
endif()

#add_subdirectory( examples )
if(EXISTS ${CMAKE_SOURCE_DIR}/qucsator_rf/CMakeLists.txt)
    add_subdirectory(qucsator_rf)
else()
    message("Qucsator RF submodule not found. Please update submodules")
endif()

if(EXISTS ${CMAKE_SOURCE_DIR}/rxcalc/CMakeLists.txt)
    add_subdirectory(rxcalc)
else()
	message("RxCalc submodule not found. Please update submodules")
endif()

if(EXISTS ${CMAKE_SOURCE_DIR}/RFdudeSmithChartV2/CMakeLists.txt)
    # Skip RFdude Smith Chart if Qt version is lower than 6.5
    if(QT_VERSION VERSION_GREATER_EQUAL "6.5")
        add_subdirectory(RFdudeSmithChartV2)
    else()
        message(WARNING "Qt ${QT_VERSION} < 6.5: skipping RFdude Smith chart")
    endif()
else()
	message("Smith Chart submodule not found. Please update submodules")
endif()

endif(WITH_RF_EXTENSIONS)

if(WITH_TRANSLATIONS)
IF (UPDATE_TRANSLATIONS)
  file(GLOB_RECURSE FILES_TO_TRANSLATE "*.cpp" "*.h" "*.ui")
ENDIF (UPDATE_TRANSLATIONS)
add_subdirectory( translations )
endif(WITH_TRANSLATIONS)

if(WITH_EXAMPLES)
install(DIRECTORY "examples" DESTINATION "share/${QUCS_NAME}")
endif(WITH_EXAMPLES)

if(WITH_GOST)
add_compile_definitions(GOST)
endif(WITH_GOST)

install(FILES contrib/io.github.ra3xdh.qucs_s.metainfo.xml DESTINATION ${CMAKE_INSTALL_PREFIX}/share/metainfo)

#
# Custom uninstall target
#
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/uninstall.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/uninstall.cmake"
    IMMEDIATE @ONLY)

add_custom_target(uninstall
    COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_BINARY_DIR}/uninstall.cmake)
