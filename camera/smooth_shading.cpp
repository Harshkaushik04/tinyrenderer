#include<bits/stdc++.h>
#include "camera_helper.h"
#include "../rasterization/triangle_rasterization_helper.h"
#include "shaders.h"
#include <fstream>
using namespace std;

namespace Constants{
    const int WIDTH=1024;
    const int HEIGHT=1024;

    TGAColor white   = {255, 255, 255, 255}; 
    TGAColor green   = {  0, 255,   0, 255};
    TGAColor red     = {  0,   0, 255, 255};
    TGAColor blue    = {255, 128,  64, 255};
    TGAColor yellow  = {  0, 200, 255, 255};

    string NAME="vec_zbuffer_grayscale_head_phong_reflection_smooth_shading";
    string file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head.obj";
    float alpha=0.1;
    float beta=0.65;
    float gamma=0.25;
    vec3 lightSourceVec=vec3({-1,-1,-1});
    vector<TGAColor> colors={white,green,red,blue,yellow};
    vec3 camera=vec3({-1,0,2});
    vec3 up=vec3({0,1,0});
    vec3 center=vec3({0,0,0});
}

int main(){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0,255);
    vector<vec3> vertices;
    vector<vec3> normalsArr;
    vector<TriangleInfo> triangleInfo;
    Model ans=TriangleRasterization::perPixelPhongReflectionModelvecParseObjFileWithoutRescalingVertices(Constants::file);
    vector<vec3> nonScaledZVertices;
    vertices=ans.vertices;
    normalsArr=ans.normals;
    triangleInfo=ans.triangleInfo;
    int len=vertices.size();
    // float z_maxi=LONG_MIN;
    // float z_mini=MAXFLOAT;
    for(int i=0;i<len;i++){
        vertices[i]=Camera::vertexPipelineZunchanged(vertices[i],Constants::up,Constants::center,Constants::camera,Constants::WIDTH,Constants::HEIGHT,0,0);
    }
    vector<vector<float>> z_buffer(Constants::WIDTH,vector<float>(Constants::HEIGHT,0));
    TGAImage framebuffer(Constants::WIDTH, Constants::HEIGHT, TGAImage::RGB);
    // std::ofstream outFile("/home/harsh/cube/tinyrenderer/logs/"+NAME+".txt");
    for(int i=0;i<triangleInfo.size();i++){
        TriangleInfo indexTriplet=triangleInfo[i];
        // vec3 normal1=normals[triangleInfo[i].normal1Index-1];
        // vec3 normal2=normals[triangleInfo[i].normal2Index-1];
        // vec3 normal3=normals[triangleInfo[i].normal3Index-1];
        PhongReflectionModel::PhongReflectionModelParams reflectionParams={
            .alpha=Constants::alpha,
            .beta=Constants::beta,
            .gamma=Constants::gamma,
            .lightSourceVec=Constants::lightSourceVec,
            .camera=Constants::camera
        };
        Normals normals={ 
            .normal1=normalsArr[indexTriplet.normal1Index-1],
            .normal2=normalsArr[indexTriplet.normal2Index-1],
            .normal3=normalsArr[indexTriplet.normal3Index-1],
        };
        // uint8_t num1=dist(rd);
        // uint8_t num2=dist(rd);
        // uint8_t num3=dist(rd);
        // uint8_t num4=dist(rd);
        // TGAColor chosen_color={num1,num2,num3,num4};
        // outFile<<vertices[indexTriplet.vertex1Index-1]<<","<<vertices[indexTriplet.vertex2Index-1]<<","<<vertices[indexTriplet.vertex3Index-1]<<endl;
        // cout<<vertices[indexTriplet.vertex1Index-1]<<","<<vertices[indexTriplet.vertex2Index-1]<<","<<vertices[indexTriplet.vertex3Index-1]<<endl;
        VecTriangle3d triangle=VecTriangle3d{vec3({vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]}),vec3({vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]}),vec3({vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]})};
        // cout<<vertices[indexTriplet.vertex1Index-1]<<","<<vertices[indexTriplet.vertex2Index-1]<<","<<vertices[indexTriplet.vertex3Index-1]<<",scaledIllumination:"<<scaledIllumination<<endl;
        TriangleRasterization::per_pixel_phong_reflection_model_vec_z_buffer_triangle_rasterization(triangle,z_buffer,framebuffer,Constants::WIDTH,Constants::HEIGHT,reflectionParams,normals);
        // TriangleRasterization::z_buffer_triangle_rasterization(Triangle3d{vec3{vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]},vec3{vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]},vec3{vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]}},chosen_color,z_buffer,framebuffer);
    }
    framebuffer.write_tga_file("/home/harsh/cube/tinyrenderer/rasterization_output/"+Constants::NAME+".tga");
    return 0;
}