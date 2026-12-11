#include<bits/stdc++.h>
#include "triangle_rasterization_helper.h"
using namespace std;

struct Point{
    float x;
    float y;
    float z;
};

struct TriangleVertexIndexes{
    int vertex1Index;
    int vertex2Index;
    int vertex3Index;
};

const int WIDTH=1024;
const int HEIGHT=1024;

TGAColor white   = {255, 255, 255, 255}; 
TGAColor green   = {  0, 255,   0, 255};
TGAColor red     = {  0,   0, 255, 255};
TGAColor blue    = {255, 128,  64, 255};
TGAColor yellow  = {  0, 200, 255, 255};

int main(){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0,255);
    vector<TGAColor> colors={white,green,red,blue,yellow};
    ifstream file("/home/harsh/cube/tinyrenderer/obj/african_head/african_head.obj");
    string line;
    string xS,yS,zS;
    float x,y,z;
    float xScreen,yScreen;
    string v1IndexS,v2IndexS,v3IndexS;
    int v1Index,v2Index,v3Index;
    vector<Point> vertices;
    vector<TriangleVertexIndexes> triangleVertexIndexes;
    TGAImage framebuffer(WIDTH,HEIGHT, TGAImage::RGB);
    while(getline(file,line)){
        if(line[0]=='v' && line[1]==' '){
            int i=2;
            xS="";
            while(line[i]!=' '){
                xS+=line[i];
                i++;
            }
            i++;
            yS="";
            while(line[i]!=' '){
                yS+=line[i];
                i++;
            }
            i++;
            zS="";
            while(line[i]!=' '){
                zS+=line[i];
                i++;
            }
            cout<<xS<<","<<yS<<endl;
            x=stof(xS);
            y=stof(yS);
            z=stof(zS);
            xScreen=(x+1)*(WIDTH-1.0f)/2;
            yScreen=(y+1)*(HEIGHT-1.0f)/2;
            vertices.push_back(Point{xScreen,yScreen,z});
        }
        else if(line[0]=='f'){
            int i=2;
            v1IndexS="";
            while(line[i]!='/'){
                v1IndexS+=line[i];
                i++;
            }
            while(line[i]!=' ') i++;
            i++;
            v2IndexS="";
            while(line[i]!='/'){
                v2IndexS+=line[i];
                i++;
            }
            while(line[i]!=' ') i++;
            i++;
            v3IndexS="";
            while(line[i]!='/'){
                v3IndexS+=line[i];
                i++;
            }
            cout<<v1IndexS<<","<<v2IndexS<<","<<v3IndexS<<endl;
            v1Index=stoi(v1IndexS);
            v2Index=stoi(v2IndexS);
            v3Index=stoi(v3IndexS);
            triangleVertexIndexes.push_back(TriangleVertexIndexes{v1Index,v2Index,v3Index});
        }
    }
    TriangleRasterizationFunctions triangle_rasterization_functions;
    for(TriangleVertexIndexes indexTriplet:triangleVertexIndexes){
        uint8_t num1=dist(rd);
        uint8_t num2=dist(rd);
        uint8_t num3=dist(rd);
        uint8_t num4=dist(rd);
        TGAColor chosen_color={num1,num2,num3,num4};
        triangle_rasterization_functions.improved_triangle_rasterization(Triangle{point{vertices[indexTriplet.vertex1Index-1].x,vertices[indexTriplet.vertex1Index-1].y},point{vertices[indexTriplet.vertex2Index-1].x,vertices[indexTriplet.vertex2Index-1].y},point{vertices[indexTriplet.vertex3Index-1].x,vertices[indexTriplet.vertex3Index-1].y}},chosen_color,framebuffer);
    }
    framebuffer.write_tga_file("/home/harsh/cube/tinyrenderer/rasterization_output/improved_head.tga");
    return 0;
}