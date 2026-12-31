# DIRECTORY, not GLOBAL. Unlike common.cmake and cpp_project.cmake, this file
# does not only define things: it sets include directories, output paths and
# linker flags, all of which are directory scoped. Sibling directories do not
# inherit each other's, so every app and library directory has to include this
# for itself and a global guard would silently serve only the first one. The
# guard still stops the double inclusion within a single directory.
include_guard(DIRECTORY)

include("${CMAKE_SOURCE_DIR}/cmake/cpp_project.cmake")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

########################################################################################################################
## Self-contained (single-file) executables
##
## An .exe here runs on a bare Windows box with nothing beside it: no
## libstdc++-6.dll, no libgcc_s_seh-1.dll, no libwinpthread-1.dll. Only the CRT
## is left dynamic, and msvcrt.dll is part of Windows.
##
## Plain -static does not get there with the MinGW bundled with CLion (gcc
## 15.2.0). It also pulls in libmsvcrt.a, whose static form is missing
## __ms_vsnprintf on this toolchain, so the three libraries that actually have
## to be shipped are named individually instead.
##
## Two details of this are not obvious, and both were arrived at by linking:
##
## 1. The -Bstatic group is a link library, not a linker flag, because CMake
##    emits linker flags before the object files and link libraries after. An
##    archive member is pulled in only for a symbol that is already undefined,
##    so a -Bstatic group placed before the objects pulls nothing, the driver
##    appends its own libstdc++ afterwards, and the executable ends up importing
##    libwinpthread-1.dll regardless. libstdc++ is named before winpthread for
##    the same reason.
##
## 2. --defsym supplies one symbol this toolchain does not ship.
##    libwinpthread.a's thread.o - which static libstdc++ does pull in - calls
##    __intrinsic_setjmpex, and only the UCRT provides it. It is the UCRT name
##    for _setjmpex, which msvcrt does export, so the alias is just the name the
##    bundle was built expecting. Without it the link fails with
##        libwinpthread.a(libwinpthread_la-thread.o): undefined reference to `__intrinsic_setjmpex'
##
## Targeting the UCRT instead (-mcrtdll=ucrt) looks like the tidier fix and is
## not: the bundle's prebuilt libstdc++.a is an msvcrt build, so the UCRT's
## mbstate_t gives std::codecvt<wchar_t, char, _Mbstatet> a mangled name that
## library does not contain. Everything links until something includes
## <filesystem>, which is three of the four apps.
########################################################################################################################

# A toolchain whose -static works - MSYS2's ucrt64, which CI uses - gets plain
# -static, because there the workaround below is both unnecessary and harmful:
# the UCRT does define __intrinsic_setjmpex, and defining it again would clash.
# Which of the two is used is decided by linking a program, once per build
# directory, and the result is cached.
#
# Note what this does NOT do: there is no dynamically linked fallback. Both
# branches produce a self-contained executable; if neither can, the link fails
# and the build stops. An earlier version of this file probed -static and
# quietly fell back to a dynamic build when it failed, which is how Output/Debug
# came to hold executables importing libgcc_s_seh-1.dll with nothing said.
#
# The probe deliberately includes <filesystem>. With <iostream> alone it reports
# success on this toolchain and the apps then fail to link.
if(MINGW AND NOT DEFINED CACHE{PLAIN_STATIC_LINK_WORKS})
    include(CheckCXXSourceCompiles)
    set(CMAKE_REQUIRED_LINK_OPTIONS -static)
    check_cxx_source_compiles(
            "#include <iostream>\n#include <filesystem>\nint main() { std::filesystem::path p(\"x\"); std::cout << p.string(); return 0; }"
            PLAIN_STATIC_LINK_WORKS
    )
    unset(CMAKE_REQUIRED_LINK_OPTIONS)
endif()

# Both guards are for idempotence, not caution: this file is included once per
# app directory, and libs/dnx_utilities/tests is nested inside a directory that
# has already included it, so it inherits these and would add a second copy.
if(PLAIN_STATIC_LINK_WORKS)
    if(NOT CMAKE_EXE_LINKER_FLAGS MATCHES "-static")
        # Append rather than overwrite: a toolchain file or IDE profile may
        # already have set this, and replacing it silently discards the value.
        string(APPEND CMAKE_EXE_LINKER_FLAGS " -static")
    endif()
else()
    if(NOT CMAKE_EXE_LINKER_FLAGS MATCHES "--defsym")
        string(APPEND CMAKE_EXE_LINKER_FLAGS " -static-libgcc -Wl,--defsym,__intrinsic_setjmpex=_setjmpex")
    endif()

    set(staticCxxRuntime "-Wl,-Bstatic,-lstdc++,-lwinpthread,-Bdynamic")
    get_property(dirLinkLibraries DIRECTORY PROPERTY LINK_LIBRARIES)
    string(FIND "${dirLinkLibraries}" "-lwinpthread" staticCxxRuntimeAlreadyAdded)
    if(staticCxxRuntimeAlreadyAdded EQUAL -1)
        link_libraries("${staticCxxRuntime}")
    endif()
endif()

# -s strips the symbol table. It is a link-time flag, so it belongs in the
# linker flags - in CMAKE_CXX_FLAGS_RELEASE the compiler driver ignores it.
# Optimisation level is left to CMake: Release is -O3, MinSizeRel is -Os.
#
# Guarded like the flags above, and for the same reason: a nested directory
# inherits what its parent appended and would append a second " -s" on top.
if(NOT CMAKE_EXE_LINKER_FLAGS_RELEASE MATCHES "-s")
    string(APPEND CMAKE_EXE_LINKER_FLAGS_RELEASE " -s")
endif()
if(NOT CMAKE_EXE_LINKER_FLAGS_MINSIZEREL MATCHES "-s")
    string(APPEND CMAKE_EXE_LINKER_FLAGS_MINSIZEREL " -s")
endif()


########################################################################################################################
## Output locations
########################################################################################################################

set(EXECUTABLE_OUTPUT_PATH "${CMAKE_SOURCE_DIR}/Output/${CMAKE_BUILD_TYPE}")
set(LIBRARY_OUTPUT_PATH    "${CMAKE_CURRENT_SOURCE_DIR}/lib/${CMAKE_BUILD_TYPE}")

# Where a test executable goes instead.
#
# Test binaries are not shipped, so they go to Output.Tests rather than Output.
# CI verifies that everything in Output is a self-contained application, and a
# test runner is not one of those. Called by a test project, after this file
# has already set the path above for everything else.
macro(SetTestOutputPath)
    set(EXECUTABLE_OUTPUT_PATH "${CMAKE_SOURCE_DIR}/Output.Tests/${CMAKE_BUILD_TYPE}")
endmacro()

include_directories("${CMAKE_SOURCE_DIR}/libs")
include_directories("${CMAKE_SOURCE_DIR}/libs/dnx_utilities")
include_directories("${CMAKE_SOURCE_DIR}/extern")
