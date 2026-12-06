/* libft's containers doing real work: a growable vector, a string-keyed
 * hash map counting words, and a FIFO queue. ft_split allocates on libft's
 * heap (fn_malloc -> ft_malloc), so its words go back through fn_free: a
 * libc free() on them is a cross-heap free and aborts. */

#include "libft.h"

static const char	*g_text = "the quick brown fox jumps over the lazy dog "
	"the dog sleeps and the fox runs over the hill and the fox wins";

static void	demo_vector(void)
{
	t_vec	v;
	int		i;
	int		sum;

	ft_printf("\033[1m▸ t_vec\033[0m  push 1 000 000 ints, then read them back\n");
	vec_init(&v);
	v.elem_size = sizeof(int);
	i = -1;
	while (++i < 1000000)
		vec_push(&v, &i);
	sum = 0;
	i = -1;
	while (++i < (int)v.len)
		sum += *(int *)vec_idx(&v, (size_t)i) % 7;
	ft_printf("  len=%zu  cap=%zu  checksum=%d\n\n", v.len, v.cap, sum);
	vec_destroy(&v, NULL);
}

static void	demo_hash(void)
{
	t_hash	h;
	char	**words;
	int		i;
	long	n;
	char	*probe[] = {"the", "fox", "dog", "over", "hill", "cat"};

	ft_printf("\033[1m▸ t_hash\033[0m  word frequencies\n");
	ft_printf("  \"%s\"\n", g_text);
	hash_init(&h, 8);
	words = ft_split(g_text, ' ');
	i = -1;
	while (words[i + 1])
	{
		i++;
		n = (long)hash_get(&h, words[i]);
		hash_set(&h, words[i], (void *)(n + 1));
	}
	i = -1;
	while (++i < 6)
	{
		n = (long)hash_get(&h, probe[i]);
		ft_printf("  %-6s %ld ", probe[i], n);
		while (n-- > 0)
			ft_printf("\033[33m■\033[0m");
		ft_printf("\n");
		usleep(150000);
	}
	ft_printf("  table: %zu slots for %d words (resizes itself)\n\n", h.cap,
		i);
	i = -1;
	while (words[++i])
		fn_free(words[i]);
	fn_free(words);
	hash_destroy(&h, NULL);
}

static void	demo_queue(void)
{
	t_queue		*q;
	const char	*jobs[] = {"lex", "parse", "expand", "exec"};
	int			i;

	ft_printf("\033[1m▸ t_queue\033[0m  first in, first out\n");
	q = ft_queue_create();
	i = -1;
	while (++i < 4)
	{
		ft_queue_enqueue(q, (void *)jobs[i]);
		ft_printf("  enqueue %-7s size=%zu\n", jobs[i], ft_queue_size(q));
		usleep(150000);
	}
	while (!ft_queue_is_empty(q))
	{
		ft_printf("  dequeue %s\n", (char *)ft_queue_dequeue(q));
		usleep(150000);
	}
	ft_queue_destroy(q);
}

int	main(void)
{
	ft_print_banner("data structures", "vector · hash · queue", BANNER_SIMPLE);
	demo_vector();
	demo_hash();
	demo_queue();
	return (0);
}
