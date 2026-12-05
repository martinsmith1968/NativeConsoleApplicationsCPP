include("${CMAKE_SOURCE_DIR}/cmake/common.cmake")

SectionStart("Configuring : Boost")

set(downloadFileVersionName "boost_1_89_0.zip")
set(targetDownloadDirectory "${CMAKE_CURRENT_SOURCE_DIR}/download")
set(targetDownloadFileName "${targetDownloadDirectory}/${downloadFileVersionName}")
set(targetExtractDirectory "${targetDownloadDirectory}/boost_1_89_0")

file(MAKE_DIRECTORY
    ${targetDownloadDirectory}
)

if(NOT EXISTS "${targetDownloadFileName}")
    StatusMessage("Downloading : ${downloadFileVersionName}")
    file(DOWNLOAD
            "https://archives.boost.io/release/1.89.0/source/${downloadFileVersionName}"
            "${targetDownloadFileName}"
            SHOW_PROGRESS
            EXPECTED_HASH SHA256=77bee48e32cabab96a3fd2589ec3ab9a17798d330220fdd8bde6ff5611b4ccde
            STATUS fileStatus
    )
    StatusMessage("File Status : ${fileStatus}")
endif()

if(NOT EXISTS "${targetExtractDirectory}")
    StatusMessage("Extracting : ${targetDownloadFileName}")
    file(ARCHIVE_EXTRACT
            INPUT "${targetDownloadFileName}"
            DESTINATION "${targetDownloadDirectory}"
    )
endif()

if(EXISTS "${targetExtractDirectory}/boost/")
    file(INSTALL
           "${targetExtractDirectory}/boost/"
            DESTINATION "${CMAKE_CURRENT_SOURCE_DIR}"
            NO_SOURCE_PERMISSIONS
            PATTERN "*.*"
    )
endif()

if(EXISTS "${targetExtractDirectory}")
    StatusMessage("Cleaning : ${targetExtractDirectory}")
    file(REMOVE_RECURSE ${targetExtractDirectory})

    file(MAKE_DIRECTORY
        ${targetExtractDirectory}
    )
endif()

SectionEnd()
