#pragma once
#include "tgaimage.h"

struct point
{
    float x;
    float y;
};

struct TriangleFunctions{
    void make_line(point p1,point p2,TGAColor color,TGAImage& framebuffer);
    void make_triangle(point p1,point p2,point p3, TGAColor c1,TGAColor c2,TGAColor c3, TGAImage& framebuffer);
};
