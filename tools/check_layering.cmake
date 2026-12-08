# Checks that each module includes only the modules it may depend on. Run by ctest ("layering").
#   cmake -DFG_ROOT=<repository root> -P tools/check_layering.cmake
#
# The rules are those of docs/ARCHITECTURE.md, section 2. A module may always include itself and
# the top-level headers (fieldgeom/version.h).
cmake_minimum_required(VERSION 3.24)

set(FG_MODULES core graph prim brep gpu compile eval query feature mesh boundary io step api)
set(FG_DEPS_core "")
set(FG_DEPS_graph core)
set(FG_DEPS_prim core)
set(FG_DEPS_brep core prim)
set(FG_DEPS_gpu core prim brep)
set(FG_DEPS_compile core graph prim brep)
set(FG_DEPS_eval core graph prim brep compile)
set(FG_DEPS_query core graph prim brep compile eval)
set(FG_DEPS_feature core graph prim brep compile eval)
set(FG_DEPS_mesh core graph prim brep compile eval query)
set(FG_DEPS_boundary core graph prim brep compile)
set(FG_DEPS_io core brep)
set(FG_DEPS_step core brep io)
set(FG_DEPS_api core graph prim brep gpu compile eval query feature mesh boundary io step)

set(bad 0)
foreach(module IN LISTS FG_MODULES)
  file(GLOB_RECURSE files "${FG_ROOT}/include/fieldgeom/${module}/*.h"
       "${FG_ROOT}/src/${module}/*.h" "${FG_ROOT}/src/${module}/*.cpp"
       "${FG_ROOT}/src/${module}/*.inc")
  foreach(file IN LISTS files)
    file(STRINGS "${file}" includes REGEX "^[ \t]*#[ \t]*include[ \t]*\"fieldgeom/[a-z_]+/")
    foreach(line IN LISTS includes)
      string(REGEX REPLACE ".*\"fieldgeom/([a-z_]+)/.*" "\\1" used "${line}")
      if(NOT used STREQUAL module AND NOT used IN_LIST FG_DEPS_${module})
        message(SEND_ERROR "${file}: module '${module}' must not include module '${used}'")
        math(EXPR bad "${bad} + 1")
      endif()
    endforeach()
  endforeach()
endforeach()
if(bad GREATER 0)
  message(FATAL_ERROR "layering: ${bad} forbidden include(s)")
endif()
message(STATUS "layering: ok")
