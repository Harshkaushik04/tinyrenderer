#pragma once
#include "tgaimage.h"
#include "camera/vec.h"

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
    Triangle3d(point3d p1,point3d p2,point3d p3): p1(p1),p2(p2),p3(p3){};
    Triangle3d(vec3 p1,vec3 p2,vec3 p3);
};

struct VecTriangle3d{
    vec3 p1;
    vec3 p2;
    vec3 p3;
    vec3 normalUnitVector();
    vec3 centroid();
};


struct TriangleFunctions{
    void make_line(point p1,point p2,TGAColor color,TGAImage& framebuffer);
    void make_triangle(point p1,point p2,point p3, TGAColor c1,TGAColor c2,TGAColor c3, TGAImage& framebuffer);
};
