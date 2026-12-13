# Definitions only, so one inclusion serves the whole configure.
include_guard(GLOBAL)

include("${CMAKE_SOURCE_DIR}/cmake/common.cmake")

########################################################################################################################
## Project definition
########################################################################################################################

macro(SetProjectCompanyName companyName)
    set(APP_COMPANY_NAME ${companyName})
endmacro()

macro(SetProjectCopyright copyright)
    string(TIMESTAMP currentYear "%Y")
    string(REPLACE "{CURRENTYEAR}" "${currentYear}" appCopyright "${copyright}")
    set(APP_COPYRIGHT "${appCopyright}")
endmacro()

macro(SetProjectIcon iconFileName)
    set(APP_ICON_FILENAME ${iconFileName})
endmacro()

# No project here states its own version number. They all carry the same one -
# APP_VERSION from version.properties - because they are released together, and
# CI and a local build therefore read it from the same place.
macro(ResolveProjectVersion)
    if(NOT APP_VERSION)
        message(FATAL_ERROR
                "No APP_VERSION. ReadVersionEnv() has to run in the top-level "
                "CMakeLists before any project can resolve its version.")
    endif()

    set(resolvedVersion "${APP_VERSION}")

    # version.properties carries major.minor only. The remaining two fields identify
    # the build, which only CI knows: with them a shipped executable reports
    # <version>.<yyjjj>.<run><attempt> and can be traced back to the run and the
    # release zip it was packaged into. A local build leaves them unset, and
    # BuildBestVersionNumber then defaults both to 0.
    if(BUILD_DATE_NUMBER AND BUILD_RUN_NUMBER)
        set(resolvedVersion "${resolvedVersion}.${BUILD_DATE_NUMBER}.${BUILD_RUN_NUMBER}")
    endif()
endmacro()

macro(BeginProject projectName description)
    if("${description}" STREQUAL "")
        set(description "${projectName}")
    endif()
    ResolveProjectVersion()
    project(${projectName}
            VERSION ${resolvedVersion}
            DESCRIPTION "${description}"
    )
    StartProject()

    # After project(), so it names the project it is talking about. At the
    # bottom of this file, where it used to be, it ran at include time and
    # reported whichever project was current - usually the parent directory's.
    StatusMessage("C++ : ${CMAKE_CXX_COMPILER_ID} v${CMAKE_CXX_COMPILER_VERSION} : ${PROJECT_NAME}")
endmacro()

macro(BuildBestVersionNumber)
    set(major ${PROJECT_VERSION_MAJOR})
    set(minor ${PROJECT_VERSION_MINOR})
    set(patch ${PROJECT_VERSION_PATCH})
    set(tweak ${PROJECT_VERSION_TWEAK})

    if(NOT major OR major STREQUAL "")
        set(major 1)
    endif()
    if(NOT minor OR minor STREQUAL "")
        set(minor 0)
    endif()
    if(NOT patch OR patch STREQUAL "")
        set(patch 0)
    endif()
    if(NOT tweak OR tweak STREQUAL "")
        set(tweak 0)
    endif()

    # Set Full Version number
    set(APP_VERSION_FULL "${major}.${minor}.${patch}.${tweak}")
    string(REPLACE "." "," APP_RESOURCE_VERSION_FULL "${APP_VERSION_FULL}")

    # ProductVersion is the repository's version rather than the applications',
    # which version.properties lets move independently. The last two fields are the
    # same build identity either way: that is what ties a shipped exe to the
    # release zip it was packaged into.
    set(APP_PRODUCT_VERSION_FULL "${PRODUCT_VERSION}.${patch}.${tweak}")
    string(REPLACE "." "," APP_PRODUCT_RESOURCE_VERSION_FULL "${APP_PRODUCT_VERSION_FULL}")

    # Set Best Version number
    set(APP_VERSION_BEST "${major}.${minor}")
    if(patch GREATER 0)
        set(APP_VERSION_BEST "${major}.${minor}.${patch}")
        if(tweak GREATER 0)
            set(APP_VERSION_BEST "${major}.${minor}.${patch}.${tweak}")
        endif()
    endif ()
endmacro()


########################################################################################################################
## Generated application metadata
##
## AppDetails.h and AppVersionInfo.rc are generated into the build tree, not the
## source tree, and are not committed. Generating into the source tree meant:
##   - the copyright year (string(TIMESTAMP "%Y")) dirtied every app each January
##   - BuildConfig made a Debug configure and a Release configure fight over the
##     same tracked file, so the two were never independent
##   - file(WRITE) always rewrites, so every reconfigure touched AppDetails.h and
##     forced a full rebuild of everything that includes it
## configure_file only writes when the rendered content actually changes.
########################################################################################################################

# Put the generated headers for this project on the include path. Directory
# scope (rather than target_include_directories) because the Write* macros run
# before the target exists - AddConsoleApp and AddStaticLibrary generate the
# metadata first, so the sources that include AppDetails.h can be collected
# once it is there.
macro(SetupGeneratedAppFiles)
    set(APP_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
    include_directories("${APP_GENERATED_DIR}")
endmacro()

macro(WriteAppDetailsHeader)
    SetupGeneratedAppFiles()
    BuildBestVersionNumber()

    set(APP_DETAILS_FILE "${APP_GENERATED_DIR}/AppDetails.h")
    StatusMessage("Generating: ${APP_DETAILS_FILE}")

    configure_file(
            "${CMAKE_SOURCE_DIR}/cmake/templates/AppDetails.h.in"
            "${APP_DETAILS_FILE}"
            @ONLY
    )
endmacro()

macro(WriteAppDetailsResources)
    SetupGeneratedAppFiles()
    BuildBestVersionNumber()

    set(ICON_DEFINITION "")
    if(NOT "${APP_ICON_FILENAME}" STREQUAL "")
        # The .rc now lives in the build tree, so the icon reference has to be
        # absolute - a path relative to the .rc would no longer find assets/.
        set(ICON_DEFINITION "5555 ICON DISCARDABLE \"${PROJECT_SOURCE_DIR}/${APP_ICON_FILENAME}\"")
    endif()

    set(APP_RESOURCE_FILE "${APP_GENERATED_DIR}/AppVersionInfo.rc")
    StatusMessage("Generating: ${APP_RESOURCE_FILE}")

    configure_file(
            "${CMAKE_SOURCE_DIR}/cmake/templates/AppVersionInfo.rc.in"
            "${APP_RESOURCE_FILE}"
            @ONLY
    )
endmacro()


########################################################################################################################
## Source collection
########################################################################################################################

macro(CollectSourceFiles)
    file(GLOB_RECURSE source_files
            ${PROJECT_SOURCE_DIR}/*.cpp
            ${PROJECT_SOURCE_DIR}/*.h
            ${PROJECT_SOURCE_DIR}/*.hpp
    )

    # Test sources belong to the test target, not to the library or app being
    # built here. Without this, libs/dnx_utilities/tests/*.cpp was compiled into
    # libdnx_utilities.a - which is why gtest's include directory had to be
    # declared PUBLIC on that library, leaking it onto every app's command line.
    list(FILTER source_files EXCLUDE REGEX "/tests/")

    ShowFiles("Source" "${source_files}")
endmacro()

macro(CollectResourceFiles)
    # This used to glob *.rc from the source tree. The only .rc in the project is
    # the generated version resource, which now lives in the build tree.
    set(resource_files "")
    if(APP_RESOURCE_FILE AND EXISTS "${APP_RESOURCE_FILE}")
        list(APPEND resource_files "${APP_RESOURCE_FILE}")
    endif()

    ShowFiles("Resource" "${resource_files}")
endmacro()


########################################################################################################################
## Project kinds
##
## One macro per kind of thing this repository builds. Everything they take is
## something that genuinely differs between projects: a name, a description, the
## year its copyright starts, an icon, what it links. The seven lines that do
## not differ - generate the metadata header, generate the version resource,
## declare the target, collect the sources, collect the resources, attach both
## to the target - were copied into all four apps, where the only way to see
## they were identical was to read all four.
##
## Macros, not functions: project(), include_directories() and the Write*
## macros all act on the calling directory's scope, and a function would give
## them a scope of its own that nothing outside would ever see.
########################################################################################################################

# Every project here belongs to the same company. Set once, from the top-level
# CMakeLists; each project inherits it, and can still override with COMPANY.
macro(SetDefaultCompanyName companyName)
    set(APP_DEFAULT_COMPANY_NAME "${companyName}")
endmacro()

# Name, version, description, company, copyright, icon, generated metadata.
#
# The copyright is built from one number - the year the thing was first written
# - rather than each project repeating the whole string around a {CURRENTYEAR}
# placeholder whose rules were nowhere written down. A project with no
# START_YEAR, or one that started this year, is copyright this year alone.
macro(_BeginProjectWithMetadata projectName description startYear icon company)
    BeginProject(${projectName} "${description}")

    if("${company}" STREQUAL "")
        SetProjectCompanyName("${APP_DEFAULT_COMPANY_NAME}")
    else()
        SetProjectCompanyName("${company}")
    endif()

    string(TIMESTAMP thisYear "%Y")
    if("${startYear}" STREQUAL "" OR "${startYear}" STREQUAL "${thisYear}")
        SetProjectCopyright("Copyright (c) ${APP_COMPANY_NAME} {CURRENTYEAR}")
    else()
        SetProjectCopyright("Copyright (c) ${APP_COMPANY_NAME} ${startYear}-{CURRENTYEAR}")
    endif()

    # Before WriteAppDetailsResources, which is the ordering every app's
    # CMakeLists used to have to get right for itself: an icon set after it was
    # accepted and then silently left out of the resource.
    if(NOT "${icon}" STREQUAL "")
        SetProjectIcon("${icon}")
    endif()

    WriteAppDetailsHeader()
    WriteAppDetailsResources()
endmacro()

# The sources, the generated version resource, and what the target links.
macro(_EndProjectWithSources linkLibraries)
    CollectSourceFiles()
    CollectResourceFiles()

    # https://discourse.cmake.org/t/how-to-use-resource-files-rc-in-cmake/2628
    target_sources(${PROJECT_NAME} PRIVATE ${source_files})
    target_sources(${PROJECT_NAME} PRIVATE ${resource_files})

    if(NOT "${linkLibraries}" STREQUAL "")
        target_link_libraries(${PROJECT_NAME} ${linkLibraries})
    endif()
endmacro()

# A console application: one self-contained executable in Output/<Config>.
#
#   AddConsoleApp(PathList "Display the defined directories of PATH"
#       START_YEAR 2001
#       ICON       assets/folder.ico
#       LINK       dnx_utilities
#   )
#
# INCLUDE adds an include root for this app alone, for a third party header
# that needs one of its own.
macro(AddConsoleApp projectName description)
    cmake_parse_arguments(app "" "START_YEAR;ICON;COMPANY" "LINK;INCLUDE" ${ARGN})

    _BeginProjectWithMetadata(${projectName} "${description}"
            "${app_START_YEAR}" "${app_ICON}" "${app_COMPANY}")

    add_executable(${PROJECT_NAME})

    foreach(includeDirectory IN LISTS app_INCLUDE)
        include_directories("${includeDirectory}")
    endforeach()

    _EndProjectWithSources("${app_LINK}")
endmacro()

# A static library for the applications to link.
#
#   AddStaticLibrary(dnx_utilities "DNX Utilities" START_YEAR 2011)
macro(AddStaticLibrary projectName description)
    cmake_parse_arguments(lib "" "START_YEAR;COMPANY" "LINK" ${ARGN})

    _BeginProjectWithMetadata(${projectName} "${description}"
            "${lib_START_YEAR}" "" "${lib_COMPANY}")

    add_library(${PROJECT_NAME})

    # PUBLIC, so a consumer of this library gets the include root it needs -
    # app code includes these headers as "src/Strings.h".
    target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

    _EndProjectWithSources("${lib_LINK}")
endmacro()

# The tests subdirectory of a project, where it has one.
#
# BUILD_TESTING comes from include(CTest) at the root and defaults to ON. The
# EXISTS check is what lets this be called unconditionally by every project,
# including the ones that have no tests yet.
macro(AddProjectTests)
    if(BUILD_TESTING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
        add_subdirectory("tests")
    endif()
endmacro()
