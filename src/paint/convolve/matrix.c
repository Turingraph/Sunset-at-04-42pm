/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: phsottat <phsottat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/29 14:34:06 by phsottat          #+#    #+#             */
/*   Updated: 2026/09/14 12:13:58 by phsottat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "convolve.h"

/**
 * Free the memory allocated for a matrix and reset its dimensions.
 *
 * Safely handles a NULL matrix pointer.
 *
 * time/space: O(1) / O(1)
 *
 * status: public api
 *
 * @param src matrix to destroy
 */
void	destroy_matrix(t_matrix *src)
{
	if (src == NULL)
		return ;
	free(src->arr);
	src->arr = NULL;
	src->row = 0;
	src->col = 0;
}

/**
 * Create a matrix with the specified dimensions and initialize every
 * element to the given scale value.
 *
 * Returns a matrix with a NULL array if allocation fails or the
 * requested dimensions are invalid.
 *
 * time/space: O(n) / O(n), where n = row * col
 *
 * status: public api
 *
 * @param row number of matrix rows
 * @param col number of matrix columns
 * @param scale initial value assigned to every element
 * @return initialized matrix; arr is NULL on failure
 */
t_matrix	create_matrix(size_t row, size_t col, float scale)
{
	t_matrix	dst;
	size_t		i;

	dst.row = row;
	dst.col = col;
	dst.arr = NULL;
	if (mul_overflow_size_t(col, row) == true)
		dst.arr = (float *)malloc(sizeof(float) * row * col);
	if (dst.arr == NULL)
	{
		destroy_matrix(&dst);
		return (dst);
	}
	i = 0;
	while (i < row * col)
	{
		dst.arr[i] = scale;
		i += 1;
	}
	return (dst);
}

/**
 * Compute the outer product of two vectors and store the result in
 * a square matrix.
 *
 * The resulting element at row i and column j is vec_v[i] * vec_u[j].
 * If either vector is NULL, its contribution is treated as 1.
 *
 * Returns a matrix initialized to 1 if both vectors are NULL.
 *
 * time/space: O(n^2) / O(n^2), where n = dim
 *
 * status: public api
 *
 * @param vec_v first input vector
 * @param vec_u second input vector
 * @param dim dimension of both input vectors
 * @return resulting dim-by-dim matrix; arr is NULL on allocation failure
 */
t_matrix	outer_product(const float *vec_v,
	const float *vec_u, size_t dim)
{
	t_matrix	dst;
	size_t		i;

	dst = create_matrix(dim, dim, 1);
	if (dst.arr == NULL || (vec_u == NULL && vec_v == NULL))
		return (dst);
	i = 0;
	while (i < dim * dim)
	{
		if (vec_u != NULL)
			dst.arr[i] *= vec_u[i % dim];
		if (vec_v != NULL)
			dst.arr[i] *= vec_v[i / dim];
		i += 1;
	}
	return (dst);
}

/*
// time : O(1)
// space: O(1)
bool	isvalid_matrix(const t_matrix *src)
{
	if (src == NULL || src->arr == NULL
		|| mul_overflow_size_t(src->col, src->row) == false
		|| src->col * src->row == 0)
		return (false);
	return (true);
}

// time : O(1)
// space: O(1)
bool	is_matrix_same_dim(const t_matrix *a, const t_matrix *b)
{
	if (isvalid_matrix(a) == false || isvalid_matrix(b) == false
		|| a->col != b->col || a->row != b->row)
		return (false);
	return (true);
}
*/

/**
 * Compute the dot product of two vectors.
 *
 * Returns 0 if either input vector is NULL.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param vec_v first input vector
 * @param vec_u second input vector
 * @param dim number of elements in both vectors
 * @return dot product of the two vectors
 */
float	dot_product(const float *vec_v, const float *vec_u, size_t dim)
{
	float	y;
	size_t	i;

	if (vec_v == NULL || vec_u == NULL)
		return (0);
	y = 0;
	i = 0;
	while (i < dim)
	{
		y += vec_v[i] * vec_u[i];
		i += 1;
	}
	return (y);
}

/**
 * Add the elements of a source vector to the corresponding elements
 * of a destination vector, modifying the destination in place.
 *
 * Does nothing if either vector is NULL.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param dst destination vector to modify
 * @param src source vector to add
 * @param dim number of elements in both vectors
 */
void	add_vector(float *dst, const float *src, size_t dim)
{
	size_t	i;

	if (dst == NULL || src == NULL)
		return ;
	i = 0;
	while (i < dim)
	{
		dst[i] += src[i];
		i += 1;
	}
}
