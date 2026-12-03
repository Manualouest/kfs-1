/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbirou <mbirou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:08:36 by mbirou            #+#    #+#             */
/*   Updated: 2026/12/03 20:44:46 by mbirou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <terminal.h>

void	switch_window(int way)
{
	if (curr_window == 0 && way < 0)
		curr_window = NB_WINDOWS - 1;
	else
		curr_window += way;
	if (curr_window >= NB_WINDOWS)
		curr_window = 0;
	
	for (size_t index = 0; index < VGA_HEIGHT * VGA_WIDTH; ++index)
		visible_terminal[index] = EMPTY_CHAR;

	set_pos(0, 0);
	scroll_y = 0;
	offset_y = 0;

	int	len = FULL_HEIGHT * FULL_WIDTH - 1;
	while (len >= 0 && (windows[curr_window][len] == EMPTY_CHAR
			|| windows[curr_window][len] == EMPTY_CHAR_HIGH))
		len --;
	int	i = 0;
	while (i <= len)
	{
		putchar_color(windows[curr_window][i], windows[curr_window][i] >> 8);
		i ++;
	}
	set_pos(raw_x, raw_y);
}

void	scroll_up(void)
{
	if (scroll_y == 0)
		return ;
	remove_cursor_char();
	scroll_y --;
	offset_y ++;

	size_t	buffer_offset = scroll_y * FULL_WIDTH;
	for (size_t i = 0; i < VGA_HEIGHT * VGA_WIDTH; ++i)
		visible_terminal[i] = windows[curr_window][buffer_offset + i];

	move_cursor(0, 1);
	move_writing_cursor(0);
}

void	scroll_down(void)
{
	if (scroll_y == FULL_HEIGHT - VGA_HEIGHT || offset_y == 0)
		return ;
	remove_cursor_char();
	scroll_y ++;
	offset_y --;

	size_t	buffer_offset = scroll_y * FULL_WIDTH;
	for (size_t i = 0; i < VGA_HEIGHT * VGA_WIDTH; ++i)
		visible_terminal[i] = windows[curr_window][buffer_offset + i];

	move_cursor(0, -1);
	move_writing_cursor(0);
}

void	evil_scroll_down(void)
{
	if (scroll_y == FULL_HEIGHT - VGA_HEIGHT)
	{
		for (size_t i = 0; i < FULL_HEIGHT * FULL_WIDTH - FULL_WIDTH; ++i)
			windows[curr_window][i] = windows[curr_window][i + FULL_WIDTH];
		clear_line(VGA_HEIGHT - 1);
		size_t	buffer_offset = scroll_y * FULL_WIDTH;
		for (size_t i = 0; i < VGA_HEIGHT * VGA_WIDTH; ++i)
			visible_terminal[i] = windows[curr_window][buffer_offset + i];
		return ;
	}
	remove_cursor_char();
	scroll_y ++;

	size_t	buffer_offset = scroll_y * FULL_WIDTH;
	for (size_t i = 0; i < VGA_HEIGHT * VGA_WIDTH; ++i)
		visible_terminal[i] = windows[curr_window][buffer_offset + i];

	move_cursor(0, 1);
	move_writing_cursor(0);
}
