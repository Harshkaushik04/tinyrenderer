#include<bits/stdc++.h>
#include "color_interpolation_helper.h"
using namespace std;

constexpr TGAColor white   = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green   = {  0, 255,   0, 255};
constexpr TGAColor red     = {  0,   0, 255, 255};
constexpr TGAColor blue    = {255, 128,  64, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255};

int main(){
    constexpr int width  = 64;
    constexpr int height = 64;
    TGAImage framebuffer(width, height, TGAImage::RGB);
    int ax =  7, ay =  3;
    int bx = 12, by = 37;
    int cx = 62, cy = 53;
    point p1={static_cast<float>(ax),static_cast<float>(ay)};
    point p2={static_cast<float>(bx),static_cast<float>(by)};
    point p3={static_cast<float>(cx),static_cast<float>(cy)};
    TriangleRasterizationHelper triangle_rasterization_helper;
    Triangle triangle{p1,p2,p3};
    triangle_rasterization_helper.colorInterpolatedWireframeRasterization(triangle,red,green,blue,0.1,framebuffer);
    framebuffer.write_tga_file("/home/harsh/cube/tinyrenderer/rasterization_output/color_interpolated_wireframe.tga");
    return 0;
}