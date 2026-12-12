########################################################################################################################
## Functions
########################################################################################################################

function(BannerLine)
    message("************************************************************************************************************************")
endfunction()

function(BannerMessage text)
    message("** ${text}")
endfunction()

function(BannerStart text)
    BannerLine()
    BannerMessage("${text}")
endfunction()

function(BannerEnd)
    BannerLine()
endfunction()

function(Banner text)
    BannerStart("${text}")
    BannerEnd()
endfunction()


function(SectionLine)
    message("------------------------------------------------------------------------------------------------------------------------")
endfunction()

function(SectionMessage text)
    message("-- ${text}")
endfunction()

function(SectionStart text)
    SectionLine()
    SectionMessage("${text}")
endfunction()

function(SectionEnd)
    SectionLine()
endfunction()

function(Section text)
    SectionStart("${text}")
    SectionEnd()
endfunction()


function(Start task)
    Banner("Starting: ${task}")
endfunction()

function(StartProject)
    SectionLine()
    SectionMessage("Project     : ${PROJECT_NAME}")
    SectionMessage("Version     : ${PROJECT_VERSION}")
    SectionMessage("Description : ${PROJECT_DESCRIPTION}")
    SectionLine()
    SectionMessage("PROJECT_SOURCE_DIR       : ${PROJECT_SOURCE_DIR}")
    SectionMessage("EXECUTABLE_OUTPUT_PATH   : ${EXECUTABLE_OUTPUT_PATH}")
    SectionMessage("LIBRARY_OUTPUT_PATH      : ${LIBRARY_OUTPUT_PATH}")
    SectionMessage("CMAKE_CURRENT_BINARY_DIR : ${CMAKE_CURRENT_BINARY_DIR}")
    SectionLine()
endfunction()

function(ShowFiles typeName files)
    foreach(file IN ITEMS ${files})
        message(STATUS "Found ${typeName} : [${PROJECT_NAME}] ${file}")
    endforeach()
endfunction()


########################################################################################################################
## Macros
########################################################################################################################

macro(StatusMessage text)
    message(STATUS "${text}")
endmacro()

macro(SetOSInfo)
    # https://gitlab.kitware.com/cmake/community/-/wikis/doc/tutorials/How-To-Write-Platform-Checks
    set(OSWindows 0)
    set(OSLinux 0)
    set(OSMacOS 0)
    set(OSDescription "")

    if(${CMAKE_SYSTEM_NAME} STREQUAL "Windows" OR ${CMAKE_SYSTEM_NAME} STREQUAL "MSYS")
        set(OSWindows 1)
        BannerMessage("Windows - ${CMAKE_SYSTEM}")
    endif()
    if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
        set(OSLinux 1)
        BannerMessage("Linux - ${CMAKE_SYSTEM}")
    endif()
    if(${CMAKE_SYSTEM_NAME} STREQUAL "Darwin")
        set(OSMacOS 1)
        BannerMessage("MacOS - ${CMAKE_SYSTEM}")
    endif()
endmacro()


########################################################################################################################
## Versions
##
## version.env at the repository root is the single place a version number is
## written. This reads it into CMake variables of the same name, while the CI
## workflow appends the same lines to $GITHUB_ENV - so a release and a local
## build cannot disagree about what version they are.
########################################################################################################################

# Call this once, from the top-level CMakeLists, before any add_subdirectory:
# a macro rather than a function so the variables land in the caller's scope,
# from where every project below inherits them.
macro(ReadVersionEnv)
    set(versionEnvFile "${CMAKE_SOURCE_DIR}/version.env")

    if(NOT EXISTS "${versionEnvFile}")
        message(FATAL_ERROR
                "No ${versionEnvFile}. Every version in this repository comes from that file; "
                "there is no default to fall back to.")
    endif()

    # KEY=VALUE only; comments and blank lines are skipped. Each line is
    # trimmed first, CR included, so the file works whether it is CRLF like the
    # rest of the repository or LF as a Linux CI runner would write it. An
    # untrimmed CR would otherwise end up inside a version string, where it
    # survives into the generated .rc and is invisible in the error.
    file(STRINGS "${versionEnvFile}" versionEnvLines)
    foreach(versionEnvLine IN LISTS versionEnvLines)
        string(REGEX REPLACE "\r" "" versionEnvLine "${versionEnvLine}")
        string(STRIP "${versionEnvLine}" versionEnvLine)

        if(versionEnvLine MATCHES "^([A-Za-z_][A-Za-z0-9_]*)=(.*)$")
            # Taken out of CMAKE_MATCH_* immediately: the validation below is
            # itself a MATCHES, and would overwrite them.
            set(versionEnvName "${CMAKE_MATCH_1}")
            string(STRIP "${CMAKE_MATCH_2}" versionEnvValue)

            # major.minor, digits only. CI appends the build date and run number
            # as the remaining two fields, and a Windows version resource has
            # exactly four to put them in - anything longer here produces a
            # malformed .rc that windres reports a long way from the cause.
            if(NOT versionEnvValue MATCHES "^[0-9]+\.[0-9]+$")
                message(FATAL_ERROR
                        "version.env: ${versionEnvName} is '${versionEnvValue}', "
                        "which is not major.minor with digits only.")
            endif()

            set(${versionEnvName} "${versionEnvValue}")
            StatusMessage("Version : ${versionEnvName} = ${versionEnvValue}")
        endif()
    endforeach()

    if(NOT APP_VERSION)
        message(FATAL_ERROR
                "${versionEnvFile} defines no APP_VERSION, which is the version every "
                "application and library in this repository carries.")
    endif()
    if(NOT PRODUCT_VERSION)
        message(FATAL_ERROR
                "${versionEnvFile} defines no PRODUCT_VERSION, which is the version of "
                "the repository as a whole - what gets tagged and released.")
    endif()
endmacro()


########################################################################################################################
## Initialisation
########################################################################################################################
BannerStart("CMake v${CMAKE_VERSION} : ${PROJECT_NAME} [${CMAKE_HOST_SYSTEM_NAME} ${CMAKE_HOST_SYSTEM_PROCESSOR} - ${CMAKE_SYSTEM})")
SetOSInfo()
BannerMessage("${CMAKE_CURRENT_SOURCE_DIR}")
BannerEnd()
