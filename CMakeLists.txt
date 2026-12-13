cmake_minimum_required(VERSION 3.17)
project(nv2stats C)

set(CMAKE_C_STANDARD 17)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(BUILD_SHARED_LIBS ON)

find_package(SQLite3 REQUIRED)
find_package(ZLIB REQUIRED)

include(cmake/CheckOptionsSorted.cmake)

add_executable(nv2stats
    main.c
    base64.h base64.c
    cypher.h cypher.c
    functions.h functions.c
    opt.h opt.c
    util.h util.c
    usage.h
)

target_compile_definitions(nv2stats PRIVATE OPT_LIST_FILE="nv2stats_opts.def")
check_options_sorted(${CMAKE_CURRENT_SOURCE_DIR}/nv2stats_opts.def)
set(NV2_HS_URL "" CACHE STRING "URL of Nv2.0 highscore files, e.g. example.com/scores.")
set(NV2_DEMO_URL "" CACHE STRING "URL of Nv2.0 demo files, e.g. example.com/demos.")

if(NOT NV2_HS_URL OR NOT NV2_DEMO_URL)
  message(WARNING
    "NV2_HS_URL and NV2_DEMO_URL must both be set, nv2stats will not compile.\n"
    "Configure with:\n"
    "  cmake -S . -B build -DNV2_HS_URL=example.com/scores -DNV2_DEMO_URL=example.com/demos")
endif()

if(NV2_HS_URL)
  target_compile_definitions(nv2stats PRIVATE NV2_HS_URL="${NV2_HS_URL}")
endif()

if(NV2_DEMO_URL)
  target_compile_definitions(nv2stats PRIVATE NV2_DEMO_URL="${NV2_DEMO_URL}")
endif()

add_executable(nv2editor
    main.c
    nv2editor.c
    opt.c
)

target_compile_definitions(nv2editor PRIVATE OPT_LIST_FILE="nv2editor_opts.def")
check_options_sorted(${CMAKE_CURRENT_SOURCE_DIR}/nv2editor_opts.def)

function(common_target_options target)
    target_compile_options(${target} PRIVATE
        -Wall -Wextra -Wpedantic
        -Wshadow -Wdouble-promotion -Wconversion -Wsign-conversion
        -Wnull-dereference -Wstrict-prototypes -Wmissing-prototypes
        -Wno-unused-function -Wno-missing-braces

        -fanalyzer

        -fstack-protector-strong

        -O3
        -march=native
        -flto
        -funroll-loops
        -fomit-frame-pointer
    )
    target_link_options(${target} PRIVATE
        -flto
    )
endfunction()

if(MSVC)
    target_compile_options(nv2editor PRIVATE
        $<$<NOT:$<CONFIG:Debug>>:/O2 /Oi /GL /Gy>
    )
    target_link_options(nv2editor PRIVATE
        $<$<NOT:$<CONFIG:Debug>>:/LTCG>
    )
else()
    common_target_options(nv2editor)
    common_target_options(nv2stats)
endif()

target_link_libraries(nv2stats PRIVATE
    SQLite::SQLite3
    ZLIB::ZLIB
)

if(UNIX)
    target_link_libraries(nv2stats PRIVATE m)
endif()

if(WIN32)
    target_compile_definitions(nv2stats PRIVATE _CRT_SECURE_NO_WARNINGS=1)

    add_custom_command(TARGET nv2stats POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SQLite::SQLite3>
            $<TARGET_FILE:ZLIB::ZLIB>
            $<TARGET_FILE_DIR:nv2stats>
    )
endif()
