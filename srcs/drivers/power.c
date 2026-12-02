/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   power.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eblondee <eblondee@student.42angouleme.fr  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 20:58:56 by eblondee          #+#    #+#             */
/*   Updated: 2026/12/02 21:21:59 by eblondee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "kernel.h"

void cpu_reset(void)
{
	uint8_t good = 0x02;

	while (good & 0x02)
		good = read_port(0x64);

	write_port(0x64, 0xFE);

	struct {
		uint16_t limit;
		uint32_t base;
	} __attribute__((packed)) null_idt = { 0, 0 };

	__asm__ volatile (
		"lidt %0\n\t"
		"int $0x03\n\t"
		: : "m"(null_idt)
	);

	while (1)
		__asm__ volatile ("cli; hlt");
}

void cpu_shutdown(void)
{
	printk("Shutting down...\n");

	medium_write_port(0x604, 0x2000);

	printk("System halted. You can safely power off the machine.\n");
	while (1)
		__asm__ volatile ("cli; hlt");
}
