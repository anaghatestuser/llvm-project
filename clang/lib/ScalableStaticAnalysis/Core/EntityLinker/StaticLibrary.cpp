//===- StaticLibrary.cpp --------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
//  This file implements StaticLibrary::create, the factory that owns
//  member-triple verification and duplicate-member detection when
//  assembling a StaticLibrary from a set of TU summary members.
//
//===----------------------------------------------------------------------===//

#include "clang/ScalableStaticAnalysis/Core/EntityLinker/StaticLibrary.h"
#include "clang/ScalableStaticAnalysis/Core/Support/ErrorBuilder.h"
#include "clang/ScalableStaticAnalysis/Core/Support/FormatProviders.h"
#include "llvm/TargetParser/Triple.h"

namespace clang::ssaf {

namespace {

constexpr const char *MemberTripleMismatch =
    "target triple '{0}' from TU summary member does not match "
    "expected triple '{1}'";

constexpr const char *DuplicateMember =
    "duplicate TU summary member with namespace {0}";

} // namespace

llvm::Expected<StaticLibrary>
StaticLibrary::create(llvm::Triple TargetTriple, BuildNamespace Namespace,
                      std::vector<std::unique_ptr<TUSummaryEncoding>> Members) {
  StaticLibrary Result(std::move(TargetTriple), std::move(Namespace));

  for (auto &Member : Members) {
    if (Member->getTargetTriple() != Result.TargetTriple) {
      return ErrorBuilder::create(
                 std::errc::invalid_argument, MemberTripleMismatch,
                 llvm::Triple::normalize(Member->getTargetTriple().str()),
                 llvm::Triple::normalize(Result.TargetTriple.str()))
          .build();
    }
    // StaticLibrary is a friend of TUSummaryEncoding, so we can read the
    // private TUNamespace field directly for the duplicate-member error.
    auto MemberNamespace = Member->TUNamespace;
    auto [It, Inserted] = Result.Members.insert(std::move(Member));
    if (!Inserted) {
      return ErrorBuilder::create(std::errc::invalid_argument, DuplicateMember,
                                  MemberNamespace)
          .build();
    }
  }

  return std::move(Result);
}

} // namespace clang::ssaf
