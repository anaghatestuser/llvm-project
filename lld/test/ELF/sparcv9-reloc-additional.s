# REQUIRES: sparc
# RUN: llvm-mc -filetype=obj -triple=sparcv9 %s -o %t.o
# RUN: ld.lld %t.o --defsym=abs8=0x7f --defsym=abs16=0x1234 \
# RUN:   --defsym=sym=0x12345678 --defsym=sym64=0x123456789abcdef \
# RUN:   --defsym=sym44=0x123456789ab --defsym=small=0x123 \
# RUN:   --defsym=neg1=0xffffffffffffffff -o %t
# RUN: llvm-objdump -s --section=.data %t | FileCheck --check-prefix=HEX %s
# RUN: llvm-objdump -d --no-show-raw-insn %t | FileCheck --check-prefix=DIS %s
# RUN: llvm-mc --position-independent -filetype=obj -triple=sparcv9 \
# RUN:   --defsym=GOT=1 %s -o %t.got.o
# RUN: ld.lld -shared %t.got.o -o %t.got.so
# RUN: llvm-readelf -r %t.got.so | FileCheck --check-prefix=GOT %s

.ifdef GOT
# GOT: R_SPARC_GLOB_DAT {{.*}} value

.text
.globl _start
_start:
  ldx [%i0 + value], %i0
.else
## R_SPARC_8, R_SPARC_16, and R_SPARC_UA16.
# HEX:      Contents of section .data:
# HEX-NEXT: {{[0-9a-f]+}} 7f123412 34
.data
  .byte abs8
  .half abs16
  .uahalf abs16

## R_SPARC_13, R_SPARC_HIX22, R_SPARC_LOX10, R_SPARC_HI22,
## R_SPARC_LO10, R_SPARC_HH22, R_SPARC_HM10, R_SPARC_LM22,
## R_SPARC_H44, R_SPARC_M44, R_SPARC_L44, R_SPARC_WDISP22,
## R_SPARC_WDISP16, and R_SPARC_DISP64.
# DIS-LABEL: <_start>:
# DIS-NEXT:  mov 0x123, %g1
# DIS-NEXT:  sethi 0x0, %g2
# DIS-NEXT:  xor %g2, -0x1, %g2
# DIS-NEXT:  sethi 0x48d15, %g3
# DIS-NEXT:  or %g3, 0x278, %g3
# DIS-NEXT:  sethi 0x48d1, %g4
# DIS-NEXT:  or %g4, 0x167, %g4
# DIS-NEXT:  sethi 0x226af3, %g5
# DIS-NEXT:  sethi 0x48d15, %o0
# DIS-NEXT:  or %o0, 0x278, %o0
# DIS-NEXT:  or %o0, 0x9ab, %o0
# DIS-NEXT:  ba,a
# DIS-NEXT:  brnz
.text
.globl _start
_start:
  or %g0, small, %g1
  sethi %hix(neg1), %g2
  xor %g2, %lox(neg1), %g2
  sethi %hi(sym), %g3
  or %g3, %lo(sym), %g3
  sethi %hh(sym64), %g4
  or %g4, %hm(sym64), %g4
  sethi %lm(sym64), %g5
  sethi %h44(sym44), %o0
  or %o0, %m44(sym44), %o0
  or %o0, %l44(sym44), %o0
  ba,a target
  brnz %g1, target
  .xword target - .
target:
  nop
.endif
