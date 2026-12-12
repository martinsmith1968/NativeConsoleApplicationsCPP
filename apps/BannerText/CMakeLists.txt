include("${CMAKE_SOURCE_DIR}/cmake/common.cmake")
include("${CMAKE_SOURCE_DIR}/cmake/cpp_defaults.cmake")

BeginProjectCPP(BannerText 1.0 "Show Banner messages to the console")
SetProjectCompanyName("Martin Smith")
SetProjectCopyright("Copyright (c) ${APP_COMPANY_NAME} 2025-{CURRENTYEAR}")

WriteAppDetailsHeader()
WriteAppDetailsResources()

add_executable(${PROJECT_NAME})

CollectSourceFilesCPP()
CollectResourceFilesCPP()

# https://discourse.cmake.org/t/how-to-use-resource-files-rc-in-cmake/2628
target_sources(${PROJECT_NAME} PRIVATE ${source_files})
target_sources(${PROJECT_NAME} PRIVATE ${resource_files})

target_link_libraries(
    ${PROJECT_NAME}
    dnx_utilities
)
