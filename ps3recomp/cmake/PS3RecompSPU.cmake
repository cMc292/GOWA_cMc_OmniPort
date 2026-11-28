# Generate all discovered SPU ELF programs from explicitly supplied input files.
# The helper runs at configure time so the source list belongs to this exact
# generation. Input/tool changes trigger reconfiguration before compilation.
# PS3RECOMP_SPU_MERGE_CHUNKS=ON lifts with --merge-chunks: the chunks of one SPU
# function become one C function, and branches between them gotos rather than
# trampoline round trips through the drain loop.
function(ps3recomp_generate_spu output_dir)
    find_package(Python3 COMPONENTS Interpreter REQUIRED)
    set(command "${Python3_EXECUTABLE}" "${PS3RECOMP_DIR}/tools/build_spu_workloads.py"
        --lifted "${output_dir}" --out "${output_dir}/spu_workloads.c" --constructor)
    if(PS3RECOMP_SPU_MERGE_CHUNKS)
        list(APPEND command --merge-chunks)
    endif()
    foreach(input IN LISTS ARGN)
        get_filename_component(input "${input}" ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
        list(APPEND command --input "${input}")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${input}")
    endforeach()
    foreach(tool IN ITEMS build_spu_workloads.py spu_program_pipeline.py spu_elf.py
                          extract_spu_images.py spu_lifter.py find_spu_functions.py spu_disasm.py)
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${PS3RECOMP_DIR}/tools/${tool}")
    endforeach()
    execute_process(COMMAND ${command} RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE error)
    if(NOT result EQUAL 0)
        message(FATAL_ERROR "SPU generation incomplete. Inspect ${output_dir}/inventory.json.\n${output}\n${error}")
    endif()
    include("${output_dir}/sources.cmake")
    # Every image lifts to spu_recomp.c, so their objects shared one name in maps and audits. Name each after its
    # image hash: the generator rewrites the canonical file on each configure and it is renamed here again.
    set(_spu_renamed "")
    foreach(_src IN LISTS SPU_GENERATED_SOURCES)
        get_filename_component(_leaf "${_src}" NAME)
        get_filename_component(_dir "${_src}" DIRECTORY)
        if(_leaf STREQUAL "spu_recomp.c")
            get_filename_component(_img "${_dir}" NAME)
            string(REGEX REPLACE "^spu_" "" _h "${_img}")
            string(SUBSTRING "${_h}" 0 12 _h)
            file(GLOB _stale "${_dir}/spu_*_recomp.c")
            foreach(_s IN LISTS _stale)
                file(REMOVE "${_s}")
            endforeach()
            if(EXISTS "${_src}")
                file(RENAME "${_src}" "${_dir}/spu_${_h}_recomp.c")
            endif()
            list(APPEND _spu_renamed "${_dir}/spu_${_h}_recomp.c")
        else()
            list(APPEND _spu_renamed "${_src}")
        endif()
    endforeach()
    set(SPU_GENERATED_SOURCES "${_spu_renamed}" PARENT_SCOPE)
endfunction()
