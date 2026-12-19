#include<bits/stdc++.h>
#include "camera_helper.h"
#include "../rasterization/triangle_rasterization_helper.h"
#include "shaders.h"
#include <fstream>
#define breakpoint() __asm__ volatile("int3")
using namespace std;

namespace Constants{
    const int WIDTH=1024;
    const int HEIGHT=1024;

    TGAColor white   = {255, 255, 255, 255}; 
    TGAColor green   = {  0, 255,   0, 255};
    TGAColor red     = {  0,   0, 255, 255};
    TGAColor blue    = {255, 128,  64, 255};
    TGAColor yellow  = {  0, 200, 255, 255};

    string NAME="vec_zbuffer_grayscale_head_phong_reflection_all_3mapping";
    string file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head.obj";
    string normals_file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head_nm.tga";
    string colors_file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head_diffuse.tga";
    string speculars_file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head_spec.tga";
    float alpha=0.1;
    float beta=1;
    float gamma=1;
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
    vector<TriangleInfoV2> triangleInfo;
    vector<vec3> vtArr;
    ModelV2 ans=TriangleRasterization::perPixelPhongReflectionModelWithNormalIndexesvecParseObjFileWithoutRescalingVertices(Constants::file);
    vector<vec3> nonScaledZVertices;
    vertices=ans.vertices;
    normalsArr=ans.vnArr;
    triangleInfo=ans.triangleInfo;
    vtArr=ans.vtArr;
    nonScaledZVertices=vertices;
    int len=vertices.size();
    TGAImage normalsImg;
    TGAImage colorsImg;
    TGAImage specularsImg;
    normalsImg.read_tga_file(Constants::normals_file);
    colorsImg.read_tga_file(Constants::colors_file);
    specularsImg.read_tga_file(Constants::speculars_file);
    // float z_maxi=LONG_MIN;
    // float z_mini=MAXFLOAT;
    // breakpoint();
    for(int i=0;i<len;i++){
        vertices[i]=Camera::vertexPipelineZunchanged(vertices[i],Constants::up,Constants::center,Constants::camera,Constants::WIDTH,Constants::HEIGHT,0,0);
    }
    const float INF=1e6;
    vector<vector<float>> z_buffer(Constants::WIDTH,vector<float>(Constants::HEIGHT,-INF));
    TGAImage framebuffer(Constants::WIDTH, Constants::HEIGHT, TGAImage::RGB);
    // std::ofstream outFile("/home/harsh/cube/tinyrenderer/logs/"+NAME+".txt");
    for(int i=0;i<triangleInfo.size();i++){
        TriangleInfoV2 indexTriplet=triangleInfo[i];
        PhongReflectionModel::PhongReflectionModelParams reflectionParams={
            .alpha=Constants::alpha,
            .beta=Constants::beta,
            .gamma=Constants::gamma,
            .lightSourceVec=Constants::lightSourceVec,
            .camera=Constants::camera
        };
        vec3 np1Intermediate=vtArr[indexTriplet.vt1Index-1];
        vec3 np2Intermediate=vtArr[indexTriplet.vt2Index-1];
        vec3 np3Intermediate=vtArr[indexTriplet.vt3Index-1];
        // normals,colors,speculars img have same width,height as 1024
        TextureCoOrdinatesTraingle normalsTextureCoOrdinatesTraingle={
          .tp1=vec3({np1Intermediate[0]*normalsImg.width(),(1-np1Intermediate[1])*normalsImg.height(),np1Intermediate[2]}),
          .tp2=vec3({np2Intermediate[0]*normalsImg.width(),(1-np2Intermediate[1])*normalsImg.height(),np2Intermediate[2]}),
          .tp3=vec3({np3Intermediate[0]*normalsImg.width(),(1-np3Intermediate[1])*normalsImg.height(),np3Intermediate[2]}) 
        };
        VecTriangle3d triangle=VecTriangle3d{vec3({vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]}),vec3({vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]}),vec3({vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]})};
        VecTriangle3d initialTriangle=VecTriangle3d{vec3({nonScaledZVertices[indexTriplet.vertex1Index-1][0],nonScaledZVertices[indexTriplet.vertex1Index-1][1],nonScaledZVertices[indexTriplet.vertex1Index-1][2]}),vec3({nonScaledZVertices[indexTriplet.vertex2Index-1][0],nonScaledZVertices[indexTriplet.vertex2Index-1][1],nonScaledZVertices[indexTriplet.vertex2Index-1][2]}),vec3({nonScaledZVertices[indexTriplet.vertex3Index-1][0],nonScaledZVertices[indexTriplet.vertex3Index-1][1],nonScaledZVertices[indexTriplet.vertex3Index-1][2]})};
        // cout<<vertices[indexTriplet.vertex1Index-1]<<","<<vertices[indexTriplet.vertex2Index-1]<<","<<vertices[indexTriplet.vertex3Index-1]<<",scaledIllumination:"<<scaledIllumination<<endl;
        TriangleRasterization::per_pixel_phong_reflection_model_all_3mappings_vec_z_buffer_triangle_rasterization(triangle,initialTriangle,z_buffer,framebuffer,Constants::WIDTH,Constants::HEIGHT,reflectionParams,normalsTextureCoOrdinatesTraingle,normalsImg,colorsImg,specularsImg);
    }
    framebuffer.write_tga_file("/home/harsh/cube/tinyrenderer/rasterization_output/"+Constants::NAME+".tga");
    return 0;
}