# Compiler flags shared by every fieldgeom target.
#
# Floating point: no fast-math and no fused multiply-add contraction. Interval arithmetic and the
# error bounds built on it assume IEEE 754 operations that are rounded exactly once.
function(fg_set_compiler_flags target)
  if(MSVC) # true for cl and for clang-cl
    target_compile_options(${target} PRIVATE /W4 /WX /utf-8 /fp:precise)
    target_compile_definitions(${target} PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
      target_compile_options(${target} PRIVATE /clang:-ffp-contract=off)
    else()
      target_compile_options(${target} PRIVATE /permissive-)
    endif()
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror -ffp-contract=off)
  endif()
endfunction()
