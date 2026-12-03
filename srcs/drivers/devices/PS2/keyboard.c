/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyboard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbirou <mbirou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:24:49 by mbirou            #+#    #+#             */
/*   Updated: 2026/12/03 19:03:41 by mbirou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <kernel.h>


enum KEYS{	NONE, KEY_ESCAPE, KEY_1, KEY_2, KEY_3, KEY_4, KEY_5, KEY_6, KEY_7, KEY_8, KEY_9, KEY_0, KEY_MINUS, KEY_EQUAL, KEY_BACKSPACE, KEY_TAB,
			KEY_Q, KEY_W, KEY_E, KEY_R, KEY_T, KEY_Y, KEY_U, KEY_I, KEY_O, KEY_P, KEY_LEFT_BRAQUET, KEY_RIGHT_BRAQUET, KEY_ENTER, KEY_LEFT_CTRL,
			KEY_A, KEY_S, KEY_D, KEY_F, KEY_G, KEY_H, KEY_J, KEY_K, KEY_L, KEY_SEMICOLON, KEY_SINGLE_QUOTE, KEY_BACK_TICK, KEY_LEFT_SHIFT, KEY_BACK_SLASH,
			KEY_Z, KEY_X, KEY_C, KEY_V, KEY_B, KEY_N, KEY_M, KEY_COMA, KEY_DOT, KEY_SLASH, KEY_RIGHT_SHIFT, KEY_KP_MULT, KEY_LEFT_ALT, KEY_SPACE,
			KEY_CAPS_LOCK, KEY_F1, KEY_F2, KEY_F3, KEY_F4, KEY_F5, KEY_F6, KEY_F7, KEY_F8, KEY_F9, KEY_F10, KEY_NUM_LOCK, KEY_SCROLL_LOCK,
			KEY_KP_7, KEY_KP_8, KEY_KP_9, KEY_KP_SUB, KEY_KP_4, KEY_KP_5, KEY_KP_6, KEY_KP_ADD, KEY_KP_1, KEY_KP_2, KEY_KP_3, KEY_KP_0,
			KEY_KP_DOT, BAD, BAD1, BAD2, KEY_F11, KEY_F12 };

enum SPECIAL_KEYS{	KEY_KP_ENTER = 0x1C, KEY_UP = 0xC8, KEY_PG_UP = 0x49, KEY_LEFT = 0xCB, KEY_RIGHT = 0xCD, KEY_DOWN = 0xD0, KEY_PG_DOWN = 0x51};

static const char	*key_values[89] = {	"BAD", "ESCAPE", "1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "-", "=", "BACKSPACE", "TAB",
									"q", "w", "e", "r", "t", "y", "u", "i", "o", "p", "[", "]", "ENTER", "LEFT_CTRL",
									"a", "s", "d", "f", "g", "h", "j", "k", "l", ";", "'", "`", "LEFT_SHIFT", "\\",
									"z", "x", "c", "v", "b", "n", "m", ",", ".", "/", "RIGHT_SHIFT", "*", "LEFT_ALT", " ", "CAPS_LOCK",
									"F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "F10", "NUM_LOCK", "SCROLL_LOCK",
									"7", "8", "9", "-", "4", "5", "6", "+", "1", "2", "3", "0", ".", "BAD", "BAD", "BAD", "F11", "F12"};

static const char	*shift_value[89] = { "BAD", "ESCAPE", "!", "@", "#", "$", "%", "^", "&", "*", "(", ")", "_", "+", "BACKSPACE", "TAB",
									"Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", "{", "}", "ENTER", "LEFT_CTRL",
									"A", "S", "D", "F", "G", "H", "J", "K", "L", ":", "\"", "~", "LEFT_SHIFT", "|",
									"Z", "X", "C", "V", "B", "N", "M", "<", ">", "?", "RIGHT_SHIFT", "*", "LEFT_ALT", " ", "CAPS_LOCK",
									"F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "F10", "NUM_LOCK", "SCROLL_LOCK",
									"7", "8", "9", "-", "4", "5", "6", "+", "1", "2", "3", "0", ".", "BAD", "BAD", "BAD", "F11", "F12"};

static uint8_t	keyboard_state = 0;


inline STATE	get_state_key_status(STATE_KEY key)
{
	return ((keyboard_state & key) != 0);
}

static inline void	set_state_key_status(STATE_KEY key, STATE state)
{
	keyboard_state = (keyboard_state & ~key) | (state ? 0xFF & key : 0);
}

int	setup_keyboard(void)
{
	set_state_key_status(NUM, ON);
	// set scan code to 1 -> this changes the code made by keys
	if (ACK_safe_write_port(0x60, 0xF0) == -1)
		return (0);
	if (ACK_safe_write_port(0x60, 1) == -1)
		return (0);
	return (1);
}

static int	second_special_keys(uint8_t keycode)
{
	switch (keycode)
	{
		case KEY_KP_ENTER:
			if (!get_state_key_status(CTRL | ALT))
				confirm_command();
			break;
		case KEY_UP: case KEY_PG_UP:
			move_past_cmd(1);
			break;
		case KEY_LEFT:
			move_writing_cursor(-1);
			break;
		case KEY_RIGHT:
			move_writing_cursor(1);
			break;
		case KEY_DOWN: case KEY_PG_DOWN:
			move_past_cmd(-1);
			break;
		
		default:
			return (0);
	}
	return (1);
}

static int	special_keys(uint8_t keycode)
{
	switch (keycode)
	{
		case 0xE0:
			int	new_code = safe_read_port(0x60);
			if (new_code == -1)
				return (-1);
			return (second_special_keys(new_code));
		case KEY_BACKSPACE:
			if (!get_state_key_status(CTRL | ALT))
				erase_char();
			break;
		case KEY_TAB:
			if (get_state_key_status(ALT))
			{
				if (get_state_key_status(SHIFT))
					switch_window(-1);
				else
					switch_window(1);
			}
			else if (!get_state_key_status(CTRL))
				tabulation();
			break;
		case KEY_ENTER:
			if (!get_state_key_status(CTRL | ALT))
				confirm_command();
			break ;

		case KEY_LEFT_CTRL:
			set_state_key_status(CTRL, ON);
			break ;
		case KEY_LEFT_SHIFT: case KEY_RIGHT_SHIFT:
			set_state_key_status(SHIFT, ON);
			break ;
		case KEY_LEFT_ALT:
			set_state_key_status(ALT, ON);
			break ;
		case KEY_CAPS_LOCK:
			set_state_key_status(CAPS, !get_state_key_status(CAPS));
			break ;
		case KEY_NUM_LOCK:
			set_state_key_status(NUM, !get_state_key_status(NUM));
			break ;
		case KEY_SCROLL_LOCK:
			set_state_key_status(SCRL, !get_state_key_status(SCRL));
			break ;

		case KEY_F1: case KEY_F2: case KEY_F3: case KEY_F4: case KEY_F5: case KEY_F6:
		case KEY_F7: case KEY_F8: case KEY_F9: case KEY_F10: case KEY_F11: case KEY_F12:
		case NONE: case BAD: case BAD1: case BAD2:
			break;

		default:
			if (keycode > KEY_F12)
				break;
			return (0);
	}
	if (keycode > KEY_F12)
	{
		keycode -= 0x80;
		switch (keycode)
		{
			case 0xE0: case KEY_BACKSPACE: case KEY_TAB: case KEY_ENTER:
				break ;

			case KEY_LEFT_CTRL:
				set_state_key_status(CTRL, OFF);
				break ;
			case KEY_LEFT_SHIFT: case KEY_RIGHT_SHIFT:
				set_state_key_status(SHIFT, OFF);
				break ;
			case KEY_LEFT_ALT:
				set_state_key_status(ALT, OFF);
				break ;

			default:
				return (0);
		}
	}
	return (1);
}

static int	is_alpha(char c)
{
	return ('a' <= c && c <= 'z');
}

static int	key_is_from_keypad(uint8_t keycode)
{
	switch (keycode)
	{
		case KEY_KP_7: case KEY_KP_8: case KEY_KP_9: case KEY_KP_4:case KEY_KP_5:
		case KEY_KP_6: case KEY_KP_1: case KEY_KP_2: case KEY_KP_3: case KEY_KP_0: case KEY_KP_DOT:
			return (1);
		
		default:
			return (0);
	}
}

static void	special_keypad_action(uint8_t scancode)
{
	switch (scancode)
	{
		case KEY_KP_8: case KEY_KP_9:
			move_past_cmd(1);
			break;
		case KEY_KP_4:
			move_writing_cursor(-1);
			break;
		case KEY_KP_6:
			move_writing_cursor(1);
			break;
		case KEY_KP_2: case KEY_KP_3:
			move_past_cmd(-1);
			break;
		default:
			return ;
	}
}

int	poll_keyboard(void)
{
	int	scancode = safe_read_port(0x60);

	if (scancode == -1)
		return (0);

	int	special_keys_check = special_keys(scancode);

	if (special_keys_check == -1)
		return (0);

	if (special_keys_check)
		return (1);

	if (scancode > KEY_F12)
		return (1);

	if (get_state_key_status(CTRL))
	{
		if (scancode== KEY_C)
			region_to_clipboard(get_highlight_start(), get_highlight_end());
		else if (scancode== KEY_V)
			clipboard_to_cursor();
		return (1);
	}

	if (get_state_key_status(ALT))
		return (1);
	
	if (get_state_key_status(NUM) == OFF && key_is_from_keypad(scancode))
	{
		special_keypad_action(scancode);
		return (1);
	}

	if (get_state_key_status(SHIFT) ^ get_state_key_status(CAPS))
	{
		if (get_state_key_status(CAPS) && is_alpha(key_values[scancode][0]))
			printk("%c", shift_value[scancode][0]);
		else if (get_state_key_status(SHIFT))
			printk("%c", shift_value[scancode][0]);
		else
			printk("%c", key_values[scancode][0]);
	}
	else
		printk("%c", key_values[scancode][0]);

	return (1);
}
