# Definitions only, so one inclusion serves the whole configure.
include_guard(GLOBAL)

include("${CMAKE_SOURCE_DIR}/cmake/common.cmake")

########################################################################################################################
## Third party sources
##
## These are vendored at configure time rather than committed: a wrapper
## directory under extern/ downloads what it needs into its own download/
## directory, extracts it, and copies the headers up into the directory the
## rest of the build has on its include path.
##
## Each wrapper used to spell all of that out for itself - four variables of
## its own naming, the same two if(NOT EXISTS) guards, the same file(DOWNLOAD)
## and file(ARCHIVE_EXTRACT) - which is how extern/stduuid ended up with three
## variables it set and never read. What actually differs between them is the
## URL and which directories to copy out, so that is all a wrapper now states.
########################################################################################################################

# A single header, downloaded under this wrapper's download/ and then copied
# up into the wrapper directory under the name the build includes.
#
# Two reasons it is not just downloaded straight to its final name. The
# downloaded name carries the version, so a version bump downloads a file that
# is not there yet instead of being skipped by an "already downloaded" check
# that cannot tell the versions apart. And everything under download/ is what
# CI caches, so a flaky upstream cannot fail a build.
#
#   FetchExternalHeader("https://github.com/.../v2.7.2/CLI11.hpp"
#                       "CLI11-2.7.2.hpp" "CLI11.hpp")
macro(FetchExternalHeader url downloadFileName installedFileName)
    set(externalDownloadDirectory "${CMAKE_CURRENT_SOURCE_DIR}/download")
    set(externalDownloadFileName  "${externalDownloadDirectory}/${downloadFileName}")
    set(externalInstalledFileName "${CMAKE_CURRENT_SOURCE_DIR}/${installedFileName}")

    file(MAKE_DIRECTORY "${externalDownloadDirectory}")

    if(NOT EXISTS "${externalDownloadFileName}")
        StatusMessage("Downloading : ${downloadFileName}")
        file(DOWNLOAD
                "${url}"
                "${externalDownloadFileName}"
                STATUS fileStatus
        )
        StatusMessage("File Status : ${fileStatus}")
    endif()

    # ONLY_IF_DIFFERENT: this header is included by every app, so copying it
    # unconditionally would touch it on each configure and rebuild everything.
    file(COPY_FILE
            "${externalDownloadFileName}"
            "${externalInstalledFileName}"
            ONLY_IF_DIFFERENT
    )
endmacro()

# An archive, downloaded and extracted under this wrapper's download/.
#
# Sets externalExtractDirectory for the InstallExternalHeaders calls that
# follow. Both steps are skipped when their output is already there, so a
# second configure costs nothing and works offline.
#
#   FetchExternalArchive("https://github.com/.../v1.2.3.zip"
#                        stduuid-1.2.3.zip stduuid-1.2.3)
macro(FetchExternalArchive url archiveFileName extractDirectoryName)
    set(externalDownloadDirectory "${CMAKE_CURRENT_SOURCE_DIR}/download")
    set(externalArchiveFileName   "${externalDownloadDirectory}/${archiveFileName}")
    set(externalExtractDirectory  "${externalDownloadDirectory}/${extractDirectoryName}")

    file(MAKE_DIRECTORY "${externalDownloadDirectory}")

    if(NOT EXISTS "${externalArchiveFileName}")
        StatusMessage("Downloading : ${archiveFileName}")
        file(DOWNLOAD
                "${url}"
                "${externalArchiveFileName}"
                STATUS fileStatus
        )
        StatusMessage("File Status : ${fileStatus}")
    endif()

    if(NOT EXISTS "${externalExtractDirectory}")
        StatusMessage("Extracting : ${externalArchiveFileName}")
        file(ARCHIVE_EXTRACT
                INPUT "${externalArchiveFileName}"
                DESTINATION "${externalDownloadDirectory}"
        )
    endif()
endmacro()

# Copies one directory out of the extracted archive into the wrapper directory,
# which is what the rest of the build includes. destinationSubdirectory may be
# empty, for the wrapper directory itself.
#
#   InstallExternalHeaders("include/" "")
#   InstallExternalHeaders("gsl/" "gsl")
macro(InstallExternalHeaders sourceSubdirectory destinationSubdirectory)
    file(INSTALL
            "${externalExtractDirectory}/${sourceSubdirectory}"
            DESTINATION "${CMAKE_CURRENT_SOURCE_DIR}/${destinationSubdirectory}"
            NO_SOURCE_PERMISSIONS
            PATTERN "*.*"
    )
endmacro()
