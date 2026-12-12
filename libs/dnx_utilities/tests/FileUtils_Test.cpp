#include <gtest/gtest.h>

#include "src/FileUtils.h"

#include <string>

using namespace DNX::Utilities;

//
// The path functions all take a FileSystemSettings, so both conventions can be
// exercised on any host without touching the filesystem.
//

//------------------------------------------------------------------------------
// GetFileNameAndExtension
//------------------------------------------------------------------------------

TEST(FileUtils_GetFileNameAndExtension, TakesTheLastSegmentOfAWindowsPath)
{
    EXPECT_EQ("file.txt",
        FileUtils::GetFileNameAndExtension("C:\\dir\\file.txt", FileSystemSettings::Windows));
}

TEST(FileUtils_GetFileNameAndExtension, TakesTheLastSegmentOfALinuxPath)
{
    EXPECT_EQ("file.txt",
        FileUtils::GetFileNameAndExtension("/usr/share/file.txt", FileSystemSettings::Linux));
}

TEST(FileUtils_GetFileNameAndExtension, ReturnsTheWholeValueWhenThereIsNoDirectory)
{
    EXPECT_EQ("file.txt",
        FileUtils::GetFileNameAndExtension("file.txt", FileSystemSettings::Windows));
}

TEST(FileUtils_GetFileNameAndExtension, HandlesAnEmptyPath)
{
    EXPECT_EQ("", FileUtils::GetFileNameAndExtension("", FileSystemSettings::Windows));
}

//------------------------------------------------------------------------------
// GetFileNameOnly
//------------------------------------------------------------------------------

TEST(FileUtils_GetFileNameOnly, DropsTheDirectoryAndTheExtension)
{
    EXPECT_EQ("file",
        FileUtils::GetFileNameOnly("C:\\dir\\file.txt", FileSystemSettings::Windows));
}

TEST(FileUtils_GetFileNameOnly, KeepsANameThatHasNoExtension)
{
    EXPECT_EQ("file",
        FileUtils::GetFileNameOnly("C:\\dir\\file", FileSystemSettings::Windows));
}

TEST(FileUtils_GetFileNameOnly, DropsOnlyTheLastExtension)
{
    EXPECT_EQ("archive.tar",
        FileUtils::GetFileNameOnly("C:\\dir\\archive.tar.gz", FileSystemSettings::Windows));
}

// GetFileNameOnly used to call GetFileNameAndExtension without passing the
// settings on, so the directory was always split using whichever convention
// the host happens to use rather than the one asked for.
TEST(FileUtils_GetFileNameOnly, UsesTheSettingsItWasGivenForTheDirectoryToo)
{
    EXPECT_EQ("tool",
        FileUtils::GetFileNameOnly("/usr/bin/tool.sh", FileSystemSettings::Linux));
}

//------------------------------------------------------------------------------
// ChangeFileExtension
//------------------------------------------------------------------------------

TEST(FileUtils_ChangeFileExtension, ReplacesAnExistingExtension)
{
    EXPECT_EQ("C:\\dir\\file.md",
        FileUtils::ChangeFileExtension("C:\\dir\\file.txt", "md", FileSystemSettings::Windows));
}

TEST(FileUtils_ChangeFileExtension, AcceptsAnExtensionWithOrWithoutTheSeparator)
{
    EXPECT_EQ("file.md", FileUtils::ChangeFileExtension("file.txt", "md", FileSystemSettings::Windows));
    EXPECT_EQ("file.md", FileUtils::ChangeFileExtension("file.txt", ".md", FileSystemSettings::Windows));
}

TEST(FileUtils_ChangeFileExtension, AddsAnExtensionWhenThereIsNone)
{
    EXPECT_EQ("file.md", FileUtils::ChangeFileExtension("file", "md", FileSystemSettings::Windows));
}

TEST(FileUtils_ChangeFileExtension, AnEmptyExtensionRemovesTheExisting)
{
    EXPECT_EQ("file", FileUtils::ChangeFileExtension("file.txt", "", FileSystemSettings::Windows));
}

//------------------------------------------------------------------------------
// FileSystemSettings
//------------------------------------------------------------------------------

TEST(FileUtils_FileSystemSettings, DescribeTheTwoConventions)
{
    EXPECT_EQ('\\', FileSystemSettings::Windows.DIRECTORY_SEPARATOR);
    EXPECT_EQ(';', FileSystemSettings::Windows.PATH_SEPARATOR);

    EXPECT_EQ('/', FileSystemSettings::Linux.DIRECTORY_SEPARATOR);
    EXPECT_EQ(':', FileSystemSettings::Linux.PATH_SEPARATOR);
}

// PathList splits PATH on this, so getting it wrong on the host platform would
// make the tool read the whole variable as a single directory.
TEST(FileUtils_FileSystemSettings, CurrentMatchesTheHostPlatform)
{
#ifdef _WIN32
    EXPECT_EQ(';', FileSystemSettings::Current.PATH_SEPARATOR);
    EXPECT_EQ('\\', FileSystemSettings::Current.DIRECTORY_SEPARATOR);
#else
    EXPECT_EQ(':', FileSystemSettings::Current.PATH_SEPARATOR);
    EXPECT_EQ('/', FileSystemSettings::Current.DIRECTORY_SEPARATOR);
#endif
}

//------------------------------------------------------------------------------
// FileExists
//------------------------------------------------------------------------------

TEST(FileUtils_FileExists, FindsThisTestExecutable)
{
    // Whatever the runner is called, argv[0] is a file that must exist.
    EXPECT_TRUE(FileUtils::FileExists(::testing::internal::GetArgvs()[0]));
}

TEST(FileUtils_FileExists, DoesNotFindSomethingThatIsNotThere)
{
    EXPECT_FALSE(FileUtils::FileExists("no_such_file_12345.tmp"));
}
