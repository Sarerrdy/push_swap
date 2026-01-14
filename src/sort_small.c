/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eina <eina@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 19:43:17 by eina              #+#    #+#             */
/*   Updated: 2026/01/13 19:43:24 by eina             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min(t_stack *a)
{
	t_node	*current;
	int		min;

	if (!a || !a->top)
		return (0);
	current = a->top;
	min = current->value;
	while (current)
	{
		if (current->value < min)
			min = current->value;
		current = current->next;
	}
	return (min);
}

static void	bring_to_top(t_stack *a, int val)
{
	t_node	*current;
	int		pos;

	current = a->top;
	pos = 0;
	while (current && current->value != val)
	{
		pos++;
		current = current->next;
	}
	if (pos <= a->size / 2)
	{
		while (a->top->value != val)
			ra(a);
	}
	else
	{
		while (a->top->value != val)
			rra(a);
	}
}

void	sort_two(t_stack *a)
{
	if (a->top->value > a->top->next->value)
		sa(a);
}

void	sort_three(t_stack *a)
{
	int	x;
	int	y;
	int	z;

	x = a->top->value;
	y = a->top->next->value;
	z = a->top->next->next->value;
	if (x > y && y < z && x < z)
		sa(a);
	else if (x > y && y > z)
	{
		sa(a);
		rra(a);
	}
	else if (x > y && y < z && x > z)
		ra(a);
	else if (x < y && y > z && x < z)
	{
		sa(a);
		ra(a);
	}
	else if (x < y && y > z && x > z)
		rra(a);
}

void	sort_five(t_stack *a, t_stack *b)
{
	int	min;

	while (stack_size(a) > 3)
	{
		min = find_min(a);
		bring_to_top(a, min);
		pb(a, b);
	}
	sort_three(a);
	while (stack_size(b) > 0)
		pa(a, b);
}
