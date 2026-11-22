.586P
.MODEL FLAT, STDCALL
.STACK 4096
.CONST
.DATA

type_log_1 SDWORD -123456    ; переменная типа long (4 байта)
type_log_2 SDWORD 0    ; переменная типа long (4 байта)
type_log_3 SDWORD 2147483647    ; переменная типа long (4 байта)
type_log_4 SDWORD -2147483648    ; переменная типа long (4 байта)
lit_byte_1 BYTE 0  ; Беззнаковый литерал (1 байт)
lit_byte_2 BYTE 200  ; Беззнаковый литерал (1 байт)
lit_byte_3 BYTE 255  ; Беззнаковый литерал (1 байт)

.CODE
main PROC
START:
    mov eax, type_log_1         ; Загружаем long в регистр EAX
    mov bl, lit_byte_1          ; Загружаем литерал в регистр BL
    ret
main ENDP
end main
