include("${CMAKE_SOURCE_DIR}/cmake/cpp_toolchain.cmake")

AddConsoleApp(GUIDGen "Generate GUIDs, optionally with formatting"
    START_YEAR 2011
    LINK       dnx_utilities
    # Not covered by the extern/ root cpp_toolchain.cmake adds: stduuid's
    # uuid.h includes <gsl/span>, and the gsl headers it ships sit under
    # extern/stduuid, so that has to be an include root of its own.
    INCLUDE    "${CMAKE_SOURCE_DIR}/extern/stduuid"
)

AddProjectTests()
