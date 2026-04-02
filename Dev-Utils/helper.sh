#!/usr/bin/env bash


BASE_DIR=$(pwd)
SOURCE_CODE_DIR=${BASE_DIR}/src/code
SOURCE_HEADER_DIR=${BASE_DIR}/src/headers
CMAKE_FILE=${BASE_DIR}/CMakeLists.txt
declare -A file_found_dict

_check_if_files_found() {
    local filename="$1"
    local code_rs=$(find "${SOURCE_CODE_DIR}" -name "$filename.c" -type f)
    local header_rs=$(find "${SOURCE_HEADER_DIR}" -name "$filename.h" -type f)

    file_found_dict["code"]=""
    if [[ -n "$code_rs" ]]; then
        file_found_dict["code"]=${code_rs}
    fi

    file_found_dict["header"]=""
    if [[ -n "$header_rs" ]]; then
        file_found_dict["header"]=${header_rs}
    fi
}

# Add source file to CMakeLists.txt
add_to_cmake() {
    local file="src/code/$1.c"
    # Check if file is already in CMakeLists.txt
    if grep -q "$file" "$CMAKE_FILE"; then
        echo "$file already in CMakeLists.txt"
        return
    fi
    # Find the line with 'add_library(linked_list STATIC' and add after it
    sed -i "/add_library(linked_list STATIC/a\\    $file" "$CMAKE_FILE"
    echo "Added $file to CMakeLists.txt"
}

# Remove source file from CMakeLists.txt
remove_from_cmake() {
    local file="src/code/$1.c"
    if grep -q "$file" "$CMAKE_FILE"; then
        sed -i "\|$file|d" "$CMAKE_FILE"
        echo "Removed $file from CMakeLists.txt"
    else
        echo "$file not found in CMakeLists.txt"
    fi
}

help() {
    echo "Usage: $0 <command> [options] <name>"
    echo ""
    echo "Commands:"
    echo "  add           Create new source/header files"
    echo "  rm           Delete source/header files"
    echo ""
    echo "Options for add/rm:"
    echo "  -c <name>     Only create/delete .c file in src/code"
    echo "  -h <name>     Only create/delete .h file in src/headers"
    echo "  <name>        Without -c/-h, creates/deletes both .c and .h files"
    echo ""
    echo "Examples:"
    echo "  $0 add foo           # creates src/code/foo.c and src/headers/foo.h"
    echo "  $0 add -c foo        # creates only src/code/foo.c"
    echo "  $0 add -h foo        # creates only src/headers/foo.h"
    echo "  $0 rm foo           # deletes both foo.c and foo.h"
    echo "  $0 rm -c foo        # deletes only foo.c"
    echo "  $0 rm -h foo        # deletes only foo.h"
    echo ""
}

add() {
    echo ""

    if [[ -z "$1" ]]; then
        echo "Error: No filename provided for creation."
        help
        exit 1
    fi

    if [[ $1 == "-c" ]]; then
        shift;
        touch "${SOURCE_CODE_DIR}/$1.c"
        echo "Created ${SOURCE_CODE_DIR}/$1.c"
        add_to_cmake "$1"
    elif [[ $1 == "-h" ]]; then
        shift;
        touch "${SOURCE_HEADER_DIR}/$1.h"
        echo "Created ${SOURCE_HEADER_DIR}/$1.h"
    else
        touch "${SOURCE_CODE_DIR}/$1.c"
        echo "Created ${SOURCE_CODE_DIR}/$1.c"
        touch "${SOURCE_HEADER_DIR}/$1.h"
        echo "Created ${SOURCE_HEADER_DIR}/$1.h"
        add_to_cmake "$1"
    fi
}


del() {
    echo ""

    if [[ -z "$1" ]]; then
        echo "Error: No filename provided for deletion."
        help
        exit 1
    fi

    if [[ $1 == "-c" ]]; then
        shift;
        _check_if_files_found "$1"


        if [[ -n "${file_found_dict[code]}" ]]; then
            rm "${file_found_dict[code]}"
            echo "Found and deleted ${file_found_dict[code]}"
        else
            echo "No $1.c file found"
        fi
        remove_from_cmake "$1"

    elif [[ $1 == "-h" ]]; then
        shift;
        _check_if_files_found "$1"
        if [[ -n "${file_found_dict[header]}" ]]; then
            rm "${file_found_dict[header]}"
            echo "Found and deleted ${file_found_dict[header]}"
        else
            echo "No $1.h file found"
        fi
    else
        _check_if_files_found "$1"
        if [[ -n "${file_found_dict[code]}" ]]; then
            rm "${file_found_dict[code]}"
            echo "Found and deleted ${file_found_dict[code]}"
        else
            echo "No $1.c file found"
        fi
        if [[ -n "${file_found_dict[header]}" ]]; then
            rm "${file_found_dict[header]}"
            echo "Found and deleted ${file_found_dict[header]}"
        else
            echo "No $1.h file found"
        fi
        remove_from_cmake "$1"
    fi
}


main() {
    if [[ $1 == "add" ]]; then
        shift;
        add "$@"
    elif [[ $1 == "rm" ]]; then
        shift;
        del "$@"
    else
        help
    fi
}

main "$@"
