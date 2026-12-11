# The command-line tool `fg`. Its commands are a library so that the tests can run them
# (tests/cli_test.cpp). Both are clients of the engine facade.

# The page of `fg view`, carried inside the tool as bytes.
set(FG_VIEW_PAGE ${CMAKE_CURRENT_SOURCE_DIR}/fg/view_page.html)
set(FG_VIEW_INC ${CMAKE_CURRENT_BINARY_DIR}/generated/view_page.inc)
add_custom_command(
  OUTPUT ${FG_VIEW_INC}
  COMMAND ${CMAKE_COMMAND} -DINPUT=${FG_VIEW_PAGE} -DOUTPUT=${FG_VIEW_INC} -P
          ${PROJECT_SOURCE_DIR}/tools/embed_file.cmake
  DEPENDS ${FG_VIEW_PAGE} ${PROJECT_SOURCE_DIR}/tools/embed_file.cmake
  COMMENT "Embedding the page of fg view"
  VERBATIM)

add_library(fg_cli STATIC fg/cli.cpp fg/checks.cpp fg/features.cpp fg/fingerprint.cpp fg/model.cpp fg/probe.cpp fg/simulate.cpp fg/view.cpp
                          fg/view_slices.cpp ${FG_VIEW_INC})
target_include_directories(
  fg_cli
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/fg
  PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/generated)
target_link_libraries(fg_cli PUBLIC fieldgeom::fieldgeom)
fg_set_compiler_flags(fg_cli)

add_executable(fg fg/main.cpp)
target_link_libraries(fg PRIVATE fg_cli)
fg_set_compiler_flags(fg)

# The web viewer's service (docs/specs/P4.md). cpp-httplib is MIT, fetched and pinned like GoogleTest.
# Only its header is used, so its own CMake files are not run.
include(FetchContent)
FetchContent_Declare(
  httplib
  URL https://github.com/yhirose/cpp-httplib/archive/refs/tags/v0.67.0.tar.gz
  URL_HASH SHA256=be711ddaf7a3655d8f23aa5655709250b24d247aedd4b2629989d18b6164e5be
  DOWNLOAD_EXTRACT_TIMESTAMP FALSE
  SOURCE_SUBDIR none)
FetchContent_MakeAvailable(httplib)
find_package(Threads REQUIRED)

add_library(fg_service_lib STATIC service/service.cpp service/face.cpp)
target_include_directories(fg_service_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/service)
target_include_directories(fg_service_lib SYSTEM PUBLIC ${httplib_SOURCE_DIR})
target_link_libraries(fg_service_lib PUBLIC fg_cli Threads::Threads)
if(WIN32)
  target_link_libraries(fg_service_lib PUBLIC ws2_32)
endif()
fg_set_compiler_flags(fg_service_lib)

add_executable(fg_service service/main.cpp)
target_link_libraries(fg_service PRIVATE fg_service_lib)
if(WIN32)
  target_link_libraries(fg_service PRIVATE shell32)
endif()
fg_set_compiler_flags(fg_service)
