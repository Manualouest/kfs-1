/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbirou <mbirou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:14:32 by mbirou            #+#    #+#             */
/*   Updated: 2026/12/03 20:44:10 by mbirou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <terminal.h>

size_t				raw_x;
size_t				raw_y;
volatile uint16_t	*visible_terminal = (uint16_t *)VGA_ADDRESS;
size_t				lines_start[FULL_HEIGHT];

size_t				scroll_y;
size_t				offset_y;
size_t				curr_window;
volatile uint16_t	windows[NB_WINDOWS][FULL_HEIGHT * FULL_WIDTH] = {0};

volatile uint16_t	clipboard[VGA_HEIGHT + 1][VGA_WIDTH + 1] = {0};

STATE				cursos_status;
char				command_buffer[FULL_HEIGHT * FULL_WIDTH + 1] = {0};
char				curr_command_buffer[FULL_HEIGHT * FULL_WIDTH + 1] = {0};
int					curr_cmd;
size_t				save_cursor_y;
size_t				save_scroll_y;
char				past_command_buffer[NB_SAVE_CMDS][FULL_HEIGHT * FULL_WIDTH + 1] = {0};


void	remove_cursor_char()
{
	if (visible_terminal[raw_y * VGA_WIDTH + raw_x] == EMPTY_CHAR_CUR)
		visible_terminal[raw_y * VGA_WIDTH + raw_x] = EMPTY_CHAR;
	else if (visible_terminal[raw_y * VGA_WIDTH + raw_x] == invert_color(EMPTY_CHAR_CUR))
		visible_terminal[raw_y * VGA_WIDTH + raw_x] = EMPTY_CHAR_HIGH;
}

void	verify_pos(void)
{
	if (raw_x >= VGA_WIDTH)
	{
		raw_x = 0;
		raw_y ++;
		set_cursor_pos(raw_x, raw_y);
	}
	if (raw_y >= VGA_HEIGHT)
	{
		evil_scroll_down();
		raw_y = VGA_HEIGHT - 1;
		set_cursor_pos(raw_x, raw_y);
	}
	move_writing_cursor(0);
}

static void	init_buffers(void)
{
	for (size_t index = 0; index < VGA_HEIGHT * VGA_WIDTH; ++index)
		visible_terminal[index] = EMPTY_CHAR;

	for (size_t window = 0; window < NB_WINDOWS; ++window)
		for (size_t index = 0; index < FULL_HEIGHT * FULL_WIDTH; ++index)
			windows[window][index] = EMPTY_CHAR;

	for (size_t i = 0; i < VGA_HEIGHT + 1; ++i)
		for (size_t ii = 0; ii < VGA_WIDTH + 1; ++ii)
			clipboard[i][ii] = encode_char(0, 0);

	raw_x = 0;
	raw_y = 0;
	move_writing_cursor(0);
}

void	init_terminal(void)
{
	raw_x = 0;
	raw_y = 0;
	scroll_y = 0;
	offset_y = 0;
	cursos_status = 1;
	curr_window = 0;
	curr_cmd = -1;
	save_cursor_y = 0;
	save_scroll_y = 0;

	init_buffers();
	toggle_cursor(ON);
	set_cursor_pos(0, 0);

	printk_color(RED, forty_two1);
	printk("\n\nthis is window 1");
	switch_window(1);
	printk_color(GREEN, forty_two2);
	printk("\n\nthis is window 2");
	switch_window(1);
	printk_color(CYAN, forty_two3);
	printk("\n\nthis is window 3");
	switch_window(1);
	printk_color(MAGENTA, forty_two4);
	printk("\n\nthis is window 4");
	switch_window(1);
	printk_color(BROWN, forty_two5);
	printk("\n\nthis is window 5");
	switch_window(1);
}
