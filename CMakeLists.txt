cmake_minimum_required (VERSION 3.28.3)

get_cmake_property(vars CACHE_VARIABLES)
foreach(var ${vars})
  get_property(currentHelpString CACHE "${var}" PROPERTY HELPSTRING)
    if("${currentHelpString}" MATCHES "No help, variable specified on the command line." OR "${currentHelpString}" STREQUAL "")
        # message("${var} = [${${var}}]  --  ${currentHelpString}") # uncomment to see the variables being processed
        list(APPEND CL_ARGS "-D${var}=${${var}}")
    endif()
endforeach()

project (wine_linux_ipc_experiments)

set(WINDOWS_TOOLCHAIN_PATH "llvm-windows-x64.cmake" CACHE STRING "Path to the windows toolchain")
list(REMOVE_ITEM CL_ARGS "WINDOWS_TOOLCHAIN_PATH")

add_subdirectory (basic_ping_pong)