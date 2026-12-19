#include<bits/stdc++.h>
#include "camera_helper.h"
#include "../rasterization/triangle_rasterization_helper.h"
#include <fstream>
using namespace std;

const int WIDTH=1024;
const int HEIGHT=1024;

TGAColor white   = {255, 255, 255, 255}; 
TGAColor green   = {  0, 255,   0, 255};
TGAColor red     = {  0,   0, 255, 255};
TGAColor blue    = {255, 128,  64, 255};
TGAColor yellow  = {  0, 200, 255, 255};

string NAME="vec_zbuffer_grayscale_head_simple_much_closer";


int main(){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0,255);
    vector<TGAColor> colors={white,green,red,blue,yellow};
    vector<vec3> vertices;
    vector<TriangleVertexIndexes> triangleVertexIndexes;
    pair<vector<vec3>,vector<TriangleVertexIndexes>> ans=TriangleRasterization::vecParseObjFileWithoutRescalingVertices("/home/harsh/cube/tinyrenderer/obj/african_head/african_head.obj",(float)WIDTH,(float)HEIGHT);
    vertices=ans.first;
    triangleVertexIndexes=ans.second;
    int len=vertices.size();
    float z_maxi=LONG_MIN;
    float z_mini=MAXFLOAT;
    for(int i=0;i<len;i++){
        // vertices[i]=Camera::vertexPipeline(vertices[i],vec<3>({0.7071,0,0.7071}),vec<3>({-0.4082,0.8165,0.4082}),vec<3>({-0.5774,-0.5774,0.5774}),vec<3>({0.25,0.25,0.5}),vec<3>({-1.75,-1.75,2.5}),WIDTH,HEIGHT,0,0);
        vertices[i]=Camera::vertexPipeline(vertices[i],vec<3>({1,0,0}),vec<3>({0,1,0}),vec<3>({0,0,1}),vec<3>({0,0,0}),vec<3>({0,0,0.8}),WIDTH,HEIGHT,0,0);
        z_maxi=max(z_maxi,vertices[i][2]);
        z_mini=min(z_mini,vertices[i][2]);
    }
    for(int i=0;i<len;i++){
        vertices[i][2]= (vertices[i][2]-z_mini)*255/(z_maxi-z_mini);
    }
    const float INF=1e6;
    vector<vector<float>> z_buffer(WIDTH,vector<float>(HEIGHT,-INF));
    TGAImage framebuffer(WIDTH, HEIGHT, TGAImage::RGB);
    // std::ofstream outFile("/home/harsh/cube/tinyrenderer/logs/"+NAME+".txt");
    for(TriangleVertexIndexes indexTriplet:triangleVertexIndexes){
        // uint8_t num1=dist(rd);
        // uint8_t num2=dist(rd);
        // uint8_t num3=dist(rd);
        // uint8_t num4=dist(rd);
        // TGAColor chosen_color={num1,num2,num3,num4};
        // outFile<<vertices[indexTriplet.vertex1Index-1]<<","<<vertices[indexTriplet.vertex2Index-1]<<","<<vertices[indexTriplet.vertex3Index-1]<<endl;
        // cout<<vertices[indexTriplet.vertex1Index-1]<<","<<vertices[indexTriplet.vertex2Index-1]<<","<<vertices[indexTriplet.vertex3Index-1]<<endl;
        TriangleRasterization::vec_z_buffer_grayscale_triangle_rasterization(VecTriangle3d{vec3({vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]}),vec3({vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]}),vec3({vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]})},z_buffer,framebuffer,WIDTH,HEIGHT);
        // TriangleRasterization::z_buffer_triangle_rasterization(Triangle3d{vec3{vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]},vec3{vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]},vec3{vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]}},chosen_color,z_buffer,framebuffer);
    }
    framebuffer.write_tga_file("/home/harsh/cube/tinyrenderer/rasterization_output/"+NAME+".tga");
    return 0;
}