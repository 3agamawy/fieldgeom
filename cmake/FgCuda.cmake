# The graphics card part of the library, when a CUDA 12 toolkit is there. FG_CUDA_ROOT is the folder
# that holds bin/nvcc. Without it the library is built all the same, and fg::gpu says that it is
# not there.
#
# nvcc is called directly and not as a CMake language: the host part is then always compiled by
# cl, also in the clang-cl build, which nvcc does not support as a host compiler.
set(FG_CUDA_ROOT "$ENV{FG_CUDA_ROOT}" CACHE PATH "Folder of a CUDA 12 toolkit (holds bin/nvcc)")
set(FG_CUDA_ARCH sm_61 CACHE STRING "The oldest graphics card generation to build for")

function(fg_add_gpu target)
  target_sources(${target} PRIVATE src/gpu/score.cpp)
  find_program(FG_NVCC nvcc HINTS "${FG_CUDA_ROOT}/bin" NO_DEFAULT_PATH)
  if(NOT FG_CUDA_ROOT OR NOT FG_NVCC OR NOT MSVC)
    message(STATUS "fieldgeom: no CUDA toolkit, the graphics card part is left out")
    target_sources(${target} PRIVATE src/gpu/brick_engine_none.cpp src/gpu/sweep_engine_none.cpp)
    return()
  endif()
  message(STATUS "fieldgeom: graphics card part with ${FG_NVCC}")
  set(object "${CMAKE_CURRENT_BINARY_DIR}/brick_engine.cu.obj")
  # The same C++ runtime as the rest: part of the program in a build that runs on its own.
  set(runtime /MD)
  if(CMAKE_MSVC_RUNTIME_LIBRARY STREQUAL "MultiThreaded")
    set(runtime /MT)
  endif()
  # No fused multiply-add, no flushing of tiny numbers, exact division and square root: the card
  # then gives the same bits as the processor.
  add_custom_command(
    OUTPUT "${object}"
    COMMAND
      "${FG_NVCC}" -c -std=c++20 -arch=${FG_CUDA_ARCH} -O3 -fmad=false -ftz=false -prec-div=true
      -prec-sqrt=true --extended-lambda -Xcompiler "${runtime},/EHsc,/O2,/fp:precise,/utf-8,/DNOMINMAX" -I
      "${PROJECT_SOURCE_DIR}/include" -o "${object}" "${PROJECT_SOURCE_DIR}/src/gpu/brick_engine.cu"
    # Every header it includes, itself or through another: one that is missing here leaves old code
    # on the GPU when it changes.
    DEPENDS src/gpu/brick_engine.cu
            include/fieldgeom/brep/brick_fine.h include/fieldgeom/brep/brick_kernel.h
            include/fieldgeom/brep/brick_math.h include/fieldgeom/brep/brick_parts.h
            include/fieldgeom/brep/brick_patch.h include/fieldgeom/brep/brick_scene.h
            include/fieldgeom/brep/brick_score.h include/fieldgeom/brep/brick_tree.h
            include/fieldgeom/brep/bricks.h include/fieldgeom/brep/check.h
            include/fieldgeom/brep/face_set.h include/fieldgeom/brep/kernel.h
            include/fieldgeom/brep/model.h include/fieldgeom/core/diagnostic.h
            include/fieldgeom/core/interval.h include/fieldgeom/core/interval_math.h
            include/fieldgeom/core/ivec.h include/fieldgeom/gpu/interval_probe.h
            include/fieldgeom/core/sha256.h include/fieldgeom/core/vec.h
            include/fieldgeom/gpu/brick_engine.h include/fieldgeom/prim/formula.h
            include/fieldgeom/prim/formula_edges.h
    COMMENT "Building the graphics card part"
    VERBATIM)
  # The swept solid of a tool (fieldgeom/gpu/sweep_engine.h), by itself: a change of its kernel
  # does not build the bricks again.
  set(sweep_object "${CMAKE_CURRENT_BINARY_DIR}/sweep_engine.cu.obj")
  add_custom_command(
    OUTPUT "${sweep_object}"
    COMMAND
      "${FG_NVCC}" -c -std=c++20 -arch=${FG_CUDA_ARCH} -O3 -fmad=false -ftz=false -prec-div=true
      -prec-sqrt=true --extended-lambda -Xcompiler "${runtime},/EHsc,/O2,/fp:precise,/utf-8,/DNOMINMAX" -I
      "${PROJECT_SOURCE_DIR}/include" -o "${sweep_object}" "${PROJECT_SOURCE_DIR}/src/gpu/sweep_engine.cu"
    DEPENDS src/gpu/sweep_engine.cu
            include/fieldgeom/gpu/sweep_engine.h include/fieldgeom/gpu/brick_engine.h
            include/fieldgeom/sweep/kernel32.h include/fieldgeom/sweep/packed.h
            include/fieldgeom/sweep/sweep.h include/fieldgeom/sweep/move_index.h
            include/fieldgeom/sweep/profile.h include/fieldgeom/core/interval_math.h
            include/fieldgeom/core/interval.h include/fieldgeom/core/ivec.h
            include/fieldgeom/core/vec.h
    COMMENT "Building the graphics card part for swept solids"
    VERBATIM)
  target_sources(${target} PRIVATE "${object}" "${sweep_object}")
  set_source_files_properties("${object}" "${sweep_object}"
                              PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
  target_link_libraries(${target} PUBLIC "${FG_CUDA_ROOT}/lib/x64/cudart_static.lib")
endfunction()
