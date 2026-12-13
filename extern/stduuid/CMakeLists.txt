include("${CMAKE_SOURCE_DIR}/cmake/common.cmake")

Section("Downloading stduuid")

set(downloadFileVersionName "stduuid-1.2.3.zip")
set(targetDownloadDirectory "${CMAKE_CURRENT_SOURCE_DIR}/download")
set(targetDownloadFileName "${targetDownloadDirectory}/${downloadFileVersionName}")
set(targetExtractDirectory "${targetDownloadDirectory}/stduuid-1.2.3")

file(MAKE_DIRECTORY
        ${targetDownloadDirectory}
)

if(NOT EXISTS ${targetDownloadFileName})
    StatusMessage("Downloading : ${downloadFileVersionName}")
    file(DOWNLOAD
            "https://github.com/mariusbancila/stduuid/archive/refs/tags/v1.2.3.zip"
            ${targetDownloadFileName}
            STATUS fileStatus
    )
    StatusMessage("File Status : ${fileStatus}")
endif()

if(NOT EXISTS "${targetExtractDirectory}")
    StatusMessage("Extracting : ${targetDownloadFileName}")
    file(ARCHIVE_EXTRACT
            INPUT ${targetDownloadFileName}
            DESTINATION "${targetDownloadDirectory}"
    )
endif()

file(INSTALL
        "${targetExtractDirectory}/include/"
        DESTINATION "${CMAKE_CURRENT_SOURCE_DIR}"
        NO_SOURCE_PERMISSIONS
        PATTERN "*.*"
)
file(INSTALL
        "${targetExtractDirectory}/gsl/"
        DESTINATION "${CMAKE_CURRENT_SOURCE_DIR}/gsl"
        NO_SOURCE_PERMISSIONS
        PATTERN "*.*"
)

# No include_directories here. The one that used to be pointed at
# ${PROJECT_SOURCE_DIR}/gsl - the repository root, since this directory calls
# no project() - and was directory scoped around no target, so it did nothing
# either way. uuid.h really does need gsl/span on an include path, and the
# consumer that includes it says so: see apps/GUIDGen/CMakeLists.txt.
