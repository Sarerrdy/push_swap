/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_radix.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eina <eina@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/14 01:48:28 by eina              #+#    #+#             */
/*   Updated: 2026/01/13 20:14:44 by eina             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdlib.h>

static void	bubble_sort(int *arr, int size)
{
	int	i;
	int	j;
	int	tmp;

	i = 0;
	while (i < size - 1)
	{
		j = 0;
		while (j < size - i - 1)
		{
			if (arr[j] > arr[j + 1])
			{
				tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

static void	assign_indices(t_stack *a, int *sorted, int size)
{
	t_node	*current;
	int		i;

	current = a->top;
	while (current)
	{
		i = 0;
		while (i < size)
		{
			if (current->value == sorted[i])
			{
				current->index = i;
				break ;
			}
			i++;
		}
		current = current->next;
	}
}

int	*normalize(t_stack *a)
{
	int		*arr;
	int		i;
	t_node	*current;

	arr = malloc(sizeof(int) * a->size);
	if (!arr)
		return (NULL);
	current = a->top;
	i = 0;
	while (current)
	{
		arr[i++] = current->value;
		current = current->next;
	}
	bubble_sort(arr, a->size);
	assign_indices(a, arr, a->size);
	return (arr);
}

void	radix_pass(t_stack *a, t_stack *b, int bit)
{
	int	count;
	int	num;

	count = a->size;
	while (count--)
	{
		num = a->top->index;
		if (((num >> bit) & 1) == 0)
			pb(a, b);
		else
			ra(a);
	}
	while (b->size > 0)
		pa(a, b);
}

void	sort_radix(t_stack *a, t_stack *b)
{
	int	max_num;
	int	max_bits;
	int	*arr;
	int	i;

	max_num = a->size - 1;
	max_bits = 0;
	arr = normalize(a);
	if (!arr)
		return ;
	while ((max_num >> max_bits) != 0)
		max_bits++;
	free(arr);
	i = 0;
	while (i < max_bits)
	{
		radix_pass(a, b, i);
		i++;
	}
}
