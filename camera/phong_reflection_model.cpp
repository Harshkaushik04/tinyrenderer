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

    string NAME="vec_zbuffer_grayscale_head_phong_reflection_CANNOT_TRY_2";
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
    vector<TriangleVertexIndexes> triangleVertexIndexes;
    pair<vector<vec3>,vector<TriangleVertexIndexes>> ans=TriangleRasterization::vecParseObjFileWithoutRescalingVertices(Constants::file,(float)Constants::WIDTH,(float)Constants::HEIGHT);
    vector<vec3> nonScaledZVertices;
    vertices=ans.first;
    triangleVertexIndexes=ans.second;
    int len=vertices.size();
    // float z_maxi=LONG_MIN;
    // float z_mini=MAXFLOAT;
    vector<float> illuminationsArr(triangleVertexIndexes.size());
    for(int i=0;i<triangleVertexIndexes.size();i++){
        TriangleVertexIndexes indexTriplet=triangleVertexIndexes[i];
        VecTriangle3d triangle=VecTriangle3d{vec3({vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]}),vec3({vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]}),vec3({vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]})};
        float illumination=PhongReflectionModel::phongReflectionCalculator(Constants::alpha,Constants::beta,Constants::gamma,Constants::lightSourceVec,Constants::camera,triangle);
        illuminationsArr[i]=illumination;
    }
    for(int i=0;i<len;i++){
        vertices[i]=Camera::vertexPipelineZunchanged(vertices[i],Constants::up,Constants::center,Constants::camera,Constants::WIDTH,Constants::HEIGHT,0,0);
    }
    vector<vector<float>> z_buffer(Constants::WIDTH,vector<float>(Constants::HEIGHT,0));
    TGAImage framebuffer(Constants::WIDTH, Constants::HEIGHT, TGAImage::RGB);
    // std::ofstream outFile("/home/harsh/cube/tinyrenderer/logs/"+Constants::NAME+".txt");
    for(int i=0;i<triangleVertexIndexes.size();i++){
        // uint8_t num1=dist(rd);
        // uint8_t num2=dist(rd);
        // uint8_t num3=dist(rd);
        // uint8_t num4=dist(rd);
        // TGAColor chosen_color={num1,num2,num3,num4};
        // outFile<<vertices[indexTriplet.vertex1Index-1]<<","<<vertices[indexTriplet.vertex2Index-1]<<","<<vertices[indexTriplet.vertex3Index-1]<<endl;
        // cout<<vertices[indexTriplet.vertex1Index-1]<<","<<vertices[indexTriplet.vertex2Index-1]<<","<<vertices[indexTriplet.vertex3Index-1]<<endl;
        TriangleVertexIndexes indexTriplet=triangleVertexIndexes[i];
        VecTriangle3d triangle=VecTriangle3d{vec3({vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]}),vec3({vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]}),vec3({vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]})};
        float illumination=illuminationsArr[i];
        float scaledIllumination=illumination*255;
        if(scaledIllumination>255) scaledIllumination=255;
        cout<<vertices[indexTriplet.vertex1Index-1]<<","<<vertices[indexTriplet.vertex2Index-1]<<","<<vertices[indexTriplet.vertex3Index-1]<<",scaledIllumination:"<<scaledIllumination<<endl;
        if(scaledIllumination>255||scaledIllumination<0) cout<<"============================="<<endl<<endl<<"scaled illumination:"<<scaledIllumination<<endl<<endl<<"==================================="<<endl;
        TGAColor color={(uint8_t)scaledIllumination,(uint8_t)scaledIllumination,(uint8_t)scaledIllumination,255};
        TriangleRasterization::vec_z_buffer_single_color_triangle_rasterization(triangle,z_buffer,framebuffer,Constants::WIDTH,Constants::HEIGHT,color);
        // TriangleRasterization::z_buffer_triangle_rasterization(Triangle3d{vec3{vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]},vec3{vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]},vec3{vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]}},chosen_color,z_buffer,framebuffer);
    }
    framebuffer.write_tga_file("/home/harsh/cube/tinyrenderer/rasterization_output/"+Constants::NAME+".tga");
    return 0;
}