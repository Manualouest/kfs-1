/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eblondee <eblondee@student.42angouleme.fr  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:47:40 by eblondee          #+#    #+#             */
/*   Updated: 2026/12/03 18:43:19 by eblondee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <kernel.h>

void	launch_cmd(char *cmd)
{
	if (strcmp(cmd, "print_stack") == 0)
		stack_cmd();
	else if (strcmp(cmd, "reboot") == 0)
		reboot_cmd();
	else if (strcmp(cmd, "shutdown") == 0)
		shutdown_cmd();
	else if (strcmp(cmd, "clear") == 0)
		clear_cmd();
}
