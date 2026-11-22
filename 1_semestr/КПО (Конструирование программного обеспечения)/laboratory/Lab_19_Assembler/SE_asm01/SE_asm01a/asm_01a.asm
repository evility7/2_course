.586
.model flat, stdcall

.CODE

PUBLIC getmin              

getmin PROC USES ebx esi pArr:DWORD, count:DWORD
	mov ebx, pArr
	mov esi, 0
	mov ecx, count
	mov eax, [ebx + esi]
	dec ecx
	jz done

	mov esi, 4
chicl:
	cmp eax, [ebx + esi]
	jle next
	mov eax, [ebx + esi]

next:
	add esi, 4
	loop chicl

done:
	ret
getmin ENDP

PUBLIC getmax

getmax PROC USES ebx esi pArr:DWORD, count:DWORD
	mov ebx, pArr
	mov esi, 0
	mov ecx, count
	mov eax, [ebx + esi]
	dec ecx
	jz done

	mov esi, 4
chicl:
	cmp eax, [ebx + esi]
	jge next
	mov eax, [ebx + esi]

next:
	add esi, 4
	loop chicl

done:
	ret
getmax ENDP

end                         
