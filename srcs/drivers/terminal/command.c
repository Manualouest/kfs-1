/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbirou <mbirou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:22:26 by mbirou            #+#    #+#             */
/*   Updated: 2026/12/03 20:31:13 by mbirou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "terminal.h"

char	*get_cmd()
{
	size_t	offset = writing_lines[curr_window][START] * VGA_WIDTH;
	size_t	i = offset;
	while (i < writing_lines[curr_window][END_Y] * VGA_WIDTH + writing_lines[curr_window][END_X])
	{
		command_buffer[i - offset] = (visible_terminal[i] & 0xFF);
		i ++;
	}
	command_buffer[i - offset] = 0;
	return (command_buffer);
}

static void	save_cmd(const char *cmd)
{
	if (cmd[0])
	{
		int	i = 0;
		for (i = NB_SAVE_CMDS - 1; i > 0; --i)
		{
			int	ii = 0;
			while (past_command_buffer[i - 1][ii])
			{
				past_command_buffer[i][ii] = past_command_buffer[i - 1][ii];
				ii ++;
			}
			past_command_buffer[i][ii] = 0;
		}
		i = 0;
		for (i = 0; cmd[i]; ++i)
			past_command_buffer[0][i] = cmd[i];
		past_command_buffer[0][i] = 0;
	}
}

void	move_past_cmd(int move)
{
	if (curr_cmd == -1 && move > 0)
	{
		char *cmd = get_cmd();
		int	i = 0;
		for (i = 0; cmd[i]; ++i)
			curr_command_buffer[i] = cmd[i];
		curr_command_buffer[i] = 0;
		move_writing_cursor(0);
	}

	if ((curr_cmd == -1 && move < 0)
	 	|| (curr_cmd == NB_SAVE_CMDS - 1 && move > 0)
		|| (curr_cmd + move != -1 && !past_command_buffer[curr_cmd + move][0]))
		return ;

	if (curr_cmd != -1)
	{
		char *cmd = get_cmd();
		int	i = 0;
		for (i = 0; cmd[i]; ++i)
			past_command_buffer[curr_cmd][i] = cmd[i];
		past_command_buffer[curr_cmd][i] = 0;
	}

	curr_cmd += move;

	clear_zone(0, writing_lines[curr_window][START], VGA_WIDTH, writing_lines[curr_window][END_Y]);

	set_pos(0, writing_lines[curr_window][START]);
	writing_lines[curr_window][END_X] = 0;
	writing_lines[curr_window][END_Y] = 0;

	if (curr_cmd == -1)
		write(curr_command_buffer);
	else
		write(past_command_buffer[curr_cmd]);
}

void	confirm_command(void)
{	
	raw_x = 0;

	char	*cmd = get_cmd();
	save_cmd(cmd);

	raw_y ++;
	verify_pos();
	set_cursor_pos(raw_x, raw_y);
	save_cursor_y = raw_y;
	save_scroll_y = scroll_y;
	curr_cmd = -1;

	launch_cmd(cmd);

	writing_lines[curr_window][START] = writing_lines[curr_window][END_Y];
	writing_lines[curr_window][END_X] = raw_x;
}