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

add_library(fg_cli STATIC fg/cli.cpp fg/features.cpp fg/fingerprint.cpp fg/model.cpp fg/probe.cpp fg/simulate.cpp fg/view.cpp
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
