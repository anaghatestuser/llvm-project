// An unknown C++ [[...]] attribute, retained as an UnknownAttr, prints back to
// equivalent source under -ast-print: the scope, name and the source text of
// the argument clause are reproduced. This is the round-trip oracle for the
// retention feature.

// RUN: %clang_cc1 -std=c++17 -Wno-unknown-attributes -ast-print %s | FileCheck %s

struct X {
  int x [[ns::transient(a, b)]];
};
// CHECK: struct X {
// CHECK-NEXT: int x {{\[\[}}ns::transient(a, b){{\]\]}};
// CHECK-NEXT: };

[[frobble]] void g();
// CHECK: {{\[\[}}frobble{{\]\]}} void g();

[[ns::plain]] void h();
// CHECK: {{\[\[}}ns::plain{{\]\]}} void h();
