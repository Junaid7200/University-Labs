
;irvine is the library, assembler we are using is masm
; --> AddTwo.asm - adds two 32-bit integers.
; --> Chapter 3 example

.386
.model flat,stdcall
.stack 4096

; --> (ignore it) ExitProcess proto,dwExitCode:dword

include Irvine32.inc  ; Include the Irvine32 library

;--> Variables Decleration starts here

.data	; this is the data segment where we declare variables

message db "The Result is: ", 0
result dw ?
result2 dw ?


xeno dw 50
yeno dw 10


;--> Variables Declaration Ends here

.code
main proc

; value of A
mov eax, 0
mov ebx, 0
mov ax, xeno
add ax, yeno
sub ax, 3
mov result, ax	; A = 57
mov bx, ax
sub bx, 9
add bx, yeno
mov result2, bx




mov edx, offset message
call writestring
mov ax, result
call writedec
call crlf


mov edx, offset message
call writestring
mov ax, result2
call writedec
call crlf


    call DumpRegs            ; Display register contents

;--> Coding Ends here

	invoke ExitProcess,0
main endp
end main