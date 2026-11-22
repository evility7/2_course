.586P                                       ; система команд (Pentium)
.MODEL FLAT, STDCALL                        ; модель памяти, соглашение о вызовах
includelib kernel32.lib                     ; библиотека KERNEL32
includelib user32.lib                       ; библиотека USER32 (для MessageBoxA)

ExitProcess PROTO : DWORD                   ; прототип функции завершения процесса
MessageBoxA PROTO : DWORD, : DWORD, : DWORD, : DWORD ; прототип API-функции MessageBoxA

.STACK 4096                                 ; размер стека

.DATA
STR1        BYTE     "Филон Алина Алесеевна 2-6", 0 ; Заголовок окна (ФИО, курс, группа)
myBytes     BYTE     10h, 20h, 30h, 40h
myWords     WORD     8Ah, 3Bh, 44h, 5Fh, 99h
myDoubles   DWORD    1, 2, 3, 4, 5, 6, 7
myPointer   DWORD    OFFSET myDoubles
suma        DWORD    0

; Строка сообщения для MessageBoxA
msg         BYTE     "Результат проверки на ноль: "
isChange    BYTE     ?, 0                   

.CODE                                       
main PROC                                   
START:

    mov ESI, OFFSET myWords
    mov AX, [ESI + 4]                       ; AX = 0044h (68)
    mov BX, [ESI + 2]                       ; BX = 003Bh (59)
               

    mov eax, 0                             
    mov ecx, LENGTHOF myDoubles             
    mov ebx, 1                              ; 1 - нет нулей, 0 - есть ноль
    mov esi, myPointer                   

myLoop:
    mov edx, [esi]                          ; Читаем элемент массива
    add eax, edx                            ; Прибавляем к сумме
    
    cmp edx, 0                              ; Проверяем на равенство нулю
    jne skipZero                         
    mov ebx, 0                             

skipZero:
    add esi, 4                              ; Переход к следующему элементу (4 байта)
    loop myLoop

    mov suma, eax                           ; Сохраняем сумму в переменную

    add ebx, '0'
    mov isChange, bl                        ; Записываем символ в строку msg

    ; Вывод окна с результатом
    INVOKE MessageBoxA, 0, OFFSET msg, OFFSET STR1, 0

    INVOKE ExitProcess, 0                   
main ENDP                                   
END main