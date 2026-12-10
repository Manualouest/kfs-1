/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   editing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbirou <mbirou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:16:24 by mbirou            #+#    #+#             */
/*   Updated: 2026/12/03 20:33:27 by mbirou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <terminal.h>

void	clear_line(size_t target_y)
{
	size_t	offset = target_y * VGA_WIDTH;
	size_t	buffer_offset = offset + (scroll_y * FULL_WIDTH);
	for (size_t i = 0; i < VGA_WIDTH; ++i)
	{
		visible_terminal[offset + i] = EMPTY_CHAR;
		windows[curr_window][buffer_offset + i] = EMPTY_CHAR;
	}
	if (target_y == raw_y)
		raw_x = 0;
	move_writing_cursor(0);
}

void	clear_zone(size_t target_x, size_t target_y, size_t size_x, size_t size_y) // TODO Static
{
	for (size_t index_y = 0; index_y < size_y; ++index_y)
	{
		for (size_t index_x = 0; index_x < size_x; ++index_x)
		{
			if (target_y + index_y < VGA_HEIGHT)
				visible_terminal[(target_y + index_y) * VGA_WIDTH + (target_x + index_x)] = EMPTY_CHAR;
			windows[curr_window][(target_y + index_y + scroll_y) * FULL_WIDTH + (target_x + index_x)] = EMPTY_CHAR;
		}
	}
}
void	clear_terminal(void)
{
	for (size_t index = 0; index < VGA_HEIGHT * VGA_WIDTH; ++index)
		visible_terminal[index] = EMPTY_CHAR;

	for (size_t index = 0; index < FULL_HEIGHT * FULL_WIDTH; ++index)
		windows[curr_window][index] = EMPTY_CHAR;

	raw_x = 0;
	raw_y = 0;
	
	writing_lines[curr_window][START] = 0;
	writing_lines[curr_window][END_Y] = 0;
	writing_lines[curr_window][END_X] = 0;
	set_pos(0, 0);
}

static size_t	find_last_char(size_t line)
{
	size_t	line_x = VGA_WIDTH;

	for (; line_x > 0; --line_x)
		if (visible_terminal[line * VGA_WIDTH + line_x] != EMPTY_CHAR && visible_terminal[line * VGA_WIDTH + line_x] != EMPTY_CHAR_HIGH)
			break;
	return (line_x + (line_x != VGA_WIDTH - 1 && line_x != 0));
}

void	erase_char(void)
{
	if (raw_x == 0)
	{
		if (raw_y <= writing_lines[curr_window][START])
			return ;
		if (raw_y == 0)
			return ;
		raw_y --;
		raw_x = find_last_char(raw_y);
		writing_lines[curr_window][END_Y] = 0;
		writing_lines[curr_window][END_X] = raw_x;
		move_cursor(raw_x, -1);
		move_writing_cursor(0);
		visible_terminal[raw_y * VGA_WIDTH + raw_x] = EMPTY_CHAR;
		windows[curr_window][(raw_y + scroll_y) * FULL_WIDTH + raw_x] = EMPTY_CHAR;

		return ;
	}

	writing_lines[curr_window][END_X] -= 1;

	move_cursor(-1, 0);
	move_writing_cursor(-1);

	visible_terminal[raw_y * VGA_WIDTH + raw_x] = EMPTY_CHAR;
	windows[curr_window][(raw_y + scroll_y) * FULL_WIDTH + raw_x] = EMPTY_CHAR;
}
