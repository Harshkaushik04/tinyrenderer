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

namespace TriangleRasterization{
    float l1(float x,float y,Triangle triangle);
    float l2(float x,float y,Triangle triangle);
    float l3(float x,float y,Triangle triangle);
    void triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer);
    void improved_triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer);
    void z_buffer_triangle_rasterization(Triangle3d triangle,TGAColor color,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer);
    void vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,TGAColor color,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height);
    void z_buffer_grayscale_triangle_rasterization(Triangle3d triangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer);
    void vec_z_buffer_grayscale_triangle_rasterization(VecTriangle3d triangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height);
    void vec_z_buffer_single_color_triangle_rasterization(VecTriangle3d triangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,TGAColor color);
    bool isSignedAreaPositive(Triangle triangle);
    float signedArea(Triangle triangle);
    std::pair<std::vector<point3d>,std::vector<TriangleVertexIndexes>> parseObjFile(std::string filename,float width,float height);
    std::pair<std::vector<vec3>,std::vector<TriangleVertexIndexes>> vecParseObjFile(std::string filename,float width,float height);
    std::pair<std::vector<point3d>,std::vector<TriangleVertexIndexes>> parseObjFileWithoutRescalingVertices(std::string filename,float width,float height);
    std::pair<std::vector<vec3>,std::vector<TriangleVertexIndexes>> vecParseObjFileWithoutRescalingVertices(std::string filename,float width,float height);
};