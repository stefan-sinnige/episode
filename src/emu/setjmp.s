;
; setjmp.s  --  ISO/IEC 9899:1999 (E)  -- Section 7.13
;
; Copyright (C) 2003 Stefan Sinnige.
; 
; This library is free software; you can redistribute it and/or
; modify it under the terms of the GNU Lesser General Public
; License as published by the Free Software Foundation; either
; version 2.1 of the License, or (at your option) any later version.
; 
; This library is distributed in the hope that it will be useful,
; but WITHOUT ANY WARRANTY; without even the implied warranty of
; MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
; Lesser General Public License for more details.
; 
; You should have received a copy of the GNU Lesser General Public
; License along with this library; if not, write to the Free Software
; Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
;

    .386
    .model flat, c
    .code

setjmp PROC
    push    ebp             ; Save ebp
    mov     ebp, esp        ; Let ebp point to the start of the stack
    push    edi             ; Save edi
    mov     edi, [ebp+8]    ; edi = jmp_buf
    mov     [edi   ], eax   ; Save eax
    mov     [edi+ 4], ebx   ; Save ebx
    mov     [edi+ 8], ecx   ; Save ecx
    mov     [edi+12], edx   ; Save edx
    mov     [edi+16], esi   ; Save esi
    mov     eax, [ebp- 4]   ; Save edi - value was pushed on the stack
    mov     [edi+20], eax
    mov     eax, [ebp   ]   ; Save ebp - value was pushed on the stack
    mov     [edi+24], eax
    mov     eax, ebp        ; Save esp - 
    add     eax, 8          ;            
    mov     [edi+28], eax   ;            
    mov     [edi+32], ds    ; Save ds
    mov     [edi+36], es    ; Save es
    mov     [edi+40], fs    ; Save fs
    mov     [edi+44], gs    ; Save gs
    mov     eax, [ebp+4]    ; Save eip - return value
    mov     [edi+48], eax
    pop     edi
    mov     esp, ebp
    pop     ebp
    mov     eax, 0          ; Return value
    ret
setjmp ENDP

longjmp PROC    
    mov     ebp, esp        ; Let ebp point to the start of the stack   
    mov     edi, [ebp+ 4]   ; edi = jmp_buf
    mov     eax, [ebp+ 8]   ; Restore eax to be the return value
    mov     ebx, [edi+ 4]   ; Restore ebx
    mov     ecx, [edi+ 8]   ; Restore ecx
    mov     edx, [edi+12]   ; Restore edx
    mov     edx, [edi+16]   ; Restore esi   
    mov     ebp, [edi+24]   ; Restore ebp
    mov     esp, [edi+28]   ; Restore esp
    mov     ds,  [edi+32]   ; Restore ds
    mov     es,  [edi+36]   ; Restore es
    mov     fs,  [edi+40]   ; Restore fs
    mov     gs,  [edi+44]   ; Restore gs    
    push    [edi+48]        ; Push the eip
    mov     edi, [edi+20]   ; Restore edi
    ret                     ; Jump to the pushed eip
longjmp ENDP

    END
