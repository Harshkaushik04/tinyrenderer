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

    // string NAME="vec_zbuffer_grayscale_head_phong_reflection_shadow_mapping";
    // string file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head.obj";
    // string normals_file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head_nm.tga";
    // string colors_file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head_diffuse.tga";
    // string speculars_file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head_spec.tga";
    // string tangent_space_normals_file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head_nm_tangent.tga";
    string NAME="vec_zbuffer_diablo_phong_reflection_shadow_mapping_2";
    string file="/home/harsh/cube/tinyrenderer/obj/diablo3_pose/diablo3_pose.obj";
    string normals_file="/home/harsh/cube/tinyrenderer/obj/diablo3_pose/diablo3_pose_nm.tga";
    string colors_file="/home/harsh/cube/tinyrenderer/obj/diablo3_pose/diablo3_pose_diffuse.tga";
    string speculars_file="/home/harsh/cube/tinyrenderer/obj/diablo3_pose/diablo3_pose_spec.tga";
    string tangent_space_normals_file="/home/harsh/cube/tinyrenderer/obj/diablo3_pose/diablo3_pose_nm_tangent.tga";
    float alpha=0.1;
    float beta=1;
    float gamma=1;
    vec3 lightSourceVec=vec3({-1,-1,-1});
    vec3 lightSourceLocation=(vec3({0,0,0})-Constants::lightSourceVec)*2; //hypothetical:for easier matrix calculation and numeric stability, since actual light source is coming from infinity
    vector<TGAColor> colors={white,green,red,blue,yellow};
    vec3 camera=vec3({-1,0,2});
    vec3 up=vec3({0,1,0});
    vec3 center=vec3({0,0,0});
    float shadowZBufferBias=0.01;
    int x1=0;
    int y1=0;
}

int main(){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0,255);
    vector<vec3> vertices;
    vector<vec3> normalsArr;
    vector<TriangleInfoV2> triangleInfo;
    vector<vec3> vtArr;
    vector<vec3> vnArr;
    ModelV2 ans=TriangleRasterization::perPixelPhongReflectionModelWithNormalIndexesvecParseObjFileWithoutRescalingVertices(Constants::file);
    vector<vec3> nonScaledZVertices;
    vertices=ans.vertices;
    normalsArr=ans.vnArr;
    triangleInfo=ans.triangleInfo;
    vtArr=ans.vtArr;
    vnArr=ans.vnArr;
    nonScaledZVertices=vertices;
    int len=vertices.size();
    TGAImage colorsImg;
    TGAImage specularsImg;
    TGAImage normalsTangentSpaceImg;
    colorsImg.read_tga_file(Constants::colors_file);
    specularsImg.read_tga_file(Constants::speculars_file);
    normalsTangentSpaceImg.read_tga_file(Constants::tangent_space_normals_file);
    // float z_maxi=LONG_MIN;
    // float z_mini=MAXFLOAT;
    // breakpoint();
    const float INF=1e6;
    vector<vector<float>> lightZBuffer(Constants::WIDTH+1,vector<float>(Constants::HEIGHT+1,-INF));
    // TGAImage lightZBufferImg(Constants::WIDTH,Constants::HEIGHT,4);
    // for(int i=0;i<Constants::WIDTH;i++){
    //     for(int j=0;j<Constants::HEIGHT;j++){
    //         float z_initial=lightZBuffer[i][j];
    //         float z=(z_initial+1)*255/2;
    //         TGAColor color={(uint8_t)z,(uint8_t)z,(uint8_t)z,255};
    //         // color.bgra={(uint8_t)z,(uint8_t)z,(uint8_t)z,255};
    //         lightZBufferImg.set(i,j,color);
    //     }
    // }
    mat<4,4> globalToCameraMatrix=Camera::makeViewPortTransformationZUnchangedMatrix(Constants::WIDTH,Constants::HEIGHT,Constants::x1,Constants::y1)*Camera::makePerspectiveProjectionMatrix(Constants::camera,Constants::center)*Camera::makeCameraTransformationMatrix(Constants::camera,Constants::center,Constants::up);
    mat<4,4> cameraToGlobalMatrix=globalToCameraMatrix.inverse();
    mat<4,4> globalToLightMatrix=Camera::makeViewPortTransformationZUnchangedMatrix(Constants::WIDTH,Constants::HEIGHT,Constants::x1,Constants::y1)*Camera::makeCameraTransformationMatrix(Constants::lightSourceLocation,Constants::center,Constants::up);
    lightZBuffer=TriangleRasterization::calculateLightZBuffer(vertices,triangleInfo,globalToLightMatrix,Constants::WIDTH,Constants::HEIGHT);
    // lightZBufferImg.write_tga_file("/home/harsh/cube/tinyrenderer/testing/lightZBuffer.tga");
    for(int i=0;i<len;i++){
        vec4 verctices_i_intermediate=globalToCameraMatrix*vec4({vertices[i][0],vertices[i][1],vertices[i][2],1});  
        //Camera::vertexPipelineZunchanged(vertices[i],Constants::up,Constants::center,Constants::camera,Constants::WIDTH,Constants::HEIGHT,0,0);
        vertices[i]=vec3({verctices_i_intermediate[0]/verctices_i_intermediate[3],verctices_i_intermediate[1]/verctices_i_intermediate[3],verctices_i_intermediate[2]/verctices_i_intermediate[3]});
    }
    vector<vector<float>> z_buffer(Constants::WIDTH+1,vector<float>(Constants::HEIGHT+1,-INF));
    TGAImage framebuffer(Constants::WIDTH, Constants::HEIGHT, TGAImage::RGB);
    // std::ofstream outFile("/home/harsh/cube/tinyrenderer/logs/"+NAME+".txt");
    for(int i=0;i<triangleInfo.size();i++){
        std::cout << "\rCountdown(rasterization of each triangle): " << i <<"/"<<triangleInfo.size()<< "\033[K" << std::flush;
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
        // normals,colors,speculars,tangent space normals img have same width,height as 1024 
        TextureCoOrdinatesTraingle normalsTextureCoOrdinatesTraingle={
          .tp1=vec3({np1Intermediate[0]*colorsImg.width(),(1-np1Intermediate[1])*colorsImg.height(),np1Intermediate[2]}),
          .tp2=vec3({np2Intermediate[0]*colorsImg.width(),(1-np2Intermediate[1])*colorsImg.height(),np2Intermediate[2]}),
          .tp3=vec3({np3Intermediate[0]*colorsImg.width(),(1-np3Intermediate[1])*colorsImg.height(),np3Intermediate[2]}) 
        };
        vec3 p1=vec3({vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]});
        vec3 p2=vec3({vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]});
        vec3 p3=vec3({vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]});
        vec3 nonScaledp1=vec3({nonScaledZVertices[indexTriplet.vertex1Index-1][0],nonScaledZVertices[indexTriplet.vertex1Index-1][1],nonScaledZVertices[indexTriplet.vertex1Index-1][2]});
        vec3 nonScaledp2=vec3({nonScaledZVertices[indexTriplet.vertex2Index-1][0],nonScaledZVertices[indexTriplet.vertex2Index-1][1],nonScaledZVertices[indexTriplet.vertex2Index-1][2]});
        vec3 nonScaledp3=vec3({nonScaledZVertices[indexTriplet.vertex3Index-1][0],nonScaledZVertices[indexTriplet.vertex3Index-1][1],nonScaledZVertices[indexTriplet.vertex3Index-1][2]});
        vec3 vnp1=vnArr[indexTriplet.vn1Index-1];
        vec3 vnp2=vnArr[indexTriplet.vn2Index-1];
        vec3 vnp3=vnArr[indexTriplet.vn3Index-1];
        Normals normals={
            .normal1=vnp1,
            .normal2=vnp2,
            .normal3=vnp3
        };
        // calculation of t and b vectors
        vec3 e0=nonScaledp2-nonScaledp1;
        vec3 e1=nonScaledp3-nonScaledp2;
        vec3 u0=np2Intermediate-np1Intermediate;
        vec3 u1=np3Intermediate-np2Intermediate;
        mat<3,2> E=mat<3,2>({{e0[0],e1[0]},{e0[1],e1[1]},{e0[2],e1[2]}});
        mat<2,2> U=mat<2,2>({{u0[0],u1[0]},{u0[1],u1[1]}});
        mat<3,2> TB;
        bool isUdeterminantZero=false;
        if(U.determinant()!=0) TB=E*U.inverse();
        else isUdeterminantZero=true;
        VecTriangle3d triangle=VecTriangle3d{vec3({vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]}),vec3({vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]}),vec3({vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]})};
        VecTriangle3d initialTriangle=VecTriangle3d{vec3({nonScaledZVertices[indexTriplet.vertex1Index-1][0],nonScaledZVertices[indexTriplet.vertex1Index-1][1],nonScaledZVertices[indexTriplet.vertex1Index-1][2]}),vec3({nonScaledZVertices[indexTriplet.vertex2Index-1][0],nonScaledZVertices[indexTriplet.vertex2Index-1][1],nonScaledZVertices[indexTriplet.vertex2Index-1][2]}),vec3({nonScaledZVertices[indexTriplet.vertex3Index-1][0],nonScaledZVertices[indexTriplet.vertex3Index-1][1],nonScaledZVertices[indexTriplet.vertex3Index-1][2]})};
        // cout<<vertices[indexTriplet.vertex1Index-1]<<","<<vertices[indexTriplet.vertex2Index-1]<<","<<vertices[indexTriplet.vertex3Index-1]<<",scaledIllumination:"<<scaledIllumination<<endl;
        TriangleRasterization::per_pixel_phong_reflection_model_tangent_space_shadow_mapping_vec_z_buffer_triangle_rasterization(triangle,initialTriangle,z_buffer,framebuffer,Constants::WIDTH,Constants::HEIGHT,reflectionParams,normalsTextureCoOrdinatesTraingle,colorsImg,specularsImg,normalsTangentSpaceImg,TB,isUdeterminantZero,normals,lightZBuffer,Constants::shadowZBufferBias,cameraToGlobalMatrix,globalToLightMatrix);
    }
    framebuffer.write_tga_file("/home/harsh/cube/tinyrenderer/rasterization_output/"+Constants::NAME+".tga");
    return 0;
}