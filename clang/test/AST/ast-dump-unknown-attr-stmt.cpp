// An unknown [[...]] attribute is retained on a statement too, not just a
// declaration: UnknownAttr is a DeclOrStmtAttr, so it lands on the AttributedStmt
// the attribute appertains to. Retaining it never emits an "attribute cannot be
// applied to a statement" diagnostic, because an unrecognized attribute-token is
// ignored per [dcl.attr.grammar]/6. Exercised across standard modes.

// RUN: %clang_cc1 -std=c++17 -Wno-unknown-attributes -ast-dump %s | FileCheck %s
// RUN: %clang_cc1 -std=c++20 -Wno-unknown-attributes -ast-dump %s | FileCheck %s
// RUN: %clang_cc1 -std=c++23 -Wno-unknown-attributes -ast-dump %s | FileCheck %s

void f() {
  [[ns::transient(a, b)]] { }
}
// CHECK: AttributedStmt
// CHECK: UnknownAttr {{.*}} ns::transient
