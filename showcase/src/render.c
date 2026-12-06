/* Terminal rendering: every widget in include/ft_render.h, in one pass. */

#include "libft.h"

static void	pause_ms(int ms)
{
	usleep((useconds_t)ms * 1000);
}

static void	widgets_text(void)
{
	ft_print_banner("libft", "render module", BANNER_DOUBLE);
	pause_ms(500);
	ft_print_banner("rounded", "BANNER_ROUNDED", BANNER_ROUNDED);
	pause_ms(500);
	ft_print_boxed("ft_print_boxed: any text, measured with ft_vislen");
	pause_ms(500);
	ft_print_notification("build", "libft.a linked", "success");
	ft_print_notification("cache", "LTO probe skipped", "info");
	ft_print_notification("deprecated", "sbrk on Darwin", "warning");
	ft_print_notification("valgrind", "DWARF 5 unreadable", "error");
	pause_ms(600);
	ft_print_code_block("int main(void)\n{\n\treturn (ft_printf(\"hi\\n\"));\n}",
		"c");
	pause_ms(500);
	ft_print_diff("CFLAGS += -g", "CFLAGS += -gdwarf-4");
	ft_print_emoji_status("all 19 unit tests pass", "✅");
	pause_ms(600);
}

static void	widgets_data(void)
{
	char	*headers[] = {"module", "files", "status"};
	char	*r0[] = {"render", "8", "ok"};
	char	*r1[] = {"sort", "41", "ok"};
	char	*r2[] = {"stdio", "37", "ok"};
	char	**rows[] = {r0, r1, r2};
	int		values[] = {3, 7, 2, 9, 5, 8, 1, 6, 4, 10};
	char	*events[] = {"clone", "build", "test", "ship"};
	char	*times[] = {"09:00", "09:02", "09:05", "09:10"};
	char	*menu[] = {"Build", "Test", "Package", "Quit"};

	ft_print_table(headers, rows, 3, 3);
	pause_ms(600);
	ft_print_graph(values, 10, 8);
	pause_ms(600);
	ft_print_timeline(events, times, 4);
	pause_ms(600);
	ft_print_menu(menu, 4, 1);
	pause_ms(600);
	ft_typewriter_effect("ft_typewriter_effect: one character at a time.\n",
		35);
	ft_print_loading_spinner(1500);
	ft_printf("\n");
}

int	main(void)
{
	widgets_text();
	widgets_data();
	return (0);
}
