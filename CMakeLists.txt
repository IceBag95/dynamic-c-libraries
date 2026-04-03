cmake_minimum_required(VERSION 3.20)

project(MyCProject VERSION 1.0 LANGUAGES C)

# ---- C Standard ----
include(CheckCCompilerFlag)

check_c_compiler_flag("-std=c23" HAS_C23)

if(HAS_C23)
    set(CMAKE_C_STANDARD 23)
else()
    set(CMAKE_C_STANDARD 17)
endif()

set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# ---- Warnings ----
option(ENABLE_WARNINGS "Enable compiler warnings" ON)

function(enable_project_warnings target)
    if(ENABLE_WARNINGS)
        if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
            target_compile_options(${target} PRIVATE
                -Wall -Wextra -Wpedantic
                -Wshadow -Wconversion
            )
        elseif (MSVC)
            target_compile_options(${target} PRIVATE /W4)
        endif()
    endif()
endfunction()

# ---- Library ----
add_library(linked_list STATIC
    src/code/arraylist.c
    src/code/hashmap.c
    src/code/linked-list.c
)

target_include_directories(linked_list
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src/headers
)

enable_project_warnings(linked_list)

# ---- Executable ----
add_executable(type_agnostic_lists_main
    main.c
)

target_link_libraries(type_agnostic_lists_main
    PRIVATE
        linked_list
)

enable_project_warnings(type_agnostic_lists_main)

# ---- Symlink: main_exec -> type_agnostic_lists_main ----
add_custom_command(TARGET type_agnostic_lists_main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E create_symlink
        $<TARGET_FILE:type_agnostic_lists_main>
        ${CMAKE_SOURCE_DIR}/main_exec
)

# ---- ArrayList Test Executable ----
add_executable(arraylist_test
    arraylist_test.c
)

target_link_libraries(arraylist_test
    PRIVATE
        linked_list
)

enable_project_warnings(arraylist_test)
