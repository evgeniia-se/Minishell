#include "minishell.h"

volatile sig_atomic_t g_interrupted = 0;

void	sigint_handler(int signo)
{
	(void)signo;

	g_interrupted = 1;
	write(STDOUT_FILENO, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
}

void	sigchld_handler(int signo)
{
	int	status;

	(void)signo;
	while (waitpid(-1, &status, WNOHANG) > 0)
		;
}

void	setup_signal_handlers(void)
{
	struct sigaction	sa_int;
	struct sigaction	sa_chld;

	sa_int.sa_handler = sigint_handler;
	sigemptyset(&sa_int.sa_mask);
	sa_int.sa_flags = 0;
	sigaction(SIGINT, &sa_int, NULL);

	sa_chld.sa_handler = sigchld_handler;
	sigemptyset(&sa_chld.sa_mask);
	sa_chld.sa_flags = SA_RESTART | SA_NOCLDSTOP;
	sigaction(SIGCHLD, &sa_chld, NULL);
}
