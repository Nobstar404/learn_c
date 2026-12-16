.globl _start
.text

_start:
  lea s1(%rip), %rdi
  add %rbx, %rdi
  call print

  xor %rdi, %rdi
  movq $60, %rax
  syscall

strlen:
  mov %rdi, %rax
  1:
    movb (%rax), %cl
    add $1, %rax
    testb %cl, %cl
    jnz 1b
  sub %rdi, %rax
  ret

print:
  push %rdi
  call strlen
  pop %rdi
  mov %rdi, %rsi
  mov %rax, %rdx
  mov $1, %rax
  mov $1, %rdi
  syscall
  ret

.data
  s1: .asciz "hello, world!\n"
