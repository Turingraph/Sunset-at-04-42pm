/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convolve.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: phsottat <phsottat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/29 16:15:53 by phsottat          #+#    #+#             */
/*   Updated: 2026/10/21 13:14:08 by phsottat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "convolve.h"

/**
 * Retrieve an FDF height value while clamping coordinates to the table bounds.
 *
 * Coordinates outside the source table are replaced with the nearest valid
 * edge coordinate before accessing the height array.
 *
 * time/space: O(1) / O(1)
 *
 * status: internal helper
 *
 * @param src source FDF table
 * @param ix horizontal coordinate
 * @param iy vertical coordinate
 * @return height value at the clamped coordinates
 */
static int	clamped(const t_fdf_table *src, int ix, int iy)
{
	if (ix < 0)
		ix = 0;
	else if (ix >= (int)src->col)
		ix = (int)src->col - 1;
	if (iy < 0)
		iy = 0;
	else if (iy >= (int)src->row)
		iy = (int)src->row - 1;
	return (src->arr[iy * src->col + ix]);
}

/**
 * Calculate the array index of a position within a square convolution kernel.
 *
 * The kernel center is treated as the origin. The supplied coordinates are
 * interpreted as offsets from that center.
 *
 * time/space: O(1) / O(1)
 *
 * status: internal helper
 *
 * @param dim kernel dimension
 * @param col number of columns in the kernel
 * @param i vertical offset from the kernel center
 * @param j horizontal offset from the kernel center
 * @return linear array index corresponding to the specified offset
 */
static size_t	get_convolve_index(size_t dim, size_t col, int i, int j)
{
	int	y;

	y = (((int)dim) / 2 + i) * ((int)col) + ((int)dim) / 2 + j;
	return ((size_t)y);
}

/**
 * Get the neighborhood matrix from the input FDF table src based on the ix and iy position.
 *
 * time/space: O(n^2) / O(n^2)
 *
 * status: internal helper
 *
 * @param src source FDF table
 * @param dst neighborhood matrix
 * @param ix horizontal center coordinate in the source table
 * @param iy vertical center coordinate in the source table
 * @return update the neighborhood matrix dst in place.
 */
static void	init_src_kernel_int(const t_fdf_table *src,
	t_matrix *dst, int ix, int iy)
{
	int			i;
	int			j;

	if (dst->arr == NULL)
		return ;
	i = 0;
	while (i <= (int)dst->col / 2)
	{
		j = 0;
		while (j <= (int)dst->col / 2)
		{
			dst->arr[get_convolve_index(dst->col, dst->col, i, j)] = clamped(src, ix + j, iy + i);
			dst->arr[get_convolve_index(dst->col, dst->col, i, -j)] = clamped(src, ix - j, iy + i);
			dst->arr[get_convolve_index(dst->col, dst->col, -i, j)] = clamped(src, ix + j, iy - i);
			dst->arr[get_convolve_index(dst->col, dst->col, -i, -j)] = clamped(src, ix - j, iy - i);
			j += 1;
		}
		i += 1;
	}
}

/**
 * Apply a convolution kernel to a single source table element.
 *
 * Extracts the source neighborhood centered on the specified index,
 * then calculates its dot product with the kernel or its average value
 * when the kernel array is NULL.
 *
 * If is_normal is true, the result is normalized according to the kernel
 * coefficient sum, or averaged when using the default averaging kernel.
 *
 * time/space: O(m^2) / O(m^2)
 *
 * status: internal helper
 *
 * @param src source FDF table
 * @param index linear index of the element to convolve
 * @param kernel convolution kernel
 * @param is_normal whether to normalize the convolution result
 * @return convolved integer value
 *
 * @note Returns 0 if neighborhood allocation fails.
 *  The allocated neighborhood is freed before returning.
 */
static int	convolve_unit(const t_fdf_table *src, size_t index,
	t_matrix kernel, bool is_normal, t_matrix *src_kernel)
{
	int			output;
	size_t		dim;

	dim = kernel.col;
	output = 0;
	init_src_kernel_int(src, src_kernel,
			(int)(index % src->col), (int)(index / src->col));
	if (src_kernel->arr == NULL)
		return (output);
	if (kernel.arr != NULL)
	{
		output = dot_product(src_kernel->arr,
				kernel.arr, dim * dim);
		if ((float)f_abs(f_sum(kernel.arr, dim * dim)) > 0.2 && is_normal == true)
			output = (int)f_round(
					(float)output / (float)(f_sum(kernel.arr, dim * dim)));
	}
	else if (is_normal == true && dim > 0)
		output = (int)f_round(
				f_sum(src_kernel->arr, dim * dim) / (float)(dim * dim));
	else
		output = (int)f_round(f_sum(src_kernel->arr, dim * dim));
	return (output);
}

/**
 * Apply a convolution kernel to FDF_HEIGHT channels.
 * 
 * The kernel must be a square matrix with odd dimensions (e.g. 3x3, 5x5).
 * For each pixel, the kernel is centered on that pixel. Samples outside
 * the source image are clamped to the nearest edge pixel.
 * 
 * If kernel is NULL, an average kernel will be utilized instead.
 *
 * time/space: O(n * m^2) / O(n)
 * 
 * status: public api
 *
 * @param src source FDF table
 * @param kernel square convolution kernel.
 * If the kernel.arr is NULL but kernel dimension is valid, than the kernel is averaging blur kernel.
 * If the kernel dimension is invalidL, then return NULL table
 * @param is_normal if true, then normalizing the kernel dot product output.
 * @return FDF table with the selected channels convolved
 * 
 * @see 3B1B convolution video https://youtu.be/KuXjwB4LzSA?si=9DNIvf9SS2SX4jET
 * for more details
 */
t_fdf_table	convolve_fdf_table(const t_fdf_table *src, t_matrix kernel, bool is_normal)
{
	t_fdf_table	dst;
	size_t		i;
	t_matrix	src_kernel;

	if (src == NULL || src->arr == NULL
		|| mul_overflow_size_t(src->col, src->row) == false
		|| mul_overflow_size_t(kernel.col, kernel.row) == false
		|| (kernel.arr != NULL
			&& (kernel.col != kernel.row || kernel.col % 2 == 0 || kernel.col < 3)))
		return (create_fdf_table(0, 0, false));
	dst = scale_dim_fdf_table(src, 1, 1);
	if (dst.arr == NULL)
		return (create_fdf_table(0, 0, false));
	src_kernel = create_matrix(kernel.row, kernel.col, 1);
	if (src_kernel.arr == NULL)
	{
		destroy_fdf_table(&dst);
		return (dst);
	}
	i = 0;
	while (i < src->col * src->row)
	{
		dst.arr[i] = convolve_unit(src, i, kernel, is_normal, &src_kernel);
		i += 1;
	}
	destroy_matrix(&src_kernel);
	return (dst);
}
