/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   writing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbirou <mbirou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 19:39:47 by mbirou            #+#    #+#             */
/*   Updated: 2026/12/03 20:50:06 by mbirou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <terminal.h>

inline uint16_t	encode_char(unsigned char c, uint8_t color)
{
	return (color << 8 | c);
}

static inline uint8_t	setup_color(uint8_t front, uint8_t back)
{
	return (back << 4 | front);
}

inline uint16_t	invert_color(uint16_t c)
{
	return (((c & 0b1111000000000000) >> 4) | ((c & 0b0000111100000000) << 4) | (c & 0b11111111));
}

void	newline(void)
{
	remove_cursor_char();
	raw_x = 0;
	raw_y ++;
	verify_pos();
	set_cursor_pos(raw_x, raw_y);
}

static int	is_special_char(unsigned char c)
{
	switch (c)
	{
		case '\n':
			newline();
			break;
		case '\t':
			tabulation();
			break;
		
		default:
			return (0);
	}
	return (1);
}

void	putchar_color(unsigned char c, uint8_t color)
{
	while (offset_y > 0)
		scroll_down();
	if (is_special_char(c))
		return ;

	visible_terminal[raw_y * VGA_WIDTH + raw_x] = encode_char(c, color);
	windows[curr_window][(raw_y + scroll_y) * FULL_WIDTH + raw_x] = encode_char(c, color);
	raw_x ++;
	move_cursor(1, 0);
	verify_pos();
}

void	putchar(unsigned char c)
{
	while (offset_y > 0)
		scroll_down();
	if (is_special_char(c))
		return ;

	visible_terminal[raw_y * VGA_WIDTH + raw_x] = encode_char(c, DEFAULT_COLOR);
	windows[curr_window][(raw_y + scroll_y) * FULL_WIDTH + raw_x] = encode_char(c, DEFAULT_COLOR);
	raw_x ++;
	move_cursor(1, 0);
	verify_pos();
}

void	write_color(const char *str, uint8_t color)
{
	for (size_t i = 0; str[i]; ++i)
		putchar_color(str[i], color);
}

void	write(const char *str)
{
	for (size_t i = 0; str[i]; ++i)
		putchar(str[i]);
}

void	tabulation(void)
{
	int	nb_spaces = ((raw_x + 4) & ~3) - raw_x;
	for (int i = 0; i < nb_spaces; ++i)
		putchar(' ');
	raw_x = (raw_x + 4) & ~3;
	verify_pos();
	set_cursor_pos(raw_x, raw_y);
}
