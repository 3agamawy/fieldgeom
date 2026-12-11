# Checks that each module includes only the modules it may depend on. Run by ctest ("layering").
#   cmake -DFG_ROOT=<repository root> -P tools/check_layering.cmake
#
# The rules are those of docs/ARCHITECTURE.md, section 2. A module may always include itself and
# the top-level headers (fieldgeom/version.h).
cmake_minimum_required(VERSION 3.24)

# `process` and `motion` are planned modules (Phase 2). Their names are held since step #6, so that
# the rule is in force before the first file of either is written.
set(FG_GEOMETRY core graph prim brep gpu compile eval query feature mesh boundary io step)
set(FG_MODULES ${FG_GEOMETRY} process motion api)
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
set(FG_DEPS_process core graph prim brep compile eval query)
set(FG_DEPS_motion core graph prim brep compile eval query process)
set(FG_DEPS_api ${FG_GEOMETRY} process motion)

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

# Outward rounding is in one file, fieldgeom/core/interval_math.h (docs/specs/STEPS_1_TO_7.md,
# step #3). Nothing else of the engine steps a float to its neighbour, asks for a rounding
# direction or changes the rounding mode. Comments count: a name that is not there cannot be called.
set(FG_ROUNDING
    "nextafter|nexttoward|fesetround|_controlfp|_MM_SET_ROUNDING_MODE|__[fd](add|sub|mul|div|sqrt|rcp)_r[dunz]|__fmaf?_r[dunz]")
file(GLOB_RECURSE files "${FG_ROOT}/include/fieldgeom/*.h" "${FG_ROOT}/src/*.h"
     "${FG_ROOT}/src/*.cpp" "${FG_ROOT}/src/*.inc" "${FG_ROOT}/src/*.cu")
foreach(file IN LISTS files)
  if(file MATCHES "/fieldgeom/core/interval_math\\.h$")
    continue()
  endif()
  file(STRINGS "${file}" lines REGEX "${FG_ROUNDING}")
  foreach(line IN LISTS lines)
    message(SEND_ERROR "${file}: rounds outside fieldgeom/core/interval_math.h: ${line}")
    math(EXPR bad "${bad} + 1")
  endforeach()
endforeach()
if(bad GREATER 0)
  message(FATAL_ERROR "layering: ${bad} line(s) that round outside the one place for it")
endif()

# A point is answered without an angle (docs/specs/STEPS_1_TO_7.md, step #4). An angle about an
# axis has a seam, where it jumps from pi to minus pi, and the place of that seam depends on how
# the axes were named. So the modules that answer a point call no inverse trigonometric function:
# they compare sines and cosines taken from coordinates. In `brep`, three files read the angles
# that a file itself gives, when a face is set up, checked or drawn, and only those may.
# Comments count here too.
set(FG_ANGLES "(^|[^A-Za-z_])(atan2?|acos|asin)[fl]?[ \t]*\\(")
foreach(module IN ITEMS core graph prim brep gpu compile eval query)
  file(GLOB_RECURSE files "${FG_ROOT}/include/fieldgeom/${module}/*.h"
       "${FG_ROOT}/src/${module}/*.h" "${FG_ROOT}/src/${module}/*.cpp"
       "${FG_ROOT}/src/${module}/*.inc" "${FG_ROOT}/src/${module}/*.cu")
  foreach(file IN LISTS files)
    if(file MATCHES "/src/brep/(check|face_set_build|tessellate)\\.cpp$")
      continue()
    endif()
    file(STRINGS "${file}" lines REGEX "${FG_ANGLES}")
    foreach(line IN LISTS lines)
      message(SEND_ERROR "${file}: asks for an angle where a point is answered: ${line}")
      math(EXPR bad "${bad} + 1")
    endforeach()
  endforeach()
endforeach()
if(bad GREATER 0)
  message(FATAL_ERROR "layering: ${bad} line(s) that ask for an angle")
endif()

# The same bits on every computer. The standard library's length of (x, y) is not rounded the same
# way by every C library: the first Linux run, on 2026-12-11, gave other surfaces than Windows for
# that reason. The engine calls hypot2 of fieldgeom/core/vec.h, a square root of a sum of squares,
# which IEEE 754 fixes. Comments count here too.
set(FG_LIBRARY_LENGTH "(^|[^A-Za-z_0-9])hypot[fl]?[ \t]*\\(")
file(GLOB_RECURSE files "${FG_ROOT}/include/fieldgeom/*.h" "${FG_ROOT}/src/*.h"
     "${FG_ROOT}/src/*.cpp" "${FG_ROOT}/src/*.inc")
foreach(file IN LISTS files)
  file(STRINGS "${file}" lines REGEX "${FG_LIBRARY_LENGTH}")
  foreach(line IN LISTS lines)
    message(SEND_ERROR "${file}: calls the library's hypot, use hypot2 of core/vec.h: ${line}")
    math(EXPR bad "${bad} + 1")
  endforeach()
endforeach()
if(bad GREATER 0)
  message(FATAL_ERROR "layering: ${bad} call(s) of the library's hypot")
endif()

# The field is geometry alone (docs/specs/STEPS_1_TO_7.md, step #6). What a machine is told about
# a cut, and how a tool moves in time, belong to `process` and `motion`. No geometry module holds
# one of their terms, in code or in a comment: a field that knows no feed cannot depend on one.
# The shape of a tool and the places it takes are geometry, and those words are free.
set(FG_PROCESS_TERMS
    "[Ff]eed[_ ]?[Rr]ate|[Ff]eed_per|[Ss]pindle|(^|[^A-Za-z])(rpm|RPM)([^A-Za-z]|$)|[Jj]erk|[Aa]cceleration|[Vv]elocit|[Tt]ool[_ ]?[Pp]ath|(^|[^A-Za-z])([Gg]_?code|G-code)|[Cc]hip[_ ]?[Ll]oad|[Cc]utting[_ ][Ss]peed|[Dd]well|[Tt]ime[_ ]?[Ss]tep|[Tt]imestamp")
foreach(module IN LISTS FG_GEOMETRY)
  file(GLOB_RECURSE files "${FG_ROOT}/include/fieldgeom/${module}/*.h"
       "${FG_ROOT}/src/${module}/*.h" "${FG_ROOT}/src/${module}/*.cpp"
       "${FG_ROOT}/src/${module}/*.inc" "${FG_ROOT}/src/${module}/*.cu")
  foreach(file IN LISTS files)
    file(STRINGS "${file}" lines REGEX "${FG_PROCESS_TERMS}")
    foreach(line IN LISTS lines)
      message(SEND_ERROR "${file}: module '${module}' holds a term of process or motion: ${line}")
      math(EXPR bad "${bad} + 1")
    endforeach()
  endforeach()
endforeach()
if(bad GREATER 0)
  message(FATAL_ERROR "layering: ${bad} line(s) with a term of process or motion")
endif()
message(STATUS "layering: ok")
