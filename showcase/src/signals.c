/* ft_sigabbrev: the async-signal-safe signal-name table, on this platform's
 * own numbering (Darwin and Linux disagree on SIGUSR1, SIGCHLD, SIGIO...). */

#include "libft.h"

const char	*ft_sigabbrev(int sig);

int	main(void)
{
	int			sig;
	const char	*name;

	ft_print_banner("signals", "ft_sigabbrev, safe inside a handler",
		BANNER_ROUNDED);
	sig = 0;
	while (++sig < 32)
	{
		name = ft_sigabbrev(sig);
		if (!name)
			continue ;
		ft_printf("  \033[36m%2d\033[0m  SIG%-7s", sig, name);
		if (sig % 3 == 0)
			ft_printf("\n");
		usleep(40000);
	}
	ft_printf("\n");
	return (0);
}
