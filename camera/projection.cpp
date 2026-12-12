#include<bits/stdc++.h>
#include "camera_helper.h"
#include "../rasterization/triangle_rasterization_helper.h"
using namespace std;

const int WIDTH=1024;
const int HEIGHT=1024;

TGAColor white   = {255, 255, 255, 255}; 
TGAColor green   = {  0, 255,   0, 255};
TGAColor red     = {  0,   0, 255, 255};
TGAColor blue    = {255, 128,  64, 255};
TGAColor yellow  = {  0, 200, 255, 255};


int main(){
    CameraHelper cameraHelper;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0,255);
    vector<TGAColor> colors={white,green,red,blue,yellow};
    vector<point3d> vertices;
    vector<TriangleVertexIndexes> triangleVertexIndexes;
    TriangleRasterizationFunctions triangle_rasterization_functions;
    pair<vector<point3d>,vector<TriangleVertexIndexes>> ans=triangle_rasterization_functions.parseObjFileWithoutRescalingVertices("/home/harsh/cube/tinyrenderer/obj/african_head/african_head.obj",(float)WIDTH,(float)HEIGHT);
    vertices=ans.first;
    triangleVertexIndexes=ans.second;
    int len=vertices.size();
    for(int i=0;i<len;i++){
        vertices[i]=cameraHelper.rotateInY(vertices[i],M_PI/6);
        vertices[i]=cameraHelper.centralProjection(vertices[i],2);
        vertices[i].x=(vertices[i].x+sqrt(2))*(WIDTH-1)/(2*sqrt(2));
        vertices[i].z=(vertices[i].z+sqrt(2))*(255-1)/(2*sqrt(2));
        vertices[i].y=(vertices[i].y+sqrt(2))*(HEIGHT-1)/(2*sqrt(2));
    }
    vector<vector<float>> z_buffer(WIDTH,vector<float>(HEIGHT,0));
    TGAImage framebuffer(2*WIDTH, 2*HEIGHT, TGAImage::RGB);
    for(TriangleVertexIndexes indexTriplet:triangleVertexIndexes){
        // uint8_t num1=dist(rd);
        // uint8_t num2=dist(rd);
        // uint8_t num3=dist(rd);
        // uint8_t num4=dist(rd);
        // TGAColor chosen_color={num1,num2,num3,num4};
        cout<<vertices[indexTriplet.vertex1Index-1].x<<","<<vertices[indexTriplet.vertex1Index-1].y<<","<<vertices[indexTriplet.vertex1Index-1].z<<","<<vertices[indexTriplet.vertex2Index-1].x<<","<<vertices[indexTriplet.vertex2Index-1].y<<","<<vertices[indexTriplet.vertex2Index-1].z<<","<<vertices[indexTriplet.vertex3Index-1].x<<","<<vertices[indexTriplet.vertex3Index-1].y<<","<<vertices[indexTriplet.vertex3Index-1].z<<endl;
        triangle_rasterization_functions.z_buffer_grayscale_triangle_rasterization(Triangle3d{point3d{vertices[indexTriplet.vertex1Index-1].x,vertices[indexTriplet.vertex1Index-1].y,vertices[indexTriplet.vertex1Index-1].z},point3d{vertices[indexTriplet.vertex2Index-1].x,vertices[indexTriplet.vertex2Index-1].y,vertices[indexTriplet.vertex2Index-1].z},point3d{vertices[indexTriplet.vertex3Index-1].x,vertices[indexTriplet.vertex3Index-1].y,vertices[indexTriplet.vertex3Index-1].z}},z_buffer,framebuffer);
        // triangle_rasterization_functions.z_buffer_triangle_rasterization(Triangle3d{point3d{vertices[indexTriplet.vertex1Index-1].x,vertices[indexTriplet.vertex1Index-1].y,vertices[indexTriplet.vertex1Index-1].z},point3d{vertices[indexTriplet.vertex2Index-1].x,vertices[indexTriplet.vertex2Index-1].y,vertices[indexTriplet.vertex2Index-1].z},point3d{vertices[indexTriplet.vertex3Index-1].x,vertices[indexTriplet.vertex3Index-1].y,vertices[indexTriplet.vertex3Index-1].z}},chosen_color,z_buffer,framebuffer);
    }
    framebuffer.write_tga_file("/home/harsh/cube/tinyrenderer/rasterization_output/zbuffer_grayscale_head_projection_2.tga");
    return 0;
}