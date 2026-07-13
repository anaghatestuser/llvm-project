//===- SSAFLinker.cpp - SSAF Linker ---------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
//  This file implements the SSAF entity linker tool. Its default behavior
//  is to link N TU summaries into one LU summary via the EntityLinker
//  framework. It also provides the `static-library` subcommand for
//  bundling TU summaries into a StaticLibrary (SSAF's analogue of
//  `ar` / `libtool -static`) without performing entity resolution.
//
//===----------------------------------------------------------------------===//

#include "clang/ScalableStaticAnalysis/Core/EntityLinker/EntityLinker.h"
#include "clang/ScalableStaticAnalysis/Core/EntityLinker/StaticLibrary.h"
#include "clang/ScalableStaticAnalysis/Core/EntityLinker/TUSummaryEncoding.h"
#include "clang/ScalableStaticAnalysis/Core/Model/BuildNamespace.h"
#include "clang/ScalableStaticAnalysis/Core/Support/ErrorBuilder.h"
#include "clang/ScalableStaticAnalysis/SSAFForceLinker.h" // IWYU pragma: keep
#include "clang/ScalableStaticAnalysis/Tool/Utils.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/FormatVariadic.h"
#include "llvm/Support/InitLLVM.h"
#include "llvm/Support/Path.h"
#include "llvm/Support/Timer.h"
#include "llvm/Support/WithColor.h"
#include "llvm/Support/raw_ostream.h"
#include <memory>
#include <string>

using namespace llvm;
using namespace clang::ssaf;

namespace path = llvm::sys::path;

namespace {

//===----------------------------------------------------------------------===//
// Command-Line Options
//===----------------------------------------------------------------------===//

cl::OptionCategory SsafLinkerCategory("clang-ssaf-linker options");

// The `static-library` subcommand groups all StaticLibrary operations.
// The first positional argument selects the verb (currently only
// `create`) and the driver dispatches on it. Declared before the
// options that reference it so those options can attach to its scope.

cl::SubCommand StaticLibraryCmd("static-library",
                                "Operations on StaticLibraries");

// The `link` action is the default when no subcommand is named. It
// parses against these top-level options.

cl::list<std::string> InputPaths(cl::Positional, cl::desc("<input files>"),
                                 cl::OneOrMore, cl::cat(SsafLinkerCategory));

cl::opt<std::string> OutputPath("o", cl::desc("Output file path"),
                                cl::value_desc("path"), cl::Required,
                                cl::cat(SsafLinkerCategory));

// --verbose and --time apply to every subcommand: they're one conceptual
// switch each for the whole tool. Attaching a single cl::opt to both the
// top-level scope and every named subcommand lets a single global back
// both `clang-ssaf-linker --verbose ...` and
// `clang-ssaf-linker static-library create --verbose ...`.

cl::opt<bool> Verbose("verbose", cl::desc("Enable verbose output"),
                      cl::init(false), cl::cat(SsafLinkerCategory),
                      cl::sub(cl::SubCommand::getTopLevel()),
                      cl::sub(StaticLibraryCmd));

cl::opt<bool> Time("time", cl::desc("Enable timing"), cl::init(false),
                   cl::cat(SsafLinkerCategory),
                   cl::sub(cl::SubCommand::getTopLevel()),
                   cl::sub(StaticLibraryCmd));

// static-library subcommand options.

cl::opt<std::string> StaticLibraryVerb(cl::Positional, cl::Required,
                                       cl::sub(StaticLibraryCmd),
                                       cl::desc("<verb>"),
                                       cl::value_desc("create"),
                                       cl::cat(SsafLinkerCategory));

cl::list<std::string> StaticLibraryInputs(cl::Positional,
                                          cl::sub(StaticLibraryCmd),
                                          cl::desc("<TU summary files>"),
                                          cl::cat(SsafLinkerCategory));

cl::opt<std::string> StaticLibraryOutput("o", cl::Required,
                                         cl::sub(StaticLibraryCmd),
                                         cl::desc("Output file path"),
                                         cl::value_desc("path"),
                                         cl::cat(SsafLinkerCategory));

cl::opt<std::string> StaticLibraryNamespace(
    "namespace", cl::sub(StaticLibraryCmd),
    cl::desc("Namespace name for the StaticLibrary (defaults to output "
             "file stem)"),
    cl::value_desc("name"), cl::cat(SsafLinkerCategory));

cl::opt<std::string> StaticLibraryTriple(
    "target-triple", cl::sub(StaticLibraryCmd),
    cl::desc("Target triple (defaults to inputs' triple; must match all "
             "inputs when set)"),
    cl::value_desc("triple"), cl::cat(SsafLinkerCategory));

//===----------------------------------------------------------------------===//
// StaticLibrary Verbs
//===----------------------------------------------------------------------===//

// Verb strings for the `static-library` subcommand. Kept in sync with
// UnknownStaticLibraryVerb below.
constexpr const char *StaticLibraryCreateVerb = "create";

//===----------------------------------------------------------------------===//
// Error Messages
//===----------------------------------------------------------------------===//

namespace LocalErrorMessages {

constexpr const char *LinkingSummary = "Linking summary '{0}'";

constexpr const char *ReadingSummary = "Reading TU summary '{0}'";

constexpr const char *UnknownStaticLibraryVerb =
    "unknown static-library verb '{0}': expected 'create'";

constexpr const char *TargetTripleMismatch =
    "target triple '{0}' from TU summary '{1}' does not match expected "
    "triple '{2}'";

} // namespace LocalErrorMessages

//===----------------------------------------------------------------------===//
// Diagnostic Utilities
//===----------------------------------------------------------------------===//

constexpr unsigned IndentationWidth = 2;

template <typename... Ts>
void info(unsigned IndentationLevel, const char *Fmt, Ts &&...Args) {
  if (Verbose) {
    llvm::WithColor::note()
        << std::string(IndentationLevel * IndentationWidth, ' ') << "- "
        << llvm::formatv(Fmt, std::forward<Ts>(Args)...) << "\n";
  }
}

//===----------------------------------------------------------------------===//
// link subcommand
//===----------------------------------------------------------------------===//

struct LinkerInput {
  std::vector<FormatFile> InputFiles;
  FormatFile OutputFile;
  std::string LinkUnitName;
};

LinkerInput validateLink(llvm::TimerGroup &TG) {
  llvm::Timer TValidate("validate", "Validate Input", TG);
  LinkerInput LI;

  {
    llvm::TimeRegion _(Time ? &TValidate : nullptr);

    LI.OutputFile = FormatFile::fromOutputPath(OutputPath);
    LI.LinkUnitName = path::stem(LI.OutputFile.Path).str();
  }

  info(2, "Validated output summary path '{0}'.", LI.OutputFile.Path);

  {
    llvm::TimeRegion _(Time ? &TValidate : nullptr);
    for (const auto &InputPath : InputPaths) {
      LI.InputFiles.push_back(FormatFile::fromInputPath(InputPath));
    }
  }

  info(2, "Validated {0} input summary paths.", LI.InputFiles.size());

  return LI;
}

void runLink(llvm::TimerGroup &TG) {
  info(0, "Linking started.");

  LinkerInput LI;
  {
    info(1, "Validating input.");
    LI = validateLink(TG);
  }

  info(1, "Linking input.");
  info(2, "Constructing linker.");

  // TODO: The linker currently uses a hardcoded target triple. Architecture
  // tracking in the linker will be handled properly in a separate PR.
  EntityLinker EL(llvm::Triple("arm64-apple-macosx"),
                  NestedBuildNamespace(BuildNamespace(
                      BuildNamespaceKind::LinkUnit, LI.LinkUnitName)));

  llvm::Timer TRead("read", "Read Summaries", TG);
  llvm::Timer TLink("link", "Link Summaries", TG);
  llvm::Timer TWrite("write", "Write Summary", TG);

  info(2, "Linking summaries.");

  for (auto [Index, InputFile] : llvm::enumerate(LI.InputFiles)) {
    std::unique_ptr<TUSummaryEncoding> Summary;

    {
      info(3, "[{0}/{1}] Reading '{2}'.", (Index + 1), LI.InputFiles.size(),
           InputFile.Path);

      llvm::TimeRegion _(Time ? &TRead : nullptr);

      auto ExpectedSummaryEncoding =
          InputFile.Format->readTUSummaryEncoding(InputFile.Path);
      if (!ExpectedSummaryEncoding) {
        fail(ExpectedSummaryEncoding.takeError());
      }

      Summary = std::make_unique<TUSummaryEncoding>(
          std::move(*ExpectedSummaryEncoding));
    }

    {
      info(3, "[{0}/{1}] Linking '{2}'.", (Index + 1), LI.InputFiles.size(),
           InputFile.Path);

      llvm::TimeRegion _(Time ? &TLink : nullptr);

      if (auto Err = EL.link(std::move(Summary))) {
        fail(ErrorBuilder::wrap(std::move(Err))
                 .context(LocalErrorMessages::LinkingSummary, InputFile.Path)
                 .build());
      }
    }
  }

  {
    info(2, "Writing output summary to '{0}'.", LI.OutputFile.Path);

    llvm::TimeRegion _(Time ? &TWrite : nullptr);

    auto Output = std::move(EL).takeOutput();
    if (auto Err = LI.OutputFile.Format->writeLUSummaryEncoding(
            Output, LI.OutputFile.Path)) {
      fail(std::move(Err));
    }
  }

  info(0, "Linking finished.");
}

//===----------------------------------------------------------------------===//
// static-library subcommand
//===----------------------------------------------------------------------===//

void runStaticLibraryCreate(llvm::TimerGroup &TG) {
  info(0, "Creating StaticLibrary.");

  // Validate inputs and output up front so all path errors surface before
  // any deserialization work.
  FormatFile OutputFile;
  std::vector<FormatFile> InputFiles;
  std::string NamespaceName;
  {
    llvm::Timer TValidate("validate", "Validate Input", TG);
    llvm::TimeRegion _(Time ? &TValidate : nullptr);

    OutputFile = FormatFile::fromOutputPath(StaticLibraryOutput);
    NamespaceName = StaticLibraryNamespace.empty()
                        ? path::stem(OutputFile.Path).str()
                        : StaticLibraryNamespace;

    if (StaticLibraryInputs.empty()) {
      fail("no input TU summaries: at least one input is required");
    }

    for (const auto &InputPath : StaticLibraryInputs) {
      InputFiles.push_back(FormatFile::fromInputPath(InputPath));
    }
  }

  info(2, "Validated output path '{0}'.", OutputFile.Path);
  info(2, "Validated {0} input summary paths.", InputFiles.size());
  info(2, "Namespace name: '{0}'.", NamespaceName);

  // Deserialize all inputs. Determine the target triple either from the
  // explicit flag or by inferring it from the first input, then verify
  // every subsequent input matches. This surfaces triple mismatches with
  // the offending input file's path in the error, which the StaticLibrary
  // factory (which sees only the encoding, not the source path) cannot.
  llvm::Timer TRead("read", "Read Summaries", TG);
  std::vector<std::unique_ptr<TUSummaryEncoding>> Members;
  Members.reserve(InputFiles.size());

  std::optional<llvm::Triple> ExpectedTriple;
  if (!StaticLibraryTriple.empty()) {
    ExpectedTriple = llvm::Triple(StaticLibraryTriple);
  }

  for (auto [Index, InputFile] : llvm::enumerate(InputFiles)) {
    info(3, "[{0}/{1}] Reading '{2}'.", (Index + 1), InputFiles.size(),
         InputFile.Path);

    llvm::TimeRegion _(Time ? &TRead : nullptr);

    auto ExpectedSummary =
        InputFile.Format->readTUSummaryEncoding(InputFile.Path);
    if (!ExpectedSummary) {
      fail(ErrorBuilder::wrap(ExpectedSummary.takeError())
               .context(LocalErrorMessages::ReadingSummary, InputFile.Path)
               .build());
    }

    const llvm::Triple &MemberTriple = ExpectedSummary->getTargetTriple();
    if (!ExpectedTriple) {
      ExpectedTriple = MemberTriple;
    } else if (MemberTriple != *ExpectedTriple) {
      fail(LocalErrorMessages::TargetTripleMismatch,
           llvm::Triple::normalize(MemberTriple.str()), InputFile.Path,
           llvm::Triple::normalize(ExpectedTriple->str()));
    }

    Members.push_back(
        std::make_unique<TUSummaryEncoding>(std::move(*ExpectedSummary)));
  }

  info(2, "Target triple: '{0}'.",
       llvm::Triple::normalize(ExpectedTriple->str()));

  // Assemble the StaticLibrary via the factory, which owns duplicate
  // detection.
  llvm::Timer TAssemble("assemble", "Assemble StaticLibrary", TG);
  StaticLibrary Result = [&] {
    llvm::TimeRegion _(Time ? &TAssemble : nullptr);
    auto Expected = StaticLibrary::create(
        std::move(*ExpectedTriple),
        BuildNamespace(BuildNamespaceKind::StaticLibrary, NamespaceName),
        std::move(Members));
    if (!Expected) {
      fail(Expected.takeError());
    }
    return std::move(*Expected);
  }();

  // Serialize.
  llvm::Timer TWrite("write", "Write StaticLibrary", TG);
  {
    info(2, "Writing StaticLibrary to '{0}'.", OutputFile.Path);
    llvm::TimeRegion _(Time ? &TWrite : nullptr);
    if (auto Err =
            OutputFile.Format->writeStaticLibrary(Result, OutputFile.Path)) {
      fail(std::move(Err));
    }
  }

  info(0, "StaticLibrary created.");
}

void runStaticLibrary(llvm::TimerGroup &TG) {
  if (StaticLibraryVerb == StaticLibraryCreateVerb) {
    runStaticLibraryCreate(TG);
  } else {
    fail(LocalErrorMessages::UnknownStaticLibraryVerb,
         StaticLibraryVerb.getValue());
  }
}

} // namespace

//===----------------------------------------------------------------------===//
// Driver
//===----------------------------------------------------------------------===//

int main(int argc, const char **argv) {
  llvm::StringRef ToolHeading = "SSAF Linker";

  InitLLVM X(argc, argv);
  initTool(argc, argv, "0.1", SsafLinkerCategory, ToolHeading);

  llvm::TimerGroup Timers(getToolName(), ToolHeading);

  if (StaticLibraryCmd) {
    runStaticLibrary(Timers);
  } else {
    // Default (no subcommand): run the linker pipeline.
    runLink(Timers);
  }

  return 0;
}
