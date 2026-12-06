/* ft_printf against the C library's printf, conversion by conversion.
 * Each row is rendered by both into a buffer and compared byte for byte. */

#include "libft.h"
#include <stdio.h>
#include <limits.h>

#define CASES 14

static int	render(char *ft, char *lc, int i)
{
	if (i == 0)
		return (ft_snprintf(ft, 64, "[%d]", INT_MIN), snprintf(lc, 64, "[%d]", INT_MIN));
	if (i == 1)
		return (ft_snprintf(ft, 64, "[%+08d]", 42), snprintf(lc, 64, "[%+08d]", 42));
	if (i == 2)
		return (ft_snprintf(ft, 64, "[%-8s|]", "left"), snprintf(lc, 64, "[%-8s|]", "left"));
	if (i == 3)
		return (ft_snprintf(ft, 64, "[%.3s]", "truncate"), snprintf(lc, 64, "[%.3s]", "truncate"));
	if (i == 4)
		return (ft_snprintf(ft, 64, "[%x]", 48879u), snprintf(lc, 64, "[%x]", 48879u));
	if (i == 5)
		return (ft_snprintf(ft, 64, "[%#X]", 3054u), snprintf(lc, 64, "[%#X]", 3054u));
	if (i == 6)
		return (ft_snprintf(ft, 64, "[% i]", 7), snprintf(lc, 64, "[% i]", 7));
	if (i == 7)
		return (ft_snprintf(ft, 64, "[%u]", UINT_MAX), snprintf(lc, 64, "[%u]", UINT_MAX));
	if (i == 8)
		return (ft_snprintf(ft, 64, "[%ld]", LONG_MIN), snprintf(lc, 64, "[%ld]", LONG_MIN));
	if (i == 9)
		return (ft_snprintf(ft, 64, "[%llu]", ULLONG_MAX), snprintf(lc, 64, "[%llu]", ULLONG_MAX));
	if (i == 10)
		return (ft_snprintf(ft, 64, "[%hhd]", 300), snprintf(lc, 64, "[%hhd]", 300));
	if (i == 11)
		return (ft_snprintf(ft, 64, "[%zu]", (size_t)123456789), snprintf(lc, 64, "[%zu]", (size_t)123456789));
	if (i == 12)
		return (ft_snprintf(ft, 64, "[%c%c%c]", 'f', 't', '!'), snprintf(lc, 64, "[%c%c%c]", 'f', 't', '!'));
	return (ft_snprintf(ft, 64, "[%5d%%]", 99), snprintf(lc, 64, "[%5d%%]", 99));
}

static const char	*g_fmt[CASES] = {"%d", "%+08d", "%-8s|", "%.3s", "%x",
	"%#X", "% i", "%u", "%ld", "%llu", "%hhd", "%zu", "%c%c%c", "%5d%%"};

int	main(void)
{
	char	ft[64];
	char	lc[64];
	int		i;
	int		same;

	ft_printf("\033[1m%-10s %-26s %-26s %s\033[0m\n", "format", "ft_printf",
		"printf (libc)", "");
	same = 0;
	i = -1;
	while (++i < CASES)
	{
		render(ft, lc, i);
		ft_printf("%-10s %-26s %-26s %s\n", g_fmt[i], ft, lc,
			ft_strcmp(ft, lc) == 0 ? "\033[32m✓ same\033[0m"
			: "\033[31m✗ differs\033[0m");
		same += (ft_strcmp(ft, lc) == 0);
		usleep(120000);
	}
	ft_printf("\n\033[1m%d/%d conversions byte-identical to libc\033[0m\n",
		same, CASES);
	return (0);
}
