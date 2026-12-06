/* A race between libft's sorting algorithms on the same shuffled input.
 * Every result is verified to be in order next to its time. */

#include "libft.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 30000

typedef struct s_algo
{
	const char	*name;
	void		(*fn)(int *, int);
}	t_algo;

static void	merge_wrap(int *a, int n)
{
	ft_merge_sort(a, 0, n - 1);
}

static void	select_wrap(int *a, int n)
{
	ft_selection_sort(a, n);
}

static void	gnome_wrap(int *a, int n)
{
	ft_gnome_sort(a, n);
}

static const t_algo	g_algos[] = {
{"intro_sort", intro_sort}, {"tim_sort", tim_sort},
{"heap_sort", heap_sort}, {"merge_sort", merge_wrap},
{"shell_sort", shell_sort}, {"comb_sort", comb_sort},
{"counting_sort", counting_sort}, {"pigeonhole_sort", pigeonhole_sort},
{"cocktail_shaker", cocktail_shaker_sort}, {"selection_sort", select_wrap},
{"gnome_sort", gnome_wrap}, {"odd_even_sort", odd_even_sort}};

static double	now_ms(void)
{
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (ts.tv_sec * 1e3 + ts.tv_nsec / 1e6);
}

static int	is_sorted(const int *a, int n)
{
	int	i;

	i = 0;
	while (++i < n)
		if (a[i - 1] > a[i])
			return (0);
	return (1);
}

int	main(void)
{
	int		*src;
	int		*work;
	int		i;
	int		k;
	double	t0;
	double	ms;
	double	best;
	double	times[sizeof(g_algos) / sizeof(*g_algos)];
	int		count;

	count = (int)(sizeof(g_algos) / sizeof(*g_algos));
	src = malloc(sizeof(int) * N);
	work = malloc(sizeof(int) * N);
	srand(42);
	i = -1;
	while (++i < N)
		src[i] = rand() % 100000;
	ft_print_banner("sort race", "30 000 shuffled ints, same input", BANNER_ROUNDED);
	best = 1e9;
	k = -1;
	while (++k < count)
	{
		ft_memcpy(work, src, sizeof(int) * N);
		t0 = now_ms();
		g_algos[k].fn(work, N);
		ms = now_ms() - t0;
		times[k] = ms;
		if (ms < best)
			best = ms;
		ft_printf("  %-16s %s %6d.%02d ms\n", g_algos[k].name,
			is_sorted(work, N) ? "\033[32m✓\033[0m" : "\033[31m✗\033[0m",
			(int)ms, (int)((ms - (int)ms) * 100));
	}
	ft_printf("\n\033[1m  time, log scale (each 10 cells = 10x slower)\033[0m\n");
	k = -1;
	while (++k < count)
	{
		ft_printf("  %-16s \033[36m", g_algos[k].name);
		i = -1;
		while (++i < 1 + (int)(log10(times[k] / best) * 10))
			ft_printf("█");
		ft_printf("\033[0m\n");
		usleep(80000);
	}
	free(src);
	free(work);
	return (0);
}
