#pragma once
#include "../triangleHelpers.h"
#include<vector>
#include<utility>
#include<string>

struct TriangleVertexIndexes{
    int vertex1Index;
    int vertex2Index;
    int vertex3Index;
};

struct TriangleRasterizationFunctions{
    float l1(float x,float y,Triangle triangle);
    float l2(float x,float y,Triangle triangle);
    float l3(float x,float y,Triangle triangle);
    void triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer);
    void improved_triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer);
    void z_buffer_triangle_rasterization(Triangle3d triangle,TGAColor color,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer);
    void z_buffer_grayscale_triangle_rasterization(Triangle3d triangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer);
    bool isSignedAreaPositive(Triangle triangle);
    float signedArea(Triangle triangle);
    std::pair<std::vector<point3d>,std::vector<TriangleVertexIndexes>> parseObjFile(std::string filename,float width,float height);
    std::pair<std::vector<point3d>,std::vector<TriangleVertexIndexes>> parseObjFileWithoutRescalingVertices(std::string filename,float width,float height);
};