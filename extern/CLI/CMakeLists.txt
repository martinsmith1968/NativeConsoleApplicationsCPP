include("${CMAKE_SOURCE_DIR}/cmake/external.cmake")

SectionStart("Configuring : CLI11")

FetchExternalHeader(
        "https://github.com/CLIUtils/CLI11/releases/download/v2.7.2/CLI11.hpp"
        "CLI11-2.7.2.hpp"
        "CLI11.hpp"
)

SectionEnd()
