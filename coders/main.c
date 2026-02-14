/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mawelsch <mawelsch@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 00:21:46 by mawelsch          #+#    #+#             */
/*   Updated: 2026/02/12 21:26:32 by mawelsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	bootstrap(t_args *args)
{
	pthread_t	monitor_thread;

	pthread_create(&monitor_thread, NULL, monitor, args);
	thread_manager(args);
	pthread_join(monitor_thread, NULL);
}

void	translate_args(t_args *args, int *num_args)
{
	args->num_of_coders = num_args[0];
	args->time_to_burnout = num_args[1];
	args->time_to_compile = num_args[2];
	args->time_to_debug = num_args[3];
	args->time_to_refacor = num_args[4];
	args->num_of_compiles_required = num_args[5];
	args->dongle_cooldowm = num_args[6];
	args->ended = 0;
	args->start = get_unix_msecs();
	args->affected_coder = -1;
	args->compile_times = malloc(num_args[0] * sizeof(long));
	if (args->compile_times == NULL)
		args->validator = 0;
	args->all_states_set = 0;
	pthread_mutex_init(&args->arg_guard, NULL);
	pthread_mutex_init(&args->printer_guard, NULL);
	pthread_mutex_init(&args->time_guard, NULL);
}

t_args	parseargs(char **argv)
{
	t_args	args;
	int		index;
	int		num_args[7];

	index = 0;
	args.validator = 1;
	while (++index < 8)
	{
		num_args[index - 1] = atoi(argv[index]);
		if (num_args[index - 1] < 1)
			args.validator = 0;
	}
	if (!strcmp(argv[index], "fifo") || !strcmp(argv[index], "edf"))
		args.scheduler = argv[index];
	else
		args.validator = 0;
	return (translate_args(&args, num_args), args);
}

int	main(int argc, char **argv)
{
	t_args	args;

	if (argc != 9)
	{
		printf("Please specify all arguments correctly!\n");
		return (1);
	}
	args = parseargs(argv);
	if (!args.validator)
	{
		printf("Please specify all arguments correctly!\n");
		return (1);
	}
	bootstrap(&args);
}
