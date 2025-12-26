extern _printf
extern _scanf
extern _exit

section .data
fmt_in: db "%d", 0
fmt_out: db "%d", 0
fmt_nl: db 10, 0

section .text
global _main
_main:

section .data
a: dd 0
section .text

section .data
b: dd 0
section .text

section .data
c: dd 0
section .text
	push a
	push fmt_in
	call _scanf
	add esp, 8
	push b
	push fmt_in
	call _scanf
	add esp, 8
	push c
	push fmt_in
	call _scanf
	add esp, 8
	push dword [a]
	push dword [b]
	pop ebx
	pop eax
	add eax, ebx
	push eax
	push 3
	push 4
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	pop ebx
	pop eax
	add eax, ebx
	push eax
	push dword [c]
	pop ebx
	pop eax
	add eax, ebx
	push eax
	push 1
	pop ebx
	pop eax
	sub eax, ebx
	push eax
	push fmt_out
	call _printf
	add esp, 8
	push fmt_nl
	call _printf
	add esp, 4

	; Program valid sintactic.
	push 0
	call _exit
