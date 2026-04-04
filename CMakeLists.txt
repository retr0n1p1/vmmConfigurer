cmake_minimum_required(VERSION 3.5[...4.0])
project(vmmConfigurer VERSION 0.1 LANGUAGES CXX)

# ################################################################################
# # Load cmake modules
# list(PREPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake/modules")
# or
# list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
# ################################################################################

set(PROJECT_MIN_CXX_STANDARD 20) # 17
set(CMAKE_CXX_STANDARD 20) # 17
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/lib)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/app)

################################################################################
# QT
find_package(QT NAMES Qt6 REQUIRED COMPONENTS Core Gui SerialPort Widgets) # Optional: "Qt6 Qt5" on place of "Qt6"
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui SerialPort Widgets)
message("QT used: Qt${QT_VERSION_MAJOR}")
if(QT_VERSION VERSION_LESS 6.3.0)
  set(CMAKE_AUTOUIC ON)
  set(CMAKE_AUTOMOC ON)
  set(CMAKE_AUTORCC ON)
else()
  qt_standard_project_setup()
endif()
################################################################################

################################################################################
# ROOT
# You need to tell CMake where to find the ROOT installation. This can be done in a number of ways:
#   - ROOT built with classic configure/make use the provided $ROOTSYS/etc/cmake/FindROOT.cmake
#   - ROOT built with CMake. Add in CMAKE_PREFIX_PATH the installation prefix for ROOT
list(APPEND CMAKE_PREFIX_PATH $ENV{ROOTSYS})
#---Locate the ROOT package and defines a number of variables (e.g. ROOT_INCLUDE_DIRS)
# https://cliutils.gitlab.io/modern-cmake/chapters/packages/ROOT.html
find_package(ROOT COMPONENTS Core Hist RIO Net)
#---Define useful ROOT functions and macros (e.g. ROOT_GENERATE_DICTIONARY)
include(${ROOT_USE_FILE})
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${ROOT_CXX_FLAGS}")
# Then, target_link_libraries(target ${ROOT_LIBRARIES})
################################################################################

################################################################################
# Information from git: everything moved to custom target
include_directories(${CMAKE_CURRENT_BINARY_DIR}/generated)
add_custom_target(gitVersion
  ${CMAKE_COMMAND} -D PROJECT_VERSION=${PROJECT_VERSION}
                   -D IN_FILE=${CMAKE_CURRENT_SOURCE_DIR}/app/version.h.in
                   -D OUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/generated/version.h
                   -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/GitVersion.cmake
)
################################################################################

################################################################################
# Library
set(LIB_SRC lib/vmmTypes.cxx
            lib/vmmConfig.cxx
            lib/stmCommunication.cxx
)
add_library(vmmconfig SHARED ${LIB_SRC})
################################################################################

set(PROJ_SRC main.cxx
             app/configurationJson.cxx
             # app manager classes
             app/mainWindow.cxx
             app/analyser.cxx
             app/serialPortManager.cxx
             app/configurationManager.cxx
             app/rootFileManager.cxx
             app/multiBoardRunCoordinator.cxx
             app/runPreparationManager.cxx
             # Widgets
             app/channelConfigWidget.cxx
             app/generalConfigWidget1.cxx
             app/generalConfigWidget2.cxx
             app/generalConfigWidget3.cxx
             )
qt_add_executable(${PROJECT_NAME} ${PROJ_SRC})

target_link_libraries(${PROJECT_NAME} PRIVATE
  vmmconfig
  Qt${QT_VERSION_MAJOR}::Core
  Qt${QT_VERSION_MAJOR}::Gui
  Qt${QT_VERSION_MAJOR}::SerialPort
  Qt${QT_VERSION_MAJOR}::Widgets
  ${ROOT_LIBRARIES}
)

# git hash target
add_dependencies(${PROJECT_NAME} gitVersion)
