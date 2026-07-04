//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Unit tests for realpath.
///
//===----------------------------------------------------------------------===//

#include "hdr/errno_macros.h"
#include "hdr/func/free.h"
#include "hdr/limits_macros.h"
#include "hdr/types/size_t.h"
#include "src/__support/CPP/string.h"
#include "src/__support/CPP/string_view.h"
#include "src/__support/CPP/utility.h"
#include "src/__support/OSUtil/path.h"
#include "src/__support/fixedvector.h"
#include "src/__support/libc_errno.h"
#include "src/__support/macros/config.h"
#include "src/fcntl/openat.h"
#include "src/stdio/remove.h"
#include "src/stdlib/realpath.h"
#include "src/sys/stat/mkdirat.h"
#include "src/unistd/chdir.h"
#include "src/unistd/close.h"
#include "src/unistd/getcwd.h"
#include "test/UnitTest/ErrnoCheckingTest.h"
#include "test/UnitTest/ErrnoSetterMatcher.h"

namespace cpp = LIBC_NAMESPACE::cpp;
namespace path = LIBC_NAMESPACE::path;
using LIBC_NAMESPACE::FixedVector;
using LIBC_NAMESPACE::testing::tlog;
using LIBC_NAMESPACE::testing::ErrnoSetterMatcher::Succeeds;

// This test assumes the following values, so fail early if they mismatch.
static_assert(path::SEPARATOR == '/');
static_assert(path::CURRENT_DIR_COMPONENT == ".");
static_assert(path::PARENT_DIR_COMPONENT == "..");

// Size of path separator.
// Allows arithmetic expressions to reference a name rather than just "1".
constexpr size_t PATH_SEP_SIZE = 1;

// Creates the given directory if it does not exist. Returns zero on success.
int ensure_directory_exists(const char *path, mode_t mode = 0755) {
  if (LIBC_NAMESPACE::mkdirat(AT_FDCWD, path, mode) == 0)
    return 0;
  if (libc_errno == EEXIST)
    libc_errno = 0;
  if (libc_errno != 0)
    tlog << "Failed to create temp directory: " << path << "\n";
  return libc_errno != 0;
}

// A test directory that removes itself on destruction.
class TestDir {
  cpp::string path_ = "";
  FixedVector<cpp::string, 64> cleanup_paths_;

  bool mark_path_for_cleanup(const cpp::string &path) {
    bool ok = cleanup_paths_.push_back(path);
    if (!ok)
      tlog << "Not enough space in TestDir::cleanup_paths_\n";
    return ok;
  }

  void reset() {
    path_.resize(0);
    cleanup_paths_.reset();
  }

public:
  explicit TestDir(cpp::string path) : path_(cpp::move(path)) {}

  ~TestDir() {
    if (path_.empty())
      return;

    for (size_t i = cleanup_paths_.size(); i > 0; i--)
      // FixedVector does not call element destructors, so move out of it.
      LIBC_NAMESPACE::remove(cpp::move(cleanup_paths_[i - 1]).c_str());
    LIBC_NAMESPACE::remove(path_.c_str());
  }

  TestDir(const TestDir &) = delete;
  TestDir &operator=(const TestDir &) = delete;

  TestDir(TestDir &&other) { *this = cpp::move(other); }
  TestDir &operator=(TestDir &&other) {
    path_ = cpp::move(other.path_);
    cleanup_paths_ = cpp::move(other.cleanup_paths_);
    other.reset();
    return *this;
  }

  cpp::string abspath(cpp::string_view relpath) const {
    return path_ + "/" + relpath;
  }

  const char *c_str() const { return path_.c_str(); }

  const cpp::string_view view() const { return path_; }

  // Creates a directory relative to TestDir. Returns zero on success.
  [[nodiscard]] int mkdir(const char *relpath, mode_t mode = 0755) {
    cpp::string path = abspath(relpath);
    if (!mark_path_for_cleanup(path))
      return -1;
    if (ensure_directory_exists(path.c_str(), mode))
      return -1;
    return 0;
  }

  // Creates an empty file relative to TestDir. Returns zero on success.
  [[nodiscard]] int touch(const char *relpath, mode_t mode = 0644) {
    cpp::string path = abspath(relpath);
    if (!mark_path_for_cleanup(path))
      return -1;

    int fd = LIBC_NAMESPACE::openat(AT_FDCWD, path.c_str(), O_RDONLY | O_CREAT,
                                    mode);
    if (fd < 0)
      return -1;

    return LIBC_NAMESPACE::close(fd);
  }
};

class LlvmLibcRealpathTest : public LIBC_NAMESPACE::testing::ErrnoCheckingTest {
public:
  void SetUp() override {
    ErrnoCheckingTest::SetUp();

    LIBC_NAMESPACE::getcwd(test_cwd_, sizeof(test_cwd_));
    ASSERT_ERRNO_SUCCESS();
  }

  void TearDown() override {
    ASSERT_THAT(LIBC_NAMESPACE::chdir(test_cwd_), Succeeds());

    ErrnoCheckingTest::TearDown();
  }

  char *realpath_buffered(const char *path) {
    return LIBC_NAMESPACE::realpath(path, realpath_buf_);
  }

  char *realpath_buffered(const cpp::string &path) {
    return realpath_buffered(path.c_str());
  }

  cpp::optional<TestDir> create_test_dir(const char *name) {
    // Use /tmp instead of the typical libc_make_test_file_path to ensure
    // the path is absolute and does not contain symlinks.
    cpp::string test_dir_path =
        cpp::string("/tmp/LlvmLibcRealpathTest.") + name;
    if (ensure_directory_exists(test_dir_path.c_str()))
      return cpp::nullopt;

    return TestDir(cpp::move(test_dir_path));
  }

private:
  // Buffer for storing realpath results.
  char realpath_buf_[PATH_MAX];

  // Current working dir at test set up.
  char test_cwd_[PATH_MAX];
};

TEST_F(LlvmLibcRealpathTest, ErrorsWithInvalidArgIfNullPath) {
  ASSERT_EQ(realpath_buffered(nullptr), nullptr);
  ASSERT_ERRNO_EQ(EINVAL);
}

TEST_F(LlvmLibcRealpathTest, ErrorsWithNoEntryIfEmptyPath) {
  ASSERT_EQ(realpath_buffered(""), nullptr);
  ASSERT_ERRNO_EQ(ENOENT);
}

TEST_F(LlvmLibcRealpathTest, OkIfPathArgIsExactlyMaxSize) {
  // PATH_MAX counts null terminator, so construct a path of size PATH_MAX-1.
  cpp::string s(PATH_MAX - 1, '/');
  for (size_t i = 1; i < s.size(); i += 2)
    s[i] = '.';

  ASSERT_STREQ(realpath_buffered(s), "/");
}

cpp::optional<cpp::string> create_abspath_with_size(TestDir &test_dir,
                                                    size_t desired_size) {
  // This method should only be used for a fairly large desired_size.
  if (desired_size < test_dir.view().size() + PATH_SEP_SIZE) {
    tlog << "Test directory is already too long in create_abspath_with_size: "
         << test_dir.view().size() << "\n";
    return cpp::nullopt;
  }
  size_t remaining_size = desired_size - test_dir.view().size() - PATH_SEP_SIZE;

  cpp::string relpath;
  relpath.reserve(remaining_size);

  while (remaining_size != 0) {
    if (!relpath.empty()) {
      relpath += '/';
      remaining_size -= PATH_SEP_SIZE;
    }

    size_t component_size = NAME_MAX;
    if (component_size > remaining_size)
      component_size = remaining_size;

    // If adding a component of this size would leave us in a state where
    // we only have enough space for a separator, shorten the component.
    if (remaining_size - component_size == PATH_SEP_SIZE)
      component_size -= 1;

    for (size_t i = 0; i < component_size; ++i)
      relpath += 'a';
    remaining_size -= component_size;

    if (test_dir.mkdir(relpath.c_str()))
      return cpp::nullopt;
  }

  return test_dir.abspath(relpath);
}

TEST_F(LlvmLibcRealpathTest, OkIfResolvedPathIsExactlyMaxSize) {
  cpp::optional<TestDir> test_dir =
      create_test_dir("OkIfResolvedPathIsExactlyMaxSize");
  ASSERT_TRUE(test_dir.has_value());

  cpp::optional<cpp::string> path =
      create_abspath_with_size(*test_dir, PATH_MAX - 1);
  ASSERT_TRUE(path.has_value());
  EXPECT_EQ(path->size(), static_cast<size_t>(PATH_MAX - 1));

  ASSERT_STREQ(realpath_buffered(*path), path->c_str());
}

TEST_F(LlvmLibcRealpathTest, ErrorsWithNameTooLongIfPathArgExceedsMaxSize) {
  // PATH_MAX counts null terminator, so construct a path of size PATH_MAX.
  cpp::string s(PATH_MAX, '/');
  for (size_t i = 1; i < s.size(); i += 2)
    s[i] = '.';

  ASSERT_EQ(realpath_buffered(s), nullptr);
  ASSERT_ERRNO_EQ(ENAMETOOLONG);
}

TEST_F(LlvmLibcRealpathTest, RootResolvesToRoot) {
  ASSERT_STREQ(realpath_buffered("/"), "/");
}

TEST_F(LlvmLibcRealpathTest, RootDotDotTraversalStaysAtRoot) {
  ASSERT_STREQ(realpath_buffered("/.."), "/");
}

TEST_F(LlvmLibcRealpathTest, SimpleAbsolutePath) {
  cpp::optional<TestDir> test_dir = create_test_dir("SimpleAbsolutePath");
  ASSERT_TRUE(test_dir.has_value());

  ASSERT_THAT(test_dir->mkdir("a"), Succeeds());
  ASSERT_THAT(test_dir->mkdir("a/b"), Succeeds());

  ASSERT_STREQ(realpath_buffered(test_dir->abspath("a/b")),
               test_dir->abspath("a/b").c_str());
}

TEST_F(LlvmLibcRealpathTest, DotDotTraversesParent) {
  cpp::optional<TestDir> test_dir = create_test_dir("DotDotTraversesParent");
  ASSERT_TRUE(test_dir.has_value());

  ASSERT_THAT(test_dir->mkdir("a"), Succeeds());
  ASSERT_THAT(test_dir->mkdir("a/b"), Succeeds());

  ASSERT_STREQ(realpath_buffered(test_dir->abspath("a/b/..")),
               test_dir->abspath("a").c_str());
}

TEST_F(LlvmLibcRealpathTest, DotTraversalIsNop) {
  cpp::optional<TestDir> test_dir = create_test_dir("DotTraversalIsNop");
  ASSERT_TRUE(test_dir.has_value());

  ASSERT_TRUE(test_dir.has_value());
  ASSERT_THAT(test_dir->mkdir("a"), Succeeds());
  ASSERT_THAT(test_dir->mkdir("a/b"), Succeeds());

  ASSERT_STREQ(realpath_buffered(test_dir->abspath("a/b/./")),
               test_dir->abspath("a/b").c_str());
}

TEST_F(LlvmLibcRealpathTest, ConsecutiveSeparatorsIgnored) {
  cpp::optional<TestDir> test_dir =
      create_test_dir("ConsecutiveSeparatorsIgnored");
  ASSERT_TRUE(test_dir.has_value());

  ASSERT_THAT(test_dir->mkdir("a"), Succeeds());

  ASSERT_STREQ(realpath_buffered(test_dir->abspath("a//..///a//")),
               test_dir->abspath("a").c_str());
}

TEST_F(LlvmLibcRealpathTest, AllocatesResultWhenBufferIsNull) {
  char *result = LIBC_NAMESPACE::realpath("/", nullptr);
  ASSERT_STREQ(result, "/");
  ::free(result);
}

TEST_F(LlvmLibcRealpathTest, ErrorsWithNotDirWhenFileIsInPath) {
  cpp::optional<TestDir> test_dir =
      create_test_dir("ErrorsWithNotDirWhenFileIsInPath");
  ASSERT_TRUE(test_dir.has_value());

  ASSERT_THAT(test_dir->touch("file"), Succeeds());

  ASSERT_EQ(realpath_buffered(test_dir->abspath("file/.")), nullptr);
  ASSERT_ERRNO_EQ(ENOTDIR);

  ASSERT_EQ(realpath_buffered(test_dir->abspath("file/")), nullptr);
  ASSERT_ERRNO_EQ(ENOTDIR);
}

TEST_F(LlvmLibcRealpathTest, FileAtEndOfPathIsOk) {
  cpp::optional<TestDir> test_dir = create_test_dir("FileAtEndOfPathIsOk");
  ASSERT_TRUE(test_dir.has_value());

  ASSERT_THAT(test_dir->mkdir("a"), Succeeds());
  ASSERT_THAT(test_dir->touch("a/file"), Succeeds());

  ASSERT_STREQ(realpath_buffered(test_dir->abspath("a/file")),
               test_dir->abspath("a/file").c_str());
}

TEST_F(LlvmLibcRealpathTest, ErrorsWithNoEntWhenComponentDoesNotExist) {
  cpp::optional<TestDir> test_dir =
      create_test_dir("ErrorsWithNoEntWhenComponentDoesNotExist");
  ASSERT_TRUE(test_dir.has_value());

  // A missing directory should give ENOENT.
  ASSERT_STREQ(realpath_buffered(test_dir->abspath("a/b")), nullptr);
  ASSERT_ERRNO_EQ(ENOENT);

  // Should fail if the final compnent doesn't exist.
  ASSERT_STREQ(realpath_buffered(test_dir->abspath("a")), nullptr);
  ASSERT_ERRNO_EQ(ENOENT);
}

TEST_F(LlvmLibcRealpathTest, ErrorsWithNoAccesWhenDirectoryNotSearchable) {
  cpp::optional<TestDir> test_dir =
      create_test_dir("ErrorsWithNoAccesWhenDirectoryNotSearchable");
  ASSERT_TRUE(test_dir.has_value());

  ASSERT_THAT(test_dir->mkdir("a", /* mode= */ 0644), Succeeds());

  ASSERT_STREQ(realpath_buffered(test_dir->abspath("a/b")), nullptr);
  ASSERT_ERRNO_EQ(EACCES);
}

TEST_F(LlvmLibcRealpathTest, RelativePathResolvesToCurrentWorkingDir) {
  cpp::optional<TestDir> test_dir =
      create_test_dir("RelativePathResolvesToCurrentWorkingDir");
  ASSERT_TRUE(test_dir.has_value());

  ASSERT_THAT(test_dir->mkdir("a"), Succeeds());

  ASSERT_THAT(LIBC_NAMESPACE::chdir(test_dir->c_str()), Succeeds());
  ASSERT_STREQ(realpath_buffered("a"), test_dir->abspath("a").c_str());

  ASSERT_THAT(LIBC_NAMESPACE::chdir(test_dir->c_str()), Succeeds());
  ASSERT_STREQ(realpath_buffered("."), test_dir->c_str());
}
