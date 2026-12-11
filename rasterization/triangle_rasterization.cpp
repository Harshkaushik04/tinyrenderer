#include<bits/stdc++.h>
#include "triangle_rasterization_helper.h"
using namespace std;

const int WIDTH=64;
const int HEIGHT=64;
constexpr TGAColor red = {  0,   0, 255, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255};

int main(){
    TGAImage framebuffer(WIDTH,HEIGHT,TGAImage::RGB);
    int ax =  7, ay =  3;
    int bx = 12, by = 37;
    int cx = 62, cy = 53;
    int dx = 40, dy=10;
    point p1={static_cast<float>(ax),static_cast<float>(ay)};
    point p2={static_cast<float>(bx),static_cast<float>(by)};
    point p3={static_cast<float>(cx),static_cast<float>(cy)};
    point p4={static_cast<float>(dx),static_cast<float>(dy)};
    Triangle triangle1{p1,p2,p3};
    Triangle triangle2{p1,p3,p4};
    TriangleRasterizationFunctions triangle_rasterization_functions;
    triangle_rasterization_functions.triangle_rasterization(triangle1,red,framebuffer);
    triangle_rasterization_functions.triangle_rasterization(triangle2,yellow,framebuffer);
    framebuffer.write_tga_file("rasterization/triangle.tga");
    return 0;
}