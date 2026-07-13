// REQUIRES: aarch64-registered-target || arm-registered-target

// RUN:                   %clang_cc1_cg_arm64_neon           -emit-llvm %s -disable-O0-optnone | opt -S -passes=mem2reg,sroa,instcombine | FileCheck %s --check-prefix=LLVM
// RUN: %if cir-enabled %{%clang_cc1_cg_arm64_neon -fclangir -emit-llvm %s -disable-O0-optnone | opt -S -passes=mem2reg,sroa,instcombine,simplifycfg | FileCheck %s --check-prefix=LLVM %}
// RUN: %if cir-enabled %{%clang_cc1_cg_arm64_neon -fclangir -emit-cir  %s -disable-O0-optnone |                               FileCheck %s --check-prefix=CIR %}

#include <arm_neon.h>

//===------------------------------------------------------===//
// 2.14.3. Store
// https://arm-software.github.io/acle/neon_intrinsics/advsimd.html#store
//===------------------------------------------------------===//

// LLVM-LABEL: @test_vst1_f16(
// CIR-LABEL: @test_vst1_f16(
void test_vst1_f16(float16_t *a, float16x4_t b) {
// CIR: cir.store align(2) {{.*}}, {{.*}} : !cir.vector<4 x !cir.f16>, !cir.ptr<!cir.vector<4 x !cir.f16>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x half> noundef {{.*}}[[B:%.*]])
// LLVM: store <4 x half> [[B]], ptr [[A]], align 2
// LLVM: ret void
  vst1_f16(a, b);
}

// LLVM-LABEL: @test_vst1_f32(
// CIR-LABEL: @test_vst1_f32(
void test_vst1_f32(float32_t *a, float32x2_t b) {
// CIR: cir.store align(4) {{.*}}, {{.*}} : !cir.vector<2 x !cir.float>, !cir.ptr<!cir.vector<2 x !cir.float>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x float> noundef {{.*}}[[B:%.*]])
// LLVM: store <2 x float> [[B]], ptr [[A]], align 4
// LLVM: ret void
  vst1_f32(a, b);
}

// LLVM-LABEL: @test_vst1_f64(
// CIR-LABEL: @test_vst1_f64(
void test_vst1_f64(float64_t *a, float64x1_t b) {
// CIR: cir.store align(8) {{.*}}, {{.*}} : !cir.vector<1 x !cir.double>, !cir.ptr<!cir.vector<1 x !cir.double>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <1 x double> noundef {{.*}}[[B:%.*]])
// LLVM: store <1 x double> [[B]], ptr [[A]], align 8
// LLVM: ret void
  vst1_f64(a, b);
}

// LLVM-LABEL: @test_vst1_mf8(
// CIR-LABEL: @test_vst1_mf8(
void test_vst1_mf8(mfloat8_t *a, mfloat8x8_t val) {
// CIR: cir.store align(1) {{.*}}, {{.*}} : !cir.vector<8 x !u8i>, !cir.ptr<!cir.vector<8 x !u8i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i8> {{.*}}[[B:%.*]])
// LLVM: store <8 x i8> [[B]], ptr [[A]], align 1
// LLVM: ret void
  vst1_mf8(a, val);
}

// LLVM-LABEL: @test_vst1_p16(
// CIR-LABEL: @test_vst1_p16(
void test_vst1_p16(poly16_t *a, poly16x4_t b) {
// CIR: cir.store align(2) {{.*}}, {{.*}} : !cir.vector<4 x !s16i>, !cir.ptr<!cir.vector<4 x !s16i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: store <4 x i16> [[B]], ptr [[A]], align 2
// LLVM: ret void
  vst1_p16(a, b);
}

// LLVM-LABEL: @test_vst1_p64(
// CIR-LABEL: @test_vst1_p64(
void test_vst1_p64(poly64_t * ptr, poly64x1_t val) {
// CIR: cir.store align(8) {{.*}}, {{.*}} : !cir.vector<1 x !s64i>, !cir.ptr<!cir.vector<1 x !s64i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <1 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: store <1 x i64> [[B]], ptr [[A]], align 8
// LLVM: ret void
  return vst1_p64(ptr, val);
}

// LLVM-LABEL: @test_vst1_p8(
// CIR-LABEL: @test_vst1_p8(
void test_vst1_p8(poly8_t *a, poly8x8_t b) {
// CIR: cir.store align(1) {{.*}}, {{.*}} : !cir.vector<8 x !s8i>, !cir.ptr<!cir.vector<8 x !s8i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: store <8 x i8> [[B]], ptr [[A]], align 1
// LLVM: ret void
  vst1_p8(a, b);
}

// LLVM-LABEL: @test_vst1q_f16(
// CIR-LABEL: @test_vst1q_f16(
void test_vst1q_f16(float16_t *a, float16x8_t b) {
// CIR: cir.store align(2) {{.*}}, {{.*}} : !cir.vector<8 x !cir.f16>, !cir.ptr<!cir.vector<8 x !cir.f16>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x half> noundef {{.*}}[[B:%.*]])
// LLVM: store <8 x half> [[B]], ptr [[A]], align 2
// LLVM: ret void
  vst1q_f16(a, b);
}

// LLVM-LABEL: @test_vst1q_f32(
// CIR-LABEL: @test_vst1q_f32(
void test_vst1q_f32(float32_t *a, float32x4_t b) {
// CIR: cir.store align(4) {{.*}}, {{.*}} : !cir.vector<4 x !cir.float>, !cir.ptr<!cir.vector<4 x !cir.float>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x float> noundef {{.*}}[[B:%.*]])
// LLVM: store <4 x float> [[B]], ptr [[A]], align 4
// LLVM: ret void
  vst1q_f32(a, b);
}

// LLVM-LABEL: @test_vst1q_f64(
// CIR-LABEL: @test_vst1q_f64(
void test_vst1q_f64(float64_t *a, float64x2_t b) {
// CIR: cir.store align(8) {{.*}}, {{.*}} : !cir.vector<2 x !cir.double>, !cir.ptr<!cir.vector<2 x !cir.double>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x double> noundef {{.*}}[[B:%.*]])
// LLVM: store <2 x double> [[B]], ptr [[A]], align 8
// LLVM: ret void
  vst1q_f64(a, b);
}

// LLVM-LABEL: @test_vst1q_mf8(
// CIR-LABEL: @test_vst1q_mf8(
void test_vst1q_mf8(mfloat8_t *a, mfloat8x16_t val) {
// CIR: cir.store align(1) {{.*}}, {{.*}} : !cir.vector<16 x !u8i>, !cir.ptr<!cir.vector<16 x !u8i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <16 x i8> {{.*}}[[B:%.*]])
// LLVM: store <16 x i8> [[B]], ptr [[A]], align 1
// LLVM: ret void
  vst1q_mf8(a, val);
}

// LLVM-LABEL: @test_vst1q_p16(
// CIR-LABEL: @test_vst1q_p16(
void test_vst1q_p16(poly16_t *a, poly16x8_t b) {
// CIR: cir.store align(2) {{.*}}, {{.*}} : !cir.vector<8 x !s16i>, !cir.ptr<!cir.vector<8 x !s16i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: store <8 x i16> [[B]], ptr [[A]], align 2
// LLVM: ret void
  vst1q_p16(a, b);
}

// LLVM-LABEL: @test_vst1q_p64(
// CIR-LABEL: @test_vst1q_p64(
void test_vst1q_p64(poly64_t * ptr, poly64x2_t val) {
// CIR: cir.store align(8) {{.*}}, {{.*}} : !cir.vector<2 x !s64i>, !cir.ptr<!cir.vector<2 x !s64i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: store <2 x i64> [[B]], ptr [[A]], align 8
// LLVM: ret void
  return vst1q_p64(ptr, val);
}

// LLVM-LABEL: @test_vst1q_p8(
// CIR-LABEL: @test_vst1q_p8(
void test_vst1q_p8(poly8_t *a, poly8x16_t b) {
// CIR: cir.store align(1) {{.*}}, {{.*}} : !cir.vector<16 x !s8i>, !cir.ptr<!cir.vector<16 x !s8i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <16 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: store <16 x i8> [[B]], ptr [[A]], align 1
// LLVM: ret void
  vst1q_p8(a, b);
}

// LLVM-LABEL: @test_vst1q_s16(
// CIR-LABEL: @test_vst1q_s16(
void test_vst1q_s16(int16_t *a, int16x8_t b) {
// CIR: cir.store align(2) {{.*}}, {{.*}} : !cir.vector<8 x !s16i>, !cir.ptr<!cir.vector<8 x !s16i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: store <8 x i16> [[B]], ptr [[A]], align 2
// LLVM: ret void
  vst1q_s16(a, b);
}

// LLVM-LABEL: @test_vst1q_s32(
// CIR-LABEL: @test_vst1q_s32(
void test_vst1q_s32(int32_t *a, int32x4_t b) {
// CIR: cir.store align(4) {{.*}}, {{.*}} : !cir.vector<4 x !s32i>, !cir.ptr<!cir.vector<4 x !s32i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x i32> noundef {{.*}}[[B:%.*]])
// LLVM: store <4 x i32> [[B]], ptr [[A]], align 4
// LLVM: ret void
  vst1q_s32(a, b);
}

// LLVM-LABEL: @test_vst1q_s64(
// CIR-LABEL: @test_vst1q_s64(
void test_vst1q_s64(int64_t *a, int64x2_t b) {
// CIR: cir.store align(8) {{.*}}, {{.*}} : !cir.vector<2 x !s64i>, !cir.ptr<!cir.vector<2 x !s64i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: store <2 x i64> [[B]], ptr [[A]], align 8
// LLVM: ret void
  vst1q_s64(a, b);
}

// LLVM-LABEL: @test_vst1q_s8(
// CIR-LABEL: @test_vst1q_s8(
void test_vst1q_s8(int8_t *a, int8x16_t b) {
// CIR: cir.store align(1) {{.*}}, {{.*}} : !cir.vector<16 x !s8i>, !cir.ptr<!cir.vector<16 x !s8i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <16 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: store <16 x i8> [[B]], ptr [[A]], align 1
// LLVM: ret void
  vst1q_s8(a, b);
}

// LLVM-LABEL: @test_vst1q_u16(
// CIR-LABEL: @test_vst1q_u16(
void test_vst1q_u16(uint16_t *a, uint16x8_t b) {
// CIR: cir.store align(2) {{.*}}, {{.*}} : !cir.vector<8 x !u16i>, !cir.ptr<!cir.vector<8 x !u16i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: store <8 x i16> [[B]], ptr [[A]], align 2
// LLVM: ret void
  vst1q_u16(a, b);
}

// LLVM-LABEL: @test_vst1q_u32(
// CIR-LABEL: @test_vst1q_u32(
void test_vst1q_u32(uint32_t *a, uint32x4_t b) {
// CIR: cir.store align(4) {{.*}}, {{.*}} : !cir.vector<4 x !u32i>, !cir.ptr<!cir.vector<4 x !u32i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x i32> noundef {{.*}}[[B:%.*]])
// LLVM: store <4 x i32> [[B]], ptr [[A]], align 4
// LLVM: ret void
  vst1q_u32(a, b);
}

// LLVM-LABEL: @test_vst1q_u64(
// CIR-LABEL: @test_vst1q_u64(
void test_vst1q_u64(uint64_t *a, uint64x2_t b) {
// CIR: cir.store align(8) {{.*}}, {{.*}} : !cir.vector<2 x !u64i>, !cir.ptr<!cir.vector<2 x !u64i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: store <2 x i64> [[B]], ptr [[A]], align 8
// LLVM: ret void
  vst1q_u64(a, b);
}

// LLVM-LABEL: @test_vst1q_u8(
// CIR-LABEL: @test_vst1q_u8(
void test_vst1q_u8(uint8_t *a, uint8x16_t b) {
// CIR: cir.store align(1) {{.*}}, {{.*}} : !cir.vector<16 x !u8i>, !cir.ptr<!cir.vector<16 x !u8i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <16 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: store <16 x i8> [[B]], ptr [[A]], align 1
// LLVM: ret void
  vst1q_u8(a, b);
}

// LLVM-LABEL: @test_vst1_s16(
// CIR-LABEL: @test_vst1_s16(
void test_vst1_s16(int16_t *a, int16x4_t b) {
// CIR: cir.store align(2) {{.*}}, {{.*}} : !cir.vector<4 x !s16i>, !cir.ptr<!cir.vector<4 x !s16i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: store <4 x i16> [[B]], ptr [[A]], align 2
// LLVM: ret void
  vst1_s16(a, b);
}

// LLVM-LABEL: @test_vst1_s32(
// CIR-LABEL: @test_vst1_s32(
void test_vst1_s32(int32_t *a, int32x2_t b) {
// CIR: cir.store align(4) {{.*}}, {{.*}} : !cir.vector<2 x !s32i>, !cir.ptr<!cir.vector<2 x !s32i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x i32> noundef {{.*}}[[B:%.*]])
// LLVM: store <2 x i32> [[B]], ptr [[A]], align 4
// LLVM: ret void
  vst1_s32(a, b);
}

// LLVM-LABEL: @test_vst1_s64(
// CIR-LABEL: @test_vst1_s64(
void test_vst1_s64(int64_t *a, int64x1_t b) {
// CIR: cir.store align(8) {{.*}}, {{.*}} : !cir.vector<1 x !s64i>, !cir.ptr<!cir.vector<1 x !s64i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <1 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: store <1 x i64> [[B]], ptr [[A]], align 8
// LLVM: ret void
  vst1_s64(a, b);
}

// LLVM-LABEL: @test_vst1_s8(
// CIR-LABEL: @test_vst1_s8(
void test_vst1_s8(int8_t *a, int8x8_t b) {
// CIR: cir.store align(1) {{.*}}, {{.*}} : !cir.vector<8 x !s8i>, !cir.ptr<!cir.vector<8 x !s8i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: store <8 x i8> [[B]], ptr [[A]], align 1
// LLVM: ret void
  vst1_s8(a, b);
}

// LLVM-LABEL: @test_vst1_u16(
// CIR-LABEL: @test_vst1_u16(
void test_vst1_u16(uint16_t *a, uint16x4_t b) {
// CIR: cir.store align(2) {{.*}}, {{.*}} : !cir.vector<4 x !u16i>, !cir.ptr<!cir.vector<4 x !u16i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: store <4 x i16> [[B]], ptr [[A]], align 2
// LLVM: ret void
  vst1_u16(a, b);
}

// LLVM-LABEL: @test_vst1_u32(
// CIR-LABEL: @test_vst1_u32(
void test_vst1_u32(uint32_t *a, uint32x2_t b) {
// CIR: cir.store align(4) {{.*}}, {{.*}} : !cir.vector<2 x !u32i>, !cir.ptr<!cir.vector<2 x !u32i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x i32> noundef {{.*}}[[B:%.*]])
// LLVM: store <2 x i32> [[B]], ptr [[A]], align 4
// LLVM: ret void
  vst1_u32(a, b);
}

// LLVM-LABEL: @test_vst1_u64(
// CIR-LABEL: @test_vst1_u64(
void test_vst1_u64(uint64_t *a, uint64x1_t b) {
// CIR: cir.store align(8) {{.*}}, {{.*}} : !cir.vector<1 x !u64i>, !cir.ptr<!cir.vector<1 x !u64i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <1 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: store <1 x i64> [[B]], ptr [[A]], align 8
// LLVM: ret void
  vst1_u64(a, b);
}

// LLVM-LABEL: @test_vst1_u8(
// CIR-LABEL: @test_vst1_u8(
void test_vst1_u8(uint8_t *a, uint8x8_t b) {
// CIR: cir.store align(1) {{.*}}, {{.*}} : !cir.vector<8 x !u8i>, !cir.ptr<!cir.vector<8 x !u8i>>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: store <8 x i8> [[B]], ptr [[A]], align 1
// LLVM: ret void
  vst1_u8(a, b);
}

//===------------------------------------------------------===//
// Store single lane
// https://arm-software.github.io/acle/neon_intrinsics/advsimd.html#store-single-lane
//===------------------------------------------------------===//

// LLVM-LABEL: @test_vst1_lane_f16(
// CIR-LABEL: @test_vst1_lane_f16(
void test_vst1_lane_f16(float16_t  *a, float16x4_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<4 x !cir.f16>
// CIR: cir.store align(2) {{.*}}, {{.*}} : !cir.f16, !cir.ptr<!cir.f16>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x half> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <4 x half> [[B]], i64 3
// LLVM: store half [[TMP1]], ptr [[A]], align 2
// LLVM: ret void
  vst1_lane_f16(a, b, 3);
}

// LLVM-LABEL: @test_vst1_lane_f32(
// CIR-LABEL: @test_vst1_lane_f32(
void test_vst1_lane_f32(float32_t  *a, float32x2_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<2 x !cir.float>
// CIR: cir.store align(4) {{.*}}, {{.*}} : !cir.float, !cir.ptr<!cir.float>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x float> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <2 x float> [[B]], i64 1
// LLVM: store float [[TMP1]], ptr [[A]], align 4
// LLVM: ret void
  vst1_lane_f32(a, b, 1);
}

// LLVM-LABEL: @test_vst1_lane_f64(
// CIR-LABEL: @test_vst1_lane_f64(
void test_vst1_lane_f64(float64_t  *a, float64x1_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<1 x !cir.double>
// CIR: cir.store align(8) {{.*}}, {{.*}} : !cir.double, !cir.ptr<!cir.double>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <1 x double> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <1 x double> [[B]], i64 0
// LLVM: store double [[TMP1]], ptr [[A]], align 8
// LLVM: ret void
  vst1_lane_f64(a, b, 0);
}

// LLVM-LABEL: @test_vst1_lane_mf8(
// CIR-LABEL: @test_vst1_lane_mf8(
void test_vst1_lane_mf8(mfloat8_t *a, mfloat8x8_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<8 x !u8i>
// CIR: cir.store align(1) {{.*}}, {{.*}} : !u8i, !cir.ptr<!u8i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i8> {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <8 x i8> [[B]], i64 7
// LLVM: store i8 [[TMP1]], ptr [[A]], align 1
// LLVM: ret void
  vst1_lane_mf8(a, b, 7);
}

// LLVM-LABEL: @test_vst1_lane_p16(
// CIR-LABEL: @test_vst1_lane_p16(
void test_vst1_lane_p16(poly16_t  *a, poly16x4_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<4 x !s16i>
// CIR: cir.store align(2) {{.*}}, {{.*}} : !s16i, !cir.ptr<!s16i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <4 x i16> [[B]], i64 3
// LLVM: store i16 [[TMP1]], ptr [[A]], align 2
// LLVM: ret void
  vst1_lane_p16(a, b, 3);
}

// LLVM-LABEL: @test_vst1_lane_p64(
// CIR-LABEL: @test_vst1_lane_p64(
void test_vst1_lane_p64(poly64_t  *a, poly64x1_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<1 x !s64i>
// CIR: cir.store align(8) {{.*}}, {{.*}} : !s64i, !cir.ptr<!s64i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <1 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <1 x i64> [[B]], i64 0
// LLVM: store i64 [[TMP1]], ptr [[A]], align 8
// LLVM: ret void
  vst1_lane_p64(a, b, 0);
}

// LLVM-LABEL: @test_vst1_lane_p8(
// CIR-LABEL: @test_vst1_lane_p8(
void test_vst1_lane_p8(poly8_t  *a, poly8x8_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<8 x !s8i>
// CIR: cir.store align(1) {{.*}}, {{.*}} : !s8i, !cir.ptr<!s8i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <8 x i8> [[B]], i64 7
// LLVM: store i8 [[TMP1]], ptr [[A]], align 1
// LLVM: ret void
  vst1_lane_p8(a, b, 7);
}

// LLVM-LABEL: @test_vst1_lane_s16(
// CIR-LABEL: @test_vst1_lane_s16(
void test_vst1_lane_s16(int16_t  *a, int16x4_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<4 x !s16i>
// CIR: cir.store align(2) {{.*}}, {{.*}} : !s16i, !cir.ptr<!s16i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <4 x i16> [[B]], i64 3
// LLVM: store i16 [[TMP1]], ptr [[A]], align 2
// LLVM: ret void
  vst1_lane_s16(a, b, 3);
}

// LLVM-LABEL: @test_vst1_lane_s32(
// CIR-LABEL: @test_vst1_lane_s32(
void test_vst1_lane_s32(int32_t  *a, int32x2_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<2 x !s32i>
// CIR: cir.store align(4) {{.*}}, {{.*}} : !s32i, !cir.ptr<!s32i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x i32> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <2 x i32> [[B]], i64 1
// LLVM: store i32 [[TMP1]], ptr [[A]], align 4
// LLVM: ret void
  vst1_lane_s32(a, b, 1);
}

// LLVM-LABEL: @test_vst1_lane_s64(
// CIR-LABEL: @test_vst1_lane_s64(
void test_vst1_lane_s64(int64_t  *a, int64x1_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<1 x !s64i>
// CIR: cir.store align(8) {{.*}}, {{.*}} : !s64i, !cir.ptr<!s64i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <1 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <1 x i64> [[B]], i64 0
// LLVM: store i64 [[TMP1]], ptr [[A]], align 8
// LLVM: ret void
  vst1_lane_s64(a, b, 0);
}

// LLVM-LABEL: @test_vst1_lane_s8(
// CIR-LABEL: @test_vst1_lane_s8(
void test_vst1_lane_s8(int8_t  *a, int8x8_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<8 x !s8i>
// CIR: cir.store align(1) {{.*}}, {{.*}} : !s8i, !cir.ptr<!s8i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <8 x i8> [[B]], i64 7
// LLVM: store i8 [[TMP1]], ptr [[A]], align 1
// LLVM: ret void
  vst1_lane_s8(a, b, 7);
}

// LLVM-LABEL: @test_vst1_lane_u16(
// CIR-LABEL: @test_vst1_lane_u16(
void test_vst1_lane_u16(uint16_t  *a, uint16x4_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<4 x !u16i>
// CIR: cir.store align(2) {{.*}}, {{.*}} : !u16i, !cir.ptr<!u16i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <4 x i16> [[B]], i64 3
// LLVM: store i16 [[TMP1]], ptr [[A]], align 2
// LLVM: ret void
  vst1_lane_u16(a, b, 3);
}

// LLVM-LABEL: @test_vst1_lane_u32(
// CIR-LABEL: @test_vst1_lane_u32(
void test_vst1_lane_u32(uint32_t  *a, uint32x2_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<2 x !u32i>
// CIR: cir.store align(4) {{.*}}, {{.*}} : !u32i, !cir.ptr<!u32i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x i32> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <2 x i32> [[B]], i64 1
// LLVM: store i32 [[TMP1]], ptr [[A]], align 4
// LLVM: ret void
  vst1_lane_u32(a, b, 1);
}

// LLVM-LABEL: @test_vst1_lane_u64(
// CIR-LABEL: @test_vst1_lane_u64(
void test_vst1_lane_u64(uint64_t  *a, uint64x1_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<1 x !u64i>
// CIR: cir.store align(8) {{.*}}, {{.*}} : !u64i, !cir.ptr<!u64i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <1 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <1 x i64> [[B]], i64 0
// LLVM: store i64 [[TMP1]], ptr [[A]], align 8
// LLVM: ret void
  vst1_lane_u64(a, b, 0);
}

// LLVM-LABEL: @test_vst1_lane_u8(
// CIR-LABEL: @test_vst1_lane_u8(
void test_vst1_lane_u8(uint8_t  *a, uint8x8_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<8 x !u8i>
// CIR: cir.store align(1) {{.*}}, {{.*}} : !u8i, !cir.ptr<!u8i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <8 x i8> [[B]], i64 7
// LLVM: store i8 [[TMP1]], ptr [[A]], align 1
// LLVM: ret void
  vst1_lane_u8(a, b, 7);
}

// LLVM-LABEL: @test_vst1q_lane_f16(
// CIR-LABEL: @test_vst1q_lane_f16(
void test_vst1q_lane_f16(float16_t  *a, float16x8_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<8 x !cir.f16>
// CIR: cir.store align(2) {{.*}}, {{.*}} : !cir.f16, !cir.ptr<!cir.f16>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x half> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <8 x half> [[B]], i64 7
// LLVM: store half [[TMP1]], ptr [[A]], align 2
// LLVM: ret void
  vst1q_lane_f16(a, b, 7);
}

// LLVM-LABEL: @test_vst1q_lane_f32(
// CIR-LABEL: @test_vst1q_lane_f32(
void test_vst1q_lane_f32(float32_t  *a, float32x4_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<4 x !cir.float>
// CIR: cir.store align(4) {{.*}}, {{.*}} : !cir.float, !cir.ptr<!cir.float>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x float> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <4 x float> [[B]], i64 3
// LLVM: store float [[TMP1]], ptr [[A]], align 4
// LLVM: ret void
  vst1q_lane_f32(a, b, 3);
}

// LLVM-LABEL: @test_vst1q_lane_f64(
// CIR-LABEL: @test_vst1q_lane_f64(
void test_vst1q_lane_f64(float64_t  *a, float64x2_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<2 x !cir.double>
// CIR: cir.store align(8) {{.*}}, {{.*}} : !cir.double, !cir.ptr<!cir.double>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x double> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <2 x double> [[B]], i64 1
// LLVM: store double [[TMP1]], ptr [[A]], align 8
// LLVM: ret void
  vst1q_lane_f64(a, b, 1);
}

// LLVM-LABEL: @test_vst1q_lane_mf8(
// CIR-LABEL: @test_vst1q_lane_mf8(
void test_vst1q_lane_mf8(mfloat8_t *a, mfloat8x16_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<16 x !u8i>
// CIR: cir.store align(1) {{.*}}, {{.*}} : !u8i, !cir.ptr<!u8i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <16 x i8> {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <16 x i8> [[B]], i64 15
// LLVM: store i8 [[TMP1]], ptr [[A]], align 1
// LLVM: ret void
  vst1q_lane_mf8(a, b, 15);
}

// LLVM-LABEL: @test_vst1q_lane_p16(
// CIR-LABEL: @test_vst1q_lane_p16(
void test_vst1q_lane_p16(poly16_t  *a, poly16x8_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<8 x !s16i>
// CIR: cir.store align(2) {{.*}}, {{.*}} : !s16i, !cir.ptr<!s16i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <8 x i16> [[B]], i64 7
// LLVM: store i16 [[TMP1]], ptr [[A]], align 2
// LLVM: ret void
  vst1q_lane_p16(a, b, 7);
}

// LLVM-LABEL: @test_vst1q_lane_p64(
// CIR-LABEL: @test_vst1q_lane_p64(
void test_vst1q_lane_p64(poly64_t  *a, poly64x2_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<2 x !s64i>
// CIR: cir.store align(8) {{.*}}, {{.*}} : !s64i, !cir.ptr<!s64i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <2 x i64> [[B]], i64 1
// LLVM: store i64 [[TMP1]], ptr [[A]], align 8
// LLVM: ret void
  vst1q_lane_p64(a, b, 1);
}

// LLVM-LABEL: @test_vst1q_lane_p8(
// CIR-LABEL: @test_vst1q_lane_p8(
void test_vst1q_lane_p8(poly8_t  *a, poly8x16_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<16 x !s8i>
// CIR: cir.store align(1) {{.*}}, {{.*}} : !s8i, !cir.ptr<!s8i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <16 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <16 x i8> [[B]], i64 15
// LLVM: store i8 [[TMP1]], ptr [[A]], align 1
// LLVM: ret void
  vst1q_lane_p8(a, b, 15);
}

// LLVM-LABEL: @test_vst1q_lane_s16(
// CIR-LABEL: @test_vst1q_lane_s16(
void test_vst1q_lane_s16(int16_t  *a, int16x8_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<8 x !s16i>
// CIR: cir.store align(2) {{.*}}, {{.*}} : !s16i, !cir.ptr<!s16i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <8 x i16> [[B]], i64 7
// LLVM: store i16 [[TMP1]], ptr [[A]], align 2
// LLVM: ret void
  vst1q_lane_s16(a, b, 7);
}

// LLVM-LABEL: @test_vst1q_lane_s32(
// CIR-LABEL: @test_vst1q_lane_s32(
void test_vst1q_lane_s32(int32_t  *a, int32x4_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<4 x !s32i>
// CIR: cir.store align(4) {{.*}}, {{.*}} : !s32i, !cir.ptr<!s32i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x i32> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <4 x i32> [[B]], i64 3
// LLVM: store i32 [[TMP1]], ptr [[A]], align 4
// LLVM: ret void
  vst1q_lane_s32(a, b, 3);
}

// LLVM-LABEL: @test_vst1q_lane_s64(
// CIR-LABEL: @test_vst1q_lane_s64(
void test_vst1q_lane_s64(int64_t  *a, int64x2_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<2 x !s64i>
// CIR: cir.store align(8) {{.*}}, {{.*}} : !s64i, !cir.ptr<!s64i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <2 x i64> [[B]], i64 1
// LLVM: store i64 [[TMP1]], ptr [[A]], align 8
// LLVM: ret void
  vst1q_lane_s64(a, b, 1);
}

// LLVM-LABEL: @test_vst1q_lane_s8(
// CIR-LABEL: @test_vst1q_lane_s8(
void test_vst1q_lane_s8(int8_t  *a, int8x16_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<16 x !s8i>
// CIR: cir.store align(1) {{.*}}, {{.*}} : !s8i, !cir.ptr<!s8i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <16 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <16 x i8> [[B]], i64 15
// LLVM: store i8 [[TMP1]], ptr [[A]], align 1
// LLVM: ret void
  vst1q_lane_s8(a, b, 15);
}

// LLVM-LABEL: @test_vst1q_lane_u16(
// CIR-LABEL: @test_vst1q_lane_u16(
void test_vst1q_lane_u16(uint16_t  *a, uint16x8_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<8 x !u16i>
// CIR: cir.store align(2) {{.*}}, {{.*}} : !u16i, !cir.ptr<!u16i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <8 x i16> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <8 x i16> [[B]], i64 7
// LLVM: store i16 [[TMP1]], ptr [[A]], align 2
// LLVM: ret void
  vst1q_lane_u16(a, b, 7);
}

// LLVM-LABEL: @test_vst1q_lane_u32(
// CIR-LABEL: @test_vst1q_lane_u32(
void test_vst1q_lane_u32(uint32_t  *a, uint32x4_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<4 x !u32i>
// CIR: cir.store align(4) {{.*}}, {{.*}} : !u32i, !cir.ptr<!u32i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <4 x i32> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <4 x i32> [[B]], i64 3
// LLVM: store i32 [[TMP1]], ptr [[A]], align 4
// LLVM: ret void
  vst1q_lane_u32(a, b, 3);
}

// LLVM-LABEL: @test_vst1q_lane_u64(
// CIR-LABEL: @test_vst1q_lane_u64(
void test_vst1q_lane_u64(uint64_t  *a, uint64x2_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<2 x !u64i>
// CIR: cir.store align(8) {{.*}}, {{.*}} : !u64i, !cir.ptr<!u64i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <2 x i64> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <2 x i64> [[B]], i64 1
// LLVM: store i64 [[TMP1]], ptr [[A]], align 8
// LLVM: ret void
  vst1q_lane_u64(a, b, 1);
}

// LLVM-LABEL: @test_vst1q_lane_u8(
// CIR-LABEL: @test_vst1q_lane_u8(
void test_vst1q_lane_u8(uint8_t  *a, uint8x16_t b) {
// CIR: {{.*}} = cir.vec.extract {{.*}}[{{.*}} : !u64i] : !cir.vector<16 x !u8i>
// CIR: cir.store align(1) {{.*}}, {{.*}} : !u8i, !cir.ptr<!u8i>

// LLVM-SAME: ptr noundef {{.*}}[[A:%.*]], <16 x i8> noundef {{.*}}[[B:%.*]])
// LLVM: [[TMP1:%.*]] = extractelement <16 x i8> [[B]], i64 15
// LLVM: store i8 [[TMP1]], ptr [[A]], align 1
// LLVM: ret void
  vst1q_lane_u8(a, b, 15);
}

//===------------------------------------------------------===//
// Store multiple single-element structures
// https://arm-software.github.io/acle/neon_intrinsics/advsimd.html#store-multiple-single-element-structures
//===------------------------------------------------------===//

// LLVM-LABEL: @test_vst1_f64_x2(
// CIR-LABEL: @test_vst1_f64_x2(
void test_vst1_f64_x2(float64_t *a, float64x1x2_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x2" {{.*}} : (!cir.vector<1 x !cir.double>, !cir.vector<1 x !cir.double>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x2.v1f64.p0(<1 x double> {{.*}}, <1 x double> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1_f64_x2(a, b);
}

// LLVM-LABEL: @test_vst1_f64_x3(
// CIR-LABEL: @test_vst1_f64_x3(
void test_vst1_f64_x3(float64_t *a, float64x1x3_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x3" {{.*}} : (!cir.vector<1 x !cir.double>, !cir.vector<1 x !cir.double>, !cir.vector<1 x !cir.double>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x3.v1f64.p0(<1 x double> {{.*}}, <1 x double> {{.*}}, <1 x double> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1_f64_x3(a, b);
}

// LLVM-LABEL: @test_vst1_f64_x4(
// CIR-LABEL: @test_vst1_f64_x4(
void test_vst1_f64_x4(float64_t *a, float64x1x4_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x4" {{.*}} : (!cir.vector<1 x !cir.double>, !cir.vector<1 x !cir.double>, !cir.vector<1 x !cir.double>, !cir.vector<1 x !cir.double>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x4.v1f64.p0(<1 x double> {{.*}}, <1 x double> {{.*}}, <1 x double> {{.*}}, <1 x double> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1_f64_x4(a, b);
}

// LLVM-LABEL: @test_vst1_mf8_x2(
// CIR-LABEL: @test_vst1_mf8_x2(
void test_vst1_mf8_x2(mfloat8_t *a, mfloat8x8x2_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x2" {{.*}} : (!cir.vector<8 x !u8i>, !cir.vector<8 x !u8i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x2.v8i8.p0(<8 x i8> {{.*}}, <8 x i8> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1_mf8_x2(a, b);
}

// LLVM-LABEL: @test_vst1_mf8_x3(
// CIR-LABEL: @test_vst1_mf8_x3(
void test_vst1_mf8_x3(mfloat8_t *a, mfloat8x8x3_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x3" {{.*}} : (!cir.vector<8 x !u8i>, !cir.vector<8 x !u8i>, !cir.vector<8 x !u8i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x3.v8i8.p0(<8 x i8> {{.*}}, <8 x i8> {{.*}}, <8 x i8> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1_mf8_x3(a, b);
}

// LLVM-LABEL: @test_vst1_mf8_x4(
// CIR-LABEL: @test_vst1_mf8_x4(
void test_vst1_mf8_x4(mfloat8_t *a, mfloat8x8x4_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x4" {{.*}} : (!cir.vector<8 x !u8i>, !cir.vector<8 x !u8i>, !cir.vector<8 x !u8i>, !cir.vector<8 x !u8i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x4.v8i8.p0(<8 x i8> {{.*}}, <8 x i8> {{.*}}, <8 x i8> {{.*}}, <8 x i8> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1_mf8_x4(a, b);
}

// LLVM-LABEL: @test_vst1_p64_x2(
// CIR-LABEL: @test_vst1_p64_x2(
void test_vst1_p64_x2(poly64_t *a, poly64x1x2_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x2" {{.*}} : (!cir.vector<1 x !s64i>, !cir.vector<1 x !s64i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x2.v1i64.p0(<1 x i64> {{.*}}, <1 x i64> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1_p64_x2(a, b);
}

// LLVM-LABEL: @test_vst1_p64_x3(
// CIR-LABEL: @test_vst1_p64_x3(
void test_vst1_p64_x3(poly64_t *a, poly64x1x3_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x3" {{.*}} : (!cir.vector<1 x !s64i>, !cir.vector<1 x !s64i>, !cir.vector<1 x !s64i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x3.v1i64.p0(<1 x i64> {{.*}}, <1 x i64> {{.*}}, <1 x i64> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1_p64_x3(a, b);
}

// LLVM-LABEL: @test_vst1_p64_x4(
// CIR-LABEL: @test_vst1_p64_x4(
void test_vst1_p64_x4(poly64_t *a, poly64x1x4_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x4" {{.*}} : (!cir.vector<1 x !s64i>, !cir.vector<1 x !s64i>, !cir.vector<1 x !s64i>, !cir.vector<1 x !s64i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x4.v1i64.p0(<1 x i64> {{.*}}, <1 x i64> {{.*}}, <1 x i64> {{.*}}, <1 x i64> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1_p64_x4(a, b);
}

// LLVM-LABEL: @test_vst1q_f64_x2(
// CIR-LABEL: @test_vst1q_f64_x2(
void test_vst1q_f64_x2(float64_t *a, float64x2x2_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x2" {{.*}} : (!cir.vector<2 x !cir.double>, !cir.vector<2 x !cir.double>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x2.v2f64.p0(<2 x double> {{.*}}, <2 x double> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1q_f64_x2(a, b);
}

// LLVM-LABEL: @test_vst1q_f64_x3(
// CIR-LABEL: @test_vst1q_f64_x3(
void test_vst1q_f64_x3(float64_t *a, float64x2x3_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x3" {{.*}} : (!cir.vector<2 x !cir.double>, !cir.vector<2 x !cir.double>, !cir.vector<2 x !cir.double>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x3.v2f64.p0(<2 x double> {{.*}}, <2 x double> {{.*}}, <2 x double> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1q_f64_x3(a, b);
}

// LLVM-LABEL: @test_vst1q_f64_x4(
// CIR-LABEL: @test_vst1q_f64_x4(
void test_vst1q_f64_x4(float64_t *a, float64x2x4_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x4" {{.*}} : (!cir.vector<2 x !cir.double>, !cir.vector<2 x !cir.double>, !cir.vector<2 x !cir.double>, !cir.vector<2 x !cir.double>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x4.v2f64.p0(<2 x double> {{.*}}, <2 x double> {{.*}}, <2 x double> {{.*}}, <2 x double> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1q_f64_x4(a, b);
}

// LLVM-LABEL: @test_vst1q_mf8_x2(
// CIR-LABEL: @test_vst1q_mf8_x2(
void test_vst1q_mf8_x2(mfloat8_t *a, mfloat8x16x2_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x2" {{.*}} : (!cir.vector<16 x !u8i>, !cir.vector<16 x !u8i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x2.v16i8.p0(<16 x i8> {{.*}}, <16 x i8> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1q_mf8_x2(a, b);
}

// LLVM-LABEL: @test_vst1q_mf8_x3(
// CIR-LABEL: @test_vst1q_mf8_x3(
void test_vst1q_mf8_x3(mfloat8_t *a, mfloat8x16x3_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x3" {{.*}} : (!cir.vector<16 x !u8i>, !cir.vector<16 x !u8i>, !cir.vector<16 x !u8i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x3.v16i8.p0(<16 x i8> {{.*}}, <16 x i8> {{.*}}, <16 x i8> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1q_mf8_x3(a, b);
}

// LLVM-LABEL: @test_vst1q_mf8_x4(
// CIR-LABEL: @test_vst1q_mf8_x4(
void test_vst1q_mf8_x4(mfloat8_t *a, mfloat8x16x4_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x4" {{.*}} : (!cir.vector<16 x !u8i>, !cir.vector<16 x !u8i>, !cir.vector<16 x !u8i>, !cir.vector<16 x !u8i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x4.v16i8.p0(<16 x i8> {{.*}}, <16 x i8> {{.*}}, <16 x i8> {{.*}}, <16 x i8> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1q_mf8_x4(a, b);
}

// LLVM-LABEL: @test_vst1q_p64_x2(
// CIR-LABEL: @test_vst1q_p64_x2(
void test_vst1q_p64_x2(poly64_t *a, poly64x2x2_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x2" {{.*}} : (!cir.vector<2 x !s64i>, !cir.vector<2 x !s64i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x2.v2i64.p0(<2 x i64> {{.*}}, <2 x i64> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1q_p64_x2(a, b);
}

// LLVM-LABEL: @test_vst1q_p64_x3(
// CIR-LABEL: @test_vst1q_p64_x3(
void test_vst1q_p64_x3(poly64_t *a, poly64x2x3_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x3" {{.*}} : (!cir.vector<2 x !s64i>, !cir.vector<2 x !s64i>, !cir.vector<2 x !s64i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x3.v2i64.p0(<2 x i64> {{.*}}, <2 x i64> {{.*}}, <2 x i64> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1q_p64_x3(a, b);
}

// LLVM-LABEL: @test_vst1q_p64_x4(
// CIR-LABEL: @test_vst1q_p64_x4(
void test_vst1q_p64_x4(poly64_t *a, poly64x2x4_t b) {
// CIR: cir.call_llvm_intrinsic "aarch64.neon.st1x4" {{.*}} : (!cir.vector<2 x !s64i>, !cir.vector<2 x !s64i>, !cir.vector<2 x !s64i>, !cir.vector<2 x !s64i>, !cir.ptr<!void>) -> !void

// LLVM: call void @llvm.aarch64.neon.st1x4.v2i64.p0(<2 x i64> {{.*}}, <2 x i64> {{.*}}, <2 x i64> {{.*}}, <2 x i64> {{.*}}, ptr {{.*}})
// LLVM: ret void
  vst1q_p64_x4(a, b);
}

