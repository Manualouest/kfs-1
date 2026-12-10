/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   terminal.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbirou <mbirou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 19:39:58 by mbirou            #+#    #+#             */
/*   Updated: 2026/12/03 20:55:42 by mbirou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TERMINAL_H
# define TERMINAL_H

# include <art.h>

# include <stdint.h>
# include <stddef.h>

typedef enum	STATE
{
	OFF,
	ON
}	STATE;

enum vga_color {
	BLACK = 0,
	BLUE = 1,
	GREEN = 2,
	CYAN = 3,
	RED = 4,
	MAGENTA = 5,
	BROWN = 6,
	LIGHT_GREY = 7,
	DARK_GREY = 8,
	LIGHT_BLUE = 9,
	LIGHT_GREEN = 10,
	LIGHT_CYAN = 11,
	LIGHT_RED = 12,
	LIGHT_MAGENTA = 13,
	LIGHT_BROWN = 14,
	WHITE = 15,
};
# define DEFAULT_COLOR   	0b00001111			//(BLACK << 4 | WHITE)

# define VGA_WIDTH			80
# define VGA_HEIGHT			25
# define FULL_WIDTH			80
# define FULL_HEIGHT		100
# define NB_WINDOWS			5
# define NB_SAVE_CMDS		20
# define VGA_ADDRESS		0xB8000
# define EMPTY_CHAR			0b0000111100100000	// ' ' in FULL BLACK
# define EMPTY_CHAR_HIGH	0b1111111100100000	// ' ' in FULL WHITE
# define EMPTY_CHAR_CUR		0b0000111100100000	// ' ' in default color for the cursor

extern size_t				raw_x;
extern size_t				raw_y;
extern volatile uint16_t	*visible_terminal;
extern size_t				lines_start[FULL_HEIGHT];

extern size_t				scroll_y;
extern size_t				offset_y;
extern size_t				curr_window;
extern volatile uint16_t	windows[NB_WINDOWS][FULL_HEIGHT * FULL_WIDTH];

extern volatile uint16_t	clipboard[VGA_HEIGHT + 1][VGA_WIDTH + 1];

extern STATE				cursos_status;
extern char					command_buffer[FULL_HEIGHT * FULL_WIDTH + 1];
extern char					curr_command_buffer[FULL_HEIGHT * FULL_WIDTH + 1];
extern int					curr_cmd;
extern size_t				save_cursor_y;
extern size_t				save_scroll_y;
extern char					past_command_buffer[NB_SAVE_CMDS][FULL_HEIGHT * FULL_WIDTH + 1];

extern size_t				writing_lines[NB_WINDOWS][3];

enum stend {
	START = 0,
	END_Y = 1,
	END_X = 2,
};


// ##################################################
// #			external utils						#
// ##################################################

void	launch_cmd(char *cmd);
uint8_t	read_port(uint16_t port);
void	write_port(uint16_t port, uint8_t data);
void	printk(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
void	printk_color(uint8_t color, const char *fmt, ...) __attribute__((format(printf, 2, 3)));


// ##################################################
// #			clipboard.c							#
// ##################################################

void	clipboard_to_cursor();
void	region_to_clipboard(int8_t region_start[2], int8_t region_end[2]);
void	highlight_char(int8_t pos[2], STATE state);
void	highlight_region(int8_t highlight_start[2], int8_t highlight_end[2], STATE state);


// ##################################################
// #			command.c							#
// ##################################################

void	move_past_cmd(int move);
void	confirm_command(void);


// ##################################################
// #			cursor.c							#
// ##################################################

void	toggle_cursor(STATE status);
void	set_cursor_pos(int x, int y);
void	move_cursor(int move_x, int move_y);
void	move_writing_cursor(int move_x);
void	set_pos(size_t nx, size_t ny);


// ##################################################
// #			editing.c							#
// ##################################################

void	clear_line(size_t target_y);
void	clear_zone(size_t target_x, size_t target_y, size_t size_x, size_t size_y);
void	clear_terminal(void);
void	erase_char(void);


// ##################################################
// #			setup.c								#
// ##################################################

void	remove_cursor_char();
void	verify_pos(void);
void	init_terminal(void);


// ##################################################
// #			window.c							#
// ##################################################

void	switch_window(int way);
void	scroll_up(void);
void	scroll_down(void);
void	evil_scroll_down(void);


// ##################################################
// #			writing.c							#
// ##################################################

uint16_t	encode_char(unsigned char c, uint8_t color);
void		newline(void);
uint16_t	invert_color(uint16_t c);
void		putchar_color(unsigned char c, uint8_t color);
void		putchar(unsigned char c);
void		write_color(const char *str, uint8_t color);
void		write(const char *str);
void		tabulation(void);

#endif