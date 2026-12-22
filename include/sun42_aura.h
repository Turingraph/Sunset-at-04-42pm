#ifndef SUN42_AURA_H
# define SUN42_AURA_H

# include "sun42.h"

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
 * 
 * status: public api
 */
double	aura_root2(double x, double y, double z);

/**
 * Calculate |x * y * z|^(1/3)
 * 
 * time/space: O(1) / O(1)
 * 
 * status: public api
 */
double	aura_root3(double x, double y, double z);

/**
 * Calculate |x + y + z|
 * 
 * time/space: O(1) / O(1)
 * 
 * status: public api
 */
double	aura_addsub(double x, double y, double z);

/**
 * Calculate x^z + y^z - floor((x^z + y^z)^(1/z))
 * 
 * time/space: O(1) / O(1)
 * 
 * status: public api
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
 * 
 * status: public api
 */
double	aura_inequality_triangle(double x, double y, double z);

/**
 * Calculate (x + y + z) / 3 - (xyz)^(1/3)
 * 
 * time/space: O(1) / O(1)
 * 
 * status: public api
 */
double	aura_inequality_amgm(double x, double y, double z);

/**
 * Calculate the x^2 + y^2 + z^2 - (x + y + z)^2
 * 
 * time/space: O(1) / O(1)
 * 
 * status: public api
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
* 
* status: public api
*/
double	aura_pythagoras(double x, double y, double z);

/**
 * Return max(x, y, z)
 * 
 * time/space: O(1) / O(1)
 * 
 * status: public api
 */
double	aura_max(double x, double y, double z);

/**
 * Calculate min(x, y, z)
 * 
 * time/space: O(1) / O(1)
 * 
 * status: public api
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
 * status: public api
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
 * status: public api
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
 * status: public api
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
