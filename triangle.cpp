#include "triangleHelpers.h"

constexpr TGAColor white   = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green   = {  0, 255,   0, 255};
constexpr TGAColor red     = {  0,   0, 255, 255};
constexpr TGAColor blue    = {255, 128,  64, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255};

int main(int argc, char** argv) {
    constexpr int width  = 64;
    constexpr int height = 64;
    TGAImage framebuffer(width, height, TGAImage::RGB);

    int ax =  7, ay =  3;
    int bx = 12, by = 37;
    int cx = 62, cy = 53;

    // framebuffer.set(ax, ay, white);
    // framebuffer.set(bx, by, white);
    // framebuffer.set(cx, cy, white);
    point p1={static_cast<float>(ax),static_cast<float>(ay)};
    point p2={static_cast<float>(bx),static_cast<float>(by)};
    point p3={static_cast<float>(cx),static_cast<float>(cy)};
    TriangleFunctions triangleFunctions;
    triangleFunctions.make_triangle(p1,p2,p3,green,red,blue,framebuffer);
    triangleFunctions.make_line(p1,p3,yellow,framebuffer);
    TGAImage tris(64, 64, TGAImage::RGB);

// Flat-bottom triangle
triangleFunctions.make_triangle({4, 4}, {30, 4}, {17, 25}, green, red, blue, tris);

// Flat-top triangle
triangleFunctions.make_triangle({35, 25}, {60, 25}, {48, 4}, green, red, blue, tris);

// Right-angled triangle (vertical + horizontal + negative slope)
triangleFunctions.make_triangle({5, 32}, {5, 58}, {28, 32}, yellow, white, red, tris);

// Skinny obtuse triangle
triangleFunctions.make_triangle({32, 34}, {61, 60}, {45, 44}, green, blue, white, tris);

// Tiny 3x3 triangle
triangleFunctions.make_triangle({20, 50}, {23, 50}, {21, 53}, white, white, white, tris);

tris.write_tga_file("test_triangles.tga");
    framebuffer.write_tga_file("framebuffer_triangle.tga");
    return 0;
}