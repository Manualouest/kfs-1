ENTRY(_start)

PHDRS
{
    text PT_LOAD FLAGS(5); /* 4 (Read) + 1 (Execute) = R E */
    rodata PT_LOAD FLAGS(4); /* 4 (Read)               = R-- */
    data PT_LOAD FLAGS(6); /* 4 (Read) + 2 (Write)   = RW  */
}

SECTIONS
{
    . = 2M;

    .text ALIGN(4K) :
    {
        KEEP(*(.multiboot))
        *(.text)
    } :text

	.rodata ALIGN(4K) :
	{
		*(.rodata*)
	} :rodata

    .data ALIGN(4K) :
    {
        *(.data)
    } :data

    .bss ALIGN(4K) :
    {
        *(COMMON)
        *(.bss)
    } :data
}
