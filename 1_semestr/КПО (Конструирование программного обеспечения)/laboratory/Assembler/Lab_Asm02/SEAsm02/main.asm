.586P                                      ; система команд(процессор Pentium)
.MODEL FLAT, STDCALL                       ; модель памяти, соглашение о вызовах
includelib kernel32.lib                    ; компановщику: компоновать с kernel32

ExitProcess PROTO : DWORD                  ; прототип функции для завершения процесса Windows
MessageBoxA PROTO : DWORD, : DWORD, : DWORD, : DWORD ; прототип API-функции MessageBoxA

.STACK 4096                                ; выделение стека

.CONST                                     ; сегмент констант

.DATA
STR1    byte "Вывод результатов", 0
num1    byte 4
num2    byte 3 

msg     byte "Результат сложения = "
digit   byte ?                           
        byte 0                             

.CODE                                      
main PROC                                  
START :

mov al, num1                            
add al, num2                            
add al, '0'                                ; Превращаем в символ
mov digit, al                             

INVOKE MessageBoxA, 0, OFFSET msg, OFFSET STR1, 0

        push  - 1                          
        call ExitProcess                   
main ENDP                                  
end main