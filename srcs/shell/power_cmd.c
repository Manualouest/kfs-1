/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   power_cmd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eblondee <eblondee@student.42angouleme.fr  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:08:37 by eblondee          #+#    #+#             */
/*   Updated: 2026/12/02 21:21:39 by eblondee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "kernel.h"

void	reboot_cmd(void)
{
	cpu_reset();
}

void	shutdown_cmd(void)
{
	cpu_shutdown();
}
