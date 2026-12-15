/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 01:48:17 by kizuna            #+#    #+#             */
/*   Updated: 2025/04/16 01:48:18 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	choose_resolve(t_elem *stack_a, t_elem *stack_b, int argc)
{
	if (argc == 3)
	{
		if (is_sorted(stack_a) == -1)
			ft_swap(stack_a, "sa\n");
	}
	else if (argc == 4)
		resolve_three(stack_a);
	else
		resolve_stack(stack_a, stack_b, argc);
}

int	args_len(char **split_args)
{
	int	i;

	i = 0;
	while (split_args[i])
		i++;
	return (i);
}

char	**split_args(int *argc, char **argv, int *tofree)
{
	char	**split_args;

	split_args = ft_split_mult(argv[0], " \t\n\r\v\f");
	if (split_args == NULL || !split_args[0])
	{
		free(split_args);
		ft_putstr_fd("Error\n", 2);
		*argc = 1;
		return (NULL);
	}
	*argc = args_len(split_args) + 1;
	*tofree = 1;
	return (split_args);
}

void	ft_free(t_elem *stack_a, t_elem *stack_b, char **split_list, int tofree)
{
	int	i;

	if (tofree)
	{
		i = 0;
		while (split_list[i] != 0)
		{
			free(split_list[i]);
			i++;
		}
		free(split_list);
	}
	if (stack_a != NULL)
		free(stack_a);
	if (stack_b != NULL)
		free(stack_b);
}

int	main(int argc, char **argv)
{
	t_elem	*stack_a;
	t_elem	*stack_b;
	int		tofree;
	int		status;

	if (argc == 1)
		return (0);
	tofree = 0;
	argv++;
	if (argc == 2)
		argv = split_args(&argc, argv, &tofree);
	if (!argv || ft_handle_errors(argc, argv) < 1)
		return (ft_free(NULL, NULL, argv, tofree), EXIT_FAILURE);
	stack_a = create_tab(argc, argv, 1);
	stack_b = create_tab(argc, argv, 0);
	status = (!stack_a || !stack_b);
	if (status)
		ft_putstr_fd("Error\n", 2);
	else if (is_sorted(stack_a) == -1)
		choose_resolve(stack_a, stack_b, argc);
	ft_free(stack_a, stack_b, argv, tofree);
	return (status);
}
