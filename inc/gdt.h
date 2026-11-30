/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gdt.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eblondee <eblondee@student.42angouleme.fr  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:03:58 by eblondee          #+#    #+#             */
/*   Updated: 2026/11/30 20:05:25 by eblondee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GDT_H
# define GDT_H

# include <stdint.h>

# define GDT_ADDRESS 0x00000800
# define GDT_ENTRIES 7

typedef struct s_gdt_entry
{
	uint16_t limit_low;
	uint16_t base_low;
	uint8_t  base_middle;
	uint8_t  access;
	uint8_t  granularity;
	uint8_t  base_high;
} __attribute__((packed)) t_gdt_entry;

typedef struct s_gdt_ptr
{
	uint16_t limit;
	uint32_t base;
} __attribute__((packed)) t_gdt_ptr;

void	init_gdt(void);

#endif
