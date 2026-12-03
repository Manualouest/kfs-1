/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kernel.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbirou <mbirou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:26:55 by mbirou            #+#    #+#             */
/*   Updated: 2026/12/03 18:33:24 by eblondee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <kernel.h>
#include <gdt.h>

void	kmain(void)
{
	init_gdt();
	init_terminal();

	if (!init_devices())
	{
		printk_color(RED, "Devices failed to initialise.\n");
		return ;
	}

	int	status = poll();
	while (status)
		status = poll();
	if (status == 0)
		printk_color(RED, "Devices error 6 | 7 happened.\n");
	else if (status == -1)
		printk_color(RED, "Timeout happened on a device.\n");
}
