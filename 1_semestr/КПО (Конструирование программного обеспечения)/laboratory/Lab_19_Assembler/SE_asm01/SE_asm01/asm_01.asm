.586
.model flat, stdcall
includelib kernel32.lib
ExitProcess PROTO : DWORD

.STACK 4096

.CONST

.DATA

arr SDWORD 10, 2, 15, 34, 2, 1,6, 7, 8, 9
arr_len DWORD LENGTHOF arr
min_val SDWORD ?

.CODE

getmin PROC pArr:DWORD, count:DWORD
	mov ebx, pArr
	mov esi, 0
	mov ecx, count
	mov eax, [ebx + esi]

	dec ecx;
	jz done

	mov esi, 4

	chicl:
		cmp eax, [ebx + esi]
		jle next;
		mov eax, [ebx + esi]

		next:
		add esi, 4
		loop chicl;
	
	done:
		ret
getmin ENDP

main PROC

	push arr_len
	push offset arr

	call getmin

	mov min_val, eax
	push 0
	call ExitProcess
main ENDP

end main