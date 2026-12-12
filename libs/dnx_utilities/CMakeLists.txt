include("${CMAKE_SOURCE_DIR}/cmake/common.cmake")
include("${CMAKE_SOURCE_DIR}/cmake/cpp_defaults.cmake")


BeginProjectCPP(dnx_utilities "DNX Utilities")
SetProjectCompanyName("Martin Smith")
SetProjectCopyright("Copyright (c) ${APP_COMPANY_NAME} 2011-{CURRENTYEAR}")

WriteAppDetailsHeader()
WriteAppDetailsResources()

add_library(${PROJECT_NAME})

CollectSourceFilesCPP()
CollectResourceFilesCPP()

# https://discourse.cmake.org/t/how-to-use-resource-files-rc-in-cmake/2628
target_sources(${PROJECT_NAME} PRIVATE ${source_files})
target_sources(${PROJECT_NAME} PRIVATE ${resource_files})

target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Process Tests
# BUILD_TESTING comes from include(CTest) at the root and defaults to ON.
if(BUILD_TESTING)
    add_subdirectory("tests")
endif()
