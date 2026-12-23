// src: libpng 1.5.13 stock source (pngset.c, png_set_cHRM)
typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;
typedef struct png_info_def png_info;
typedef png_info *png_infop;

int FUN_14245a210(png_structp png_ptr, double fp, const char *text);
void png_set_cHRM_fixed(png_structp png_ptr, png_infop info_ptr,
    int white_x, int white_y, int red_x, int red_y,
    int green_x, int green_y, int blue_x, int blue_y);

void png_set_cHRM(png_structp png_ptr, png_infop info_ptr,
    double white_x, double white_y, double red_x, double red_y,
    double green_x, double green_y, double blue_x, double blue_y)
{
   png_set_cHRM_fixed(png_ptr, info_ptr,
      FUN_14245a210(png_ptr, white_x, "cHRM White X"),
      FUN_14245a210(png_ptr, white_y, "cHRM White Y"),
      FUN_14245a210(png_ptr, red_x, "cHRM Red X"),
      FUN_14245a210(png_ptr, red_y, "cHRM Red Y"),
      FUN_14245a210(png_ptr, green_x, "cHRM Green X"),
      FUN_14245a210(png_ptr, green_y, "cHRM Green Y"),
      FUN_14245a210(png_ptr, blue_x, "cHRM Blue X"),
      FUN_14245a210(png_ptr, blue_y, "cHRM Blue Y"));
}
