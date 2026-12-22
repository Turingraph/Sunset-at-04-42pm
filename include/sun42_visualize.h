#ifndef SUN42_VISUALIZE_H
# define SUN42_VISUALIZE_H

# include "sun42.h"

/* ************************************************************************** */
/* src/visualize/raster/raster.h */
/* ************************************************************************** */

/**
 * Supported 2D motif and rendering types.
 * 
 * The type determines how the motif geometry or FDF data is interpreted
 * by the raster layer.
 * 
 * ENUM TYPE
 * 
 * - SHAPE2D_RECTANGLE draws rectangular geometry.
 * 
 * - SHAPE2D_CIRCLE draws circular geometry.
 * 
 * - SHAPE2D_LINE draws polygon edges as lines.
 */
typedef enum t_shape2d
{
	SHAPE2D_RECTANGLE,
	SHAPE2D_CIRCLE,
	SHAPE2D_LINE,
}	t_shape2d;

/**
 * Pack individual RGBA channels into a 32-bit color value.
 *
 * The channels are packed in RGBA order, with red as the most
 * significant byte and alpha as the least significant byte.
 *
 * time/space: O(1) / O(1)
 *
 * status: public api
 *
 * @param r red channel value
 * @param g green channel value
 * @param b blue channel value
 * @param a alpha channel value
 * @return packed 32-bit RGBA color
 * @see https://github.com/codam-coding-college/MLX42/blob/master/docs/Colors.md
 * to understand how to use color with MLX42 graphic library.
 */
int32_t	rgba32_from_char(unsigned char r,
	unsigned char g, unsigned char b, unsigned char a);

/* ************************************************************************** */
/* *** src/visualize/render/ *** */
/* ************************************************************************** */

/*
 * This struct control the drawing style of the Fdf.
 */
typedef struct t_style_render
{
	size_t		thickness;
	t_shape2d	shape2d;
}	t_style_render;

/* ************************************************************************** */
/* src/visualize/proj2d/proj2d.h */
/* ************************************************************************** */

/**
 * FDF object containing the 2D projected representation data of the 
 * t_fdf_table data.
 * 
 * @param r the red channel of each FdF cell.
 * @param g the green channel of each FdF cell.
 * @param b the blue channel of each FdF cell.
 * @param a the alpha channel of each FdF cell.
 * @param row the numbers of all row of the FdF object which correlated to the y axis.
 * @param col the numbers of all column of the FdF object which correlated to the x axis.
 * @param x x coordinates for each FDF cell according to the 2D projected representation.
 * @param y y coordinates for each FDF cell according to the 2D projected representation.
 * @param width current width of the transformed FDF object, for scaling the Fdf object
 * with the suitable scaling factor relative to the window height and width.
 */
typedef struct t_fdf_proj2d
{
	unsigned char	*r;
	unsigned char	*g;
	unsigned char	*b;
	unsigned char	*a;
	size_t			row;
	size_t			col;
	float			*x;
	float			*y;
	float			width;
}	t_fdf_proj2d;

/**
 * Release all resources owned by an FDF object.
 *
 * This function frees the source fdf data.
 *
 * view_fdf_proj2d() does not call destroy_fdf_proj2d(). The caller therefore remains
 * responsible for releasing an FDF object created by create_fdf_proj2d().
 *
 * Calling destroy_fdf_proj2d() with NULL is safe.
 * 
 * The return data is NULL fdf data.
 *
 * time/space: O(1) /  O(1)
 *
 * status: public api
 *
 * @param src FDF object to release
 */
t_fdf_proj2d	destroy_fdf_proj2d(t_fdf_proj2d *src);

/**
 * Initialize a FDF object from a t_fdf_table table.
 *
 * The returned FDF object owns the 2D position arrays of each cells of t_fdf_table,
 * based on the 2D projection of the table (determined by 2D projection
 * argument e.g. proj2d_isometric, proj2d_military etc.
 * ). If the projection is NULL,
 * then this function return the simple orthogonal projection of t_fdf_table.
 *
 * This function use the color of t_fdf_table table,
 * instead of deep copy and/or shallow copy the color of t_fdf_table table, for
 * preventing double free issues and preventing using too many malloc than needed.
 *
 * The future version of this program will support 3D related features e.g.
 * quaternion rotation, 3D collision detection etc. but not now for the sake of development simplicity.
 * 
 * time/space: O(n) / O(n)
 *
 * status: public api
 *
 * @param src source table containing the FDF data
 * @param proj2d the functional pointer for define the projection of
 * t_fdf_table as t_fdf. Note that the projection is always yield 3D looking results.
 * @param scale for normalizing Fdf object. This feature is useful when user apply
 * non-linear map instead of the Parallel projection.
 * @return initialized t_fdf object.
 * @see src/visualize/fdf/proj2d.c
 */
t_fdf_proj2d	create_fdf_proj2d(t_fdf_table *src,
	t_double2d (*proj2d)(t_double2d a), float scale);


/**
 * Apply an isometric projection to a 3D point.
 *
 * This projection transforms the x, y, and z coordinates into a 2D point
 * using an isometric projection. The x and y coordinates contribute to both
 * the horizontal and vertical components, while z affects the vertical
 * component.
 *
 * formula:
 * - x' = 0.866 * vec2d.x - 0.866 * y
 * - y' = 0.5 * vec2d.x + 0.5 * vec2d.y
 * 
 * time/space: O(1) / O(1)
 *
 * status: public api
 * 
 * @param x x-coordinate of the 3D point
 * @param y y-coordinate of the 3D point
 * @param z z-coordinate of the 3D point
 * @return 2D complex point containing the projected coordinates
 */
t_double2d	proj2d_isometric(t_double2d vec2d);

/**
 * Apply a military projection to a 3D point.
 *
 * This projection transforms the x, y, and z coordinates into a 2D point
 * using a military projection. The x and y coordinates contribute equally
 * to the horizontal and vertical components, while z affects the vertical
 * component.
 *
 * formula:
 * - x' = 0.707 * vec2d.x - 0.707 * y
 * - y' = 0.707 * vec2d.x + 0.707 * vec2d.y
 * 
 * time/space: O(1) / O(1)
 *
 * status: public api
 * 
 * @param x x-coordinate of the 3D point
 * @param y y-coordinate of the 3D point
 * @param z z-coordinate of the 3D point
 * @return 2D complex point containing the projected coordinates
 */
t_double2d	proj2d_military(t_double2d vec2d);

/**
 * Apply a cabinet projection to a 3D point.
 *
 * This projection transforms the x, y, and z coordinates into a 2D point
 * using a cabinet projection. The x coordinate is preserved horizontally,
 * while the y coordinate contributes to both horizontal and vertical
 * components. The z coordinate affects the vertical component.
 *
 * formula:
 * - x' = vec2d.x - 0.353 * y
 * - y' = 0.707 * vec2d.y
 * 
 * time/space: O(1) / O(1)
 *
 * status: public api
 * 
 * @param x x-coordinate of the 3D point
 * @param y y-coordinate of the 3D point
 * @param z z-coordinate of the 3D point
 * @return 2D complex point containing the projected coordinates
 */
t_double2d	proj2d_cabinet(t_double2d vec2d);

/**
 * Apply an orthogonal projection to a 3D point.
 *
 * This projection transforms the x, y, and z coordinates into a 2D point
 * by preserving the x coordinate as the horizontal component and combining
 * the y and z coordinates into the vertical component.
 *
 * formula:
 * - x' = vec2d.x
 * - y' = vec2d.y
 * 
 * time/space: O(1) / O(1)
 *
 * status: public api
 * 
 * @param x x-coordinate of the 3D point
 * @param y y-coordinate of the 3D point
 * @param z z-coordinate of the 3D point
 * @return 2D complex point containing the projected coordinates
 */
t_double2d	proj2d_orthogonal(t_double2d vec2d);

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
void	scale_vector(float *update_v, float scale, size_t dim);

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
void	scale_fdf_proj2d(t_fdf_proj2d *dst, float scale_x, float scale_y);

/* ************************************************************************** */
/* src/visualize/window/window.h */
/* ************************************************************************** */

void		view_fdf_proj2d(t_fdf_proj2d *fdf, t_style_render drawing_style, int32_t background_color);
void		view_fdf_pixel_art(t_fdf_table *src, int32_t background_color);

#endif
