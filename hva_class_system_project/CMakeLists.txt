#CMakeLists.txt for the ImGame application
#
# Declare the minimum required CMake version
cmake_minimum_required(VERSION 3.5...3.31)
 
# Name the project
project(myapp)
 
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
 
# Make sure compile_commands.json is generated
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
 
# Disable shared executable, avoid DLL trouble
#set(wxBUILD_SHARED OFF)
 
# library build settings. Both should be ON for a monolithic library
set(wxBUILD_SHARED ON)
set(wxBUILD_MONOLITHIC ON)
 
# Request the required wxWidgets libs
#find_package(wxWidgets 3.2)
#find_package(wxWidgets 3.2 COMPONENTS core base richtext REQUIRED CONFIG)
 
find_library(wxWidgets_DLL names libwxmsw32u.a PATHS "../../lib/gcc_dll")
 
find_library(OTHERDLL NAMES thirdparty PATHS ${CMAKE_SOURCE_DIR}/lib)
 
# Define a variable containing a list of source files for the project
set(SRC_FILES

  ControllerListener.cpp
  ADCEvent.cpp
  AccelerometerEvent.cpp
  ButtonPressEvent.cpp
  ButtonReleaseEvent.cpp
  Controller.cpp
  Physics.cpp
  Position.cpp
  Movement.cpp
  Collision.cpp
  Objects.cpp
  Animate.cpp
  Player.cpp
  Enemy.cpp
  Inanimate.cpp
  Weapon.cpp
  Wall.cpp
  Map.cpp
  Game.cpp
  myapp.cpp
  message.c
  rs232.c
)
 
include_directories("../../include")
include_directories("../../lib/gcc_dll/mswu")
 
# Define the build target for the executable
add_executable(${PROJECT_NAME} WIN32 MACOSX_BUNDLE ${SRC_FILES})
# Enable warnings from the compiler
target_compile_options(${PROJECT_NAME} PRIVATE -Wall)
#enable command line output
set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE NO)
# Link executable to the wxWidgets target
target_link_libraries(${PROJECT_NAME} ${wxWidgets_DLL})



add_custom_command(TARGET myapp POST_BUILD        # Adds a post-build event to MyTest
    COMMAND ${CMAKE_COMMAND} -E copy_if_different  # which executes "cmake - E copy_if_different..."
        "${PROJECT_SOURCE_DIR}/../../lib/gcc_dll/wxmsw32u_gcc_custom.dll"      # <--this is in-file
        $<TARGET_FILE_DIR:myapp>)                 # <--this is out-file path