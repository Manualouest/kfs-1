/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kernel.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbirou <mbirou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 17:55:43 by mbirou            #+#    #+#             */
/*   Updated: 2026/12/03 20:58:04 by mbirou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef KERNEL_H
# define KERNEL_H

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

// ##################################################
// #			klib/kstr.c							#
// ##################################################
size_t	strlen(const char *str);
int	strcmp(const char *str1, const char *str2);


// ##################################################
// #			klib/printk.c						#
// ##################################################
# include <stdarg.h>

void printk(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
void printk_color(uint8_t color, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
void vprintk(uint8_t color, const char *fmt, va_list args);


// ##################################################
// #			klib/kmem.c							#
// ##################################################
void	*memset(void *s, int c, size_t n);
void	bzero(void *s, size_t n);
void	*memcpy(void *dest, const void *src, size_t n);
void	swap(void *a, void *b);


// ##################################################
// #			klib/cast.c							#
// ##################################################
int32_t	float_int_cast(float f);
#define int(f) float_int_cast(f)


// ##################################################
// #			drivers/power.c						#
// ##################################################
void	cpu_reset(void);
void	cpu_shutdown(void);


// ##################################################
// #			drivers/utils.c						#
// ##################################################
uint8_t	read_port(uint16_t port);
void	write_port(uint16_t port, uint8_t data);
void	medium_write_port(uint16_t port, uint16_t val);


// ##################################################
// #			drivers/devices/PS2/keyboard.c		#
// ##################################################
typedef enum	STATE_KEY
{
	INVALID,
	SHIFT	= 0b1,
	CAPS	= 0b10,
	NUM		= 0b100,
	CTRL	= 0b1000,
	ALT		= 0b10000,
	SCRL	= 0b100000
}	STATE_KEY;

int		setup_keyboard(void);
int		poll_keyboard(void);
STATE	get_state_key_status(STATE_KEY key);


// ##################################################
// #			drivers/devices/PS2/mouse.c			#
// ##################################################
int		activate_mouse(void);
int8_t	*get_highlight_start();
int8_t	*get_highlight_end();
int		poll_mouse(void);


// ##################################################
// #			drivers/devices/PS2/controller.c	#
// ##################################################
int		safe_write_port(uint16_t port, uint8_t data);
int		ACK_safe_write_port(uint16_t port, uint8_t data);
int		safe_write_port_second_device(uint16_t port, uint8_t data);
int		ACK_safe_write_port_second_device(uint16_t port, uint8_t data);
int		safe_read_port(uint16_t port);
void	flush(void);
int		init_devices(void);
int		poll(void);


// ##################################################
// #			shell/cmd.c							#
// ##################################################
void	launch_cmd(char *cmd);


// ##################################################
// #			shell/power_cmd.c					#
// ##################################################
void	reboot_cmd(void);
void	shutdown_cmd(void);


// ##################################################
// #			shell/stack_cmd.c					#
// ##################################################
void	stack_cmd(void);


// ##################################################
// #			shell/terminal_cmd.c				#
// ##################################################
void	clear_cmd(void);


// ##################################################
// #			terminal/clipboard.c				#
// ##################################################

void	clipboard_to_cursor();
void	region_to_clipboard(int8_t region_start[2], int8_t region_end[2]);
void	highlight_char(int8_t pos[2], STATE state);
void	highlight_region(int8_t highlight_start[2], int8_t highlight_end[2], STATE state);


// ##################################################
// #			terminal/command.c					#
// ##################################################

void	move_past_cmd(int move);
void	confirm_command(void);


// ##################################################
// #			terminal/cursor.c					#
// ##################################################

void	move_writing_cursor(int move_x);


// ##################################################
// #			terminal/editing.c					#
// ##################################################

void	clear_terminal(void);
void	erase_char(void);


// ##################################################
// #			terminal/setup.c					#
// ##################################################

void	init_terminal(void);


// ##################################################
// #			terminal/window.c					#
// ##################################################

void	switch_window(int way);
void	scroll_up(void);
void	scroll_down(void);


// ##################################################
// #			terminal/writing.c					#
// ##################################################

void		putchar_color(unsigned char c, uint8_t color);
void		putchar(unsigned char c);
void		write_color(const char *str, uint8_t color);
void		write(const char *str);
void		tabulation(void);

#endif
