/* ft_malloc, libft's own heap, observed from the inside: show_alloc_mem
 * walks the live blocks by zone. On macOS the heap now grows through the
 * mmap-backed page provider instead of the deprecated sbrk. */

#include "libft.h"

void	*ft_malloc(size_t size);
void	ft_free(void *ptr);
void	*ft_realloc(void *ptr, size_t size);
void	show_alloc_mem(void);

/* Two buffers share fd 1 here: ft_printf's and the C library's, which
 * show_alloc_mem prints through. Each is flushed before the other writes. */
static void	dump(const char *heading)
{
	ft_printf("\n\033[1m▸ %s\033[0m\n", heading);
	ft_fflush(STDOUT_FILENO);
	show_alloc_mem();
	fflush(stdout);
}

int	main(void)
{
	void	*tiny[3];
	void	*small;
	void	*large;

	ft_print_banner("ft_malloc", "tiny · small · large zones", BANNER_DOUBLE);
	ft_fflush(STDOUT_FILENO);
	tiny[0] = ft_malloc(16);
	tiny[1] = ft_malloc(48);
	tiny[2] = ft_malloc(96);
	small = ft_malloc(900);
	large = ft_malloc(256 * 1024);
	ft_strlcpy(tiny[0], "hello", 16);
	dump("five live allocations");
	usleep(900000);
	small = ft_realloc(small, 3000);
	ft_free(tiny[1]);
	dump("realloc(small, 3000) + free(tiny[1])");
	usleep(900000);
	ft_free(tiny[0]);
	ft_free(tiny[2]);
	ft_free(small);
	ft_free(large);
	dump("everything freed");
	return (0);
}
