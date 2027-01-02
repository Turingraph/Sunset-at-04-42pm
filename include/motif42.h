#ifndef SUN42_MOTIF_H
# define SUN42_MOTIF_H

/* ************************************************************************** */
/* src/visualize/raster/raster.h */
/* ************************************************************************** */

# include <stdbool.h>
# include <stdlib.h>

# ifndef SUNSET_WINDOW_WIDTH
#  define SUNSET_WINDOW_WIDTH 1920
# endif

# ifndef SUNSET_WINDOW_HEIGHT
#  define SUNSET_WINDOW_HEIGHT 1080
# endif

typedef struct t_float2d
{
	float	x;
	float	y;
}	t_float2d;

/**
 * Describes the rendering properties of a 2D motif or FDF drawing.
 * 
 * color stores the 32-bit drawing color. shape2d determines how the associated
 * geometry or FDF data is rendered. thickness controls the size of the
 * rendered primitive where applicable.
 * 
 * @param color 32-bit drawing color
 * @param thickness size parameter used by the selected rendering shape2d
 */
typedef struct t_style_raster
{
	int32_t		color;
	size_t		thickness;
}	t_style_raster;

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
/* src/visualize/motif/motif.h */
/* ************************************************************************** */

/**
 * 2D polygon represented by normalized coordinates.
 *
 * Each coordinate in arr must be within the range [0, 1]. The polygon
 * is scaled to the supplied drawing boundary when rendered, allowing
 * the same polygon to be reused across different areas and tile sizes.
 *
 * @param arr polygon vertices using normalized x and y coordinates
 * @param length number of vertices
 * @param is_loop connect the final vertex back to the first vertex
 */
typedef struct t_polygon2d
{
	t_float2d	*arr;
	size_t		length;
	bool		is_loop;
}	t_polygon2d;

/**
 * Reusable 2D drawing motif composed of geometry and drawing properties.
 *
 * polygon provides the geometric data while style_raster describes how that geometry
 * should be rendered. A motif can therefore be reused with different
 * positions, transformations, or drawing operations.
 */
typedef struct t_motif
{
	t_polygon2d		polygon;
	t_style_raster	style_raster;
	t_shape2d		shape2d;
}	t_motif;

/**
 * Array of reusable 2D drawing motifs.
 *
 * A motif array represents a collection of independent drawing elements
 * that can be rendered together. It can be used to construct geometric or
 * line-based artwork such as Islamic patterns, Piet Mondrian-style
 * compositions, Kusama-inspired patterns, and other procedural drawings.
 */
typedef struct t_motif_arr
{
	t_motif	*arr;
	size_t	length;
}	t_motif_arr;

/**
 * Display a motif as a tiled 2D composition in an MLX window.
 *
 * Creates a 1920x1080 static MLX window, initializes the rendering image and tile
 * format, fills the image with the requested motif, and keeps the window
 * open until the MLX loop terminates.
 *
 * The motif coordinates are interpreted by the motif rendering system and
 * repeated according to the requested tile resolution.
 *
 * The caller retains ownership of the supplied motif array.
 *
 * time/space: O(n) / O(n)
 *
 * @param src motif array to render (as Islamic Art,
 * Kusama art, Piet Mondrian inspired art etc.)
 * @param background_color background colour of the rendered composition
 * @param resolution tile subdivision resolution (equal to or less than 10).
 * If the resolution more than 10, then resolution equal to 10, given that 1920 < 2^n when 10 < n
 * If the resolution is equal to 0, then there will be only 1 tile, given that 1 = 2^0.
 */
void	view_motif(t_motif_arr *src,
			int32_t background_color, size_t resolution);

#endif
