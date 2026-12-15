/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 01:47:53 by kizuna            #+#    #+#             */
/*   Updated: 2025/05/09 19:16:26 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	rotate(t_elem *stack, int steps, char *up, char *down)
{
	while (steps > 0)
	{
		shift_up(stack, up);
		steps--;
	}
	while (steps < 0)
	{
		shift_down(stack, down);
		steps++;
	}
}

static void	apply_move(t_elem *a, t_elem *b, t_move move)
{
	while (move.a > 0 && move.b > 0)
	{
		ft_double_shift(a, b, 0);
		move.a--;
		move.b--;
	}
	while (move.a < 0 && move.b < 0)
	{
		ft_double_shift(a, b, 1);
		move.a++;
		move.b++;
	}
	rotate(a, move.a, "ra\n", "rra\n");
	rotate(b, move.b, "rb\n", "rrb\n");
	push_stack(b, a, "pa\n");
}

static int	get_median(t_elem *stack)
{
	int	i;

	i = 0;
	while (stack[i].index != -1)
	{
		if (is_median(stack, stack[i].num))
			return (stack[i].num);
		i++;
	}
	return (0);
}

void	resolve_stack(t_elem *a, t_elem *b, int argc)
{
	int	median;
	int	count;
	int	size;
	int	top;

	size = argc - 1;
	count = 0;
	median = get_median(a);
	while (count < size - 3)
	{
		push_stack(a, b, "pb\n");
		count++;
		if (b[size - count].num > median && count < size - 3)
			shift_up(b, "rb\n");
	}
	resolve_three(a);
	while (count > 0)
	{
		apply_move(a, b, best_move(a, b, size - count, count));
		count--;
	}
	top = get_min_stack(a).index;
	if (top > size / 2)
		top -= size;
	rotate(a, top, "ra\n", "rra\n");
}
