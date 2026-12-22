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

struct TriangleInfoV2{
    int vertex1Index;
    int vertex2Index;
    int vertex3Index;
    int vt1Index;
    int vt2Index;
    int vt3Index;
    int vn1Index;
    int vn2Index;
    int vn3Index;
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

struct ModelV2{
    std::vector<vec3> vertices;       // v
    std::vector<vec3> vnArr;
    std::vector<vec3> vtArr;
    std::vector<TriangleInfoV2> triangleInfo;  // f (vertex + normal indices)
};

struct TextureCoOrdinatesTraingle{
    vec3 tp1;
    vec3 tp2;
    vec3 tp3;
};

namespace TriangleRasterization{
    float l1(float x,float y,Triangle& triangle);
    float l2(float x,float y,Triangle& triangle);
    float l3(float x,float y,Triangle& triangle);
    void triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer);
    void improved_triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer);
    void z_buffer_triangle_rasterization(Triangle3d triangle,TGAColor color,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer);
    void vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,TGAColor color,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height);
    void z_buffer_grayscale_triangle_rasterization(Triangle3d triangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer);
    void vec_z_buffer_grayscale_triangle_rasterization(VecTriangle3d triangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height);
    void vec_z_buffer_single_color_triangle_rasterization(VecTriangle3d triangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,TGAColor color);
    void per_pixel_phong_reflection_model_vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,VecTriangle3d initialTriangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,PhongReflectionModel::PhongReflectionModelParams reflectionParams,Normals normals);
    void per_pixel_phong_reflection_model_normals_mapping_vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,VecTriangle3d initialTriangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,PhongReflectionModel::PhongReflectionModelParams reflectionParams,TextureCoOrdinatesTraingle textureCoOrdinatesTraingle,TGAImage& normalsImg);
    void per_pixel_phong_reflection_model_all_3mappings_vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,VecTriangle3d initialTriangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,PhongReflectionModel::PhongReflectionModelParams reflectionParams,TextureCoOrdinatesTraingle textureCoOrdinatesTraingle,TGAImage& normalsImg,TGAImage& colorsImg,TGAImage& specularsImg);
    void per_pixel_phong_reflection_model_tangent_space_vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,VecTriangle3d initialTriangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,PhongReflectionModel::PhongReflectionModelParams reflectionParams,TextureCoOrdinatesTraingle textureCoOrdinatesTraingle,TGAImage& colorsImg,TGAImage& specularsImg,TGAImage& normalsTangentSpaceImg,mat<3,2> TB,bool isUdeterminantZero,Normals normals);
    void per_pixel_phong_reflection_model_tangent_space_shadow_mapping_vec_z_buffer_triangle_rasterization(VecTriangle3d& triangle,VecTriangle3d& initialTriangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,PhongReflectionModel::PhongReflectionModelParams reflectionParams,TextureCoOrdinatesTraingle& textureCoOrdinatesTraingle,TGAImage& colorsImg,TGAImage& specularsImg,TGAImage& normalsTangentSpaceImg,mat<3,2> TB,bool isUdeterminantZero,Normals& normals,std::vector<std::vector<float>>& lightZBuffer,float shadowZBufferBias,mat<4,4>& cameraToGlobalMatrix,mat<4,4>& globalToLightMatrix);
    void ambient_occlusion_display_triangle_rasterization(VecTriangle3d& triangle,VecTriangle3d& initialTriangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,PhongReflectionModel::PhongReflectionModelParams reflectionParams,TextureCoOrdinatesTraingle& textureCoOrdinatesTraingle,TGAImage& normalsTangentSpaceImg,mat<3,2> TB,bool isUdeterminantZero,Normals& normals,mat<4,4>& cameraToGlobalMatrix,std::vector<std::vector<float>>& occulusions);
    void ambient_occlusion_with_normals_triangle_rasterization(VecTriangle3d& triangle,VecTriangle3d& initialTriangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,PhongReflectionModel::PhongReflectionModelParams& reflectionParams,TextureCoOrdinatesTraingle& textureCoOrdinatesTraingle,TGAImage& specularImg,mat<4,4>& cameraToGlobalMatrix,std::vector<std::vector<std::vector<float>>>& occulusions,std::vector<std::vector<vec3>>& actualNormals,std::vector<vec3>& lightSourceLocations);
    void SSAO_triangle_rasterization(VecTriangle3d& triangle,VecTriangle3d& initialTriangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,PhongReflectionModel::PhongReflectionModelParams& reflectionParams,TextureCoOrdinatesTraingle& textureCoOrdinatesTraingle,TGAImage& specularImg,mat<4,4>& cameraToGlobalMatrix,std::vector<std::vector<float>>& occulusions,std::vector<std::vector<vec3>>& actualNormals);
    bool isSignedAreaPositive(Triangle& triangle);
    float signedArea(Triangle& triangle);
    float signedArea(VecTriangle3d& triangle);
    std::pair<std::vector<point3d>,std::vector<TriangleVertexIndexes>> parseObjFile(std::string filename,float width,float height);
    std::pair<std::vector<vec3>,std::vector<TriangleVertexIndexes>> vecParseObjFile(std::string filename,float width,float height);
    std::pair<std::vector<point3d>,std::vector<TriangleVertexIndexes>> parseObjFileWithoutRescalingVertices(std::string filename,float width,float height);
    std::pair<std::vector<vec3>,std::vector<TriangleVertexIndexes>> vecParseObjFileWithoutRescalingVertices(std::string filename,float width,float height);
    Model perPixelPhongReflectionModelvecParseObjFileWithoutRescalingVertices(std::string filename);
    ModelV2 perPixelPhongReflectionModelWithNormalIndexesvecParseObjFileWithoutRescalingVertices(std::string filename);
    std::vector<std::vector<float>> calculateLightZBuffer(std::vector<vec3>& vertices,std::vector<TriangleInfoV2>& triangleInfoArr, mat<4,4>& globalToLightMatrix,int w,int h);
};