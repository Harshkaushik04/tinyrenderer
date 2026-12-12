#include<bits/stdc++.h>
#include "../triangleHelpers.h"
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
constexpr TGAColor red = {  0,   0, 255, 255};

int main(){
    ifstream file("/home/harsh/cube/tinyrenderer/obj/boggie/body.obj");
    string line;
    string xS,yS,zS;
    float x,y,z;
    float xScreen,yScreen,zScreen;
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
    TriangleFunctions triangleFunctions;
    for(TriangleVertexIndexes indexTriplet:triangleVertexIndexes){
        triangleFunctions.make_triangle(point{vertices[indexTriplet.vertex1Index-1].x,vertices[indexTriplet.vertex1Index-1].y},point{vertices[indexTriplet.vertex2Index-1].x,vertices[indexTriplet.vertex2Index-1].y},point{vertices[indexTriplet.vertex3Index-1].x,vertices[indexTriplet.vertex3Index-1].y},red,red,red,framebuffer);
    }
    framebuffer.write_tga_file("/home/harsh/cube/tinyrenderer/wireframe_rendering_output/boggie2.tga");
    return 0;
}