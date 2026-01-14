/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_parsing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eina <eina@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 20:51:10 by eina              #+#    #+#             */
/*   Updated: 2026/01/13 21:34:05 by eina             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	add_node(t_stack *a, int value)
{
	t_node	*new;
	t_node	*tmp;

	new = malloc(sizeof(t_node));
	if (!new)
		return ;
	new->value = value;
	new->index = 0;
	new->next = NULL;
	if (!a->top)
	{
		a->top = new;
		a->size++;
		return ;
	}
	tmp = a->top;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
	a->size++;
}

static int	build_stack_from_tokens(t_stack *a, char **tokens)
{
	int		i;
	int		error;
	long	val;

	if (!tokens[0])
		return (0);
	i = 0;
	while (tokens[i])
	{
		if (!is_valid_integer_string(tokens[i]))
			return (0);
		error = 0;
		val = safe_atoi_long(tokens[i], &error);
		if (error)
			return (0);
		add_node(a, (int)val);
		i++;
	}
	return (1);
}

int	check_duplicates(t_stack *a)
{
	t_node	*cur;
	t_node	*cmp;

	cur = a->top;
	while (cur)
	{
		cmp = cur->next;
		while (cmp)
		{
			if (cmp->value == cur->value)
				return (1);
			cmp = cmp->next;
		}
		cur = cur->next;
	}
	return (0);
}

static int	process_argument(t_stack *a, char *arg)
{
	char	**tokens;
	int		ok;

	tokens = split_tokens(arg);
	if (!tokens)
		return (0);
	ok = build_stack_from_tokens(a, tokens);
	free_split(tokens);
	return (ok);
}

int	parse_input(t_stack *a, int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (!process_argument(a, argv[i]))
		{
			free_stack(a);
			print_error();
			return (0);
		}
		i++;
	}
	if (check_duplicates(a))
	{
		free_stack(a);
		print_error();
		return (0);
	}
	return (1);
}
