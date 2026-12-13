include("${CMAKE_SOURCE_DIR}/cmake/external.cmake")

SectionStart("Configuring : stduuid")

FetchExternalArchive(
        "https://github.com/mariusbancila/stduuid/archive/refs/tags/v1.2.3.zip"
        "stduuid-1.2.3.zip"
        "stduuid-1.2.3"
)

InstallExternalHeaders("include/" "")
InstallExternalHeaders("gsl/" "gsl")

# No include_directories here. The one that used to be pointed at
# PROJECT_SOURCE_DIR/gsl - the repository root, since this directory calls no
# project() - and was directory scoped around no target, so it did nothing
# either way. uuid.h really does need gsl/span on an include path, and the
# consumer that includes it says so: see apps/GUIDGen/CMakeLists.txt.

SectionEnd()
