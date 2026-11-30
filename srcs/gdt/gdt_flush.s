.section .text
.intel_syntax noprefix
.global gdt_flush
.type gdt_flush, @function

gdt_flush:
	mov eax, [esp + 4]      # Adresse de gdt_ptr passée sur la pile
	lgdt [eax]              # Enregistre la GDT dans le registre GDTR du CPU

	mov ax, 0x10            # 0x10 = Kernel Data
	mov ds, ax
	mov es, ax
	mov fs, ax
	mov gs, ax

	mov ax, 0x18            # 0x18 = Kernel Stack
	mov ss, ax

	jmp 0x08:.flush_cs
.flush_cs:
	ret

.section .note.GNU-stack,"",@progbits
