[bits 32]
[global _start]
[extern kmain]    ; استدعاء دالة C (مع الشرطة السفلية الخاصة بـ Windows GCC)

_start:
call kmain        ; القفز إلى كود C
jmp $              ; حلقة توقف إذا انتهت الدالة