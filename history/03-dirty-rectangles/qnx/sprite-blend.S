/* Reference source for the byte-coded Quantum assembler routine in hw.a.
 * 80186 near Quantum C ABI: segment, source offset, destination, row bytes,
 * rows. DS restored; ES addresses caller data. Mask is source + 1440.
 * Assemble for verification with ia16-elf-as; native build uses hw.a only.
 */
.intel_syntax noprefix
.code16
.text
.global sprite_blend
sprite_blend:
 push bp
 mov bp,sp
 push ds
 push es
 push si
 push di
 push bx
 push cx
 push dx
 mov ax,ds
 mov es,ax
 mov ax,[bp+4]
 mov ds,ax
 mov si,[bp+6]
 mov bx,si
 add bx,1440
 mov di,[bp+8]
 mov dx,[bp+12]
row:
 mov cx,[bp+10]
pixel:
 mov al,es:[di]
 xor al,[si]
 and al,[bx]
 xor es:[di],al
 inc si
 inc bx
 inc di
 loop pixel
 add di,80
 sub di,[bp+10]
 dec dx
 jnz row
 pop dx
 pop cx
 pop bx
 pop di
 pop si
 pop es
 pop ds
 pop bp
 ret
