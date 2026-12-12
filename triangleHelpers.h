#pragma once
#include "tgaimage.h"

struct point
{
    float x;
    float y;
};

struct point3d{
    float x;
    float y;
    float z;
};

struct Triangle{
    point p1;
    point p2;
    point p3;
};

struct Triangle3d{
    point3d p1;
    point3d p2;
    point3d p3;
};


struct TriangleFunctions{
    void make_line(point p1,point p2,TGAColor color,TGAImage& framebuffer);
    void make_triangle(point p1,point p2,point p3, TGAColor c1,TGAColor c2,TGAColor c3, TGAImage& framebuffer);
};
