cmake_minimum_required(VERSION 3.20)

project(CoordSpace VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(GNUInstallDirs)

set(COORDSPACE_SOURCES
  src/coordspace/mat4.cpp
  src/coordspace/vec3.cpp
  src/coordspace/vec3_vec4.cpp
  src/coordspace/vec4_mat4.cpp
)

add_library(coordspace_static STATIC ${COORDSPACE_SOURCES})
target_include_directories(coordspace_static PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
set_target_properties(coordspace_static PROPERTIES
  OUTPUT_NAME coordspace
  POSITION_INDEPENDENT_CODE ON
)

add_library(coordspace_shared SHARED ${COORDSPACE_SOURCES})
target_include_directories(coordspace_shared PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
set_target_properties(coordspace_shared PROPERTIES
  OUTPUT_NAME coordspace
  SOVERSION ${PROJECT_VERSION_MAJOR}
  VERSION ${PROJECT_VERSION}
)

add_library(CoordSpace::coordspace_static ALIAS coordspace_static)
add_library(CoordSpace::coordspace_shared ALIAS coordspace_shared)

install(TARGETS coordspace_static coordspace_shared
  EXPORT CoordSpaceTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT CoordSpaceTargets
  FILE CoordSpaceTargets.cmake
  NAMESPACE CoordSpace::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/CoordSpace
)

option(COORDSPACE_BUILD_EXAMPLES "Build the CoordSpace examples" ON)

if(COORDSPACE_BUILD_EXAMPLES)
  add_executable(coordspace_example examples/stylus_demo.cpp)
  target_link_libraries(coordspace_example PRIVATE coordspace_shared)
endif()
