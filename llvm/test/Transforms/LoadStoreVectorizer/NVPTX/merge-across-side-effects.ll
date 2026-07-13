; RUN: opt -mtriple=nvptx64-nvidia-cuda -passes=load-store-vectorizer -S -o - %s | FileCheck %s

; Check that the load/store vectorizer is willing to move loads/stores across
; intervening instructions only if it's safe.
;
;  - Loads can be moved across instructions that don't write or throw.
;  - Stores can only be moved across instructions which don't read, write, or
;    throw.

declare void @fn()
declare void @fn_nounwind() #0
declare void @fn_nounwind_writeonly() #1
declare void @fn_nounwind_readonly() #2
declare void @fn_writeonly() #3
declare void @fn_readonly() #4
declare void @fn_readnone() #5

; CHECK-LABEL: @load_fn
; CHECK: load
; CHECK: call void @fn()
; CHECK: load
define void @load_fn(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  %v0 = load i32, ptr %p, align 8
  call void @fn()
  %v1 = load i32, ptr %p.1, align 4
  ret void
}

; CHECK-LABEL: @load_fn_nounwind
; CHECK: load
; CHECK: call void @fn_nounwind()
; CHECK: load
define void @load_fn_nounwind(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  %v0 = load i32, ptr %p, align 8
  call void @fn_nounwind() #0
  %v1 = load i32, ptr %p.1, align 4
  ret void
}

; CHECK-LABEL: @load_fn_nounwind_writeonly
; CHECK: load
; CHECK: call void @fn_nounwind_writeonly()
; CHECK: load
define void @load_fn_nounwind_writeonly(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  %v0 = load i32, ptr %p, align 8
  call void @fn_nounwind_writeonly() #1
  %v1 = load i32, ptr %p.1, align 4
  ret void
}

; CHECK-LABEL: @load_fn_nounwind_readonly
; CHECK-DAG: load <2 x i32>
; CHECK-DAG: call void @fn_nounwind_readonly()
define void @load_fn_nounwind_readonly(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  %v0 = load i32, ptr %p, align 8
  call void @fn_nounwind_readonly() #2
  %v1 = load i32, ptr %p.1, align 4
  ret void
}

; CHECK-LABEL: @load_fn_readonly
; CHECK: load
; CHECK: call void @fn_readonly
; CHECK: load
define void @load_fn_readonly(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  %v0 = load i32, ptr %p, align 8
  call void @fn_readonly() #4
  %v1 = load i32, ptr %p.1, align 4
  ret void
}

; CHECK-LABEL: @load_fn_writeonly
; CHECK: load
; CHECK: call void @fn_writeonly()
; CHECK: load
define void @load_fn_writeonly(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  %v0 = load i32, ptr %p, align 8
  call void @fn_writeonly() #3
  %v1 = load i32, ptr %p.1, align 4
  ret void
}

; CHECK-LABEL: @load_fn_readnone
; CHECK-DAG: load <2 x i32>
; CHECK-DAG: call void @fn_readnone()
define void @load_fn_readnone(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  %v0 = load i32, ptr %p, align 8
  call void @fn_readnone() #5
  %v1 = load i32, ptr %p.1, align 4
  ret void
}

; ------------------------------------------------
; Same tests, but now for stores instead of loads.
; ------------------------------------------------

; CHECK-LABEL: @store_fn
; CHECK: store
; CHECK: call void @fn()
; CHECK: store
define void @store_fn(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  store i32 0, ptr %p
  call void @fn()
  store i32 0, ptr %p.1
  ret void
}

; CHECK-LABEL: @store_fn_nounwind
; CHECK: store
; CHECK: call void @fn_nounwind()
; CHECK: store
define void @store_fn_nounwind(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  store i32 0, ptr %p
  call void @fn_nounwind() #0
  store i32 0, ptr %p.1
  ret void
}

; CHECK-LABEL: @store_fn_nounwind_writeonly
; CHECK: store
; CHECK: call void @fn_nounwind_writeonly()
; CHECK: store
define void @store_fn_nounwind_writeonly(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  store i32 0, ptr %p
  call void @fn_nounwind_writeonly() #1
  store i32 0, ptr %p.1
  ret void
}

; CHECK-LABEL: @store_fn_nounwind_readonly
; CHECK: store
; CHECK: call void @fn_nounwind_readonly()
; CHECK: store
define void @store_fn_nounwind_readonly(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  store i32 0, ptr %p
  call void @fn_nounwind_readonly() #2
  store i32 0, ptr %p.1
  ret void
}

; CHECK-LABEL: @store_fn_readonly
; CHECK: store
; CHECK: call void @fn_readonly
; CHECK: store
define void @store_fn_readonly(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  store i32 0, ptr %p
  call void @fn_readonly() #4
  store i32 0, ptr %p.1
  ret void
}

; CHECK-LABEL: @store_fn_writeonly
; CHECK: store
; CHECK: call void @fn_writeonly()
; CHECK: store
define void @store_fn_writeonly(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  store i32 0, ptr %p
  call void @fn_writeonly() #3
  store i32 0, ptr %p.1
  ret void
}

; This is the only store idiom we can vectorize.
; CHECK-LABEL: @store_fn_readnone
; CHECK-DAG: store <2 x i32>
; CHECK-DAG: call void @fn_readnone()
define void @store_fn_readnone(ptr %p) #0 {
  %p.1 = getelementptr i32, ptr %p, i32 1

  store i32 0, ptr %p, align 8
  call void @fn_readnone() #5
  store i32 0, ptr %p.1, align 8
  ret void
}


attributes #0 = { nounwind willreturn }
attributes #1 = { nounwind willreturn writeonly }
attributes #2 = { nounwind readonly willreturn }
attributes #3 = { writeonly }
attributes #4 = { readonly }
; readnone implies nounwind, so no need to test separately
attributes #5 = { nounwind willreturn readnone }

; --------------------------------------------------------
; Load chains across atomics.
; --------------------------------------------------------
; Vectorizing a load chain merges it at the position of its first element,
; hoisting the later loads up.  Per llvm/docs/Atomics.md that motion is
; forbidden by acquire semantics but not by release semantics, so an
; acquire operation always splits the chain, while a release-only operation
; splits it only if it writes a location the chain reads.

; Loads are not merged across an ordered atomic load: the load of %p.1 would
; be hoisted above the acquire load of %flag, breaking the release/acquire
; message-passing idiom.

define <2 x i32> @load_acquire(ptr %p, ptr %flag) {
; CHECK-LABEL: define <2 x i32> @load_acquire(
; CHECK-SAME: ptr [[P:%.*]], ptr [[FLAG:%.*]]) {
; CHECK-NEXT:    [[P_1:%.*]] = getelementptr i8, ptr [[P]], i64 4
; CHECK-NEXT:    [[V0:%.*]] = load i32, ptr [[P]], align 8
; CHECK-NEXT:    [[F:%.*]] = load atomic i32, ptr [[FLAG]] acquire, align 4
; CHECK-NEXT:    [[V1:%.*]] = load i32, ptr [[P_1]], align 4
; CHECK-NEXT:    [[ADD:%.*]] = add i32 [[V0]], [[F]]
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[ADD]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V1]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  %f = load atomic i32, ptr %flag acquire, align 4
  %v1 = load i32, ptr %p.1, align 4
  %add = add i32 %v0, %f
  %r0 = insertelement <2 x i32> poison, i32 %add, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; Even when AA proves the flag doesn't alias the chain, %p may be observed by
; other threads, so the ordering alone blocks vectorization.

define <2 x i32> @load_seq_cst(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define <2 x i32> @load_seq_cst(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[P_1:%.*]] = getelementptr i8, ptr [[P]], i64 4
; CHECK-NEXT:    [[V0:%.*]] = load i32, ptr [[P]], align 8
; CHECK-NEXT:    [[F:%.*]] = load atomic i32, ptr [[FLAG]] seq_cst, align 4
; CHECK-NEXT:    [[V1:%.*]] = load i32, ptr [[P_1]], align 4
; CHECK-NEXT:    [[ADD:%.*]] = add i32 [[V0]], [[F]]
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[ADD]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V1]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  %f = load atomic i32, ptr %flag seq_cst, align 4
  %v1 = load i32, ptr %p.1, align 4
  %add = add i32 %v0, %f
  %r0 = insertelement <2 x i32> poison, i32 %add, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; A monotonic load imposes no ordering on other locations, and AA proves the
; flag doesn't alias the chain, so this still vectorizes.

define <2 x i32> @load_monotonic(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define <2 x i32> @load_monotonic(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[TMP1:%.*]] = load <2 x i32>, ptr [[P]], align 8
; CHECK-NEXT:    [[V01:%.*]] = extractelement <2 x i32> [[TMP1]], i32 0
; CHECK-NEXT:    [[V12:%.*]] = extractelement <2 x i32> [[TMP1]], i32 1
; CHECK-NEXT:    [[F:%.*]] = load atomic i32, ptr [[FLAG]] monotonic, align 4
; CHECK-NEXT:    [[ADD:%.*]] = add i32 [[V01]], [[F]]
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[ADD]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V12]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  %f = load atomic i32, ptr %flag monotonic, align 4
  %v1 = load i32, ptr %p.1, align 4
  %add = add i32 %v0, %f
  %r0 = insertelement <2 x i32> poison, i32 %add, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; Unordered loads don't order anything; still vectorizes.

define <2 x i32> @load_unordered(ptr %p, ptr %flag) {
; CHECK-LABEL: define <2 x i32> @load_unordered(
; CHECK-SAME: ptr [[P:%.*]], ptr [[FLAG:%.*]]) {
; CHECK-NEXT:    [[TMP1:%.*]] = load <2 x i32>, ptr [[P]], align 8
; CHECK-NEXT:    [[V01:%.*]] = extractelement <2 x i32> [[TMP1]], i32 0
; CHECK-NEXT:    [[V12:%.*]] = extractelement <2 x i32> [[TMP1]], i32 1
; CHECK-NEXT:    [[F:%.*]] = load atomic i32, ptr [[FLAG]] unordered, align 4
; CHECK-NEXT:    [[ADD:%.*]] = add i32 [[V01]], [[F]]
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[ADD]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V12]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  %f = load atomic i32, ptr %flag unordered, align 4
  %v1 = load i32, ptr %p.1, align 4
  %add = add i32 %v0, %f
  %r0 = insertelement <2 x i32> poison, i32 %add, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; A volatile load is not guaranteed to transfer execution to its successor, so
; it already terminates the region LSV vectorizes within; not vectorized,
; before or after.

define <2 x i32> @load_volatile(ptr %p, ptr %flag) {
; CHECK-LABEL: define <2 x i32> @load_volatile(
; CHECK-SAME: ptr [[P:%.*]], ptr [[FLAG:%.*]]) {
; CHECK-NEXT:    [[P_1:%.*]] = getelementptr i8, ptr [[P]], i64 4
; CHECK-NEXT:    [[V0:%.*]] = load i32, ptr [[P]], align 8
; CHECK-NEXT:    [[F:%.*]] = load volatile i32, ptr [[FLAG]], align 4
; CHECK-NEXT:    [[V1:%.*]] = load i32, ptr [[P_1]], align 4
; CHECK-NEXT:    [[ADD:%.*]] = add i32 [[V0]], [[F]]
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[ADD]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V1]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  %f = load volatile i32, ptr %flag, align 4
  %v1 = load i32, ptr %p.1, align 4
  %add = add i32 %v0, %f
  %r0 = insertelement <2 x i32> poison, i32 %add, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; A release store doesn't forbid hoisting loads above it ("it is possible to
; move loads from after a Release store or read-modify-write operation to
; before it"), so with AA proving no-alias this vectorizes.

define <2 x i32> @load_release_store(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define <2 x i32> @load_release_store(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[TMP1:%.*]] = load <2 x i32>, ptr [[P]], align 8
; CHECK-NEXT:    [[V01:%.*]] = extractelement <2 x i32> [[TMP1]], i32 0
; CHECK-NEXT:    [[V12:%.*]] = extractelement <2 x i32> [[TMP1]], i32 1
; CHECK-NEXT:    store atomic i32 1, ptr [[FLAG]] release, align 4
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[V01]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V12]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  store atomic i32 1, ptr %flag release, align 4
  %v1 = load i32, ptr %p.1, align 4
  %r0 = insertelement <2 x i32> poison, i32 %v0, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; Against the chain's simple loads a seq_cst store acts like a release store
; (seq_cst adds constraints only against other seq_cst operations), so this
; vectorizes too.

define <2 x i32> @load_seq_cst_store(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define <2 x i32> @load_seq_cst_store(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[TMP1:%.*]] = load <2 x i32>, ptr [[P]], align 8
; CHECK-NEXT:    [[V01:%.*]] = extractelement <2 x i32> [[TMP1]], i32 0
; CHECK-NEXT:    [[V12:%.*]] = extractelement <2 x i32> [[TMP1]], i32 1
; CHECK-NEXT:    store atomic i32 1, ptr [[FLAG]] seq_cst, align 4
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[V01]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V12]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  store atomic i32 1, ptr %flag seq_cst, align 4
  %v1 = load i32, ptr %p.1, align 4
  %r0 = insertelement <2 x i32> poison, i32 %v0, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; A release RMW has no acquire semantics either.  It also reads %flag, but a
; read can't clobber the chain's loads; only its write matters, and AA proves
; it doesn't alias.

define <2 x i32> @load_release_rmw(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define <2 x i32> @load_release_rmw(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[TMP1:%.*]] = load <2 x i32>, ptr [[P]], align 8
; CHECK-NEXT:    [[V01:%.*]] = extractelement <2 x i32> [[TMP1]], i32 0
; CHECK-NEXT:    [[V12:%.*]] = extractelement <2 x i32> [[TMP1]], i32 1
; CHECK-NEXT:    [[OLD:%.*]] = atomicrmw add ptr [[FLAG]], i32 1 release, align 4
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[V01]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V12]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  %old = atomicrmw add ptr %flag, i32 1 release, align 4
  %v1 = load i32, ptr %p.1, align 4
  %r0 = insertelement <2 x i32> poison, i32 %v0, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; cmpxchg release/monotonic likewise has no acquire semantics; vectorizes.

define <2 x i32> @load_release_cmpxchg(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define <2 x i32> @load_release_cmpxchg(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[TMP1:%.*]] = load <2 x i32>, ptr [[P]], align 8
; CHECK-NEXT:    [[V01:%.*]] = extractelement <2 x i32> [[TMP1]], i32 0
; CHECK-NEXT:    [[V12:%.*]] = extractelement <2 x i32> [[TMP1]], i32 1
; CHECK-NEXT:    [[OLD:%.*]] = cmpxchg ptr [[FLAG]], i32 0, i32 1 release monotonic, align 4
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[V01]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V12]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  %old = cmpxchg ptr %flag, i32 0, i32 1 release monotonic, align 4
  %v1 = load i32, ptr %p.1, align 4
  %r0 = insertelement <2 x i32> poison, i32 %v0, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; An acq_rel RMW has acquire semantics, so it's a barrier regardless of
; aliasing.

define <2 x i32> @load_acq_rel_rmw(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define <2 x i32> @load_acq_rel_rmw(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[P_1:%.*]] = getelementptr i8, ptr [[P]], i64 4
; CHECK-NEXT:    [[V0:%.*]] = load i32, ptr [[P]], align 8
; CHECK-NEXT:    [[OLD:%.*]] = atomicrmw add ptr [[FLAG]], i32 1 acq_rel, align 4
; CHECK-NEXT:    [[V1:%.*]] = load i32, ptr [[P_1]], align 4
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[V0]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V1]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  %old = atomicrmw add ptr %flag, i32 1 acq_rel, align 4
  %v1 = load i32, ptr %p.1, align 4
  %r0 = insertelement <2 x i32> poison, i32 %v0, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; The cmpxchg failure ordering counts too: success is release-only, but
; failure is acquire, so hoisting loads above the cmpxchg is forbidden.

define <2 x i32> @load_release_acquire_cmpxchg(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define <2 x i32> @load_release_acquire_cmpxchg(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[P_1:%.*]] = getelementptr i8, ptr [[P]], i64 4
; CHECK-NEXT:    [[V0:%.*]] = load i32, ptr [[P]], align 8
; CHECK-NEXT:    [[OLD:%.*]] = cmpxchg ptr [[FLAG]], i32 0, i32 1 release acquire, align 4
; CHECK-NEXT:    [[V1:%.*]] = load i32, ptr [[P_1]], align 4
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[V0]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V1]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  %old = cmpxchg ptr %flag, i32 0, i32 1 release acquire, align 4
  %v1 = load i32, ptr %p.1, align 4
  %r0 = insertelement <2 x i32> poison, i32 %v0, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; A cmpxchg with monotonic success ordering but acquire failure ordering is
; still an acquire operation on failure; no hoisting above it.

define <2 x i32> @load_monotonic_acquire_cmpxchg(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define <2 x i32> @load_monotonic_acquire_cmpxchg(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[P_1:%.*]] = getelementptr i8, ptr [[P]], i64 4
; CHECK-NEXT:    [[V0:%.*]] = load i32, ptr [[P]], align 8
; CHECK-NEXT:    [[OLD:%.*]] = cmpxchg ptr [[FLAG]], i32 0, i32 1 monotonic acquire, align 4
; CHECK-NEXT:    [[V1:%.*]] = load i32, ptr [[P_1]], align 4
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[V0]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V1]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  %old = cmpxchg ptr %flag, i32 0, i32 1 monotonic acquire, align 4
  %v1 = load i32, ptr %p.1, align 4
  %r0 = insertelement <2 x i32> poison, i32 %v0, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; The ordering of a release store permits the hoist, but data dependence
; doesn't: it writes a location the chain loads.

define <2 x i32> @load_aliasing_release_store(ptr %p) {
; CHECK-LABEL: define <2 x i32> @load_aliasing_release_store(
; CHECK-SAME: ptr [[P:%.*]]) {
; CHECK-NEXT:    [[P_1:%.*]] = getelementptr i8, ptr [[P]], i64 4
; CHECK-NEXT:    [[V0:%.*]] = load i32, ptr [[P]], align 8
; CHECK-NEXT:    store atomic i32 1, ptr [[P_1]] release, align 4
; CHECK-NEXT:    [[V1:%.*]] = load i32, ptr [[P_1]], align 4
; CHECK-NEXT:    [[R0:%.*]] = insertelement <2 x i32> poison, i32 [[V0]], i32 0
; CHECK-NEXT:    [[R1:%.*]] = insertelement <2 x i32> [[R0]], i32 [[V1]], i32 1
; CHECK-NEXT:    ret <2 x i32> [[R1]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  %v0 = load i32, ptr %p, align 8
  store atomic i32 1, ptr %p.1 release, align 4
  %v1 = load i32, ptr %p.1, align 4
  %r0 = insertelement <2 x i32> poison, i32 %v0, i32 0
  %r1 = insertelement <2 x i32> %r0, i32 %v1, i32 1
  ret <2 x i32> %r1
}

; --------------------------------------------------------
; Store chains across atomics.
; --------------------------------------------------------
; Vectorizing a store chain merges it at the position of its last element,
; sinking the earlier stores down.  That's the mirror image: release
; semantics always split the chain, while an acquire-only operation splits
; it only if it accesses a location the chain writes ("it is possible to
; move stores from before an Acquire load or read-modify-write operation to
; after it").

; An acquire load doesn't forbid sinking stores below it; AA proves no-alias,
; so this vectorizes.

define void @store_acquire_load(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define void @store_acquire_load(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[F:%.*]] = load atomic i32, ptr [[FLAG]] acquire, align 4
; CHECK-NEXT:    store <2 x i32> <i32 0, i32 1>, ptr [[P]], align 8
; CHECK-NEXT:    ret void
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  store i32 0, ptr %p, align 8
  %f = load atomic i32, ptr %flag acquire, align 4
  store i32 1, ptr %p.1, align 4
  ret void
}

; Against the chain's simple stores a seq_cst load acts like an acquire load;
; vectorizes.

define void @store_seq_cst_load(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define void @store_seq_cst_load(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[F:%.*]] = load atomic i32, ptr [[FLAG]] seq_cst, align 4
; CHECK-NEXT:    store <2 x i32> <i32 0, i32 1>, ptr [[P]], align 8
; CHECK-NEXT:    ret void
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  store i32 0, ptr %p, align 8
  %f = load atomic i32, ptr %flag seq_cst, align 4
  store i32 1, ptr %p.1, align 4
  ret void
}

; An acquire RMW has no release semantics; its read and write both stay ahead
; of the merged store, and AA proves they can't touch the chain's locations.

define void @store_acquire_rmw(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define void @store_acquire_rmw(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[OLD:%.*]] = atomicrmw add ptr [[FLAG]], i32 1 acquire, align 4
; CHECK-NEXT:    store <2 x i32> <i32 0, i32 1>, ptr [[P]], align 8
; CHECK-NEXT:    ret void
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  store i32 0, ptr %p, align 8
  %old = atomicrmw add ptr %flag, i32 1 acquire, align 4
  store i32 1, ptr %p.1, align 4
  ret void
}

; A release store is a barrier for sinking stores, regardless of aliasing.

define void @store_release_store(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define void @store_release_store(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[P_1:%.*]] = getelementptr i8, ptr [[P]], i64 4
; CHECK-NEXT:    store i32 0, ptr [[P]], align 8
; CHECK-NEXT:    store atomic i32 1, ptr [[FLAG]] release, align 4
; CHECK-NEXT:    store i32 1, ptr [[P_1]], align 4
; CHECK-NEXT:    ret void
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  store i32 0, ptr %p, align 8
  store atomic i32 1, ptr %flag release, align 4
  store i32 1, ptr %p.1, align 4
  ret void
}

; So is an acq_rel RMW.

define void @store_acq_rel_rmw(ptr %p, ptr noalias %flag) {
; CHECK-LABEL: define void @store_acq_rel_rmw(
; CHECK-SAME: ptr [[P:%.*]], ptr noalias [[FLAG:%.*]]) {
; CHECK-NEXT:    [[P_1:%.*]] = getelementptr i8, ptr [[P]], i64 4
; CHECK-NEXT:    store i32 0, ptr [[P]], align 8
; CHECK-NEXT:    [[OLD:%.*]] = atomicrmw add ptr [[FLAG]], i32 1 acq_rel, align 4
; CHECK-NEXT:    store i32 1, ptr [[P_1]], align 4
; CHECK-NEXT:    ret void
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  store i32 0, ptr %p, align 8
  %old = atomicrmw add ptr %flag, i32 1 acq_rel, align 4
  store i32 1, ptr %p.1, align 4
  ret void
}

; An acquire load reading a chain store's location: the ordering permits the
; sink, but data dependence doesn't -- the load must observe the first store.

define i32 @store_aliasing_acquire_load(ptr %p) {
; CHECK-LABEL: define i32 @store_aliasing_acquire_load(
; CHECK-SAME: ptr [[P:%.*]]) {
; CHECK-NEXT:    [[P_1:%.*]] = getelementptr i8, ptr [[P]], i64 4
; CHECK-NEXT:    store i32 0, ptr [[P]], align 8
; CHECK-NEXT:    [[F:%.*]] = load atomic i32, ptr [[P]] acquire, align 4
; CHECK-NEXT:    store i32 1, ptr [[P_1]], align 4
; CHECK-NEXT:    ret i32 [[F]]
;
  %p.1 = getelementptr i8, ptr %p, i64 4
  store i32 0, ptr %p, align 8
  %f = load atomic i32, ptr %p acquire, align 4
  store i32 1, ptr %p.1, align 4
  ret i32 %f
}
