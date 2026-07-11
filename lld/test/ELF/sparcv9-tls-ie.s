# REQUIRES: sparc
# RUN: llvm-mc -filetype=obj -triple=sparcv9 %s -o %t.o
# RUN: ld.lld -shared %t.o -o %t.so
# RUN: llvm-readelf -r %t.so | FileCheck %s
# RUN: llvm-objdump -d --no-show-raw-insn %t.so | FileCheck --check-prefix=DISASM %s

# CHECK: R_SPARC_TLS_TPOFF64 {{.*}} b

# DISASM-LABEL: <_start>:
# DISASM:       sethi {{.*}}, %i3
# DISASM-NEXT:  add %i3, {{.*}}, %i3
# DISASM-NEXT:  ldx [%i0+%i3], %i3
# DISASM-NEXT:  add %i3, %g7, %i3

.text
.globl _start
_start:
  sethi %tie_hi22(b), %i3
  add %i3, %tie_lo10(b), %i3
  ldx [%i0 + %i3], %i3, %tie_ldx(b)
  add %i3, %g7, %i3, %tie_add(b)

.section .tbss,"awT",@nobits
.globl b
b:
  .zero 8
