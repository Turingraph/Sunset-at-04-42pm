/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: phsottat <phsottat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/29 14:44:49 by phsottat          #+#    #+#             */
/*   Updated: 2026/10/21 14:03:40 by phsottat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "table.h"

/**
 * Free and reset the t_fdf_table array
 *
 * time/space: O(1) / O(1)
 * 
 * status: public api
 *
 * @param src the target t_fdf_table array
 */
void	destroy_fdf_table(t_fdf_table *src)
{
	if (src == NULL)
		return ;
	free(src->arr);
	free(src->r);
	free(src->g);
	free(src->b);
	free(src->a);
	src->arr = NULL;
	src->r = NULL;
	src->g = NULL;
	src->b = NULL;
	src->a = NULL;
	src->row = 0;
	src->col = 0;
}

/**
 * Define t_fdf_table as array with only 0.
 *
 * time/space: O(n) / O(n)
 * 
 * status: public api
 *
 * @param row row of the target table (corresponding to y position)
 * @param col row of the target table (corresponding to x position)
 * @param is_rgba if is_rgba is true, then using malloc saving more
 *  extra color (the initialized color is black).
 * 
 * @return array with only 0 as t_fdf_table with specified rows and columns.
 */
t_fdf_table	create_fdf_table(size_t row, size_t col, bool is_rgba)
{
	t_fdf_table	dst;

	dst.arr = NULL;
	if (mul_overflow_size_t(col, row) == true)
		dst.arr = malloc_talk(sizeof(int) * row * col, "create_fdf_table");
	dst.row = row;
	dst.col = col;
	dst.r = NULL;
	dst.g = NULL;
	dst.b = NULL;
	dst.a = NULL;
	if (is_rgba == true && mul_overflow_size_t(col, row) == true)
	{
		dst.r = malloc_talk(sizeof(unsigned char) * row * col,
				"create_fdf_table");
		dst.g = malloc_talk(sizeof(unsigned char) * row * col,
				"create_fdf_table");
		dst.b = malloc_talk(sizeof(unsigned char) * row * col,
				"create_fdf_table");
		dst.a = malloc_talk(sizeof(unsigned char) * row * col,
				"create_fdf_table");
	}
	if (dst.arr == NULL)
		destroy_fdf_table(&dst);
	return (dst);
}

/**
 * Get the size of the column of the t_fdf_load_arr.
 * 
 * time/space: O(n) / O(1)
 * 
 * status: internal helper
 * 
 * @param src the loading input.
 * @return the column of src
 */
static size_t	fdf_load_col(const t_fdf_load_arr *src)
{
	size_t	i;
	size_t	col;

	col = 0;
	i = 0;
	while (i < src->length && src->arr != NULL)
	{
		if (col < src->arr[i].length)
			col = src->arr[i].length;
		i += 1;
	}
	return (col);
}

/**
 * Transfer RGBA color data from a t_fdf_load to a t_fdf_table.
 *
 * time/space: O(1) / O(1)
 *
 * status: internal helper
 *
 * @param src the source t_fdf_load containing RGBA data
 * @param dst the destination t_fdf_table
 * @param row the target row-th row
 * (in the while loop of fdfload_to_fdftable.)
 * @param col the target col-th column
 * (in the while loop of fdfload_to_fdftable.)
 */
static void	transfer_fdf_load_rgba(const t_fdf_load *src,
	t_fdf_table *dst, size_t row, size_t col)
{
	if (src != NULL && dst != NULL
		&& mul_overflow_size_t(dst->col, dst->row) == true
		&& col < dst->col * dst->row
		&& row < dst->row && col < dst->col && col < src->length)
	{
		if (src->r != NULL && dst->r != NULL)
			dst->r[dst->col * row + col] = src->r[col];
		if (src->g != NULL && dst->g != NULL)
			dst->g[dst->col * row + col] = src->g[col];
		if (src->b != NULL && dst->b != NULL)
			dst->b[dst->col * row + col] = src->b[col];
		if (src->a != NULL && dst->a != NULL)
			dst->a[dst->col * row + col] = src->a[col];
	}
}

/**
 * Convert a t_fdf_load_arr into a t_fdf_table.
 *
 * time/space: O(n) / O(n)
 *
 * status: internal helper
 *
 * @param src the source t_fdf_load_arr containing loaded data
 * @param is_rgba if true, allocate and transfer RGBA color data
 *
 * @return a t_fdf_table containing the transferred values and,
 *  optionally, RGBA color data. Returns an empty table if src is invalid
 *  or table allocation fails.
 */
t_fdf_table	fdfload_to_fdftable(const t_fdf_load_arr *src, bool is_rgba)
{
	t_fdf_table	dst;
	size_t		i;
	size_t		j;

	if (src == NULL || src->arr == NULL
		|| src->length == 0 || src->capacity == 0)
		return (create_fdf_table(0, 0, false));
	dst = create_fdf_table(src->length, fdf_load_col(src), is_rgba);
	if (dst.arr == NULL)
		return (dst);
	i = 0;
	while (i < src->length)
	{
		j = 0;
		while (j < src->arr[i].length && src->arr[i].arr != NULL)
		{
			dst.arr[dst.col * i + j] = src->arr[i].arr[j];
			if (is_rgba == true)
				transfer_fdf_load_rgba(&(src->arr[i]), &dst, i, j);
			j += 1;
		}
		i += 1;
	}
	return (dst);
}

/**
 * Load target file as t_fdf_table 5 rgba and height integer array data.
 *
 * time/space: O(n) / O(n)
 *
 * status: public api
 * 
 * @param file_name the input file
 * @param format the input format (with type t_fdf_format).
 * @param is_rgba if is_rgba == true, then the program using malloc 
 * for initializing rgba color.
 * @return return the array that contains rgba and height of the height map.
 */
t_fdf_table	load_fdf_table(const char *file_name,
	t_fdf_format format, bool is_rgba)
{
	t_fdf_table		dst;
	t_fdf_load_arr	src;

	src = fetch_fdf_load(open(file_name, O_RDONLY), format);
	if (isvalid_fdf_load_arr(&src, (int)src.length - 1) == false)
	{
		destroy_fdf_load_arr(&src);
		return (create_fdf_table(0, 0, false));
	}
	dst = fdfload_to_fdftable(&src, is_rgba);
	destroy_fdf_load_arr(&src);
	return (dst);
}
