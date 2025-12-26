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
	push 10
	pop eax
	mov [x], eax
	push dword [x]
	push fmt_out
	call _printf
	add esp, 8

	; Program valid sintactic.
	push 0
	call _exit
