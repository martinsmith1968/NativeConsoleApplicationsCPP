include("${CMAKE_SOURCE_DIR}/cmake/cpp_common.cmake")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

########################################################################################################################
## Self-contained (single-file) executables
##
## The goal is an .exe that runs on a bare Windows box with nothing beside it:
## no libstdc++-6.dll, no libgcc_s_seh-1.dll, no libwinpthread-1.dll. Only
## KERNEL32 and the in-box CRT may be imported.
##
## This requires a MinGW toolchain whose thread model is win32. A posix-threads
## toolchain links libwinpthread, whose static archive references
## __intrinsic_setjmpex - a symbol that exists only in the UCRT import
## libraries. On a posix + msvcrt toolchain (such as the one bundled with
## CLion) -static therefore fails at link time with:
##     undefined reference to `__intrinsic_setjmpex'
##     undefined reference to `__ms_vsnprintf'
##
## Rather than let that surface as an opaque link error, it is probed at
## configure time:
##   - by default a toolchain that cannot do it gets a warning and a dynamically
##     linked build, so day-to-day work in an IDE is never blocked
##   - with REQUIRE_SELF_CONTAINED=ON it is a hard error, so a release build
##     cannot quietly produce executables that need DLLs beside them. The
##     release and minsize presets in CMakePresets.json set this.
########################################################################################################################

option(BUILD_SELF_CONTAINED
        "Link the C/C++ runtimes statically, producing single-file executables"
        ON)
option(REQUIRE_SELF_CONTAINED
        "Fail configuration if the toolchain cannot link statically, instead of warning"
        OFF)

set(SELF_CONTAINED_DIAGNOSIS
        "This toolchain cannot link statically, so it cannot produce single-file executables.\n"
        "  Compiler : ${CMAKE_CXX_COMPILER}\n"
        "Almost always this is a MinGW build with thread model 'posix': its static "
        "libwinpthread.a needs UCRT symbols that an msvcrt-default toolchain does not "
        "provide. Check with '${CMAKE_CXX_COMPILER} -v' and look for 'Thread model'.\n"
        "Use a MinGW toolchain with thread model 'win32' - MinGW-Builds and MSYS2 "
        "ucrt64 both qualify. In CLion: Settings > Build, Execution, Deployment > "
        "Toolchains. The MinGW bundled with CLion is a posix build. See the Building "
        "section of README.md.")

function(ResolveSelfContainedLinking)
    set(canLinkStatically OFF)

    if(MINGW AND BUILD_SELF_CONTAINED)
        # check_cxx_source_compiles caches its result, so this links a probe once
        # per build directory no matter how many times this file is included.
        include(CheckCXXSourceCompiles)
        set(CMAKE_REQUIRED_LINK_OPTIONS -static)
        check_cxx_source_compiles(
                "#include <iostream>\nint main() { std::cout << \"x\"; return 0; }"
                STATIC_LINKING_SUPPORTED
        )

        if(STATIC_LINKING_SUPPORTED)
            set(canLinkStatically ON)
        elseif(REQUIRE_SELF_CONTAINED)
            message(FATAL_ERROR ${SELF_CONTAINED_DIAGNOSIS})
        else()
            # Warn once per configure run - not once per app (this file is included
            # by each of them), and not once per build directory either: a cached
            # flag would hide the warning on every subsequent reload.
            get_property(alreadyWarned GLOBAL PROPERTY SELF_CONTAINED_WARNING_SHOWN)
            if(NOT alreadyWarned)
                set_property(GLOBAL PROPERTY SELF_CONTAINED_WARNING_SHOWN ON)
                message(WARNING ${SELF_CONTAINED_DIAGNOSIS}
                        "\nBuilding dynamically linked instead: these executables need the "
                        "MinGW runtime DLLs on PATH to run. Configure with "
                        "-DREQUIRE_SELF_CONTAINED=ON to make this an error.")
            endif()
        endif()
    endif()

    set(SELF_CONTAINED_LINKING ${canLinkStatically} PARENT_SCOPE)
endfunction()

ResolveSelfContainedLinking()

if(SELF_CONTAINED_LINKING)
    # Append rather than overwrite: a toolchain file or IDE profile may already
    # have set these, and replacing the value silently discards it.
    string(APPEND CMAKE_EXE_LINKER_FLAGS " -static")
endif()

# -s strips the symbol table. It is a link-time flag, so it belongs in the
# linker flags - in CMAKE_CXX_FLAGS_RELEASE the compiler driver ignores it.
# Optimisation level is left to CMake: Release is -O3, MinSizeRel is -Os.
string(APPEND CMAKE_EXE_LINKER_FLAGS_RELEASE " -s")
string(APPEND CMAKE_EXE_LINKER_FLAGS_MINSIZEREL " -s")

set(EXECUTABLE_OUTPUT_PATH "${CMAKE_SOURCE_DIR}/Output/${CMAKE_BUILD_TYPE}")
#TODO: Set for TEST output (Output.Tests)

#set(EXECUTABLE_OUTPUT_PATH "${CMAKE_CURRENT_SOURCE_DIR}/bin/${CMAKE_BUILD_TYPE}")
set(LIBRARY_OUTPUT_PATH    "${CMAKE_CURRENT_SOURCE_DIR}/lib/${CMAKE_BUILD_TYPE}")

include_directories("${CMAKE_SOURCE_DIR}/libs")
include_directories("${CMAKE_SOURCE_DIR}/libs/dnx_utilities")
include_directories("${CMAKE_SOURCE_DIR}/extern")
