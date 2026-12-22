/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gradient.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: phsottat <phsottat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/29 16:16:49 by phsottat          #+#    #+#             */
/*   Updated: 2026/09/11 14:28:38 by phsottat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gradient.h"

/**
 * Retrieve the value of the requested RGBA channel.
 *
 * time/space: O(1) / O(1)
 *
 * status: internal helper
 *
 * @param rgba_type RGBA channel to retrieve
 * @param src source RGBA color
 * @return requested channel value, or 0 for an invalid channel
 */
static int	get_input_rgba(t_fdf_channel rgba_type, t_input_rgba src)
{
	if (rgba_type == FDF_RED)
		return (src.r);
	if (rgba_type == FDF_GREEN)
		return (src.g);
	if (rgba_type == FDF_BLUE)
		return (src.b);
	if (rgba_type == FDF_ALPHA)
		return (src.a);
	return (0);
}

/**
 * Interpolate an RGBA channel between the gradient endpoints.
 *
 * Calculates a channel value using linear interpolation between the
 * starting and ending RGBA colors according to the input threshold.
 *
 * Height-based gradients preserve the interpolation
 * result through integer conversion, while other gradient modes
 * round and clamp the result to [-255, 255].
 *
 * time/space: O(1) / O(1)
 *
 * status: internal helper
 *
 * @param rgba_type RGBA channel to interpolate
 * @param gradient_input gradient definition containing input and RGBA endpoints
 * @param threshold current input value used for interpolation
 * @return interpolated channel value
 *
 * @note If input_start equals input_end, returns the starting
 *  channel value.
 */
static int	get_interpolate(t_fdf_channel rgba_type,
	t_gradient gradient_input, int threshold)
{
	float	y;
	float	dx;
	float	dy;
	float	y1;
	float	y2;

	if (gradient_input.input_start == gradient_input.input_end)
		return (get_input_rgba(rgba_type, gradient_input.rgba_start));
	y1 = (float)(get_input_rgba(rgba_type, gradient_input.rgba_start));
	y2 = (float)(get_input_rgba(rgba_type, gradient_input.rgba_end));
	dx = (float)(gradient_input.input_end - gradient_input.input_start);
	if (dx == 0)
		dx = 1;
	dy = (float)(y2 - y1);
	y = (((float)(threshold - gradient_input.input_start)) / dx);
	y *= dy;
	y += y1;
	if (gradient_input.cell_channel == GRADIENT_HEIGHT)
		return ((int)y);
	return (f_interval_int((int)f_round(y), -255, 255));
}

/**
 * Retrieve the value used to evaluate a cell against a gradient range.
 *
 * Supports RGBA channels, row position, column position, and height.
 *
 * time/space: O(1) / O(1)
 *
 * status: internal helper
 *
 * @param src source FDF table
 * @param mode channel or cell attribute used as gradient input
 * @param index linear index of the target cell
 * @return requested cell value, or -255 if the source, channel,
 *  or index is invalid
 */
static int	get_gradient_input(const t_fdf_table *src,
	t_gradient_channel mode, size_t index)
{
	if (src == NULL)
		return (-255);
	if (index >= src->row * src->col)
		return (-255);
	if (mode == GRADIENT_RED && src->r != NULL)
		return ((int)src->r[index]);
	if (mode == GRADIENT_GREEN && src->g != NULL)
		return ((int)src->g[index]);
	if (mode == GRADIENT_BLUE && src->b != NULL)
		return ((int)src->b[index]);
	if (mode == GRADIENT_ALPHA && src->a != NULL)
		return ((int)src->a[index]);
	if (mode == GRADIENT_ROW)
		return ((int)(index / src->col));
	if (mode == GRADIENT_COL)
		return ((int)(index % src->col));
	if (mode == GRADIENT_HEIGHT && src->arr != NULL)
		return ((int)src->arr[index]);
	return (-255);
}

/**
 * Blend or replace an existing color channel with a new color value.
 *
 * When overwrite is enabled, returns the new color directly.
 * 
 * Otherwise, combines the existing and new color values using
 * alpha-weighted blending with the following formula.
 * - out = alpha * color_new + (255 - alpha) * color_old
 *
 * time/space: O(1) / O(1)
 *
 * status: internal helper
 *
 * @param alpha blending weight of the new color (0-255)
 * @param is_overwrite if true, replace the existing color
 * @param color_old existing color channel value
 * @param color_new new gradient color channel value
 * @return resulting color channel value clamped to [0, 255]
 *
 * @note The blending calculation does not divide by 255 before
 * clamping the result.
 * https://stackoverflow.com/questions/746899/how-to-calculate-an-rgb-colour-by-specifying-an-alpha-blending-amount
 */
static int	get_rgba_blending(int alpha, bool is_overwrite,
	int color_old, int color_new)
{
	if (is_overwrite == true)
		return (color_new);
	return (f_interval_int(
			alpha * color_new + (255 - alpha) * color_old,
			0, 255));
}

/**
 * Apply gradient colors to a single FDF table cell.
 *
 * Retrieves the cell's input value and checks whether it falls
 * within the configured gradient input range. If it does, interpolates
 * the RGBA gradient channels and updates the available RGB channels.
 *
 * When overwrite is enabled, the alpha channel is also updated if
 * available, and its interpolated value becomes the blending weight.
 * Otherwise, the existing alpha channel is used as the blending weight.
 *
 * Height-based gradients allow interpolated RGB values to bypass
 * the non-negative result check before being assigned to unsigned
 * color channels.
 *
 * time/space: O(1) / O(1)
 *
 * status: internal helper
 *
 * @param dst target FDF table to modify
 * @param gradient_input gradient definition
 * @param is_overwrite if true, replace existing colors instead of blending
 * @param i linear index of the target cell
 *
 * @note RGB and alpha channels are processed only when their
 *  corresponding destination arrays are available.
 */
static void	paint_gradient_fdf_table_unit(t_fdf_table *dst,
	t_gradient gradient_input, bool is_overwrite, size_t i)
{
	int				threshold;
	unsigned char	alpha;
	bool			is_input_height;

	threshold = get_gradient_input((const t_fdf_table *)dst,
			gradient_input.cell_channel, i);
	is_input_height = gradient_input.cell_channel == GRADIENT_HEIGHT;
	alpha = 255;
	if (dst->a != NULL && is_overwrite == false)
		alpha = dst->a[i];
	if (gradient_input.input_start <= threshold
		&& threshold <= gradient_input.input_end)
	{
		if (is_overwrite == true && dst->a != NULL
			&& get_interpolate(FDF_ALPHA, gradient_input, threshold) >= 0)
		{
			dst->a[i] = get_interpolate(FDF_ALPHA, gradient_input, threshold);
			alpha = dst->a[i];
		}
		if (dst->r != NULL
			&& (get_interpolate(FDF_RED, gradient_input, threshold) >= 0
				|| is_input_height))
			dst->r[i] = get_rgba_blending(alpha, is_overwrite, dst->r[i],
					get_interpolate(FDF_RED, gradient_input, threshold));
		if (dst->g != NULL
			&& (get_interpolate(FDF_GREEN, gradient_input, threshold) >= 0
				|| is_input_height))
			dst->g[i] = get_rgba_blending(alpha, is_overwrite, dst->g[i],
					get_interpolate(FDF_GREEN, gradient_input, threshold));
		if (dst->b != NULL
			&& (get_interpolate(FDF_BLUE, gradient_input, threshold) >= 0
				|| is_input_height))
			dst->b[i] = get_rgba_blending(alpha, is_overwrite, dst->b[i],
					get_interpolate(FDF_BLUE, gradient_input, threshold));
	}
}

/**
 * Apply a color gradient to cells within an input range.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param dst FDF table to modify
 * @param gradient_input gradient definition
 * @param is_overwrite if true, then replace existing colors instead of blending the color.
 */
void	paint_gradient_fdf_table(t_fdf_table *dst,
	t_gradient gradient_input, bool is_overwrite)
{
	size_t	i;

	if (mul_overflow_size_t(dst->col, dst->row) == false)
		return ;
	i = 0;
	while (dst != NULL && i < dst->row * dst->col && dst->arr != NULL)
	{
		paint_gradient_fdf_table_unit(dst, gradient_input,
			is_overwrite, i);
		i += 1;
	}
}
