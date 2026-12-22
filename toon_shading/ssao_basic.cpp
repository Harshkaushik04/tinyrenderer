#include<bits/stdc++.h>
#include "../camera/camera_helper.h"
#include "../rasterization/triangle_rasterization_helper.h"
#include "../camera/shaders.h"
#include <fstream>
#include<chrono>
#include<omp.h>
#define breakpoint() __asm__ volatile("int3")
using namespace std;

enum SSAO_ALGO{
    CubeRoot,linear
};

namespace Constants{
    const int WIDTH=1024;
    const int HEIGHT=1024;

    TGAColor white   = {255, 255, 255, 255}; 
    TGAColor green   = {  0, 255,   0, 255};
    TGAColor red     = {  0,   0, 255, 255};
    TGAColor blue    = {255, 128,  64, 255};
    TGAColor yellow  = {  0, 200, 255, 255};
    TGAColor black     = {  0,   0, 0, 255};

    // string NAME="vec_zbuffer_grayscale_head_phong_reflection_shadow_mapping";
    // string file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head.obj";
    // string normals_file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head_nm.tga";
    // string colors_file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head_diffuse.tga";
    // string speculars_file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head_spec.tga";
    // string tangent_space_normals_file="/home/harsh/cube/tinyrenderer/obj/african_head/african_head_nm_tangent.tga";
    string NAME="burnt_orange_toon_shading_outline_ssao";
    string file="/home/harsh/cube/tinyrenderer/obj/diablo3_pose/diablo3_pose.obj";
    string normals_file="/home/harsh/cube/tinyrenderer/obj/diablo3_pose/diablo3_pose_nm.tga";
    string colors_file="/home/harsh/cube/tinyrenderer/obj/diablo3_pose/diablo3_pose_diffuse.tga";
    string speculars_file="/home/harsh/cube/tinyrenderer/obj/diablo3_pose/diablo3_pose_spec.tga";
    string tangent_space_normals_file="/home/harsh/cube/tinyrenderer/obj/diablo3_pose/diablo3_pose_nm_tangent.tga";
    float alpha=0;
    float beta=1;
    float gamma=1;
    vec3 lightSourceVec=vec3({-1,-1,-1});
    vec3 lightSourceLocation=(vec3({0,0,0})-Constants::lightSourceVec)*2; //hypothetical:for easier matrix calculation and numeric stability, since actual light source is coming from infinity
    vector<TGAColor> colors={white,green,red,blue,yellow};
    vec3 camera=vec3({-1,0,2});
    vec3 up=vec3({0,1,0});
    vec3 center=vec3({0,0,0});
    float shadowZBufferBias=0.004;
    int x1=0;
    int y1=0;
    float epsilon=1e-8;
    bool calculateTime=true;
    float baseR=0.1;
    int numSamplesSSAO=128;
    SSAO_ALGO algo=SSAO_ALGO::CubeRoot;
    float outlineThreshold=0.02;
}

int main(){
    std::chrono::_V2::steady_clock::time_point total_start;
    std::chrono::_V2::steady_clock::time_point total_end;
    std::chrono::__enable_if_is_duration<std::chrono::seconds> total_duration;
    if(Constants::calculateTime) total_start=std::chrono::steady_clock::now();;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(-1,1);
    std::uniform_real_distribution<float> dist2(0,2*M_PI);
    std::uniform_real_distribution<float> dist3(0,1);
    vector<vec3> lightSourceLocations;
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
    TGAImage colorsImg;
    TGAImage specularsImg;
    TGAImage normalsTangentSpaceImg;
    colorsImg.read_tga_file(Constants::colors_file);
    specularsImg.read_tga_file(Constants::speculars_file);
    normalsTangentSpaceImg.read_tga_file(Constants::tangent_space_normals_file);
    const float INF=1e6;
    mat<4,4> globalToCameraMatrix=Camera::makeViewPortTransformationZUnchangedMatrix(Constants::WIDTH,Constants::HEIGHT,Constants::x1,Constants::y1)*Camera::makePerspectiveProjectionMatrix(Constants::camera,Constants::center)*Camera::makeCameraTransformationMatrix(Constants::camera,Constants::center,Constants::up);
    mat<4,4> cameraToGlobalMatrix=globalToCameraMatrix.inverse();
    for(int i=0;i<vertices.size();i++){
        vec4 verctices_i_intermediate=globalToCameraMatrix*vec4({vertices[i][0],vertices[i][1],vertices[i][2],1});  
        vertices[i]=vec3({verctices_i_intermediate[0]/verctices_i_intermediate[3],verctices_i_intermediate[1]/verctices_i_intermediate[3],verctices_i_intermediate[2]/verctices_i_intermediate[3]});
    }
    vector<vector<float>> z_buffer(Constants::WIDTH+1,vector<float>(Constants::HEIGHT+1,-INF));
    // #pragma omp parallel for
    vector<vector<vec3>> actualNormals(Constants::WIDTH+1,vector<vec3>(Constants::HEIGHT+1,vec3({0,0,0})));
    for(int j=0;j<triangleInfo.size();j++){
        std::cout << "\rCountdown(z buffer precomputation): " << j <<"/"<<triangleInfo.size()<< "\033[K" << std::flush;
        vec3 p1=vertices[triangleInfo[j].vertex1Index-1];
        vec3 p2=vertices[triangleInfo[j].vertex2Index-1];
        vec3 p3=vertices[triangleInfo[j].vertex3Index-1];
        float x_min=min(p1[0],min(p2[0],p3[0]));
        float x_max=max(p1[0],max(p2[0],p3[0]));
        float y_min=min(p1[1],min(p2[1],p3[1]));
        float y_max=max(p1[1],max(p2[1],p3[1]));
        VecTriangle3d triangle=VecTriangle3d({p1,p2,p3});
        Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
        float totalSignedArea=TriangleRasterization::signedArea(triangle);
        if(totalSignedArea<Constants::epsilon) continue;
        TriangleInfoV2 indexTriplet=triangleInfo[j];
        vec3 vnp1=vnArr[indexTriplet.vn1Index-1];
        vec3 vnp2=vnArr[indexTriplet.vn2Index-1];
        vec3 vnp3=vnArr[indexTriplet.vn3Index-1];
        for(int x=max(0,(int)x_min);x<=min(Constants::WIDTH,(int)x_max);x++){
            for(int y=max(0,(int)y_min);y<=min(Constants::HEIGHT,(int)y_max);y++){
                VecTriangle3d pbc{vec3({(float)x,(float)y,0}),p2,p3};
                VecTriangle3d pca{vec3({(float)x,(float)y,0}),p3,p1};
                VecTriangle3d pab{vec3({(float)x,(float)y,0}),p1,p2};
                float alphaPointTriangle=TriangleRasterization::signedArea(pbc)/totalSignedArea;
                float betaPointTriangle=TriangleRasterization::signedArea(pca)/totalSignedArea;
                float gammaPointTriangle=TriangleRasterization::signedArea(pab)/totalSignedArea;
                float z=alphaPointTriangle*p1[2]+betaPointTriangle*p2[2]+gammaPointTriangle*p3[2];
                if(z_buffer[x][y]<z){
                    if(TriangleRasterization::l1(p3[0],p3[1],triangle2d)*TriangleRasterization::l1(x,y,triangle2d)>=0 && TriangleRasterization::l2(p1[0],p1[1],triangle2d)*TriangleRasterization::l2(x,y,triangle2d)>=0 && TriangleRasterization::l3(p2[0],p2[1],triangle2d)*TriangleRasterization::l3(x,y,triangle2d)>=0){
                        z_buffer[x][y]=z;
                        vec3 np1Intermediate=vtArr[indexTriplet.vt1Index-1];
                        vec3 np2Intermediate=vtArr[indexTriplet.vt2Index-1];
                        vec3 np3Intermediate=vtArr[indexTriplet.vt3Index-1];
                        vec3 tp1= vec3({np1Intermediate[0]*colorsImg.width(),(1-np1Intermediate[1])*colorsImg.height(),np1Intermediate[2]});
                        vec3 tp2=vec3({np2Intermediate[0]*colorsImg.width(),(1-np2Intermediate[1])*colorsImg.height(),np2Intermediate[2]});
                        vec3 tp3=vec3({np3Intermediate[0]*colorsImg.width(),(1-np3Intermediate[1])*colorsImg.height(),np3Intermediate[2]});
                        vec3 textureCoOrdinates=tp1*alphaPointTriangle+tp2*betaPointTriangle+tp3*gammaPointTriangle;
                        vec3 normal=vnp1*alphaPointTriangle+vnp2*betaPointTriangle+vnp3*gammaPointTriangle;
                        if(normal.modulus()!=0) normal=normal/normal.modulus();
                        else normal=vec3({0,0,0});
                        TGAColor normalTangentSpaceClr=normalsTangentSpaceImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
                        vec3 normalTangentSpaceNonUnit=vec3({(float)normalTangentSpaceClr.bgra[2],(float)normalTangentSpaceClr.bgra[1],(float)normalTangentSpaceClr.bgra[0]})*2/255-1;
                        vec3 normalTangentSpace;
                        if(normalTangentSpaceNonUnit.modulus()!=0) normalTangentSpace=normalTangentSpaceNonUnit/normalTangentSpaceNonUnit.modulus();
                        else normalTangentSpace=vec3({0,0,0});
                        vec3 nonScaledp1=vec3({nonScaledZVertices[indexTriplet.vertex1Index-1][0],nonScaledZVertices[indexTriplet.vertex1Index-1][1],nonScaledZVertices[indexTriplet.vertex1Index-1][2]});
                        vec3 nonScaledp2=vec3({nonScaledZVertices[indexTriplet.vertex2Index-1][0],nonScaledZVertices[indexTriplet.vertex2Index-1][1],nonScaledZVertices[indexTriplet.vertex2Index-1][2]});
                        vec3 nonScaledp3=vec3({nonScaledZVertices[indexTriplet.vertex3Index-1][0],nonScaledZVertices[indexTriplet.vertex3Index-1][1],nonScaledZVertices[indexTriplet.vertex3Index-1][2]});
                        vec3 e0=nonScaledp2-nonScaledp1;
                        vec3 e1=nonScaledp3-nonScaledp2;
                        vec3 u0=np2Intermediate-np1Intermediate;
                        vec3 u1=np3Intermediate-np2Intermediate;
                        mat<3,2> E=mat<3,2>({{e0[0],e1[0]},{e0[1],e1[1]},{e0[2],e1[2]}});
                        mat<2,2> U=mat<2,2>({{u0[0],u1[0]},{u0[1],u1[1]}});
                        mat<3,2> TB;
                        if(U.determinant()!=0) TB=E*U.inverse();
                        vec3 B=vec3({TB[0][1],TB[1][1],TB[2][1]});
                        if(B.modulus()!=0) B=B/B.modulus();
                        else B=vec3({0,0,0});
                        B=B-normal*(B.dotProduct(normal));
                        if(B.modulus()!=0) B=B/B.modulus();
                        else B=vec3({0,0,0});
                        vec3 T=B.vectorProduct(normal);
                        if(T.modulus()!=0) T=T/T.modulus();
                        else T=vec3({0,0,0});
                        mat<3,3> TBN=mat<3,3>({{T[0],B[0],normal[0]},{T[1],B[1],normal[1]},{T[2],B[2],normal[2]}});
                        vec3 actualNormal;
                        if(U.determinant()==0) actualNormal=normal;
                        else actualNormal=TBN*normalTangentSpace;
                        actualNormals[x][y]=actualNormal;
                    }    
                }
            }
        }
    }
    TGAImage framebuffer(Constants::WIDTH, Constants::HEIGHT, TGAImage::RGB);
    // std::ofstream outFile("/home/harsh/cube/tinyrenderer/logs/"+NAME+".txt");
    std::chrono::_V2::steady_clock::time_point start;
    std::chrono::_V2::steady_clock::time_point end;
    std::chrono::__enable_if_is_duration<std::chrono::microseconds> duration;
    vector<vector<float>> occlusions(Constants::WIDTH+1,vector<float>(Constants::HEIGHT+1,0));


    // =================================================================================================================


    if(Constants::calculateTime) start = std::chrono::steady_clock::now();
    unordered_set<pair<int,int>,PairHash> mpp;
    float u,phi,R,x1,y1,z1;
    // #pragma omp parallel for
    for(int j=0;j<triangleInfo.size();j++){
        std::cout << "\rCountdown(occlusion calculation): " << j <<"/"<<triangleInfo.size()<< "\033[K" << std::flush;
        vec3 p1=vertices[triangleInfo[j].vertex1Index-1];
        vec3 p2=vertices[triangleInfo[j].vertex2Index-1];
        vec3 p3=vertices[triangleInfo[j].vertex3Index-1];
        VecTriangle3d triangle=VecTriangle3d({p1,p2,p3});
        Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
        float totalSignedArea=TriangleRasterization::signedArea(triangle);
        if(totalSignedArea<Constants::epsilon) continue;
        float x_min=min(p1[0],min(p2[0],p3[0]));
        float x_max=max(p1[0],max(p2[0],p3[0]));
        float y_min=min(p1[1],min(p2[1],p3[1]));
        float y_max=max(p1[1],max(p2[1],p3[1]));
        for(int x=max(0,(int)x_min);x<=min(Constants::WIDTH,(int)x_max);x++){
            for(int y=max(0,(int)y_min);y<=min(Constants::HEIGHT,(int)y_max);y++){
                if(mpp.find(pair<int,int>{x,y})!=mpp.end()) continue;
                VecTriangle3d pbc{vec3({(float)x,(float)y,0}),p2,p3};
                VecTriangle3d pca{vec3({(float)x,(float)y,0}),p3,p1};
                VecTriangle3d pab{vec3({(float)x,(float)y,0}),p1,p2};
                float alphaPointTriangle=TriangleRasterization::signedArea(pbc)/totalSignedArea;
                float betaPointTriangle=TriangleRasterization::signedArea(pca)/totalSignedArea;
                float gammaPointTriangle=TriangleRasterization::signedArea(pab)/totalSignedArea;
                float z=alphaPointTriangle*p1[2]+betaPointTriangle*p2[2]+gammaPointTriangle*p3[2];
                if(z>=z_buffer[x][y]){
                    if(TriangleRasterization::l1(p3[0],p3[1],triangle2d)*TriangleRasterization::l1(x,y,triangle2d)>=0 && TriangleRasterization::l2(p1[0],p1[1],triangle2d)*TriangleRasterization::l2(x,y,triangle2d)>=0 && TriangleRasterization::l3(p2[0],p2[1],triangle2d)*TriangleRasterization::l3(x,y,triangle2d)>=0){
                        int num_pass=0;
                        for(int i=0;i<Constants::numSamplesSSAO;i++){
                            do{
                                if(Constants::algo==SSAO_ALGO::CubeRoot){
                                    u=dist(gen);
                                    phi=dist2(gen);
                                    R=Constants::baseR*pow(dist3(gen),1/3);
                                    x1=x+R*sqrt(1-u*u)*cos(phi);
                                    y1=y+R*u;
                                    z1=z+R*sqrt(1-u*u)*sin(phi);
                                }
                                else if(Constants::algo==SSAO_ALGO::linear){
                                    u=dist(gen);
                                    phi=dist2(gen);
                                    R=Constants::baseR*dist3(gen);
                                    x1=x+R*sqrt(1-u*u)*cos(phi);
                                    y1=y+R*u;
                                    z1=z+R*sqrt(1-u*u)*sin(phi);
                                }
                            }while(vec3({x1-x,y1-y,z1-z}).dotProduct(actualNormals[x][y])<=0);
                            if(z_buffer[x1][y1]<=z1) num_pass++;
                        }        
                        occlusions[x][y]=(float)num_pass/(float)Constants::numSamplesSSAO;
                        mpp.insert(pair<int,int>{x,y});
                    }   
                }
            }
        }
    }
    if(Constants::calculateTime){
        end = std::chrono::steady_clock::now();
        duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        cout<<"occlusion calculation:"<<duration.count()<<"ms"<<endl;
    }
    unordered_set<pair<int,int>,PairHash> outlinePoints;
    vector<pair<int,int>> neighborDeltas={{-1,-1},{0,-1},{-1,0},{-1,1},{1,-1},{0,1},{1,0},{1,1}};
    for(int i=0;i<Constants::WIDTH;i++){
        for(int j=0;j<Constants::HEIGHT;j++){
            float initialZ=z_buffer[i][j];
            for(pair<int,int>& delta:neighborDeltas){
                if(i+delta.first>=Constants::WIDTH || i+delta.first<0 || j+delta.second>=Constants::HEIGHT || j+delta.second<0) continue;
                if(z_buffer[i+delta.first][j+delta.second]>=initialZ+Constants::outlineThreshold){
                    framebuffer.set(i,j,Constants::black);
                    outlinePoints.insert(pair<int,int>{i,j});
                    continue;
                }
            }
        }
    }

    // =================================================================================================================

    
    vector<vector<float>> new_z_buffer(Constants::WIDTH+1,vector<float>(Constants::HEIGHT+1,-INF));
    // #pragma omp parallel for
    for(int j=0;j<triangleInfo.size();j++){ 
        std::cout << "\rCountdown(rasterization of each triangle): " << j <<"/"<<triangleInfo.size()<< "\033[K" << std::flush;
        TriangleInfoV2 indexTriplet=triangleInfo[j];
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
        // normals,colors,tangent space normals img have same width,height as 1024 
        TextureCoOrdinatesTraingle normalsTextureCoOrdinatesTraingle={
        .tp1=vec3({np1Intermediate[0]*colorsImg.width(),(1-np1Intermediate[1])*colorsImg.height(),np1Intermediate[2]}),
        .tp2=vec3({np2Intermediate[0]*colorsImg.width(),(1-np2Intermediate[1])*colorsImg.height(),np2Intermediate[2]}),
        .tp3=vec3({np3Intermediate[0]*colorsImg.width(),(1-np3Intermediate[1])*colorsImg.height(),np3Intermediate[2]}) 
        };
        VecTriangle3d triangle=VecTriangle3d{vec3({vertices[indexTriplet.vertex1Index-1][0],vertices[indexTriplet.vertex1Index-1][1],vertices[indexTriplet.vertex1Index-1][2]}),vec3({vertices[indexTriplet.vertex2Index-1][0],vertices[indexTriplet.vertex2Index-1][1],vertices[indexTriplet.vertex2Index-1][2]}),vec3({vertices[indexTriplet.vertex3Index-1][0],vertices[indexTriplet.vertex3Index-1][1],vertices[indexTriplet.vertex3Index-1][2]})};
        VecTriangle3d initialTriangle=VecTriangle3d{vec3({nonScaledZVertices[indexTriplet.vertex1Index-1][0],nonScaledZVertices[indexTriplet.vertex1Index-1][1],nonScaledZVertices[indexTriplet.vertex1Index-1][2]}),vec3({nonScaledZVertices[indexTriplet.vertex2Index-1][0],nonScaledZVertices[indexTriplet.vertex2Index-1][1],nonScaledZVertices[indexTriplet.vertex2Index-1][2]}),vec3({nonScaledZVertices[indexTriplet.vertex3Index-1][0],nonScaledZVertices[indexTriplet.vertex3Index-1][1],nonScaledZVertices[indexTriplet.vertex3Index-1][2]})};
        // cout<<vertices[indexTriplet.vertex1Index-1]<<","<<vertices[indexTriplet.vertex2Index-1]<<","<<vertices[indexTriplet.vertex3Index-1]<<",scaledIllumination:"<<scaledIllumination<<endl;
        TriangleRasterization::SSAO_triangle_rasterization(triangle,initialTriangle,new_z_buffer,framebuffer,Constants::WIDTH,Constants::HEIGHT,reflectionParams,normalsTextureCoOrdinatesTraingle,cameraToGlobalMatrix,occlusions,actualNormals,Color::BURNT_ORANGE,true,outlinePoints);
    }
    framebuffer.write_tga_file("/home/harsh/cube/tinyrenderer/rasterization_output/"+Constants::NAME+".tga");
    if(Constants::calculateTime) total_end=std::chrono::steady_clock::now();
    total_duration = std::chrono::duration_cast<std::chrono::seconds>(total_end - total_start);
    cout<<"total time taken(in seconds):"<<total_duration.count()<<endl;
    return 0;
}