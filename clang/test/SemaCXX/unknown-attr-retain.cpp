// Retaining an unknown [[...]] attribute must not add any diagnostic beyond the
// existing -Wunknown-attributes warning. In particular an unknown attribute on a
// statement must NOT be reported as "invalid on a statement": an unrecognized
// attribute-token is ignored, [dcl.attr.grammar]/8
// (https://eel.is/c++draft/dcl.attr.grammar#8), not misapplied. Checked across
// standard modes, since attribute appertainment is language-version sensitive.

// RUN: %clang_cc1 -std=c++17 -fsyntax-only -verify %s
// RUN: %clang_cc1 -std=c++20 -fsyntax-only -verify %s
// RUN: %clang_cc1 -std=c++23 -fsyntax-only -verify %s

// On a declaration.
struct X {
  int x [[ns::transient(a, b)]]; // expected-warning {{unknown attribute 'ns::transient' ignored}}
};

void f() {
  // On a statement: only the unknown-attribute warning, no appertainment error.
  [[ns::transient(a, b)]] { // expected-warning {{unknown attribute 'ns::transient' ignored}}
  }

  // Unknown attribute with no argument clause.
  [[frobble]] while (false) {} // expected-warning {{unknown attribute 'frobble' ignored}}
}

// Negative case: a recognized attribute is unaffected by retention -- it is
// applied normally and produces no unknown-attribute warning (and so is not
// turned into an UnknownAttr).
[[nodiscard]] int g();
