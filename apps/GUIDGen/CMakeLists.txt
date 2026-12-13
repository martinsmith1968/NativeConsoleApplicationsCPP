include("${CMAKE_SOURCE_DIR}/cmake/common.cmake")
include("${CMAKE_SOURCE_DIR}/cmake/cpp_defaults.cmake")

BeginProjectCPP(GUIDGen "Generate GUIDs, optionally with formatting")
SetProjectCompanyName("Martin Smith")
SetProjectCopyright("Copyright (c) ${APP_COMPANY_NAME} 2011-{CURRENTYEAR}")

WriteAppDetailsHeader()
WriteAppDetailsResources()

add_executable(${PROJECT_NAME})

CollectSourceFilesCPP()
CollectResourceFilesCPP()

# https://discourse.cmake.org/t/how-to-use-resource-files-rc-in-cmake/2628
target_sources(${PROJECT_NAME} PRIVATE ${source_files})
target_sources(${PROJECT_NAME} PRIVATE ${resource_files})

# Not redundant with the extern/ directory that cpp_defaults.cmake adds:
# stduuid's uuid.h includes <gsl/span>, and the gsl headers it ships sit under
# extern/stduuid/gsl, so that directory has to be an include root of its own.
include_directories("${CMAKE_SOURCE_DIR}/extern/stduuid")

target_link_libraries(
    ${PROJECT_NAME}
    dnx_utilities
)
