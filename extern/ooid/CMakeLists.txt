include("${CMAKE_SOURCE_DIR}/cmake/external.cmake")

SectionStart("Configuring : OOID")

FetchExternalArchive(
        "https://master.dl.sourceforge.net/project/ooid/ooid-0.99.tar.gz?viasf=1"
        "ooid-0.99.tar.gz"
        "ooid"
)

InstallExternalHeaders("kashmir/" "")

SectionEnd()
