/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_cmd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eblondee <eblondee@student.42angouleme.fr  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 20:54:23 by eblondee          #+#    #+#             */
/*   Updated: 2026/12/01 20:54:28 by eblondee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <kernel.h>

#define STACK_DUMP_BYTES 128
#define MAX_TRACE_FRAMES 6

static void print_backtrace(uint32_t ebp)
{
	uint32_t *frame = (uint32_t *)(uintptr_t)ebp;

	printk("--- Call Trace ---\n");
	for (int i = 0; i < MAX_TRACE_FRAMES && frame != NULL; ++i)
	{
		uint32_t next_ebp = frame[0];
		uint32_t ret_eip  = frame[1];

		if (ret_eip == 0)
			break;

		printk("  #%d  EIP: %p  (EBP: %p)\n",
			i, (void *)(uintptr_t)ret_eip, (void *)frame);

		if (next_ebp <= (uint32_t)(uintptr_t)frame)
			break;
		frame = (uint32_t *)(uintptr_t)next_ebp;
	}
}

void stack_cmd(void)
{
	uint32_t esp;
	uint32_t ebp;
	uint16_t ss;

	asm volatile (
		"movl %%esp, %0\n\t"
		"movl %%ebp, %1\n\t"
		"movw %%ss,  %2\n\t"
		: "=r"(esp), "=r"(ebp), "=r"(ss)
	);

	printk("\n=== KERNEL STACK ===\n");
	printk("SS: 0x%x | ESP: %p | EBP: %p\n",
		ss, (void *)(uintptr_t)esp, (void *)(uintptr_t)ebp);

	print_backtrace(ebp);

	printk("--- Stack Dump (128B) ---\n");
	uint32_t start = esp & ~0x07;
	uint32_t end   = start + STACK_DUMP_BYTES;

	for (uint32_t addr = start; addr < end; addr += 8)
	{
		uint32_t *words = (uint32_t *)(uintptr_t)addr;
		uint8_t  *bytes = (uint8_t *)(uintptr_t)addr;

		printk("%p: %p %p |",
			(void *)words,
			(void *)(uintptr_t)words[0],
			(void *)(uintptr_t)words[1]);

		for (int i = 0; i < 8; ++i)
		{
			char c = (bytes[i] >= 32 && bytes[i] <= 126) ? bytes[i] : '.';
			printk("%c", c);
		}

		if (esp >= addr && esp < addr + 8)
			printk(" <-ESP");
		if (ebp >= addr && ebp < addr + 8)
			printk(" <-EBP");

		printk("\n");
	}
}
