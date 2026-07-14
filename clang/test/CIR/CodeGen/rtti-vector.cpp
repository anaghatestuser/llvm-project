// RUN: %clang_cc1 -std=c++17 -triple x86_64-unknown-linux-gnu -fcxx-exceptions -fexceptions -fclangir -emit-cir %s -o %t.cir
// RUN: FileCheck --input-file=%t.cir %s -check-prefix=CIR
// RUN: %clang_cc1 -std=c++17 -triple x86_64-unknown-linux-gnu -fcxx-exceptions -fexceptions -fclangir -emit-llvm %s -o %t-cir.ll
// RUN: FileCheck --input-file=%t-cir.ll %s -check-prefix=LLVM
// RUN: %clang_cc1 -std=c++17 -triple x86_64-unknown-linux-gnu -fcxx-exceptions -fexceptions -emit-llvm %s -o %t.ll
// RUN: FileCheck --input-file=%t.ll %s -check-prefix=OGCG

// Test that throwing a vector emites correct RTTI __fundamental_type_info
// GCC/Clang treats vector as a fundamental type
typedef int vi4 __attribute__((vector_size(16)));

void f() {
  vi4 a;
  throw a;
}


// The vector type info @_ZTIDv4_i is built from the __fundamental_type_info
// vtable, and the type-string @_ZTSDv4_i holds the mangled name "Dv4_i".

// CIR-DAG: cir.global {{.*}} @_ZTSDv4_i = #cir.const_array<"Dv4_i" : !cir.array<!s8i x 5>, trailing_zeros> : !cir.array<!s8i x 6>
// CIR-DAG: cir.global {{.*}} @_ZTIDv4_i = #cir.typeinfo<{#cir.global_view<@_ZTVN10__cxxabiv123__fundamental_type_infoE, [2 : i32]> : !cir.ptr<!u8i>, #cir.global_view<@_ZTSDv4_i> : !cir.ptr<!u8i>}>
// CIR: cir.throw %{{.*}} : !cir.ptr<!cir.vector<4 x !s32i>>, @_ZTIDv4_i

// LLVM-DAG: @_ZTSDv4_i = linkonce_odr global [6 x i8] c"Dv4_i\00", comdat
// LLVM-DAG: @_ZTIDv4_i = linkonce_odr constant { ptr, ptr } { ptr getelementptr (i8, ptr @_ZTVN10__cxxabiv123__fundamental_type_infoE, i64 16), ptr @_ZTSDv4_i }, comdat
// LLVM: call void @__cxa_throw(ptr %{{.*}}, ptr @_ZTIDv4_i, ptr null)

// OGCG-DAG: @_ZTSDv4_i = linkonce_odr constant [6 x i8] c"Dv4_i\00", comdat
// OGCG-DAG: @_ZTIDv4_i = linkonce_odr constant { ptr, ptr } { ptr getelementptr inbounds (ptr, ptr @_ZTVN10__cxxabiv123__fundamental_type_infoE, i64 2), ptr @_ZTSDv4_i }, comdat
// OGCG: call void @__cxa_throw(ptr %{{.*}}, ptr @_ZTIDv4_i, ptr null)
