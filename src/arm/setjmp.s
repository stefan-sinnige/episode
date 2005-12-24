@
@ setjmp.s  --  ISO/IEC 9899:1999 (E)  -- Section 7.13
@
@ Copyright (C) 2003 Stefan Sinnige.
@ 
@ This library is free software; you can redistribute it and/or
@ modify it under the terms of the GNU Lesser General Public
@ License as published by the Free Software Foundation; either
@ version 2.1 of the License, or (at your option) any later version.
@ 
@ This library is distributed in the hope that it will be useful,
@ but WITHOUT ANY WARRANTY; without even the implied warranty of
@ MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
@ Lesser General Public License for more details.
@ 
@ You should have received a copy of the GNU Lesser General Public
@ License along with this library; if not, write to the Free Software
@ Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
@

@
@ int /* R0 */ setjmp (unsigned long *jmp_buf /* R0 */)
@

    .global setjmp
setjmp:
    stmia   r0, {r4-r14}        @ Store register R4-R14 at jmp_buf. R14=lr
    mov     r0, #0              @ Setup the return value in R0
    mov     pc, lr              @ Return from function

@
@ void longjmp(unsigned long *jmp_buf /* R0 */, int val /* R1 */ )
@

    .global longjmp
longjmp:
    ldmia   r0, {r4-r14}        @ Load registers R4-R14 from jmp_buf
    mov     r0, r1              @ Setup the 'setjmp' return value
    mov     pc, lr              @ Return from function (lr=R14 from jmp_buf)

