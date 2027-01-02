/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sun42.h                                            :+:      :+:    :+:   */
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
 * @param x initial value of the sequence
 * @param div divisor used for even values (falls back to 2 if zero)
 * @param mul multiplication factor used for odd values
 * @return maximum value encountered during the sequence
 */
size_t		f_collatz_max(size_t x, size_t div, size_t mul);

/**
 * compute normal distribution bell curve function.
 *
 * @param std standard deviation
 * @param means average score
 * @param x x value
 */
double	f_normal(double std, double means, double x);

/**
 * compute the standard deviation of the given dataset from the input array.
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
/* src/input/get_next_line/get_next_line.h */
/* ************************************************************************** */

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

typedef struct t_str_dynamic
{
	size_t	length;
	size_t	capacity;
	char	*str;
}	t_str_dynamic;

typedef enum t_file_mode
{
	FILE_READ = O_RDONLY,
	FILE_WRITE = O_WRONLY | O_CREAT | O_TRUNC,
}	t_file_mode;

/**
 * Open a file
 *
 * time/space: O(1) / O(1)
 *
 * @param file_name name or path of the file to open
 * @param file_mode file access mode
 *
 * @return file descriptor on success, or -1 when file_name is NULL
 */
int	load_file(const char *file_name, t_file_mode file_mode);

/* ************************************************************************** */
/* src/input/ascii/ascii.h */
/* ************************************************************************** */

# ifndef DICT_ASCII_LENGTH
#  define DICT_ASCII_LENGTH 80
# endif

# ifndef DICT_ASCII_A
#  define DICT_ASCII_A " `'.,:_-;~!^\"\\|)rvcilj+xnzt>=]*?}17JTC23%Yoyhk4$5IF&XVUGZEwemqdgPKO980DQRHNB#WM@"
# endif

# ifndef DICT_ASCII_B
#  define DICT_ASCII_B " .'`^\",:;Il!i>~+_-?]}1)|\\tjrxnvcz=7T23y45FXYUJCQ0OZmwqdkhoVGEegP*#MW&8%K9DRHNB@$"
# endif

# ifndef DICT_ASCII_C
#  define DICT_ASCII_C " `.-~'\":_,^=;>+!rc*\\z?TvJ7)|FiC}I31tlneoZ5Yxjy]2EwqkPh9d4VOGUKXHm8RD#$Bg0MNWQ%&@"
# endif

/**
 * Defines the writing mode used when serializing FDF data as fdf file as text
 * file with decimal numbers.
 *
 * - FDF_FORMAT_DECIMAL_BW writes only the height value of each FDF cell.
 *
 * - FDF_FORMAT_DECIMAL_RGBA writes the height value together with a full RGBA color.
 * 
 * - FDF_FORMAT_ASCII_A writes only the value of each FDF cell according to the 1st ASCII method as ASCII art.
 *
 * - FDF_FORMAT_ASCII_B writes only the value of each FDF cell according to the 2nd ASCII method as ASCII art.
 * 
 * - FDF_FORMAT_ASCII_C writes only the value of each FDF cell according to the 3rd ASCII method as ASCII art.
 */
typedef enum t_fdf_format
{
	FDF_FORMAT_DECIMAL_BW,
	FDF_FORMAT_DECIMAL_RGBA,
	FDF_FORMAT_ASCII_A,
	FDF_FORMAT_ASCII_B,
	FDF_FORMAT_ASCII_C,
	// WRITE_PNG,
	// WRITE_JPG
}	t_fdf_format;

/**
 * Count how many characters are there in a string.
 * 
 * time/space: O(n) / O(1)
 */
size_t	str_length(const char *str);

/**
 * Convert a string representing an integer in a given base.
 *
 * A leading '-' is interpreted as a negative sign.
 * The resulting value must fit within the range of an int.
 *
 * time/space: O(1) / O(1)
 *
 * @param src the string to convert
 * @param is_int set to false if conversion fails
 * @param base the numeric base used for conversion
 * @param digits maximum number of characters to convert.
 * If digits is 0, then this function will convert every input character as string.
 *
 * @return converted integer, or -1 if conversion fails or overflows
 */
int	str_to_int(const char *src, bool *is_int, const char *base, size_t digits);

/**
 * Convert a whole string representing an integer in a decimal base.
 *
 * A leading '-' is interpreted as a negative sign.
 * The resulting value must fit within the range of an int.
 *
 * time/space: O(1) / O(1)
 * 
 * @param src the string to convert
 * @param is_int set to false if conversion fails
 *
 * @return converted integer, or -1 if conversion fails or overflows
 */
int	str_to_int10(const char *src, bool *is_int);

/**
 * Write an integer to a file descriptor using the specified base.
 *
 * The output is padded with the first character of base until it
 * reaches digits characters.
 *
 * time/space: O(n) / O(1)
 * 
 * @param n integer to write
 * @param fd file descriptor used for output
 * @param base numeric base used for representation, return 0 if base is NULL
 * @param digits minimum number of characters to write
 *
 * @return number of characters written
 */
size_t	write_int(int n, int fd, const char *base, size_t digits);

/**
 * Write an integer to a file descriptor using the decimal base.
 *
 * The output is padded with the first character of base until it
 * reaches digits characters.
 *
 * time/space: O(n) / O(1)
 * 
 * @param n integer to write
 * @param fd file descriptor used for output
 *
 * @return number of characters written
 */
size_t	write_int10(int n, int fd);

/* ************************************************************************** */
/* src/input/table/table.h */
/* ************************************************************************** */

/**
 * Free and reset the t_fdf_table array
 *
 * time/space: O(1) / O(1)
 *
 * @param src the target t_fdf_table array
 */
void	destroy_fdf_table(t_fdf_table *src);

/**
 * Define t_fdf_table as array with only 0.
 *
 * time/space: O(n) / O(n)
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
 * @param dst the input t_fdf_table array
 */
void	positive_fdf_table(t_fdf_table *dst);

/**
 * Making all number that in an interval between minimum target number
 *  and maximum target number equal to the expected number
 *
 * time/space: O(n) / O(1)
 *
 * @param dst the input t_fdf_table array
 * @param min the minimum target number
 * @param max the maximum target number
 * @param expect the expected number
 */
void	relu_fdf_table(t_fdf_table *dst, int min, int max, int expect);

/**
 * Clamp every element of the selected FDF table channel to the interval
 * between 0 to DICT_ASCII_LENGTH - 1.
 * RGBA channel bounds are restricted to the range [0, 255].
 *
 * time/space: O(n) / O(1)
 *
 * @param dst FDF table to modify
 * @param input_min lower interval bound
 * @param input_max upper interval bound
 * @param channel channel to clamp (height or RGBA)
 */
void	bound_fdf_table(t_fdf_table *dst, t_fdf_channel channel);

/**
 * Scale an FDF table by duplicating its rows and columns.
 *
 * time/space: O(n^4)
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
 * @param fd output file descriptor
 * @param src source FDF table
 * @param channel the rgba or height channel of the src table.
 * @param format output format (type t_fdf_format)
 */
void	write_fdf_table(int fd, const t_fdf_table *src,
	t_fdf_channel channel, t_fdf_format format);

/* ************************************************************************** */
/* src/paint/convolve/convolve.h */
/* ************************************************************************** */

typedef struct t_matrix
{
	size_t	row;
	size_t	col;
	float	*arr;
}	t_matrix;

typedef struct t_float_arr
{
	float	*arr;
	size_t	length;
}	t_float_arr;

/**
 * Free the memory allocated for a matrix and reset its dimensions.
 *
 * Safely handles a NULL matrix pointer.
 *
 * time/space: O(1) / O(1)
 *
 * @param src matrix to destroy
 */
void	destroy_matrix(t_matrix *src);

/**
 * Create a matrix with the specified dimensions and initialize every
 * element to the given scale value.
 *
 * Returns a matrix with a NULL array if allocation fails or the
 * requested dimensions are invalid.
 *
 * time/space: O(n) / O(n), where n = row * col
 *
 * @param row number of matrix rows
 * @param col number of matrix columns
 * @param scale initial value assigned to every element
 * @return initialized matrix; arr is NULL on failure
 */
t_matrix	create_matrix(size_t row, size_t col, float scale);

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
 * @param vec_v first input vector
 * @param vec_u second input vector
 * @param dim dimension of both input vectors
 * @return resulting dim-by-dim matrix; arr is NULL on allocation failure
 */
t_matrix	outer_product(const float *vec_v,
	const float *vec_u, size_t dim);

/**
 * Compute the dot product of two vectors.
 *
 * Returns 0 if either input vector is NULL.
 *
 * time/space: O(n) / O(1)
 *
 * @param vec_v first input vector
 * @param vec_u second input vector
 * @param dim number of elements in both vectors
 * @return dot product of the two vectors
 */
float	dot_product(const float *vec_v, const float *vec_u, size_t dim);

/**
 * Add the elements of a source vector to the corresponding elements
 * of a destination vector, modifying the destination in place.
 *
 * Does nothing if either vector is NULL.
 *
 * time/space: O(n) / O(1)
 *
 * @param dst destination vector to modify
 * @param src source vector to add
 * @param dim number of elements in both vectors
 */
void	add_vector(float *dst, const float *src, size_t dim);

/**
 * Create a 1D Gaussian Blur kernel.
 *
 * time/space: O(n) / O(n)
 *
 * @param dim the dimension of the kernel.
 * @param std standard deviation arguments.
 * @return allocated 1D kernel with 2 * dim + 1 items,
 * or NULL if allocation fails
 */
t_float_arr	kernel_gauss1d(size_t dim, float std);

/**
 * Create a 2D Blur Gaussian kernel from two 1D Gaussian kernels.
 *
 * time/space: O(n^2) / O(n^2)
 *
 * @param dim half the kernel width. If dim is less than 1,
 * then the return output will have dimension equal to 3.
 * @param std_1 standard deviation for the first dimension
 * @param std_2 standard deviation for the second dimension
 * @return generated Gaussian kernel as array of float,
 * with (2 * dim + 1) * (2 * dim + 1) items.
 * 
 * @see 3B1B convolution video https://youtu.be/KuXjwB4LzSA?si=9DNIvf9SS2SX4jET
 *  for more details
 */
t_matrix	kernel_gauss(size_t dim, float std_1, float std_2);

/**
 * Create a 1D kernel with an inner region and an outer region.
 *
 * The inner region is centered on the kernel and uses inner_num.
 * Remaining elements on both sides use outer_num.
 * 
 * time/space: O(n) / O(n)
 *
 * @param inner_dim dimension of the inner region.
 * @param outer_dim dimension of the resulting kernel.
 * @param inner_num value utilized by the inner region.
 * @param outer_num value utilized by the outer region.
 * @return allocated 1D kernel, or NULL if allocation fails
 */
t_float_arr	kernel_edge1d(size_t inner_dim, size_t outer_dim,
	float inner_num, float outer_num);

/**
 * Create a square edge-detection/sharp convolution kernel.
 * The resulting kernel has odd dimensions, with a minimum dimension of 3.
 * If inner_dim is greater than outer_dim, the dimensions are swapped.
 * 
 * time/space: O(n^2) / O(n^2)
 *
 * @param inner_dim dimension of the inner region.
 * @param outer_dim dimension of the resulting square kernel.
 * @param input value utilized by the inner region.
 * @param kernel_sum if kernel_sum = 1 means sharp, 0 means edge detection.
 * @return allocated square edge kernel, or NULL if allocation fails
 * @see Image convolution tutorial https://www.youtube.com/live/8rrHTtUzyZA?si=UZVlq0cpb2X95MZN
 * for more details.
 */
t_matrix	kernel_edge(size_t inner_dim, size_t outer_dim, float input, float kernel_sum);

/**
 * Create a square cross-shaped convolution kernel.
 *
 * Constructs a kernel using the outer product of two 1D kernels.
 * The inner region of each 1D kernel is filled with 0, while the
 * remaining elements are filled with 1, producing a cross-shaped
 * pattern in the resulting 2D kernel.
 *
 * Both dimensions are adjusted to odd values with a minimum of 3.
 * If inner_dim is greater than outer_dim, the dimensions are swapped.
 *
 * time/space: O(n^2) / O(n^2)
 *
 * @param inner_dim dimension of the inner region
 * @param outer_dim dimension of the resulting square kernel
 * @return allocated cross-shaped kernel, or an empty matrix on failure
 */
t_matrix	kernel_cross(size_t inner_dim, size_t outer_dim);

/**
 * Create a square convolution kernel for counting neighboring elements.
 *
 * Initializes the kernel with 1 outside the centered inner region.
 * The inner region is excluded from neighbor counting by containing
 * 0 values.
 *
 * Both dimensions are adjusted to odd values with a minimum of 3.
 * If inner_dim is greater than outer_dim, the dimensions are swapped.
 *
 * time/space: O(n^2) / O(n^2)
 *
 * @param inner_dim dimension of the excluded inner region
 * @param outer_dim dimension of the resulting square kernel
 * @return allocated neighbor-counting kernel, or an empty matrix
 *  on failure
 *
 * @note The resulting kernel can be used to count active elements
 *  surrounding a centered region through convolution.
 */
t_matrix	kernel_count_neighbors(size_t inner_dim, size_t outer_dim);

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
t_fdf_table	convolve_fdf_table(const t_fdf_table *src, t_matrix kernel, bool is_normal);

/**
 * Apply boolean conversion to an FDF table before convolution.
 *
 * Creates a copy of the source table, converts its height values into
 * boolean-like values, then applies the specified convolution kernel.
 *
 * time/space: O(n * m^2) / O(n)
 *
 * @param src source FDF table
 * @param kernel convolution kernel
 * @param only_positive if true, map negative values to 0;
 *  otherwise, map negative values to -1.
 * @return convolved FDF table, or an empty table on failure
 *
 * @note The source table remains unchanged.
 */
t_fdf_table	convolve_bool_fdf_table(const t_fdf_table *src,
	t_matrix kernel, bool only_positive);

/**
 * Count the active neighbors of every cells within the input t_fdf_table src
 * within the dim x dim square area. Return the output as FDF table.
 *
 * time/space: O(n * m^2) / O(n + m^2)
 *
 * @param src source FDF table
 * @param dim neighborhood kernel dimension
 * @return FDF table containing the active neighbor count for each element,
 *  or an empty table on failure
 */
t_fdf_table	count_neighbors_fdf_table(const t_fdf_table *src, size_t dim);

/**
 * Apply a configurable Conway-style cellular automaton to an FDF table.
 *
 * Counts the active neighbors surrounding each cell using a square
 * neighborhood kernel, then determines cell birth and survival according
 * to the supplied lookup tables.
 *
 * The neighborhood dimension is adjusted to an odd value and has a
 * minimum dimension of 3. The center cell is excluded from neighbor
 * counting.
 *
 * Each rule string represents a lookup table indexed by the number of
 * active neighbors:
 * - An odd-parity character activates the corresponding rule.
 * - An even-parity character deactivates the corresponding rule.
 *
 * For example, "0110" means:
 * - 0 neighbors: inactive
 * - 1 neighbor : active
 * - 2 neighbors: active
 * - 3 neighbors: inactive
 *
 * rules_birth determines whether an inactive cell becomes active.
 * rules_survive determines whether an active cell remains active.
 *
 * time/space: O(n * m^2) / O(n + m^2)
 *
 * @param src source FDF table representing the current generation
 * @param dim neighborhood kernel dimension (3, 5, 7, etc.)
 * @param rules_birth lookup table for activating inactive cells
 * @param rules_survive lookup table for preserving active cells
 * @return FDF table representing the next generation,
 *  or an empty table on failure
 *
 * @note If both rule strings are NULL, returns the neighbor-count table
 *  with 1 added to each element.
 * @note If either rule string is NULL, the corresponding rule is not applied.
 */
t_fdf_table	conway_fdf_table(const t_fdf_table *src, size_t dim,
	const char *rules_birth, const char *rules_survive);

/* ************************************************************************** */
/* src/paint/gradient/gradient.h */
/* ************************************************************************** */


/**
 * Defines a color input for t_gradient argument of the function `paint_gradient_fdf_table`
 * 
 * If the color channel is less than 0, then the color isn't render.
 */
typedef struct t_input_rgba
{
	int	r;
	int	g;
	int	b;
	int	a;
}	t_input_rgba;

typedef enum t_gradient_channel
{
	GRADIENT_RED,
	GRADIENT_GREEN,
	GRADIENT_BLUE,
	GRADIENT_ALPHA,
	GRADIENT_ROW,
	GRADIENT_COL,
	GRADIENT_HEIGHT
}	t_gradient_channel;

/**
 * Defines a color gradient over a selected cell property.
 *
 * cell_channel selects the property used to determine the gradient position.
 * input_start and input_end define the affected range.
 * rgba_start and rgba_end define the colors at the range boundaries.
 */
typedef struct t_gradient
{
	t_input_rgba		rgba_start;
	t_input_rgba		rgba_end;
	t_gradient_channel	cell_channel;
	int					input_start;
	int					input_end;
}	t_gradient;

/**
 * Apply a color gradient to cells within an input range.
 *
 * time/space: O(n) / O(1)
 *
 * @param dst FDF table to modify
 * @param gradient_input gradient definition
 * @param is_overwrite if true, then replace existing colors instead of blending the color.
 */
void	paint_gradient_fdf_table(t_fdf_table *dst,
	t_gradient gradient_input, bool is_overwrite);


/* ************************************************************************** */
/* src/paint/aura/aura.h */
/* ************************************************************************** */

# ifndef AURA_PIANISSIMO
#  define AURA_PIANISSIMO 0.025
# endif

# ifndef AURA_PIANO
#  define AURA_PIANO 0.05
# endif

# ifndef AURA_MEZZO
#  define AURA_MEZZO 0.075
# endif

# ifndef AURA_FORTE
#  define AURA_FORTE 0.1
# endif

/**
 * Calculate |x * y * z|^(1/2)
 * 
 * time/space: O(1) / O(1)
 */
double	aura_root2(double x, double y, double z);

/**
 * Calculate |x * y * z|^(1/3)
 * 
 * time/space: O(1) / O(1)
 */
double	aura_root3(double x, double y, double z);

/**
 * Calculate |x + y + z|
 * 
 * time/space: O(1) / O(1)
 */
double	aura_addsub(double x, double y, double z);

/**
 * Calculate x^z + y^z - floor((x^z + y^z)^(1/z))
 * 
 * time/space: O(1) / O(1)
 */
double	aura_fermat(double x, double y, double z);

double	aura_hypnotize_no2(double x, double y, double z);
double	aura_hypnotize_no3(double x, double y, double z);
double	aura_fractal_no2(double x, double y, double z);
double	aura_fractal_no3(double x, double y, double z);

/**
 * Calculate |x| + |y| + |z| - |x + y + z|
 * 
 * time/space: O(1) / O(1)
 */
double	aura_inequality_triangle(double x, double y, double z);

/**
 * Calculate (x + y + z) / 3 - (xyz)^(1/3)
 * 
 * time/space: O(1) / O(1)
 */
double	aura_inequality_amgm(double x, double y, double z);

/**
 * Calculate the x^2 + y^2 + z^2 - (x + y + z)^2
 * 
 * time/space: O(1) / O(1)
 */
double	aura_inequality_cauchy(double x, double y, double z);
double	aura_inequality_addmul(double x, double y, double z);

double	aura_chainsawman_no2(double x, double y, double z);
double	aura_chainsawman_no3(double x, double y, double z);
double	aura_disco_no2(double x, double y, double z);
double	aura_disco_no3(double x, double y, double z);

/**
* Calculate (x^2 + y^2 + z^2)^(1/2)
* 
* time/space: O(1) / O(1)
*/
double	aura_pythagoras(double x, double y, double z);

/**
 * Return max(x, y, z)
 * 
 * time/space: O(1) / O(1)
 */
double	aura_max(double x, double y, double z);

/**
 * Calculate min(x, y, z)
 * 
 * time/space: O(1) / O(1)
 */
double	aura_min(double x, double y, double z);

t_double2d	complex_x2(t_double2d a);
t_double2d	complex_x3(t_double2d a);

/**
 * Paint a table FDF channel using the value of each cell from
 * the origin in the complex plane, as |z.x + z.im|.
 * If aura is not NULL, its output will be utilized instead
 * of the default complex-plane distance.
 * 
 * time/space: O(n) + O(aura) / O(1)
 *
 * @param dst destination FDF table to paint
 * @param channel FDF channel to paint
 * @param zoom Zoom level
 * @param aura_custom optional function to calculate the value of each cell
 * It is f(x, y, z). If it is NULL, then f(x, y, z) = |x + y + z|.
 */
void	paint_aura_fdf_table(t_fdf_table *dst,
	double zoom,
	t_fdf_channel channel,
	double (*aura_custom)(double x, double y, double z));

/**
 * Compute z' = complex_func(x).
 * Then check whether z.x is even or z.y is even
 * 
 * If complex_func is not NULL, then complex_func is identity function.
 *
 * time/space: O(1) / O(1)
 *
 * @param x complex number input
 * @param scale scaling x
 * @param complex_func optional complex function applied to the cell
 * coordinate.
 * @return true if z.x is even and z.y is even, false otherwise.
 */
double	aura_custom_andmod(t_double2d x, double z,
	t_double2d (*complex_func)(t_double2d a));

/**
 * Compute z' = complex_func(the complex coordinate of the cell).
 * Then check whether the magnitude of a z is odd.
 * 
 * If complex_func is not NULL, then complex_func is identity function.
 *
 * time/space: O(1) / O(1)
 *
 * @param dst FDF table to check
 * @param index index of the cell to check
 * @param complex_func optional complex function applied to the cell
 * coordinate before calculating its magnitude
 * @return true if the rounded coordinate magnitude is odd,
 * false otherwise.
 */
double	aura_custom_bi(t_double2d x, double z,
	double (*aura_custom)(double x, double y, double z),
	t_double2d (*complex_func)(t_double2d a));

#endif
