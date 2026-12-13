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

# A single header, downloaded straight into the wrapper directory.
#
#   FetchExternalHeader("https://github.com/.../CLI11.hpp" CLI11.hpp)
macro(FetchExternalHeader url fileName)
    set(externalTargetFileName "${CMAKE_CURRENT_SOURCE_DIR}/${fileName}")

    if(NOT EXISTS "${externalTargetFileName}")
        StatusMessage("Downloading : ${fileName}")
        file(DOWNLOAD
                "${url}"
                "${externalTargetFileName}"
                STATUS fileStatus
        )
        StatusMessage("File Status : ${fileStatus}")
    endif()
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
