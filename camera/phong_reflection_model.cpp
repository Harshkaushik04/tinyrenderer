#include<bits/stdc++.h>
#include "camera_helper.h"
#include "../rasterization/triangle_rasterization_helper.h"
#include "shaders.h"
#include <fstream>
using namespace std;

const int WIDTH=1024;
const int HEIGHT=1024;

TGAColor white   = {255, 255, 255, 255}; 
TGAColor green   = {  0, 255,   0, 255};
TGAColor red     = {  0,   0, 255, 255};
TGAColor blue    = {255, 128,  64, 255};
TGAColor yellow  = {  0, 200, 255, 255};

string NAME="vec_zbuffer_grayscale_head_phong_reflection_CANNOT_TRY_2";


int main(){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0,255);
    vector<TGAColor> colors={white,green,red,blue,yellow};
    vector<vec3> vertices;
    vector<TriangleVertexIndexes> triangleVertexIndexes;
    pair<vector<vec3>,vector<TriangleVertexIndexes>> ans=TriangleRasterization::vecParseObjFileWithoutRescalingVertices("/home/harsh/cube/tinyrenderer/obj/african_head/african_head.obj",(float)WIDTH,(float)HEIGHT);
    vec3 camera=vec3({-1,0,2});
    vector<vec3> nonScaledZVertices;
    vec3 up=vec3({0,1,0});
    vec3 center=vec3({0,0,0});
    vertices=ans.first;
    triangleVertexIndexes=ans.second;
    int len=vertices.size();
    // float z_maxi=LONG_MIN;
    // float z_mini=MAXFLOAT;
    vec3 n=(camera-center)/(camera-center).modulus();
    vec3 lIntermediate=up.vectorProduct(n);
    vec3 l=lIntermediate/lIntermediate.modulus();
    vec3 mIntermediate=n.vectorProduct(l);
    vec3 m=mIntermediate/mIntermediate.modulus();
    mat<4,4> initialMatrix=Camera::makeCameraTransformationMatrix(l,m,n,center);
    mat<4,4> laterMatrix=Camera::makeViewPortTransformationZUnchangedMatrix(WIDTH,HEIGHT,0,0)*Camera::makePerspectiveProjectionMatrix(camera,center);
    vector<float> illuminationsArr(triangleVertexIndexes.size());
    for(int i=0;i<triangleVertexIndexes.size();i++){
        TriangleVertexIndexes indexTriplet=triangleVertexIndexes[i];
        VecTriangle3d triangle=VecTriangle3d{vec3({vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]}),vec3({vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]}),vec3({vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]})};
        float illumination=PhongReflectionModel::phongReflectionCalculator(0.1,0.65,0.25,vec3({-1,-1,-1}),camera,triangle);
        illuminationsArr[i]=illumination;
    }
    for(int i=0;i<len;i++){
        // vertices[i]=Camera::vertexPipeline(vertices[i],vec<3>({0.7071,0,0.7071}),vec<3>({-0.4082,0.8165,0.4082}),vec<3>({-0.5774,-0.5774,0.5774}),vec<3>({0.25,0.25,0.5}),vec<3>({-1.75,-1.75,2.5}),WIDTH,HEIGHT,0,0);
        vec4 temp=initialMatrix*vec4({vertices[i][0],vertices[i][1],vertices[i][2],1});
        vertices[i]=vec3({temp[0]/temp[3],temp[1]/temp[3],temp[2]/temp[3]});
        // vertices[i]=Camera::vertexPipelineZunchanged(vertices[i],up,center,camera,WIDTH,HEIGHT,0,0);
        // z_maxi=max(z_maxi,vertices[i][2]);
        // z_mini=min(z_mini,vertices[i][2]);
    }
    // vector<float> illuminationsArr(triangleVertexIndexes.size());
    // for(int i=0;i<triangleVertexIndexes.size();i++){
    //     TriangleVertexIndexes indexTriplet=triangleVertexIndexes[i];
    //     VecTriangle3d triangle=VecTriangle3d{vec3({vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]}),vec3({vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]}),vec3({vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]})};
    //     float illumination=PhongReflectionModel::phongReflectionCalculator(0.1,0.65,0.25,vec3({-1,-1,-1}),camera,triangle);
    //     illuminationsArr[i]=illumination;
    // }
    for(int i=0;i<len;i++){
        // vertices[i]=Camera::vertexPipeline(vertices[i],vec<3>({0.7071,0,0.7071}),vec<3>({-0.4082,0.8165,0.4082}),vec<3>({-0.5774,-0.5774,0.5774}),vec<3>({0.25,0.25,0.5}),vec<3>({-1.75,-1.75,2.5}),WIDTH,HEIGHT,0,0);
        vec4 temp=laterMatrix*vec4({vertices[i][0],vertices[i][1],vertices[i][2],1});
        vertices[i]=vec3({temp[0]/temp[3],temp[1]/temp[3],temp[2]/temp[3]});
        // vertices[i]=Camera::vertexPipelineZunchanged(vertices[i],up,center,camera,WIDTH,HEIGHT,0,0);
        // z_maxi=max(z_maxi,vertices[i][2]);
        // z_mini=min(z_mini,vertices[i][2]);
    }
    // for(int i=0;i<len;i++){
    //     vertices[i][2]= (vertices[i][2]-z_mini)*255/(z_maxi-z_mini);
    // }
    vector<vector<float>> z_buffer(WIDTH,vector<float>(HEIGHT,0));
    TGAImage framebuffer(WIDTH, HEIGHT, TGAImage::RGB);
    // std::ofstream outFile("/home/harsh/cube/tinyrenderer/logs/"+NAME+".txt");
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
        TriangleRasterization::vec_z_buffer_single_color_triangle_rasterization(triangle,z_buffer,framebuffer,WIDTH,HEIGHT,color);
        // TriangleRasterization::z_buffer_triangle_rasterization(Triangle3d{vec3{vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]},vec3{vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]},vec3{vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]}},chosen_color,z_buffer,framebuffer);
    }
    framebuffer.write_tga_file("/home/harsh/cube/tinyrenderer/rasterization_output/"+NAME+".tga");
    return 0;
}