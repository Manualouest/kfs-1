/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gdt.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eblondee <eblondee@student.42angouleme.fr  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:06:03 by eblondee          #+#    #+#             */
/*   Updated: 2026/11/30 20:23:09 by eblondee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <gdt.h>

extern void	gdt_flush(uint32_t gdt_ptr_addr);

static t_gdt_ptr gdt_ptr;

static void	gdt_set_gate(t_gdt_entry *gdt, uint8_t idx, uint32_t base,
                         uint32_t limit, uint8_t access, uint8_t gran)
{
	gdt[idx].base_low    = (base & 0xFFFF);
	gdt[idx].base_middle = (base >> 16) & 0xFF;
	gdt[idx].base_high   = (base >> 24) & 0xFF;

	gdt[idx].limit_low   = (limit & 0xFFFF);
	gdt[idx].granularity = ((limit >> 16) & 0x0F) | (gran & 0xF0);
	gdt[idx].access      = access;
}

void	init_gdt(void)
{
	volatile uintptr_t addr = GDT_ADDRESS;
	t_gdt_entry       *gdt  = (t_gdt_entry *)addr;

	gdt_ptr.limit = (sizeof(t_gdt_entry) * GDT_ENTRIES) - 1;
	gdt_ptr.base  = GDT_ADDRESS;

	gdt_set_gate(gdt, 0, 0, 0,          0x00, 0x00); // 0x00 : Null
	gdt_set_gate(gdt, 1, 0, 0xFFFFFFFF, 0x9A, 0xCF); // 0x08 : Kernel Code
	gdt_set_gate(gdt, 2, 0, 0xFFFFFFFF, 0x92, 0xCF); // 0x10 : Kernel Data
	gdt_set_gate(gdt, 3, 0, 0xFFFFFFFF, 0x92, 0xCF); // 0x18 : Kernel Stack
	gdt_set_gate(gdt, 4, 0, 0xFFFFFFFF, 0xFA, 0xCF); // 0x20 : User Code
	gdt_set_gate(gdt, 5, 0, 0xFFFFFFFF, 0xF2, 0xCF); // 0x28 : User Data
	gdt_set_gate(gdt, 6, 0, 0xFFFFFFFF, 0xF2, 0xCF); // 0x30 : User Stack

	gdt_flush((uint32_t)&gdt_ptr);
}
