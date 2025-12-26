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
x: dd 0
section .text

section .data
y: dd 0
section .text
	push x
	push fmt_in
	call _scanf
	add esp, 8
	push y
	push fmt_in
	call _scanf
	add esp, 8
	push dword [x]
	push dword [y]
	pop ebx
	pop eax
	sub eax, ebx
	push eax

section .data
z: dd 0
section .text
	pop eax
	mov [z], eax
	push dword [z]
	push 2
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov [z], eax
	push fmt_nl
	call _printf
	add esp, 4
	push dword [z]
	push fmt_out
	call _printf
	add esp, 8
	push fmt_nl
	call _printf
	add esp, 4
	push dword [x]
	push dword [y]
	pop ebx
	pop eax
	add eax, ebx
	push eax
	push dword [z]
	pop ebx
	pop eax
	imul eax, ebx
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
