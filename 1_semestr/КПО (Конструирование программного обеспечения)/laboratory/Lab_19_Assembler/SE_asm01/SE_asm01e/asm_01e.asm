.586
.model flat, stdcall
includelib kernel32.lib

getmin PROTO :DWORD, :DWORD
getmax PROTO :DWORD, :DWORD
ExitProcess PROTO :DWORD
SetConsoleOutputCP PROTO :DWORD
GetStdHandle PROTO :DWORD
WriteConsoleA PROTO :DWORD, :DWORD, :DWORD, :DWORD, :DWORD

STD_OUTPUT EQU -11 ; код запроса консоли на вывод

.STACK 4096

.DATA
arr SDWORD 10, 2, 15, -34, 2, -1, 6, 7, -8, 9
arr_len DWORD LENGTHOF arr

min_val SDWORD ?
max_val SDWORD ?
result SDWORD ?
written DWORD ?                 

msg BYTE "getmax + getmin = "
output_buffer BYTE 12 DUP(0)

.CODE

to_char PROC res:SDWORD
	push ebx
	push esi
	push edi

	mov eax, res
	mov edi, OFFSET output_buffer
	mov esi, edi
	mov ebx, 10
	mov ecx, 0

	test eax, eax
	jns positive
	mov BYTE PTR [edi], '-'
	inc edi
	neg eax

positive:
	mov edx, 0
	div ebx
	add dl, '0'
	push edx
	inc ecx

	test eax, eax
	jnz positive
write_loop:
	pop eax
	mov [edi], al
	inc edi
	loop write_loop

	mov BYTE ptr [edi], 0
	mov eax, edi
	sub eax, esi

	pop edi
	pop esi
	pop ebx
	ret
to_char ENDP

main PROC
	push 1251
	call SetConsoleOutputCP

	push arr_len
	push offset arr
	call getmin

	mov min_val, eax
	mov result, eax

	push arr_len
	push offset arr
	call getmax

	mov max_val, eax
	add result, eax

	push result
	call to_char                

	add eax, SIZEOF msg        
	mov ebx, eax                

	push STD_OUTPUT
	call GetStdHandle          

	; Вызов вывода на консоль
	push 0                      
	push OFFSET written         
	push ebx                   
	push OFFSET msg            
	push eax                 
	call WriteConsoleA

	push 0
	call ExitProcess          
main ENDP
end main
