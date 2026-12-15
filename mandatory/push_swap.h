/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 01:48:35 by kizuna            #+#    #+#             */
/*   Updated: 2025/05/09 16:17:32 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <limits.h>
# include "../libft/libft.h"

typedef struct s_elem
{
	int		num;
	int		filled;
	int		index;
}	t_elem;

typedef struct s_move
{
	int	a;
	int	b;
	int	cost;
}	t_move;

int		ft_handle_errors(int argc, char **argv);
int		ps_parse_int(const char *str, int *out);
void	push_stack(t_elem *stack_a, t_elem *stack_b, char *str);
void	shift_up(t_elem *stack, char *str);
void	shift_down(t_elem *stack, char *str);
t_elem	*create_tab(int argc, char **argv, int boolean);
void	resolve_stack(t_elem *stack_a, t_elem *stack_b, int stack_size);
int		get_start_stack(t_elem *stack);
int		get_end_stack(t_elem *stack);
t_elem	get_max_stack(t_elem *stack, int treshold);
t_elem	get_min_stack(t_elem *stack);
void	resolve_three(t_elem *stack);
void	ft_swap(t_elem *stack, char *msg);
void	ft_double_shift(t_elem *stack_a, t_elem *stack_b, int down_up);
int		ft_max(int a, int b);
int		ft_min(int a, int b);
t_move	best_move(t_elem *a, t_elem *b, int size_a, int size_b);
int		is_sorted(t_elem *stack);
int		is_median(t_elem *stack, int num);

#endif
