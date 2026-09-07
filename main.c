/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rkadri <rkadri@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 09:34:00 by rkadri            #+#    #+#             */
/*   Updated: 2026/09/03 10:42:16 by rkadri           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	usage(void)
{
	fprintf(stderr,
		"[USAGE]: ./codexion <number_of_coders> <time_to_burnout> "
		"<time_to_compile> <time_to_debug> <time_to_refactor> "
		"<number_of_compiles_required> <dongle_cooldown> <fifo|edf>\n");
	return (1);
}

int	main(int argc, char *argv[])
{
	t_simulation	sim;
	t_config		config;
	char			*status;

	if (argc != 9)
		return (usage());
	status = parse_config(argv + 1, &config);
	if (strcmp(status, "success"))
		return (fprintf(stderr, "[ERROR]: %s\n", status), 1);
	if (!sim_init(&sim, &config))
		return (fprintf(stderr, "[ERROR]: initialization failed\n"), 1);
	sim_run(&sim);
	sim_destroy(&sim);
	return (0);
}
