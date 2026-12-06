include("${CMAKE_SOURCE_DIR}/cmake/common.cmake")

add_subdirectory(CLI)
#add_subdirectory(gtest)  # removed: GoogleTest is fetched by libs/dnx_utilities/tests
add_subdirectory(ooid)
add_subdirectory(stduuid)

# Not built - nothing in libs/ or apps/ references these.
# The wrapper in each directory still knows how to fetch it, so re-enabling
# one is a single line. Boost in particular costs a ~130MB download and a
# 70,000-file copy into the source tree, so it stays off until something needs it.
#add_subdirectory(boost)
#add_subdirectory(EasyLogging)
#add_subdirectory(plog)
