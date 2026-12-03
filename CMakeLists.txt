cmake_minimum_required(VERSION 3.23 FATAL_ERROR)

project(astrodb VERSION 0.1.0 LANGUAGES CXX)

# Forbid in-tree building
if("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
      message(STATUS "Please do an out-of-tree build:")
      message(STATUS "rm -f CMakeCache.txt && mkdir build && cd build; cmake .. && make")
      message(FATAL_ERROR "In-tree-build detected!")
endif()

include(CMakeDependentOption)

#-----------------------------------------------------------------------------
# BUILD SYSTEM
#-----------------------------------------------------------------------------

set(CMAKE_VERBOSE_MAKEFILE OFF)

#set(CMAKE_CXX_COMPILER g++)
set(CMAKE_CXX_STANDARD 17)

include(CheckTypeSize)
check_type_size("int" SIZEOF_INT LANGUAGE CXX)
if (${SIZEOF_INT} LESS "4")
  message(FATAL_ERROR "int must be at least 32bit")
endif()

include(GNUInstallDirs)

# keep rpath to actual Qt framework in executable
#set(CMAKE_INSTALL_RPATH_USE_LINK_PATH ON)

#-----------------------------------------------------------------------------
# OPTIONS
#-----------------------------------------------------------------------------
# build options 1
#-----------------------------------------------------------------------------

OPTION(USE_SPDLOG "Use spdlog logging system" OFF)

#-----------------------------------------------------------------------------
# DEPENDENCIES
#-----------------------------------------------------------------------------

# Specify search path for CMake modules to be loaded by include() and find_package()
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# CMake config files
include(CMakePackageConfigHelpers)

# load the package to obtain information from pkgconfig
# ensure that packages etc. in /usr/local are found
# do NOT use CMAKE_PREFIX_PATH as it is used by qtcreator to select the Qt version
set(ENV{PKG_CONFIG_PATH} "${PKG_CONFIG_PATH}:/usr/local/lib/pkgconfig:/usr/local/lib64/pkgconfig")
find_package(PkgConfig REQUIRED)

find_package(Qt6 COMPONENTS Widgets Sql)

find_package(SQLite3)

if (USE_SPDLOG)
  find_package(spdlog)
  if (NOT spdlog_FOUND)
    FetchContent_Declare(spdlog                              # name of the content
      GIT_REPOSITORY https://github.com/gabime/spdlog.git    # the repository
      GIT_TAG        v1.17.0                                 # the tag
      )
    FetchContent_MakeAvailable(spdlog)
  endif()
endif()

#-----------------------------------------------------------------------------
# OPTIONS 2
#-----------------------------------------------------------------------------
# dependent options
#-----------------------------------------------------------------------------

CMAKE_DEPENDENT_OPTION(BUILD_SQLITE3_DB "build sqlite3 based database" ON "SQLite3_FOUND" OFF)
CMAKE_DEPENDENT_OPTION(BUILD_QT_DB "build Qt6 based database" ON "Qt6_FOUND" OFF)

#-----------------------------------------------------------------------------
# COMPILE DEFINITIONS
#-----------------------------------------------------------------------------

set(ASTRODB_DEF)
list(APPEND ASTRODB_DEF -DVERSION_MAJOR=${PROJECT_VERSION_MAJOR})
list(APPEND ASTRODB_DEF -DVERSION_MINOR=${PROJECT_VERSION_MINOR})
list(APPEND ASTRODB_DEF -DVERSION_PATCH=${PROJECT_VERSION_PATCH})

if (Qt6_FOUND)
  set(CMAKE_AUTOUIC ON)
  set(CMAKE_AUTOMOC ON)
  set(CMAKE_AUTORCC ON)

  set(ASTRODB_QT6_DEF)
  list(APPEND ASTRODB_QT6_DEF -DVERSION_MAJOR=${PROJECT_VERSION_MAJOR})
  list(APPEND ASTRODB_QT6_DEF -DVERSION_MINOR=${PROJECT_VERSION_MINOR})
  list(APPEND ASTRODB_QT6_DEF -DVERSION_PATCH=${PROJECT_VERSION_PATCH})
endif()


#-----------------------------------------------------------------------------
# BUILD ALL COMPONENTS
#-----------------------------------------------------------------------------

add_subdirectory(src/astrodb)

add_subdirectory(src/plugins)

if (Qt6_FOUND)
  add_subdirectory(src/astrodb-guiqt)
endif()


#-----------------------------------------------------------------------------
# INSTALL
#-----------------------------------------------------------------------------


#-----------------------------------------------------------------------------
# PACKAGE GENERATION
#-----------------------------------------------------------------------------

# generate a self-extracting archive using the modified template in the
# projects cmake directory

# first all variables must be set
set(CPACK_GENERATOR "STGZ")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_NAME ${PROJECT_NAME})
set(CPACK_PACKAGE_CONTACT "Harald Braeuning")
#set(CPACK_PACKAGE_VENDOR "GSI - Beam Instrumentation")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Astro Database")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY OFF)
set(CPACK_PACKAGING_INSTALL_PREFIX "")
set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}")
#set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}.${CMAKE_SYSTEM_PROCESSOR}")

include(CPack)



