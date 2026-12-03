/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cursor.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbirou <mbirou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:12:29 by mbirou            #+#    #+#             */
/*   Updated: 2026/12/03 20:48:29 by mbirou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <terminal.h>

void	toggle_cursor(STATE status)
{
	cursos_status = status;
	if (cursos_status)
	{
		write_port(0x3D4, 0x0A);
		uint8_t cursor_start = read_port(0x3D5);
		write_port(0x3D5, cursor_start & ~0x20);
	}
	else
	{
		write_port(0x3D4, 0x0A);
		uint8_t cursor_start = read_port(0x3D5);
		write_port(0x3D5, cursor_start | 0x20);
	}
}

void	set_cursor_pos(int x, int y)
{
	uint16_t pos = y * VGA_WIDTH + x;

	write_port(0x3D4, 0x0F);
	write_port(0x3D5, (pos & 0xFF));
	write_port(0x3D4, 0x0E);
	write_port(0x3D5, ((pos >> 8) & 0xFF));
}

static uint16_t	get_cursor_pos(void)
{
    uint16_t pos = 0;
    write_port(0x3D4, 0x0F);
    pos |= read_port(0x3D5);
    write_port(0x3D4, 0x0E);
    pos |= ((uint16_t)read_port(0x3D5)) << 8;
    return pos;
}

void	move_cursor(int move_x, int move_y)
{
	uint16_t	raw_pos = get_cursor_pos();
	int			pos_x = (int)(raw_pos % VGA_WIDTH);
	int			pos_y = (int)(raw_pos / VGA_WIDTH);

	pos_x += move_x;
	pos_y += move_y;

	if (pos_x < 0 || pos_y < 0)
		return ;
	if (pos_x >= VGA_WIDTH)
		pos_x = VGA_WIDTH - 1;

	set_cursor_pos(pos_x, pos_y);
}

void	move_writing_cursor(int move_x)
{
	if ((raw_x == 0 && move_x < 0)
		|| (raw_x == VGA_WIDTH - 1 && move_x > 0))
		return ;
	
	if (move_x > 0 && visible_terminal[raw_y * VGA_WIDTH + raw_x] == EMPTY_CHAR_CUR
		&& (visible_terminal[raw_y * VGA_WIDTH + raw_x + move_x] == EMPTY_CHAR
			|| visible_terminal[raw_y * VGA_WIDTH + raw_x + move_x] == EMPTY_CHAR_HIGH))
		return ;

	remove_cursor_char();

	raw_x += move_x;

	if (visible_terminal[raw_y * VGA_WIDTH + raw_x] == EMPTY_CHAR)
		visible_terminal[raw_y * VGA_WIDTH + raw_x] = EMPTY_CHAR_CUR;
	else if (visible_terminal[raw_y * VGA_WIDTH + raw_x] == EMPTY_CHAR_HIGH)
		visible_terminal[raw_y * VGA_WIDTH + raw_x] = invert_color(EMPTY_CHAR_CUR);

	set_cursor_pos(raw_x, raw_y);
}

void	set_pos(size_t nx, size_t ny)
{
	raw_x = nx;
	raw_y = ny;
	verify_pos();
	set_cursor_pos(raw_x, raw_y);
}
