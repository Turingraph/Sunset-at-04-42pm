#ifndef SUN42_CONVOLVE_H
# define SUN42_CONVOLVE_H

# include "sun42.h"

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
 * status: public api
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
 * status: public api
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
 * status: public api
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
 * status: public api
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
 * status: public api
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
 * status: public api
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
 * status: public api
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
 * status: public api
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
 * status: public api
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
 * status: public api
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
 * status: public api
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
 * status: public api (unchecked)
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
 * status: public api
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
 * status: public api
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
 * status: public api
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
 * status: public api
 *
 * @param dst FDF table to modify
 * @param gradient_input gradient definition
 * @param is_overwrite if true, then replace existing colors instead of blending the color.
 */
void	paint_gradient_fdf_table(t_fdf_table *dst,
	t_gradient gradient_input, bool is_overwrite);

#endif
