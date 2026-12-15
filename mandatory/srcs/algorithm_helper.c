/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm_helper.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 01:47:38 by kizuna            #+#    #+#             */
/*   Updated: 2025/05/10 20:47:53 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	resolve_three(t_elem *stack)
{
	int	start;
	int	end;

	start = get_start_stack(stack);
	end = get_end_stack(stack);
	if (get_min_stack(stack).index == start
		&& get_max_stack(stack, -1).index == end)
		return ;
	if (get_min_stack(stack).index == start
		&& get_max_stack(stack, -1).index == end - 1)
	{
		ft_swap(stack, "sa\n");
		shift_up(stack, "ra\n");
	}
	if (get_max_stack(stack, -1).index == start)
		shift_up(stack, "ra\n");
	if (stack[start].num > stack[start + 1].num)
		ft_swap(stack, "sa\n");
	if (get_min_stack(stack).index == end)
		shift_down(stack, "rra\n");
}

/* A is sorted cyclically. Search from the smallest element, then wrap. */
static int	insertion(t_elem *a, int size, int pivot, int value)
{
	int	left;
	int	right;
	int	mid;

	left = 0;
	right = size;
	while (left < right)
	{
		mid = left + (right - left) / 2;
		if (a[(pivot + mid) % size].num < value)
			left = mid + 1;
		else
			right = mid;
	}
	return ((pivot + left) % size);
}

static void	consider(t_move *best, int a, int b)
{
	int	cost;

	if (a >= 0 && b >= 0)
		cost = ft_max(a, b);
	else if (a <= 0 && b <= 0)
		cost = -ft_min(a, b);
	else
		cost = ft_max(a, b) - ft_min(a, b);
	if (cost < best->cost)
	{
		best->a = a;
		best->b = b;
		best->cost = cost;
	}
}

t_move	best_move(t_elem *a, t_elem *b, int size_a, int size_b)
{
	int		pivot;
	int		i;
	int		j;
	t_move	best;

	best.cost = INT_MAX;
	pivot = get_min_stack(a).index - size_b;
	a += size_b;
	b += size_a;
	j = 0;
	while (j < size_b && best.cost)
	{
		i = insertion(a, size_a, pivot, b[j].num);
		consider(&best, i, j);
		consider(&best, i - size_a, j);
		consider(&best, i, j - size_b);
		consider(&best, i - size_a, j - size_b);
		j++;
	}
	return (best);
}
