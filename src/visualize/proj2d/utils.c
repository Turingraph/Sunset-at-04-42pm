/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: phsottat <phsottat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 17:01:02 by phsottat          #+#    #+#             */
/*   Updated: 2026/09/08 17:33:00 by phsottat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "proj2d.h"

/**
 * Combine the RGBA channels of a table element into a 32-bit color.
 *
 * Missing channels are treated as zero. The channels are packed in
 * RGBA order, with red as the most significant byte and alpha as the
 * least significant byte.
 *
 * time/space: O(1) / O(1)
 *
 * status: internal helper
 *
 * @param src source FDF object
 * @param index element index whose RGBA channels are combined
 * @return packed 32-bit RGBA color, or 0 if src is NULL or index is invalid
 */
int32_t	rgba32_from_proj2d(const t_fdf_proj2d *src, size_t index)
{
	int32_t	r;
	int32_t	g;
	int32_t	b;
	int32_t	a;

	if (src == NULL
		|| mul_overflow_size_t(src->col, src->row) == false
		|| index >= src->row * src->col)
		return (0);
	r = 0;
	g = 0;
	b = 0;
	a = 0;
	if (src->r != NULL)
		r = (int32_t)src->r[index];
	if (src->g != NULL)
		g = (int32_t)src->g[index];
	if (src->b != NULL)
		b = (int32_t)src->b[index];
	if (src->a != NULL)
		a = (int32_t)src->a[index];
	return (r << 24 | g << 16 | b << 8 | a);
}

// time : O(1)
// space: O(1)
bool	isvalid_fdf_proj2d(const t_fdf_proj2d *src)
{
	if (src == NULL)
		return (false);
	if (src->width == 0
		|| mul_overflow_size_t(src->col, src->row) == false
		|| src->x == NULL
		|| src->y == NULL)
		return (false);
	return (true);
}

/**
 * Multiply every element of a vector by a scalar value.
 *
 * Modifies the vector in place. Does nothing if the vector is NULL.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param update_v vector to modify
 * @param scale scalar multiplication factor
 * @param dim number of elements in the vector
 */
void	scale_vector(float *update_v, float scale, size_t dim)
{
	size_t	i;

	i = 0;
	while (i < dim && update_v != NULL)
	{
		update_v[i] *= scale;
		i += 1;
	}
}

/**
 * Independently scale the horizontal and vertical coordinates of an FDF
 * projection.
 *
 * Modifies the position arrays in place. The horizontal coordinates are
 * multiplied by scale_x, while the vertical coordinates are multiplied
 * by scale_y. Does nothing if the FDF object or its position arrays are
 * invalid.
 *
 * time/space: O(n) / O(1), where n = row * col
 *
 * status: public api
 *
 * @param dst FDF projection to modify
 * @param scale_x horizontal scaling factor
 * @param scale_y vertical scaling factor
 */
void	scale_fdf_proj2d(t_fdf_proj2d *dst, float scale_x, float scale_y)
{
	if (dst == NULL || mul_overflow_size_t(dst->col, dst->row) == false
		|| dst->x == NULL || dst->y == NULL)
		return ;
	scale_vector(dst->x, scale_x, dst->col * dst->row);
	scale_vector(dst->y, scale_y, dst->col * dst->row);
}
