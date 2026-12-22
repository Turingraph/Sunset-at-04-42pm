#include "convolve.h"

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
	t_matrix kernel, bool only_positive)
{
	t_fdf_table	dst;
	t_fdf_table	bi;

	if (src == NULL || src->arr == NULL
		|| mul_overflow_size_t(src->col, src->row) == false
		|| mul_overflow_size_t(kernel.col, kernel.row) == false)
		return (create_fdf_table(0, 0, false));
	bi = scale_dim_fdf_table(src, 1, 1);
	if (bi.arr == NULL)
	{
		destroy_fdf_table(&bi);
		return (create_fdf_table(0, 0, false));
	}
	bool_fdf_table(&bi, only_positive);
	dst = convolve_fdf_table(&bi, kernel, false);
	destroy_fdf_table(&bi);
	return (dst);
}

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

t_fdf_table	count_neighbors_fdf_table(const t_fdf_table *src, size_t dim)
{
	t_fdf_table	dst;
	t_matrix	kernel;

	if (src == NULL || src->arr == NULL
		|| mul_overflow_size_t(src->col, src->row) == false
		|| mul_overflow_size_t(dim, dim) == false)
		return (create_fdf_table(0, 0, false));
	if (dim % 2 == 0 && dim < SIZE_MAX)
		dim += 1;
	if (dim < 3)
		dim = 3;
	kernel = create_matrix(dim, dim, 1);
	if (kernel.arr == NULL)
		return (create_fdf_table(0, 0, false));
	kernel.arr[dim * dim / 2] = 0;
	dst = convolve_bool_fdf_table(src, kernel, true);
	free(kernel.arr);
	return (dst);
}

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
	const char *rules_birth, const char *rules_survive)
{
	t_fdf_table	dst;
	t_fdf_table	bi;
	int			i;

	if (src == NULL || src->arr == NULL
		|| mul_overflow_size_t(src->col, src->row) == false
		|| mul_overflow_size_t(dim, dim) == false)
		return (create_fdf_table(0, 0, false));
	if (dim % 2 == 0 && dim < SIZE_MAX)
		dim += 1;
	if (dim < 3)
		dim = 3;
	dst = count_neighbors_fdf_table(src, dim);
	if (dst.arr == NULL)
		return (create_fdf_table(0, 0, false));
	add_fdf_table(&dst, 1, FDF_HEIGHT);
	if (rules_birth == NULL && rules_survive == NULL)
		return (dst);
	bi = scale_dim_fdf_table(src, 1, 1);
	if (bi.arr == NULL)
	{
		destroy_fdf_table(&bi);
		return (dst);
	}
	bool_fdf_table(&bi, false);
	mix_hadamard_fdf_table(&dst, &bi, FDF_HEIGHT);
	i = 0;
	while (rules_birth != NULL && rules_birth[i] != '\0' && (size_t)i < dim * dim)
	{
		if (rules_birth[i] % 2 == '0' % 2)
			relu_fdf_table(&dst, -i - 1, -i - 1, 0);
		i += 1;
	}
	i = 0;
	while (rules_survive != NULL && rules_survive[i] != '\0' && (size_t)i < dim * dim)
	{
		if (rules_survive[i] % 2 == '0' % 2)
			relu_fdf_table(&dst, i + 1, i + 1, 0);
		i += 1;
	}
	destroy_fdf_table(&bi);
	return (dst);
}

