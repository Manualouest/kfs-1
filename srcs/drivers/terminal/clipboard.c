/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clipboard.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbirou <mbirou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:18:02 by mbirou            #+#    #+#             */
/*   Updated: 2026/12/03 20:34:35 by mbirou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <terminal.h>

void	clipboard_to_cursor()
{
	remove_cursor_char();
	for (size_t i = 0; i < VGA_HEIGHT; ++i)
	{
		for (size_t ii = 0; clipboard[i][ii]; ++ii)
			putchar_color(clipboard[i][ii], clipboard[i][ii] >> 8);
		if (clipboard[i + 1][0])
			newline();
	}
}

void	region_to_clipboard(int8_t region_start[2], int8_t region_end[2])
{
	remove_cursor_char();
	int8_t	start[2] = {region_start[0], region_start[1]};
	int8_t	end[2] = {region_end[0], region_end[1]};
	if (start[1] == end[1] && start[0] > end[0])
	{
		uint8_t	tmp = start[0];
		start[0] = end[0];
		end[0] = tmp;
	}
	if (start[1] > end[1])
	{
		uint8_t	tmp = start[1];
		start[1] = end[1];
		end[1] = tmp;
		tmp = start[0];
		start[0] = end[0];
		end[0] = tmp;
	}

	for (size_t i = 0; i < VGA_HEIGHT; ++i)
		for (size_t ii = 0; ii < VGA_WIDTH; ++ii)
			clipboard[i][ii] = 0;

	int	clip_i = end[1] - start[1];
	int	clip_ii = end[0];
	if (start[1] == end[1])
		clip_ii = end[0] - start[0];
	int	in_empty = 1;
	for (int i = end[1] * VGA_WIDTH + end[0]; i >= start[1] * VGA_WIDTH + start[0]; --i)
	{
		if (in_empty && (visible_terminal[i] == EMPTY_CHAR || visible_terminal[i] == EMPTY_CHAR_HIGH))
			clipboard[clip_i][clip_ii] = 0;
		else
		{
			in_empty = 0;
			if (visible_terminal[i] >> 12)
				clipboard[clip_i][clip_ii] = invert_color(visible_terminal[i]);
			else
				clipboard[clip_i][clip_ii] = visible_terminal[i];
		}
		clip_ii --;
		if (clip_ii < 0)
		{
			clip_i --;
			clip_ii = VGA_WIDTH - 1;
			in_empty = 1;
		}
	}
	move_writing_cursor(0);
}

void	highlight_char(int8_t pos[2], STATE state)
{
	if (state && visible_terminal[pos[1] * VGA_WIDTH + pos[0]] == EMPTY_CHAR)
		visible_terminal[pos[1] * VGA_WIDTH + pos[0]] = EMPTY_CHAR_HIGH;
	else if (!state && visible_terminal[pos[1] * VGA_WIDTH + pos[0]] == EMPTY_CHAR_HIGH)
		visible_terminal[pos[1] * VGA_WIDTH + pos[0]] = EMPTY_CHAR;
	if (state && !(visible_terminal[pos[1] * VGA_WIDTH + pos[0]] >> 12))
		visible_terminal[pos[1] * VGA_WIDTH + pos[0]] = invert_color(visible_terminal[pos[1] * VGA_WIDTH + pos[0]]);
	else if (!state && (visible_terminal[pos[1] * VGA_WIDTH + pos[0]] >> 12))
		visible_terminal[pos[1] * VGA_WIDTH + pos[0]] = invert_color(visible_terminal[pos[1] * VGA_WIDTH + pos[0]]);
}

void	highlight_region(int8_t highlight_start[2], int8_t highlight_end[2], STATE state)
{
	int8_t	start[2] = {highlight_start[0], highlight_start[1]};
	int8_t	end[2] = {highlight_end[0], highlight_end[1]};
	if (start[1] == end[1] && start[0] > end[0])
	{
		uint8_t	tmp = start[0];
		start[0] = end[0];
		end[0] = tmp;
	}
	if (start[1] > end[1])
	{
		uint8_t	tmp = start[1];
		start[1] = end[1];
		end[1] = tmp;
		tmp = start[0];
		start[0] = end[0];
		end[0] = tmp;
	}
	for (int i = start[1] * VGA_WIDTH + start[0]; i <= end[1] * VGA_WIDTH + end[0]; ++i)
	{
		if (state && visible_terminal[i] == EMPTY_CHAR)
			visible_terminal[i] = EMPTY_CHAR_HIGH;
		else if (!state && visible_terminal[i] == EMPTY_CHAR_HIGH)
			visible_terminal[i] = EMPTY_CHAR;
		else if (state && !(visible_terminal[i] >> 12))
			visible_terminal[i] = invert_color(visible_terminal[i]);
		else if (!state && (visible_terminal[i] >> 12))
			visible_terminal[i] = invert_color(visible_terminal[i]);
	}
}
