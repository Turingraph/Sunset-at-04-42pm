/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   positive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: phsottat <phsottat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/29 14:44:59 by phsottat          #+#    #+#             */
/*   Updated: 2026/10/21 14:11:57 by phsottat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "table.h"

/**
 * Get either the minimum or maximum number from src.
 *
 * time/space: O(n) / O(1)
 * 
 * status: public api
 *
 * @param src the input t_fdf_table array
 * @param is_max if is_max == true, then return maximum number, 
 * else return minimum number.
 * @param channels RGBA channel to inspect
 * 
 * @return minimum or maximum integer based on the input.
 */
int	fdf_table_minmax(const t_fdf_table *src,
	bool is_max, t_fdf_channel channel)
{
	size_t	length;

	if (src == NULL || mul_overflow_size_t(src->col, src->row) == false)
		return (0);
	length = src->col * src->row;
	if (channel == FDF_RED)
		return ((int)minmax_from_arr_uchar(src->r, length, is_max));
	if (channel == FDF_GREEN)
		return ((int)minmax_from_arr_uchar(src->g, length, is_max));
	if (channel == FDF_BLUE)
		return ((int)minmax_from_arr_uchar(src->b, length, is_max));
	if (channel == FDF_ALPHA)
		return ((int)minmax_from_arr_uchar(src->a, length, is_max));
	return (minmax_from_arr_int(src->arr, length, is_max));
}

/**
 * Adding some number, such that every number in t_fdf_table become positive.
 *
 * time/space: O(n) / O(1)
 * 
 * status: public api
 *
 * @param dst the input t_fdf_table array
 */
void	positive_fdf_table(t_fdf_table *dst)
{
	int	y;

	y = fdf_table_minmax((const t_fdf_table *)dst, false, FDF_HEIGHT);
	if (y < 0 && y > -2147483648)
		y *= -1;
	else if (y == -2147483648)
		y = 0;
	add_fdf_table(dst, y, FDF_HEIGHT);
}

/**
 * Making all number that in an interval between minimum target number
 *  and maximum target number equal to the expected number
 *
 * time/space: O(n) / O(1)
 * 
 * status: public api
 *
 * @param dst the input t_fdf_table array
 * @param min the minimum target number
 * @param max the maximum target number
 * @param expect the expected number
 */
void	relu_fdf_table(t_fdf_table *dst, int min, int max, int expect)
{
	size_t	i;
	int		temp;

	if (dst != NULL && dst->arr != NULL
		&& mul_overflow_size_t(dst->col, dst->row) == false)
		return ;
	if (min > max)
	{
		temp = min;
		min = max;
		max = temp;
	}
	i = 0;
	while (i < dst->col * dst->row)
	{
		if (min <= dst->arr[i] && dst->arr[i] <= max)
			dst->arr[i] = expect;
		i += 1;
	}
}

/**
 * Convert every negative number in the t_fdf_table into its absolute value.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param dst the target t_fdf_table array
 *
 * @note INT_MIN is replaced with 0 because its positive value cannot be
 *  represented by an int.
 */

void	abs_fdf_table(t_fdf_table *dst)
{
	size_t	i;

	if (dst == NULL || dst->arr == NULL
		|| mul_overflow_size_t(dst->col, dst->row) == false)
		return ;
	i = 0;
	while (i < dst->col * dst->row)
	{
		if (dst->arr[i] < 0 && dst->arr[i] > -2147483648)
			dst->arr[i] *= -1;
		if (dst->arr[i] == -2147483648)
			dst->arr[i] = 0;
		i += 1;
	}
}

/**
 * Convert the t_fdf_table values into boolean-like values
 * (includes only -1, 0, and 1), according to the following rules.
 * 
 * - x > 0 && only_positive  => x = 1
 * - x > 0 && !only_positive => x = 1
 * - x = 0 && only_positive  => x = 0
 * - x = 0 && !only_positive => x = -1
 * - x < 0 && only_positive  => x = 0
 * - x < 0 && !only_positive => x = -1
 * 
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param dst the target t_fdf_table array
 * @param only_positive if true, map negative values to 0;
 *  otherwise, map negative values to -1.
 *
 * @note Positive values are mapped to 1, while zero remains unchanged.
 */
void	bool_fdf_table(t_fdf_table *dst, bool only_positive)
{
	int	minmax;
	int	expect_min;

	if (dst == NULL || dst->arr == NULL
		|| mul_overflow_size_t(dst->col, dst->row) == false)
		return ;
	expect_min = 0;
	if (only_positive == false)
		expect_min = -1;
	minmax = fdf_table_minmax(dst, false, FDF_HEIGHT);
	if (minmax <= 0)
		relu_fdf_table(dst, minmax, 0, expect_min);
	minmax = fdf_table_minmax(dst, true, FDF_HEIGHT);
	if (minmax >= 1)
		relu_fdf_table(dst, 1, minmax, 1);
}
