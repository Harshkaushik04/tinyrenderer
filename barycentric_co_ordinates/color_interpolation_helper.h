#pragma once
#include "../rasterization/triangle_rasterization_helper.h"

struct TriangleRasterizationHelper{
    void colorInterpolatedRasterization(Triangle triangle,TGAColor color1,TGAColor color2,TGAColor color3,TGAImage& framebuffer);
    void colorInterpolatedWireframeRasterization(Triangle triangle,TGAColor color1,TGAColor color2,TGAColor color3,float wireframeWidthParameter,TGAImage& framebuffer);
};