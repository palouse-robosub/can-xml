cmake_minimum_required(VERSION 3.23)
project(can_xml LANGUAGES C CXX)

function(enable_warnings target)
  target_compile_options(${target} PRIVATE
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wall;-Wextra;-Wpedantic>
  )
endfunction()

find_package(tinyxml2 CONFIG QUIET)
if(NOT tinyxml2_FOUND)
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(TINYXML2 REQUIRED IMPORTED_TARGET GLOBAL tinyxml2)
  add_library(tinyxml2::tinyxml2 ALIAS PkgConfig::TINYXML2)
endif()

find_package(ament_cmake QUIET)
if (ament_cmake_FOUND)
  set(CAN_XML_LIBDIR lib)
  set(CAN_XML_INCLUDEDIR include)
  set(CAN_XML_BINDIR bin)
  set(CAN_XML_DATADIR share)
else()
  include(GNUInstallDirs)
  set(CAN_XML_LIBDIR ${CMAKE_INSTALL_LIBDIR})
  set(CAN_XML_INCLUDEDIR ${CMAKE_INSTALL_INCLUDEDIR})
  set(CAN_XML_BINDIR ${CMAKE_INSTALL_BINDIR})
  set(CAN_XML_DATADIR ${CMAKE_INSTALL_DATADIR})
endif()

# public library for guppy ros

set(CAN_XML_LIB can_xml_lib)

add_library(${CAN_XML_LIB} SHARED)
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${CAN_XML_LIB})
target_compile_features(${CAN_XML_LIB} PUBLIC cxx_std_20)
set_target_properties(${CAN_XML_LIB} PROPERTIES
  OUTPUT_NAME can_xml
  EXPORT_NAME can_xml
)
enable_warnings(${CAN_XML_LIB})
target_sources(${CAN_XML_LIB}
  PRIVATE
    src/common.cpp
    src/format.cpp
    src/xml_parse.cpp
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS include
    FILES
      include/can_xml/common.hpp
      include/can_xml/format.hpp
      include/can_xml/xml_parse.hpp
)
target_link_libraries(${CAN_XML_LIB}
  PRIVATE
    tinyxml2::tinyxml2
)
install(TARGETS ${CAN_XML_LIB} EXPORT ${CAN_XML_LIB}Targets
  ARCHIVE DESTINATION ${CAN_XML_LIBDIR}
  LIBRARY DESTINATION ${CAN_XML_LIBDIR}
  RUNTIME DESTINATION ${CAN_XML_BINDIR}
  FILE_SET HEADERS
    DESTINATION ${CAN_XML_INCLUDEDIR}
)

# optional code generation
option(CAN_XML_GENERATE "generate can header from xml" ON)

if(CAN_XML_GENERATE)
  # configure generating executable

  set(CAN_XML ${CMAKE_CURRENT_BINARY_DIR}/generated/guppy_can.hpp)
  file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/generated)

  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/resource/can-ids.xml
    ${CMAKE_CURRENT_SOURCE_DIR}/resource/prelude.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/can_generator.cpp
  )
  # Inserting shared.hpp and can-ids.xml directly into can_generator.cpp
  file(READ ${CMAKE_CURRENT_SOURCE_DIR}/resource/can-ids.xml CAN_IDS_XML)
  file(READ ${CMAKE_CURRENT_SOURCE_DIR}/resource/prelude.hpp CAN_HEADER_PRELUDE)
  configure_file(${CMAKE_CURRENT_SOURCE_DIR}/src/can_generator.cpp can_generator_replaced.cpp @ONLY)

  add_executable(can_generator
    ${CMAKE_CURRENT_BINARY_DIR}/can_generator_replaced.cpp
  )
  enable_warnings(can_generator)
  target_link_libraries(can_generator PRIVATE
    ${CAN_XML_LIB}
    tinyxml2::tinyxml2
  )

  # generate header

  add_custom_command(
    OUTPUT ${CAN_XML}
    COMMAND $<TARGET_FILE:can_generator>
    DEPENDS can_generator
    COMMENT "Generating guppy_can.hpp"
    VERBATIM
  )
  add_custom_target(run_can_generator ALL
    DEPENDS ${CAN_XML}
  )

  # generated header library for guppy embedded

  add_library(guppy_codegen INTERFACE)
  target_include_directories(guppy_codegen INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>
  )
  add_dependencies(guppy_codegen run_can_generator)
endif()

# Added for IDE intellisense
add_executable(can_generator_ide EXCLUDE_FROM_ALL
  ${CMAKE_CURRENT_SOURCE_DIR}/src/can_generator.cpp
)
target_link_libraries(can_generator_ide
  PRIVATE
    ${CAN_XML_LIB}
    tinyxml2::tinyxml2
)

if(ament_cmake_FOUND)
  find_package(rosidl_default_generators REQUIRED)
  find_package(rclcpp REQUIRED)
  find_package(rclcpp_components REQUIRED)
  find_package(ament_index_cpp REQUIRED)

  rosidl_generate_interfaces(${PROJECT_NAME}
    "msg/CANMetadataList.msg"
    "msg/CANMetadata.msg"
    "msg/MessageDataType.msg"
  )
  rosidl_get_typesupport_target(cpp_typesupport_target
    ${PROJECT_NAME}
    rosidl_typesupport_cpp
  )

  target_link_libraries(${CAN_XML_LIB}
    PUBLIC
      ${cpp_typesupport_target}
  )
  target_sources(${CAN_XML_LIB}
    PRIVATE
      src/convert.cpp
    PUBLIC
      FILE_SET HEADERS
      FILES
        include/can_xml/convert.hpp
  )

  add_library(metadata_publisher_component SHARED)
  add_library(${PROJECT_NAME}::metadata_publisher_component ALIAS metadata_publisher_component)
  target_compile_features(metadata_publisher_component PUBLIC cxx_std_17)
  set_target_properties(metadata_publisher_component PROPERTIES
    EXPORT_NAME metadata_publisher_component
  )
  enable_warnings(metadata_publisher_component)
  target_sources(metadata_publisher_component
    PRIVATE
      src/publisher.cpp
    PUBLIC
      FILE_SET HEADERS
      BASE_DIRS include
      FILES
        include/can_xml/publisher.hpp
  )
  target_link_libraries(metadata_publisher_component
    PRIVATE
      ${CAN_XML_LIB}
      ${cpp_typesupport_target}
      rclcpp::rclcpp
      rclcpp_components::component
      ament_index_cpp::ament_index_cpp
  )
  rclcpp_components_register_node(metadata_publisher_component
    PLUGIN "can_xml::MetadataPublisher"
    EXECUTABLE metadata_publisher_node
  )
  install(TARGETS metadata_publisher_component EXPORT ${CAN_XML_LIB}Targets
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
    FILE_SET HEADERS DESTINATION include
  )

  ament_index_register_resource(can_ids
    CONTENT_FILE ${CMAKE_CURRENT_SOURCE_DIR}/resource/can-ids.xml
  )

  ament_export_targets(${CAN_XML_LIB}Targets HAS_LIBRARY_TARGET)
  ament_export_dependencies(rosidl_default_runtime)
  ament_package()
else()
  install(EXPORT ${PROJECT_NAME}Targets
    FILE ${PROJECT_NAME}Targets.cmake
    NAMESPACE ${PROJECT_NAME}::
    DESTINATION ${CAN_XML_DATADIR}/${PROJECT_NAME}/cmake
  )
endif()
