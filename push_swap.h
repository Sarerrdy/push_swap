/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eina <eina@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 09:45:03 by eina              #+#    #+#             */
/*   Updated: 2026/01/13 20:14:37 by eina             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft/libft.h"
# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

// structs

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
}					t_node;

typedef struct s_stack
{
	t_node			*top;
	int				size;
}					t_stack;

// core operations

void				sa(t_stack *a);
void				sb(t_stack *b);
void				ss(t_stack *a, t_stack *b);

void				pa(t_stack *a, t_stack *b);
void				pb(t_stack *a, t_stack *b);

void				ra(t_stack *a);
void				rb(t_stack *b);
void				rr(t_stack *a, t_stack *b);

void				rra(t_stack *a);
void				rrb(t_stack *b);
void				rrr(t_stack *a, t_stack *b);

// parsers

int					parse_input(t_stack *a, int argc, char **argv);
int					check_duplicates(t_stack *a);
char				**split_tokens(char *arg);

// validations
long				safe_atoi_long(char *s, int *error);
int					count_tokens(char **arr);
int					is_valid_integer_string(char *s);

// free and errors
void				print_error(void);
void				free_stack(t_stack *s);
void				free_split(char **arr);

// small sort

void				sort_two(t_stack *s);
void				sort_three(t_stack *s);
void				sort_five(t_stack *a, t_stack *b);

// larger ranges sort

int					*normalize(t_stack *a);
void				radix_pass(t_stack *a, t_stack *b, int bit);
void				sort_radix(t_stack *a, t_stack *b);

// utils

int					stack_size(t_stack *s);
int					is_sorted(t_stack *s);

#endif