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
	push a
	push fmt_in
	call _scanf
	add esp, 8
	push b
	push fmt_in
	call _scanf
	add esp, 8
	push dword [a]
	push dword [b]
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	push dword [a]
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	push 2
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	push 9
	pop ebx
	pop eax
	imul eax, ebx
	push eax

section .data
z: dd 0
section .text
	pop eax
	mov [z], eax
	push dword [z]
	push fmt_out
	call _printf
	add esp, 8
	push fmt_nl
	call _printf
	add esp, 4

	; Program valid sintactic.
	push 0
	call _exit
