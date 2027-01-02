# Description

The project is named as Sunset at 4.42pm. It is made from C files, header files, Makefile, and MLX42 library. It is used for displaying beautiful artistic 3D Wireframe image based on user text files and user customized graphic configuration.

...(I will put some image)...

## Table of Content

1.	Installation
2.	What is FDF?
3.	Additional features
4.	Project Status
5.	Inspiration
6.	Additional resource

## Installation

### General compilation

Run the following command.

```
git clone https://github.com/Turingraph/Sunset-at-04-42pm
make -f Makefile all
```

The output library file is called `sunset442pm.a` (the path is `include/sunset442pm.a`)

Note that `include/` directory also contains `subsetat442pm.h` and `libmlx42.a`.

Make this C file (I will name it as `main.c`) and copy `subsetat442pm.h`, `sunset442pm.a`, and `libmlx42.a` within the same directory.

```
#include "sunset442pm.h"

// time : O(1)
// space: O(1)
t_gradient	init_deep_wood()
{
	t_gradient	dst;

	dst.cell_channel = GRADIENT_HEIGHT;
	dst.input_start = 0;
	dst.input_end = 300;
	dst.rgba_start.r = 70;
	dst.rgba_start.g = 75;
	dst.rgba_start.b = 113;
	dst.rgba_start.a = 255;
	dst.rgba_end.r = 124;
	dst.rgba_end.g = 213;
	dst.rgba_end.b = 199;
	dst.rgba_end.a = 255;
	return (dst);
}

// time : O(1)
// space: O(1)
t_gradient	init_white_noise()
{
	t_gradient	dst;

	dst.cell_channel = GRADIENT_HEIGHT;
	dst.input_start = 0;
	dst.input_end = 0;
	dst.rgba_start.r = 0;
	dst.rgba_start.g = 0;
	dst.rgba_start.b = 0;
	dst.rgba_start.a = 255;
	dst.rgba_end.r = 0;
	dst.rgba_end.g = 0;
	dst.rgba_end.b = 0;
	dst.rgba_end.a = 255;
	return (dst);
}

int	main(void)
{
	t_fdf_table		table_base;
	t_fdf_table		table;
	t_fdf_proj2d			output;
	t_style_render	style;

	table = create_fdf_table(300, 300, true);
	table_base = create_fdf_table(300, 300, false);
	paint_aura_fdf_table(&table, 1, FDF_HEIGHT, aura_pythagoras);
	// add_fdf_table(&table_base, 6, FDF_HEIGHT);
	paint_aura_fdf_table(&table_base, AURA_PIANO, FDF_HEIGHT, aura_chainsawman_no3);
	mix_hadamard_fdf_table(&table, &table_base, FDF_HEIGHT);
	style.thickness = 2;
	style.shape2d = SHAPE2D_RECTANGLE;
	paint_gradient_fdf_table(&table, init_deep_wood(), true);
	paint_gradient_fdf_table(&table, init_white_noise(), true);
	output = create_fdf_proj2d(&table, NULL, 0.6);
	view_fdf(&output, style, rgba32_from_char(0, 0, 0, 255));
	destroy_fdf_table(&table);
	destroy_fdf_table(&table_base);
	destroy_fdf_proj2d(&output);
	return (0);
}

```

Lastly, run

```
cc -o main.c main.out -L. libmlx42.a sunset442pm.a -ldl -lglfw -pthread -lm
./main.out
```

If `libmlx42.a` isn't compatible with your PC, you can read this manual (https://github.com/codam-coding-college/MLX42) for more information about how to install this graphic library.



### Unit Test

Run the following command.

```
git clone https://github.com/Turingraph/Sunset-at-04-42pm
make -f debug.mk all
```

Then run the specific target files in the module, for examples

```
$ valgrind --leak-check=full --show-leak-kinds=all ./test/out/paint/convolve/fdf_k.out
// This file verify that convolution features work correctly and user able to convert the result as FdF files.
```

```
$ valgrind --leak-check=full --show-leak-kinds=all ./test/out/input/table/verify_scale_dim_int.out
// This file verify that scale_dim_fdf works correctly.
```

See `doc/contribution/` for more details.

## What is FDF ?

This project is based on FDF42 which is 3D graphic 42 Coding School assignment. The purpose of this assignment is to convert the `.fdf` files with the columns of integer to 3D isometric wireframe, and display it on 2D screen using MLX42 library (https://github.com/codam-coding-college/MLX42/tree/master).

```
#include "sunset442pm.h"

// time : O(1)
// space: O(1)
t_gradient	init_gradient()
{
	t_gradient	dst;

	dst.cell_channel = GRADIENT_HEIGHT;
	dst.input_start = 0;
	dst.input_end = 200;
	dst.rgba_start.r = 70;
	dst.rgba_start.g = 75;
	dst.rgba_start.b = 113;
	dst.rgba_start.a = 255;
	dst.rgba_end.r = 124;
	dst.rgba_end.g = 213;
	dst.rgba_end.b = 199;
	dst.rgba_end.a = 255;
	return (dst);
}

// time : O(n)
// space: O(1)
bool	is_fdf_name(const char *str)
{
	size_t	len;

	len = str_length(str);
	if (len < 5
		|| str[len - 1] != 'f'
		|| str[len - 2] != 'd'
		|| str[len - 3] != 'f'
		|| str[len - 4] != '.')
		return (false);
	return (true);
}

int	main(int len, char **str)
{
	t_fdf_table		table;
	t_fdf_proj2d	output;
	t_style_render	style;

	if (len < 2 || is_fdf_name(str[1]) == false)
		return (0);
	table = load_fdf_table(str[1], FDF_FORMAT_DECIMAL_RGBA, true);
	if (table.col * table.row == 0)
	{
		write(1, "File might be invalid and/or Malloc returns NULL.\n", 51);
		destroy_fdf_table(&table);
		return (0);
	}
	style.thickness = 1;
	style.shape2d = SHAPE2D_LINE;
	paint_gradient_fdf_table(&table, init_gradient(), true);
	output = create_fdf_proj2d(&table, proj2d_isometric, 0.5);
	view_fdf(&output, style, rgba32_from_char(255, 255, 255, 255));
	destroy_fdf_table(&table);
	destroy_fdf_proj2d(&output);
	return (0);
}

/*
valgrind --leak-check=full --show-leak-kinds=all 

./test/out/visualize/window/fdf.out corpus/fdf/elem-fract.fdf

*/

```

as this picture.

```

```

Note that the i-th row, j-th column, and the integer number match with the 3D points of the 3D isometric wireframe.

FDF42 features
1.	Convert FDF files as 3D wireframe, by using `./fdf [input file name]` command. (for example `./fdf my_file.txt`, `./fdf 10-70.fdf` etc.)
2.	User able to close 3D wireframe window frame by click `ESC` button and/or the cross on the window’s frame

## Additional features

User can also convert `txt` file (including Figlet output), for examples `corpus/convolve/zutomayo_isometric2.txt`

using this code

```
#include "../../include/sun42_visualize.h"

// 14, 9, 15
unsigned char	background_r = 14;//0;
unsigned char	background_g = 9;//0;
unsigned char	background_b = 15;//0;

// time : O(1)
// space: O(1)
t_gradient	init_background()
{
	t_gradient	dst;

	dst.cell_channel = GRADIENT_HEIGHT;
	dst.input_start = 0;
	dst.input_end = 0;
	dst.rgba_start.r = background_r;
	dst.rgba_start.g = background_g;
	dst.rgba_start.b = background_b;
	dst.rgba_start.a = 255;
	dst.rgba_end.r = background_r;
	dst.rgba_end.g = background_g;
	dst.rgba_end.b = background_b;
	dst.rgba_end.a = 255;
	return (dst);
}

// time : O(1)
// space: O(1)
t_gradient	init_ztmy_timeleft(int input_start, int input_end)
{
	t_gradient	dst;

	dst.cell_channel = GRADIENT_RED;
	dst.input_start = input_start;
	dst.input_end = input_end;
	dst.rgba_start.r = 72;
	dst.rgba_start.g = 33;
	dst.rgba_start.b = 86;
	dst.rgba_start.a = 255;
	dst.rgba_end.r = 114;
	dst.rgba_end.g = 40;
	dst.rgba_end.b = 70;
	dst.rgba_end.a = 255;
	return (dst);
}

// time : O(1)
// space: O(1)
t_gradient	init_ztmy_studyme(int input_end)
{
	t_gradient	dst;

	dst.cell_channel = GRADIENT_HEIGHT;
	dst.input_start = 0;
	dst.input_end = input_end;
	dst.rgba_start.r = 66;
	dst.rgba_start.g = 54;
	dst.rgba_start.b = 118;
	dst.rgba_start.a = 255;
	dst.rgba_end.r = 204;
	dst.rgba_end.g = 131;
	dst.rgba_end.b = 240;
	dst.rgba_end.a = 255;
	return (dst);
}

t_style_render	style = {.thickness = 1, .shape2d = SHAPE2D_RECTANGLE};
float			scale_height = 0;//1.0 / 9.0;

int	main(int len, char **str)
{
	t_fdf_table		table;
	t_fdf_proj2d			output;

	if (len < 2)
		return (0);
	table = load_fdf_table(str[1], FDF_FORMAT_ASCII_A, true);
	paint_gradient_fdf_table(&table,
		init_ztmy_studyme(
			fdf_table_minmax(&table, true, FDF_HEIGHT) * 3 / 2),
		true);
	paint_gradient_fdf_table(&table,
		init_ztmy_timeleft(
			(fdf_table_minmax(&table, true, FDF_HEIGHT) + 10) * 3 / 2,
			fdf_table_minmax(&table, true, FDF_HEIGHT) * 3 / 2 + 47),
			true);
	paint_gradient_fdf_table(&table, init_background(), true);
	scale_fdf_table(&table, scale_height, FDF_HEIGHT);
	output = create_fdf_proj2d(&table, NULL, 1);
	// output = create_fdf_proj2d(&table, complex_sin, 0.007);
	// scale_fdf_proj2d(&output, 1, -1);
	view_fdf_proj2d(&output, style, rgba32_from_char(background_r, background_g, background_b, 255));
	destroy_fdf_table(&table);
	destroy_fdf_proj2d(&output);
	return (0);
}

/*
valgrind --tool=callgrind ./out/fanart/zutomayo/03_view_truth_in_lie.out fanart/zutomayo/input/convolve.txt
valgrind --leak-check=full --show-leak-kinds=all 
./out/fanart/zutomayo/03_view_truth_in_lie.out fanart/zutomayo/input/03_sharp_edit.txt
./out/fanart/zutomayo/03_view_truth_in_lie.out fanart/zutomayo/input/02_sharp.txt
*/
```

as this picture.

```

```

Additional features including
1.	Converting FDF file as txt file (where ` ` = 0, `'` = 2, ..., `@` = 80 depending on specific ASCII to number map) and vise versa.
2.	Painting each cells of the 3D FDF wireframe based on its height, red, green, blue, alpha, x-axis, and/or y-axis value.
3.	Scaling the size of the 3D FDF wireframe.
4.	Operating convolution on 3D FDF wireframe's cell.
5.	User have 2 input parser mode for FDF files and Txt files.
6.	User can choose parallel projection, including orthogonal projection, isometric projection, cabinet projection etc., background color, line width and other rendering style.
7.	User can manipulate t_fdf_table table with table pair addition, hadamard product, ReLU operation etc.
8.	Suppose a few other features that focus on manipulating `t_fdf_table` data and display accordingly. see `doc/user_manual/` for more details.

## Project Status

This coding library is release as 1st version.

## Inspiration

This project name as `Sunset at 4.42pm`. It is inspired by 42 Coding School, Graffiti art, ASCII art, Calligraphy art, Figlet, and my personal experience with grapheme color synesthesia.

Synesthesia is a perceptual phenomenon that make someone experience consistent experience when sense something e.g. see the color and/or taste the smell of sound, alphabet characters, personality etc. Everyone who have synesthesia experience synesthesia differently, for example Jane might feel that D is blue while Jone feel that D is red etc. Grapheme color synesthesia is the sub category of synesthesia that make a person feel that each written characters have its own color. 

In my case, I feel that
1.	A = Red (as apple)
2.	B = Blue (as the color blue)
3.	C = Yellow (as some cat)
4.	D = orange yellow (as some dog)
5.	E = orange (as egg)
6.	F = sky blue (as some fish)
7.	G = purple (as some grape)
8.	H = brown (as some horse)
9.	I = white (sometimes, people who have synesthesia, experience the association between 2 senses without any obvious reason)
10.	J = bright yellow (as happy joker)
11.	K = blue purple
12.	L = orange yellow (as lion)
13.	M = dark green (as matcha)
14.	N = dark blue green (as natural forest)
15.	O = white
16.	P = pink (as the color pink)
17.	Q = yellow/gold
18.	R = purple pink
19.	S = bright green (as some snake)
20.	T = orange yellow (as tiger)
21.	U = light blue
22.	V = dark blue
23.	W = dark blue (as whale)
24.	X = black/dark gray
25.	Y = gray mixing with light purple
26.	Z = brown
27.	0 = white (as O)
28.	1 = black
29.	2 = light yellow as sunlight from 2pm
30.	3 = brown as chocolate drink in 3pm tea party.
31.	4 = orange as sunlight in 4pm
32.	5 = yellow orange as sunlight in 5pm
33.	6 = purple as the light of the sun, when the sun slowly disappear in 6pm
34.	7 = purple as the light of the sun, when the sun slowly disappear in 7pm
35.	8 = light sky blue (similar to F) as neon light in 8pm.
36.	9 = light purple (similar to Y) as older neon light in 9pm.

I often feel that the smaller and the bigger letters have the same color, but sometimes there is some exception for example, q is pink, but Q is gold yellow.

This project is named as `Sunset at 4.42pm`, because it is inspired by 42 Coding School and the number 42 reminds me of sunset at 4.42pm.

## Attribution (unfinished)

...

## Additional resource

1.	see doc/user_manual/ for more details about how to use this library.
2.	see doc/contribution/ for more details about how to contribute this coding project, the directory structure of this coding project, and the future features of the next version.
3.	see doc/note/ for more details about some development logs of this coding project.

Note that some input examples of this coding project is generated by Figlet (https://textarttools.com/Figletfontstool/). I might add additional Figlet inspired ASCII art calligraphy in Thai, Spanish, Japanese, Katakana written Spanish, Thai written Japanese, neography etc.
