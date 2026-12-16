#pragma once
#include "../triangleHelpers.h"
#include "../camera/shaders.h"
#include "../camera/camera_helper.h"
#include<vector>
#include<utility>
#include<string>

struct TriangleVertexIndexes{
    int vertex1Index;
    int vertex2Index;
    int vertex3Index;
};

struct TriangleInfo{
    int vertex1Index;
    int vertex2Index;
    int vertex3Index;
    int normal1Index;
    int normal2Index;
    int normal3Index;
};

struct Normals{
    vec3 normal1;
    vec3 normal2;
    vec3 normal3;
};

struct Model {
    std::vector<vec3> vertices;       // v
    std::vector<vec3> normals;        // vn
    std::vector<TriangleInfo> triangleInfo;  // f (vertex + normal indices)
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
    void per_pixel_phong_reflection_model_vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,PhongReflectionModel::PhongReflectionModelParams reflectionParams,Normals normals);
    bool isSignedAreaPositive(Triangle triangle);
    float signedArea(Triangle triangle);
    float signedArea(VecTriangle3d triangle);
    std::pair<std::vector<point3d>,std::vector<TriangleVertexIndexes>> parseObjFile(std::string filename,float width,float height);
    std::pair<std::vector<vec3>,std::vector<TriangleVertexIndexes>> vecParseObjFile(std::string filename,float width,float height);
    std::pair<std::vector<point3d>,std::vector<TriangleVertexIndexes>> parseObjFileWithoutRescalingVertices(std::string filename,float width,float height);
    std::pair<std::vector<vec3>,std::vector<TriangleVertexIndexes>> vecParseObjFileWithoutRescalingVertices(std::string filename,float width,float height);
    Model perPixelPhongReflectionModelvecParseObjFileWithoutRescalingVertices(std::string filename);
};