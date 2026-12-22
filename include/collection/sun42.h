/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   SUN42.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: phsottat <phsottat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 14:31:33 by phsottat          #+#    #+#             */
/*   Updated: 2026/11/14 14:43:08 by phsottat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SUN42_H
# define SUN42_H

# include <unistd.h>
# include <stdlib.h>
# include <stdbool.h>
# include <stdint.h>
# include "MLX42.h"
# include <fcntl.h>

/* ************************************************************************** */
/* src/utils/libft/type.h */
/* ************************************************************************** */

/**
 * Identifies the data component stored in a t_fdf_table array.
 *
 * - FDF_RED selects the red color component.
 *
 * - FDF_GREEN selects the green color component.
 *
 * - FDF_BLUE selects the blue color component.
 *
 * - FDF_ALPHA selects the alpha color component.
 *
 * - FDF_HEIGHT selects the height (arr, Z) component.
 */
typedef enum t_fdf_channel
{
	FDF_RED,
	FDF_GREEN,
	FDF_BLUE,
	FDF_ALPHA,
	FDF_HEIGHT
}	t_fdf_channel;

/**
 * Stores the height and optional RGBA color components of an FDF table.
 *
 * The table contains row * col cells. arr stores the height value of
 * each cell, while r, g, b, and a store its corresponding color
 * components.
 *
 * The arrays use the same linear indexing scheme, where the cell at
 * position (row, col) is stored at index row * col_count + col.
 *
 * @param row number of rows in the FDF table
 * @param col number of columns in the FDF table
 * @param arr array containing the height values of each FDF cell
 * @param r array containing the red color component of each cell
 * @param g array containing the green color component of each cell
 * @param b array containing the blue color component of each cell
 * @param a array containing the alpha color component of each cell
 */
typedef struct t_fdf_table
{
	size_t			row;
	size_t			col;
	int				*arr;
	unsigned char	*r;
	unsigned char	*g;
	unsigned char	*b;
	unsigned char	*a;
}	t_fdf_table;

typedef struct t_double2d
{
	float	x;
	float	y;
}	t_double2d;

/* ************************************************************************** */
/* src/utils/libft/taylor.h */
/* ************************************************************************** */

# ifndef PI314PM
#  define PI314PM 3.141592653589
# endif

t_double2d	complex_exp(t_double2d a);
t_double2d	complex_sin(t_double2d a);
t_double2d	complex_cos(t_double2d a);
t_double2d	complex_rotate(double angle);
t_double2d	complex_multiplication(t_double2d a, t_double2d b);
t_double2d	complex_reciprocal(t_double2d a);
float		complex_magnitude(t_double2d a, char is_square);
t_double2d	complex_power(t_double2d a, size_t power);

/**
 * Count the number of iterations required by a binary-search procedure
 * to locate min_input within the range [0, max_input].
 *
 * If min_input is greater than max_input, their values are exchanged
 * before performing the search.
 *
 * time/space: O(log(n)) / O(1)
 *
 * status: public api
 *
 * @param min_input target value to search for
 * @param max_input upper bound of the search range
 * @return number of binary-search iterations
 */
size_t		f_bisearch_count(size_t min_input, size_t max_input);

/**
 * Calculate the maximum value reached during a modified Collatz sequence.
 *
 * Even values are divided by div when div is positive, otherwise by 2.
 * Odd values are transformed using mul so that the multiplication factor
 * is always odd, followed by an addition of 1.
 *
 * The sequence terminates when x reaches 1 or after 10000 iterations.
 *
 * time/space: O(k) / O(1), where k is the number of iterations
 *
 * status: public api
 *
 * @param x initial value of the sequence
 * @param div divisor used for even values (falls back to 2 if zero)
 * @param mul multiplication factor used for odd values
 * @return maximum value encountered during the sequence
 */
size_t		f_collatz_max(size_t x, size_t div, size_t mul);

/**
 * compute normal distribution bell curve function.
 * 
 * status: public api
 * 
 * @param std standard deviation
 * @param means average score
 * @param x x value
 */
double	f_normal(double std, double means, double x);

/**
 * compute the standard deviation of the given dataset from the input array.
 * 
 * status: public api
 * 
 * @param vec_v array
 * @param dim the length of the array
 */
float	f_std(const float *vec_v, size_t dim);

float		f_sum(const float *vec_v, size_t dim);
double		f_pow(double x, size_t a);
double		f_root_find(double x, size_t a);
double		f_sin(double x);
double		f_cos(double x);
double		f_exp(double x);

/* ************************************************************************** */
/* src/input/table/table.h */
/* ************************************************************************** */

/**
 * Free and reset the t_fdf_table array
 *
 * time/space: O(1) / O(1)
 * 
 * status: public api
 *
 * @param src the target t_fdf_table array
 */
void	destroy_fdf_table(t_fdf_table *src);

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
t_fdf_table	create_fdf_table(size_t row, size_t col, bool is_rgba);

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
				t_fdf_format format, bool is_rgba);

/**
 * Apply modulo operation to every element of the selected FDF table channel.
 * Negative modulo values follow the C remainder operator semantics.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param dst FDF table to modify
 * @param mod modulo divisor (must be <= -2 or >= 2)
 * @param channel channel to modify (height or RGBA)
 */
void	mod_fdf_table(t_fdf_table *dst, int mod,
	t_fdf_channel channel);

/**
 * Clamp every element of the selected FDF table channel to the given interval.
 * If input_min is greater than input_max, the bounds are swapped.
 * RGBA channel bounds are restricted to the range [0, 255].
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param dst FDF table to modify
 * @param input_min lower interval bound
 * @param input_max upper interval bound
 * @param channel channel to clamp (height or RGBA)
 */
void	interval_fdf_table(t_fdf_table *dst, int input_min, int input_max,
	t_fdf_channel channel);


/**
 * Copy the channel from source FDF table to the dst FDF table.
 * dst and src should have the same numbers of row times column.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param dst FDF table to modify
 * @param src source FDF table (It isn't const, because the dst and src can be the same fdf table).
 * @param dst_channel channel to copy
 * @param src_channel channel to copy
 */
void	copy_fdf_table_channel(t_fdf_table *dst, t_fdf_table *src,
	t_fdf_channel dst_channel, t_fdf_channel src_channel);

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
	bool is_max, t_fdf_channel channel);

/**
 * Adding some number, such that every number in t_fdf_table become positive.
 *
 * time/space: O(n) / O(1)
 * 
 * status: public api
 *
 * @param dst the input t_fdf_table array
 */
void	positive_fdf_table(t_fdf_table *dst);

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
void	relu_fdf_table(t_fdf_table *dst, int min, int max, int expect);

/**
 * Scale an FDF table by duplicating its rows and columns.
 *
 * time/space: O(n^4)
 *
 * status: public api
 *
 * @param src source FDF table
 * @param scale_row row scaling factor
 * @param scale_col column scaling factor
 * @return scaled FDF table, or an empty table on failure
 */
t_fdf_table	scale_dim_fdf_table(const t_fdf_table *src,
	size_t scale_row, size_t scale_col);

/**
 * Multiply each selected FDF channel by scale.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 * 
 * @param dst FDF table to modify
 * @param scale multiplication factor
 * @param channel channel to modify
 */
void	scale_fdf_table(t_fdf_table *dst, float scale,
	t_fdf_channel channel);

/**
 * Add input to each value in the selected FDF channel.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 * 
 * @param dst FDF table to modify
 * @param input value to add
 * @param channel channel to modify
 */
void	add_fdf_table(t_fdf_table *dst, int input, t_fdf_channel channel);

/**
 * Add the selected channel of src to dst element by element.
 * dst and src should have the same numbers of row times column.
 *
 * time/space: O(n) / O(1)
 * 
 * status: public api
 *
 * @param dst FDF table to modify
 * @param src source FDF table
 * @param channel channel to add
 */
void	mix_add_fdf_table(t_fdf_table *dst,
	const t_fdf_table *src, t_fdf_channel channel);

/**
 * Multiply the selected channel of dst by src element by element.
 * dst and src should have the same numbers of row times column.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param dst FDF table to modify
 * @param src source FDF table
 * @param channel channel to multiply
 */
void	mix_hadamard_fdf_table(t_fdf_table *dst,
	const t_fdf_table *src, t_fdf_channel channel);

/**
 * Write a selected FDF table channel as ASCII characters to a file descriptor.
 *
 * Each channel value is mapped to a character using the supplied dictionary.
 * Height values are written directly, while RGBA values are clamped to the
 * interval [0, 255] before conversion.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param fd output file descriptor
 * @param src source FDF table
 * @param channel height or RGBA channel to write
 * @param dict character dictionary used for ASCII conversion
 *
 * @note Characters are aligned according to their column position.
 *  Does nothing if the selected channel data is unavailable.
 */
void	write_fdf_table_custom(int fd, const t_fdf_table *src,
	t_fdf_channel channel, const char *dict);

/**
 * Write an FDF table to a file descriptor.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param fd output file descriptor
 * @param src source FDF table
 * @param channel the rgba or height channel of the src table.
 * @param format output format (type t_fdf_format)
 */
void	write_fdf_table(int fd, const t_fdf_table *src,
	t_fdf_channel channel, t_fdf_format format);

#endif
