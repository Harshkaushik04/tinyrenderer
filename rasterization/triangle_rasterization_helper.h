#pragma once
#include "../triangleHelpers.h"

struct Triangle{
    point p1;
    point p2;
    point p3;
};

struct TriangleRasterizationFunctions{
    float l1(float x,float y,Triangle triangle);
    float l2(float x,float y,Triangle triangle);
    float l3(float x,float y,Triangle triangle);
    void triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer);
    void improved_triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer);
    bool isSignedAreaPositive(Triangle triangle);
};