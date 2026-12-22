#include<bits/stdc++.h>
#include "triangle_rasterization_helper.h"
using namespace std;

const float epsilon=1e-5f;

float TriangleRasterization::l1(float x,float y,Triangle& triangle){
    point p1=triangle.p1;
    point p2=triangle.p2;
    float slope;
    if(p2.x==p1.x) return(x-p1.x);
    else slope=(p2.y-p1.y)/(p2.x-p1.x);
    if(slope==0) return y-p1.y;
    float c=p1.y-slope*p1.x;
    return(y-slope*x-c);
}

float TriangleRasterization::l2(float x,float y,Triangle& triangle){
    point p2=triangle.p2;
    point p3=triangle.p3;
    float slope;
    if(p3.x==p2.x) return(x-p2.x);
    else slope=(p3.y-p2.y)/(p3.x-p2.x);
    if(slope==0) return y-p2.y;
    float c=p2.y-slope*p2.x;
    return(y-slope*x-c);
}


float TriangleRasterization::l3(float x,float y,Triangle& triangle){
    point p1=triangle.p1;
    point p3=triangle.p3;
    float slope;
    if(p3.x==p1.x) return(x-p1.x);
    else slope=(p3.y-p1.y)/(p3.x-p1.x);
    if(slope==0) return y-p1.y;
    float c=p1.y-slope*p1.x;
    return(y-slope*x-c);
}

bool TriangleRasterization::isSignedAreaPositive(Triangle& triangle){
    point p1=triangle.p1;
    point p2=triangle.p2;
    point p3=triangle.p3;
    float signedArea=(p1.x*(p2.y-p3.y)-p2.x*(p1.y-p3.y)+p3.x*(p1.y-p2.y))/2;
    return (signedArea>0);
}

void TriangleRasterization::triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer){
    point p1=triangle.p1;
    point p2=triangle.p2;
    point p3=triangle.p3;
    float x_min=round(min(min(p1.x,p2.x),p3.x));
    float x_max=round(max(max(p1.x,p2.x),p3.x));
    float y_min=round(min(min(p1.y,p2.y),p3.y));
    float y_max=round(max(max(p1.y,p2.y),p3.y));
    for(int x=x_min;x<=x_max;x++){
        for(int y=y_min;y<=y_max;y++){
            if(l1(p3.x,p3.y,triangle)*l1(x,y,triangle)<epsilon && l2(p1.x,p1.y,triangle)*l2(x,y,triangle)<epsilon && l3(p2.x,p2.y,triangle)*l3(x,y,triangle)<epsilon) return;
            else if(l1(p3.x,p3.y,triangle)*l1(x,y,triangle)>=0 && l2(p1.x,p1.y,triangle)*l2(x,y,triangle)>=0 && l3(p2.x,p2.y,triangle)*l3(x,y,triangle)>=0){
                framebuffer.set(x,y,color);
            }
        }
    }
}

void TriangleRasterization::improved_triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer){
    point p1=triangle.p1;
    point p2=triangle.p2;
    point p3=triangle.p3;
    float x_min=round(min(min(p1.x,p2.x),p3.x));
    float x_max=round(max(max(p1.x,p2.x),p3.x));
    float y_min=round(min(min(p1.y,p2.y),p3.y));
    float y_max=round(max(max(p1.y,p2.y),p3.y));
    for(int x=x_min;x<=x_max;x++){
        for(int y=y_min;y<=y_max;y++){
            if(l1(p3.x,p3.y,triangle)*l1(x,y,triangle)<epsilon && l2(p1.x,p1.y,triangle)*l2(x,y,triangle)<epsilon && l3(p2.x,p2.y,triangle)*l3(x,y,triangle)<epsilon) return;
            else if(l1(p3.x,p3.y,triangle)*l1(x,y,triangle)>=0 && l2(p1.x,p1.y,triangle)*l2(x,y,triangle)>=0 && l3(p2.x,p2.y,triangle)*l3(x,y,triangle)>=0 && isSignedAreaPositive(triangle)){
                framebuffer.set(x,y,color);
            }
        }
    }
}

float TriangleRasterization::signedArea(Triangle& triangle){
    point p1=triangle.p1;
    point p2=triangle.p2;
    point p3=triangle.p3;
    float signedArea=(p1.x*(p2.y-p3.y)-p2.x*(p1.y-p3.y)+p3.x*(p1.y-p2.y))/2;
    return signedArea;
}

float TriangleRasterization::signedArea(VecTriangle3d& triangle){
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    float signedArea=(p1[0]*(p2[1]-p3[1])-p2[0]*(p1[1]-p3[1])+p3[0]*(p1[1]-p2[1]))/2;
    return signedArea;
}

void TriangleRasterization::z_buffer_triangle_rasterization(Triangle3d triangle,TGAColor color,
    vector<vector<float>>& z_buffer,TGAImage& framebuffer){
    point3d p1=triangle.p1;
    point3d p2=triangle.p2;
    point3d p3=triangle.p3;
    Triangle triangle2d{point{p1.x,p1.y},point{p2.x,p2.y},point{p3.x,p3.y}};
    float x_min=round(min(min(p1.x,p2.x),p3.x));
    float x_max=round(max(max(p1.x,p2.x),p3.x));
    float y_min=round(min(min(p1.y,p2.y),p3.y));
    float y_max=round(max(max(p1.y,p2.y),p3.y));
    float z1=p1.z;
    float z2=p2.z;
    float z3=p3.z;
    float totalSignedArea=signedArea(triangle2d);
    if(totalSignedArea<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        for(int y=y_min;y<=y_max;y++){
            Triangle pab{point{(float)x,(float)y},point{p1.x,p1.y},point{p2.x,p2.y}};
            Triangle pbc{point{(float)x,(float)y},point{p2.x,p2.y},point{p3.x,p3.y}};
            Triangle pca{point{(float)x,(float)y},point{p3.x,p3.y},point{p1.x,p1.y}};
            float alpha=signedArea(pbc)/totalSignedArea;
            float beta=signedArea(pca)/totalSignedArea;
            float gamma=signedArea(pab)/totalSignedArea;
            float z=alpha*z1+beta*z2+gamma*z3;
            if(z_buffer[round(x)][round(y)]<z){
                if(l1(p3.x,p3.y,triangle2d)*l1(x,y,triangle2d)<epsilon && l2(p1.x,p1.y,triangle2d)*l2(x,y,triangle2d)<epsilon && l3(p2.x,p2.y,triangle2d)*l3(x,y,triangle2d)<epsilon) return;
                else if(l1(p3.x,p3.y,triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1.x,p1.y,triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2.x,p2.y,triangle2d)*l3(x,y,triangle2d)>=0){
                    z_buffer[round(x)][round(y)]=z;
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}

void TriangleRasterization::vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,
    TGAColor color,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height){
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
    float x_min=round(min(min(p1[0],p2[0]),p3[0]));
    float x_max=round(max(max(p1[0],p2[0]),p3[0]));
    float y_min=round(min(min(p1[1],p2[1]),p3[1]));
    float y_max=round(max(max(p1[1],p2[1]),p3[1]));
    float z1=p1[2];
    float z2=p2[2];
    float z3=p3[2];
    float totalSignedArea=signedArea(triangle2d);
    if(totalSignedArea<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        if(x<0 || x>width) continue;
        for(int y=y_min;y<=y_max;y++){
            if(y<0 || y>height) continue;
            Triangle pab{point{(float)x,(float)y},point{p1[0],p1[1]},point{p2[0],p2[1]}};
            Triangle pbc{point{(float)x,(float)y},point{p2[0],p2[1]},point{p3[0],p3[1]}};
            Triangle pca{point{(float)x,(float)y},point{p3[0],p3[1]},point{p1[0],p1[1]}};
            float alpha=signedArea(pbc)/totalSignedArea;
            float beta=signedArea(pca)/totalSignedArea;
            float gamma=signedArea(pab)/totalSignedArea;
            float z=alpha*z1+beta*z2+gamma*z3;
            if(z_buffer[round(x)][round(y)]<z){
                if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)<epsilon && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)<epsilon && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)<epsilon) return;
                else if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)>=0){
                    z_buffer[round(x)][round(y)]=z;
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}

void TriangleRasterization::z_buffer_grayscale_triangle_rasterization(Triangle3d triangle,
    std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer){
    point3d p1=triangle.p1;
    point3d p2=triangle.p2;
    point3d p3=triangle.p3;
    Triangle triangle2d{point{p1.x,p1.y},point{p2.x,p2.y},point{p3.x,p3.y}};
    float x_min=round(min(min(p1.x,p2.x),p3.x));
    float x_max=round(max(max(p1.x,p2.x),p3.x));
    float y_min=round(min(min(p1.y,p2.y),p3.y));
    float y_max=round(max(max(p1.y,p2.y),p3.y));
    float z1=p1.z;
    float z2=p2.z;
    float z3=p3.z;
    float totalSignedArea=signedArea(triangle2d);
    if(abs(totalSignedArea)<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        for(int y=y_min;y<=y_max;y++){
            Triangle pab{point{(float)x,(float)y},point{p1.x,p1.y},point{p2.x,p2.y}};
            Triangle pbc{point{(float)x,(float)y},point{p2.x,p2.y},point{p3.x,p3.y}};
            Triangle pca{point{(float)x,(float)y},point{p3.x,p3.y},point{p1.x,p1.y}};
            float alpha=signedArea(pbc)/totalSignedArea;
            float beta=signedArea(pca)/totalSignedArea;
            float gamma=signedArea(pab)/totalSignedArea;
            float z=alpha*z1+beta*z2+gamma*z3;
            if(z_buffer[round(x)][round(y)]<z){
                if(l1(p3.x,p3.y,triangle2d)*l1(x,y,triangle2d)<epsilon && l2(p1.x,p1.y,triangle2d)*l2(x,y,triangle2d)<epsilon && l3(p2.x,p2.y,triangle2d)*l3(x,y,triangle2d)<epsilon) return;
                else if(l1(p3.x,p3.y,triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1.x,p1.y,triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2.x,p2.y,triangle2d)*l3(x,y,triangle2d)>=0){
                    z_buffer[round(x)][round(y)]=z;
                    TGAColor color={(uint8_t)z,(uint8_t)z,(uint8_t)z,255};
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}

void TriangleRasterization::vec_z_buffer_grayscale_triangle_rasterization(VecTriangle3d triangle,
    std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height){
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
    float x_min=round(min(min(p1[0],p2[0]),p3[0]));
    float x_max=round(max(max(p1[0],p2[0]),p3[0]));
    float y_min=round(min(min(p1[1],p2[1]),p3[1]));
    float y_max=round(max(max(p1[1],p2[1]),p3[1]));
    float z1=p1[2];
    float z2=p2[2];
    float z3=p3[2];
    float totalSignedArea=signedArea(triangle2d);
    if(abs(totalSignedArea)<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        if(x<=-0.5 || x>=width-0.5){
            // cout<<"hello:"<<x<<endl;
            continue;
        }
        for(int y=y_min;y<=y_max;y++){
            if(y<=-0.5 || y>=height-0.5){
                // cout<<"hello1:"<<x<<","<<y<<endl;
                continue;
            }
            Triangle pab{point{(float)x,(float)y},point{p1[0],p1[1]},point{p2[0],p2[1]}};
            Triangle pbc{point{(float)x,(float)y},point{p2[0],p2[1]},point{p3[0],p3[1]}};
            Triangle pca{point{(float)x,(float)y},point{p3[0],p3[1]},point{p1[0],p1[1]}};
            float alpha=signedArea(pbc)/totalSignedArea;
            float beta=signedArea(pca)/totalSignedArea;
            float gamma=signedArea(pab)/totalSignedArea;
            float z=alpha*z1+beta*z2+gamma*z3;
            if(z_buffer[round(x)][round(y)]<z){
                if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)<epsilon && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)<epsilon && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)<epsilon) return;
                else if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)>=0){
                    z_buffer[round(x)][round(y)]=z;
                    TGAColor color={(uint8_t)z,(uint8_t)z,(uint8_t)z,255};
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}

void TriangleRasterization::vec_z_buffer_single_color_triangle_rasterization(VecTriangle3d triangle,
    std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,TGAColor color){
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
    float x_min=round(min(min(p1[0],p2[0]),p3[0]));
    float x_max=round(max(max(p1[0],p2[0]),p3[0]));
    float y_min=round(min(min(p1[1],p2[1]),p3[1]));
    float y_max=round(max(max(p1[1],p2[1]),p3[1]));
    float z1=p1[2];
    float z2=p2[2];
    float z3=p3[2];
    float totalSignedArea=signedArea(triangle2d);
    if(abs(totalSignedArea)<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        if(x<=-0.5 || x>=width-0.5){
            // cout<<"hello:"<<x<<endl;
            continue;
        }
        for(int y=y_min;y<=y_max;y++){
            if(y<=-0.5 || y>=height-0.5){
                // cout<<"hello1:"<<x<<","<<y<<endl;
                continue;
            }
            Triangle pab{point{(float)x,(float)y},point{p1[0],p1[1]},point{p2[0],p2[1]}};
            Triangle pbc{point{(float)x,(float)y},point{p2[0],p2[1]},point{p3[0],p3[1]}};
            Triangle pca{point{(float)x,(float)y},point{p3[0],p3[1]},point{p1[0],p1[1]}};
            float alpha=signedArea(pbc)/totalSignedArea;
            float beta=signedArea(pca)/totalSignedArea;
            float gamma=signedArea(pab)/totalSignedArea;
            float z=alpha*z1+beta*z2+gamma*z3;
            if(z_buffer[round(x)][round(y)]<z){
                if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)<epsilon && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)<epsilon && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)<epsilon) return;
                else if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)>=0){
                    z_buffer[round(x)][round(y)]=z;
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}

void TriangleRasterization::per_pixel_phong_reflection_model_vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,VecTriangle3d initialTriangle,
    std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,
    int height,PhongReflectionModel::PhongReflectionModelParams reflectionParams,Normals normals){
    float alpha=reflectionParams.alpha;
    float beta=reflectionParams.beta;
    float gamma=reflectionParams.gamma;
    vec3 lightSourceVec=reflectionParams.lightSourceVec;
    vec3 camera=reflectionParams.camera;
    vec3 normal1=normals.normal1;
    vec3 normal2=normals.normal2;
    vec3 normal3=normals.normal3;
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
    float x_min=round(min(min(p1[0],p2[0]),p3[0]));
    float x_max=round(max(max(p1[0],p2[0]),p3[0]));
    float y_min=round(min(min(p1[1],p2[1]),p3[1]));
    float y_max=round(max(max(p1[1],p2[1]),p3[1]));
    float z1=p1[2];
    float z2=p2[2];
    float z3=p3[2];
    float totalSignedArea=signedArea(triangle2d);
    if(abs(totalSignedArea)<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        if(x<=-0.5 || x>=width-0.5){
            // cout<<"hello:"<<x<<endl;
            continue;
        }
        for(int y=y_min;y<=y_max;y++){
            if(y<=-0.5 || y>=height-0.5){
                // cout<<"hello1:"<<x<<","<<y<<endl;
                continue;
            }
            VecTriangle3d pbc{vec3({(float)x,(float)y,0}),p2,p3};
            VecTriangle3d pca{vec3({(float)x,(float)y,0}),p3,p1};
            VecTriangle3d pab{vec3({(float)x,(float)y,0}),p1,p2};
            float alphaPointTriangle=signedArea(pbc)/totalSignedArea;
            float betaPointTriangle=signedArea(pca)/totalSignedArea;
            float gammaPointTriangle=signedArea(pab)/totalSignedArea;
            float z=alphaPointTriangle*z1+betaPointTriangle*z2+gammaPointTriangle*z3;
            vec3 normal=normal1*alphaPointTriangle+normal2*betaPointTriangle+normal3*gammaPointTriangle;
            if(z_buffer[round(x)][round(y)]<z){
                if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)<epsilon && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)<epsilon && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)<epsilon) return;
                else if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)>=0){
                    vec3 pixelPoint=initialTriangle.p1*alphaPointTriangle+initialTriangle.p2*betaPointTriangle+initialTriangle.p3*gammaPointTriangle;
                    float illumination=PhongReflectionModel::perPixelPhongReflectionCalculator(alpha,beta,gamma,lightSourceVec,camera,normal,pixelPoint);
                    float scaledIllumination=illumination*255;
                    TGAColor color={(uint8_t)scaledIllumination,(uint8_t)scaledIllumination,(uint8_t)scaledIllumination,255};
                    z_buffer[round(x)][round(y)]=z;
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}

void TriangleRasterization::per_pixel_phong_reflection_model_normals_mapping_vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,VecTriangle3d initialTriangle,std::vector<std::vector<float>>& z_buffer,
    TGAImage& framebuffer,int width,int height,PhongReflectionModel::PhongReflectionModelParams reflectionParams,TextureCoOrdinatesTraingle textureCoOrdinatesTraingle,
    TGAImage& normalsImg){
    float alpha=reflectionParams.alpha;
    float beta=reflectionParams.beta;
    float gamma=reflectionParams.gamma;
    vec3 lightSourceVec=reflectionParams.lightSourceVec;
    vec3 camera=reflectionParams.camera;
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
    vec3 np1=textureCoOrdinatesTraingle.tp1;
    vec3 np2=textureCoOrdinatesTraingle.tp2;
    vec3 np3=textureCoOrdinatesTraingle.tp3;
    float x_min=round(min(min(p1[0],p2[0]),p3[0]));
    float x_max=round(max(max(p1[0],p2[0]),p3[0]));
    float y_min=round(min(min(p1[1],p2[1]),p3[1]));
    float y_max=round(max(max(p1[1],p2[1]),p3[1]));
    float z1=p1[2];
    float z2=p2[2];
    float z3=p3[2];
    float totalSignedArea=signedArea(triangle2d);
    if(abs(totalSignedArea)<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        if(x<=-0.5 || x>=width-0.5){
            // cout<<"hello:"<<x<<endl;
            continue;
        }
        for(int y=y_min;y<=y_max;y++){
            if(y<=-0.5 || y>=height-0.5){
                // cout<<"hello1:"<<x<<","<<y<<endl;
                continue;
            }
            VecTriangle3d pbc{vec3({(float)x,(float)y,0}),p2,p3};
            VecTriangle3d pca{vec3({(float)x,(float)y,0}),p3,p1};
            VecTriangle3d pab{vec3({(float)x,(float)y,0}),p1,p2};
            float alphaPointTriangle=signedArea(pbc)/totalSignedArea;
            float betaPointTriangle=signedArea(pca)/totalSignedArea;
            float gammaPointTriangle=signedArea(pab)/totalSignedArea;
            float z=alphaPointTriangle*z1+betaPointTriangle*z2+gammaPointTriangle*z3;
            vec3 textureCoOrdinates=np1*alphaPointTriangle+np2*betaPointTriangle+np3*gammaPointTriangle;
            TGAColor normalClr=normalsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            vec3 normalNonUnit=vec3({(float)normalClr[2],(float)normalClr[1],(float)normalClr[0]})*2/255-1;
            vec3 normal;
            if(normalNonUnit.modulus()!=0) normal=normalNonUnit/normalNonUnit.modulus();
            else normal=vec3({0,0,0});
            if(z_buffer[round(x)][round(y)]<z){
                if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)<epsilon && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)<epsilon && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)<epsilon) return;
                else if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)>=0){
                    vec3 pixelPoint=initialTriangle.p1*alphaPointTriangle+initialTriangle.p2*betaPointTriangle+initialTriangle.p3*gammaPointTriangle;
                    float illumination=PhongReflectionModel::perPixelPhongReflectionCalculator(alpha,beta,gamma,lightSourceVec,camera,normal,pixelPoint);
                    float scaledIllumination=illumination*255;
                    TGAColor color={(uint8_t)scaledIllumination,(uint8_t)scaledIllumination,(uint8_t)scaledIllumination,255};
                    z_buffer[round(x)][round(y)]=z;
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}

void TriangleRasterization::per_pixel_phong_reflection_model_all_3mappings_vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,VecTriangle3d initialTriangle,
    std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,PhongReflectionModel::PhongReflectionModelParams reflectionParams,
    TextureCoOrdinatesTraingle textureCoOrdinatesTraingle,TGAImage& normalsImg,TGAImage& colorsImg,TGAImage& specularsImg){
    float alpha=reflectionParams.alpha;
    float beta=reflectionParams.beta;
    vec3 lightSourceVec=reflectionParams.lightSourceVec;
    vec3 camera=reflectionParams.camera;
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
    vec3 tp1=textureCoOrdinatesTraingle.tp1;
    vec3 tp2=textureCoOrdinatesTraingle.tp2;
    vec3 tp3=textureCoOrdinatesTraingle.tp3;
    float x_min=round(min(min(p1[0],p2[0]),p3[0]));
    float x_max=round(max(max(p1[0],p2[0]),p3[0]));
    float y_min=round(min(min(p1[1],p2[1]),p3[1]));
    float y_max=round(max(max(p1[1],p2[1]),p3[1]));
    float z1=p1[2];
    float z2=p2[2];
    float z3=p3[2];
    float totalSignedArea=signedArea(triangle2d);
    if(abs(totalSignedArea)<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        if(x<=-0.5 || x>=width-0.5){
            // cout<<"hello:"<<x<<endl;
            continue;
        }
        for(int y=y_min;y<=y_max;y++){
            if(y<=-0.5 || y>=height-0.5){
                // cout<<"hello1:"<<x<<","<<y<<endl;
                continue;
            }
            VecTriangle3d pbc{vec3({(float)x,(float)y,0}),p2,p3};
            VecTriangle3d pca{vec3({(float)x,(float)y,0}),p3,p1};
            VecTriangle3d pab{vec3({(float)x,(float)y,0}),p1,p2};
            float alphaPointTriangle=signedArea(pbc)/totalSignedArea;
            float betaPointTriangle=signedArea(pca)/totalSignedArea;
            float gammaPointTriangle=signedArea(pab)/totalSignedArea;
            float z=alphaPointTriangle*z1+betaPointTriangle*z2+gammaPointTriangle*z3;
            vec3 textureCoOrdinates=tp1*alphaPointTriangle+tp2*betaPointTriangle+tp3*gammaPointTriangle;
            TGAColor normalClr=normalsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            vec3 normalNonUnit=vec3({(float)normalClr.bgra[2],(float)normalClr.bgra[1],(float)normalClr.bgra[0]})*2/255-1;
            vec3 normal;
            if(normalNonUnit.modulus()!=0) normal=normalNonUnit/normalNonUnit.modulus();
            else normal=vec3({0,0,0});
            TGAColor initialColor=colorsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            TGAColor specularsClr=specularsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            float specularTerm=(float)specularsClr.bgra[0]/255;
            if(z_buffer[round(x)][round(y)]<z){
                if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)>=0){
                    vec3 pixelPoint=initialTriangle.p1*alphaPointTriangle+initialTriangle.p2*betaPointTriangle+initialTriangle.p3*gammaPointTriangle;
                    float illumination=PhongReflectionModel::perPixelPhongReflectionCalculator(alpha,beta,lightSourceVec,camera,normal,pixelPoint,specularTerm);
                    TGAColor color={(uint8_t)(initialColor.bgra[0]*illumination),(uint8_t)(initialColor.bgra[1]*illumination),(uint8_t)(initialColor.bgra[2]*illumination),255};
                    z_buffer[round(x)][round(y)]=z;
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}

void TriangleRasterization::per_pixel_phong_reflection_model_tangent_space_vec_z_buffer_triangle_rasterization(VecTriangle3d triangle,
    VecTriangle3d initialTriangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,
    PhongReflectionModel::PhongReflectionModelParams reflectionParams,TextureCoOrdinatesTraingle textureCoOrdinatesTraingle,
    TGAImage& colorsImg,TGAImage& specularsImg,TGAImage& normalsTangentSpaceImg,mat<3,2> TB,
    bool isUdeterminantZero,Normals normals){
    float alpha=reflectionParams.alpha;
    float beta=reflectionParams.beta;
    vec3 lightSourceVec=reflectionParams.lightSourceVec;
    vec3 camera=reflectionParams.camera;
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
    vec3 tp1=textureCoOrdinatesTraingle.tp1;
    vec3 tp2=textureCoOrdinatesTraingle.tp2;
    vec3 tp3=textureCoOrdinatesTraingle.tp3;
    float x_min=round(min(min(p1[0],p2[0]),p3[0]));
    float x_max=round(max(max(p1[0],p2[0]),p3[0]));
    float y_min=round(min(min(p1[1],p2[1]),p3[1]));
    float y_max=round(max(max(p1[1],p2[1]),p3[1]));
    float z1=p1[2];
    float z2=p2[2];
    float z3=p3[2];
    float totalSignedArea=signedArea(triangle2d);
    if(abs(totalSignedArea)<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        if(x<=-0.5 || x>=width-0.5){
            // cout<<"hello:"<<x<<endl;
            continue;
        }
        for(int y=y_min;y<=y_max;y++){
            if(y<=-0.5 || y>=height-0.5){
                // cout<<"hello1:"<<x<<","<<y<<endl;
                continue;
            }
            VecTriangle3d pbc{vec3({(float)x,(float)y,0}),p2,p3};
            VecTriangle3d pca{vec3({(float)x,(float)y,0}),p3,p1};
            VecTriangle3d pab{vec3({(float)x,(float)y,0}),p1,p2};
            float alphaPointTriangle=signedArea(pbc)/totalSignedArea;
            float betaPointTriangle=signedArea(pca)/totalSignedArea;
            float gammaPointTriangle=signedArea(pab)/totalSignedArea;
            float z=alphaPointTriangle*z1+betaPointTriangle*z2+gammaPointTriangle*z3;
            vec3 textureCoOrdinates=tp1*alphaPointTriangle+tp2*betaPointTriangle+tp3*gammaPointTriangle;
            vec3 normal=normals.normal1*alphaPointTriangle+normals.normal2*betaPointTriangle+normals.normal3*gammaPointTriangle;
            if(normal.modulus()!=0) normal=normal/normal.modulus();
            else normal=vec3({0,0,0});
            TGAColor initialColor=colorsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            TGAColor specularsClr=specularsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            TGAColor normalTangentSpaceClr=normalsTangentSpaceImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            vec3 normalTangentSpaceNonUnit=vec3({(float)normalTangentSpaceClr.bgra[2],(float)normalTangentSpaceClr.bgra[1],(float)normalTangentSpaceClr.bgra[0]})*2/255-1;
            vec3 normalTangentSpace;
            if(normalTangentSpaceNonUnit.modulus()!=0) normalTangentSpace=normalTangentSpaceNonUnit/normalTangentSpaceNonUnit.modulus();
            else normalTangentSpace=vec3({0,0,0});
            float specularTerm=(float)specularsClr.bgra[0]/255;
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
            if(z_buffer[round(x)][round(y)]<z){
                if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)>=0){
                    vec3 actualNormal;
                    if(isUdeterminantZero) actualNormal=normal;
                    else actualNormal=TBN*normalTangentSpace;
                    vec3 pixelPoint=initialTriangle.p1*alphaPointTriangle+initialTriangle.p2*betaPointTriangle+initialTriangle.p3*gammaPointTriangle;
                    float illumination=PhongReflectionModel::perPixelPhongReflectionCalculator(alpha,beta,lightSourceVec,camera,actualNormal,pixelPoint,specularTerm);
                    TGAColor color={(uint8_t)(initialColor.bgra[0]*illumination),(uint8_t)(initialColor.bgra[1]*illumination),(uint8_t)(initialColor.bgra[2]*illumination),255};
                    z_buffer[round(x)][round(y)]=z;
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}

void TriangleRasterization::per_pixel_phong_reflection_model_tangent_space_shadow_mapping_vec_z_buffer_triangle_rasterization(VecTriangle3d& triangle,
    VecTriangle3d& initialTriangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,
    PhongReflectionModel::PhongReflectionModelParams reflectionParams,TextureCoOrdinatesTraingle& textureCoOrdinatesTraingle,
    TGAImage& colorsImg,TGAImage& specularsImg,TGAImage& normalsTangentSpaceImg,mat<3,2> TB,bool isUdeterminantZero,
    Normals& normals,std::vector<std::vector<float>>& lightZBuffer,float shadowZBufferBias,mat<4,4>& cameraToGlobalMatrix,
    mat<4,4>& globalToLightMatrix){
    float alpha=reflectionParams.alpha;
    float beta=reflectionParams.beta;
    vec3 lightSourceVec=reflectionParams.lightSourceVec;
    vec3 camera=reflectionParams.camera;
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
    vec3 tp1=textureCoOrdinatesTraingle.tp1;
    vec3 tp2=textureCoOrdinatesTraingle.tp2;
    vec3 tp3=textureCoOrdinatesTraingle.tp3;
    float x_min=round(min(min(p1[0],p2[0]),p3[0]));
    float x_max=round(max(max(p1[0],p2[0]),p3[0]));
    float y_min=round(min(min(p1[1],p2[1]),p3[1]));
    float y_max=round(max(max(p1[1],p2[1]),p3[1]));
    float z1=p1[2];
    float z2=p2[2];
    float z3=p3[2];
    float totalSignedArea=signedArea(triangle2d);
    float shadow=1;
    if(abs(totalSignedArea)<epsilon) return;

    for(int x=x_min;x<=x_max;x++){
        if(x<=-0.5 || x>=width-0.5){
            // cout<<"hello:"<<x<<endl;
            continue;
        }
        for(int y=y_min;y<=y_max;y++){
            if(y<=-0.5 || y>=height-0.5){
                // cout<<"hello1:"<<x<<","<<y<<endl;
                continue;
            }
            VecTriangle3d pbc{vec3({(float)x,(float)y,0}),p2,p3};
            VecTriangle3d pca{vec3({(float)x,(float)y,0}),p3,p1};
            VecTriangle3d pab{vec3({(float)x,(float)y,0}),p1,p2};
            float alphaPointTriangle=signedArea(pbc)/totalSignedArea;
            float betaPointTriangle=signedArea(pca)/totalSignedArea;
            float gammaPointTriangle=signedArea(pab)/totalSignedArea;
            float z=alphaPointTriangle*z1+betaPointTriangle*z2+gammaPointTriangle*z3;
            vec3 textureCoOrdinates=tp1*alphaPointTriangle+tp2*betaPointTriangle+tp3*gammaPointTriangle;
            vec3 normal=normals.normal1*alphaPointTriangle+normals.normal2*betaPointTriangle+normals.normal3*gammaPointTriangle;
            if(normal.modulus()!=0) normal=normal/normal.modulus();
            else normal=vec3({0,0,0});
            TGAColor initialColor=colorsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            TGAColor specularsClr=specularsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            TGAColor normalTangentSpaceClr=normalsTangentSpaceImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            vec3 normalTangentSpaceNonUnit=vec3({(float)normalTangentSpaceClr.bgra[2],(float)normalTangentSpaceClr.bgra[1],(float)normalTangentSpaceClr.bgra[0]})*2/255-1;
            vec3 normalTangentSpace;
            if(normalTangentSpaceNonUnit.modulus()!=0) normalTangentSpace=normalTangentSpaceNonUnit/normalTangentSpaceNonUnit.modulus();
            else normalTangentSpace=vec3({0,0,0});
            float specularTerm=(float)specularsClr.bgra[0]/255;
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
            if(z_buffer[x][y]<z){
                if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)>=0){
                    vec3 actualNormal;
                    if(isUdeterminantZero) actualNormal=normal;
                    else actualNormal=TBN*normalTangentSpace;
                    vec3 pixelPoint=initialTriangle.p1*alphaPointTriangle+initialTriangle.p2*betaPointTriangle+initialTriangle.p3*gammaPointTriangle;
                    vec4 pointIntermediate1=cameraToGlobalMatrix*vec4({(float)x,(float)y,(float)z,1});
                    vec3 pointIntermediateActual=vec3({pointIntermediate1[0]/pointIntermediate1[3],pointIntermediate1[1]/pointIntermediate1[3],pointIntermediate1[2]/pointIntermediate1[3]});
                    vec4 pointIntermediate2=vec4({pointIntermediateActual[0],pointIntermediateActual[1],pointIntermediateActual[2],1});
                    vec4 pointPenultimate=globalToLightMatrix*pointIntermediate2;
                    vec3 pointFinal=vec3({pointPenultimate[0]/pointPenultimate[3],pointPenultimate[1]/pointPenultimate[3],pointPenultimate[2]/pointPenultimate[3]});
                    float xFinal=pointFinal[0];
                    float yFinal=pointFinal[1];
                    float zFinal=pointFinal[2];
                    if(lightZBuffer[round(xFinal)][round(yFinal)]>zFinal+shadowZBufferBias) shadow=0;
                    else shadow=1;
                    float illumination=PhongReflectionModel::perPixelPhongReflectionCalculator(alpha,beta,shadow,lightSourceVec,camera,actualNormal,pixelPoint,specularTerm);
                    TGAColor color={(uint8_t)(initialColor.bgra[0]*illumination),(uint8_t)(initialColor.bgra[1]*illumination),(uint8_t)(initialColor.bgra[2]*illumination),255};
                    z_buffer[round(x)][round(y)]=z;
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}


void TriangleRasterization::ambient_occlusion_display_triangle_rasterization(VecTriangle3d& triangle,
    VecTriangle3d& initialTriangle,std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,
    PhongReflectionModel::PhongReflectionModelParams reflectionParams,TextureCoOrdinatesTraingle& textureCoOrdinatesTraingle,
    TGAImage& normalsTangentSpaceImg,mat<3,2> TB,bool isUdeterminantZero,
    Normals& normals,mat<4,4>& cameraToGlobalMatrix,vector<vector<float>>& occulusions){
    float alpha=reflectionParams.alpha;
    float beta=reflectionParams.beta;
    vec3 lightSourceVec=reflectionParams.lightSourceVec;
    vec3 camera=reflectionParams.camera;
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
    vec3 tp1=textureCoOrdinatesTraingle.tp1;
    vec3 tp2=textureCoOrdinatesTraingle.tp2;
    vec3 tp3=textureCoOrdinatesTraingle.tp3;
    float x_min=round(min(min(p1[0],p2[0]),p3[0]));
    float x_max=round(max(max(p1[0],p2[0]),p3[0]));
    float y_min=round(min(min(p1[1],p2[1]),p3[1]));
    float y_max=round(max(max(p1[1],p2[1]),p3[1]));
    float z1=p1[2];
    float z2=p2[2];
    float z3=p3[2];
    float totalSignedArea=signedArea(triangle2d);
    float shadow=1;
    if(abs(totalSignedArea)<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        if(x<=-0.5 || x>=width-0.5){
            // cout<<"hello:"<<x<<endl;
            continue;
        }
        for(int y=y_min;y<=y_max;y++){
            if(y<=-0.5 || y>=height-0.5){
                // cout<<"hello1:"<<x<<","<<y<<endl;
                continue;
            }
            VecTriangle3d pbc{vec3({(float)x,(float)y,0}),p2,p3};
            VecTriangle3d pca{vec3({(float)x,(float)y,0}),p3,p1};
            VecTriangle3d pab{vec3({(float)x,(float)y,0}),p1,p2};
            float alphaPointTriangle=signedArea(pbc)/totalSignedArea;
            float betaPointTriangle=signedArea(pca)/totalSignedArea;
            float gammaPointTriangle=signedArea(pab)/totalSignedArea;
            float z=alphaPointTriangle*z1+betaPointTriangle*z2+gammaPointTriangle*z3;
            vec3 textureCoOrdinates=tp1*alphaPointTriangle+tp2*betaPointTriangle+tp3*gammaPointTriangle;
            vec3 normal=normals.normal1*alphaPointTriangle+normals.normal2*betaPointTriangle+normals.normal3*gammaPointTriangle;
            if(normal.modulus()!=0) normal=normal/normal.modulus();
            else normal=vec3({0,0,0});
            // TGAColor initialColor=colorsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            // TGAColor specularsClr=specularsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            TGAColor normalTangentSpaceClr=normalsTangentSpaceImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            vec3 normalTangentSpaceNonUnit=vec3({(float)normalTangentSpaceClr.bgra[2],(float)normalTangentSpaceClr.bgra[1],(float)normalTangentSpaceClr.bgra[0]})*2/255-1;
            vec3 normalTangentSpace;
            if(normalTangentSpaceNonUnit.modulus()!=0) normalTangentSpace=normalTangentSpaceNonUnit/normalTangentSpaceNonUnit.modulus();
            else normalTangentSpace=vec3({0,0,0});
            // float specularTerm=(float)specularsClr.bgra[0]/255;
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
            if(z_buffer[x][y]<z){
                if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)>=0){
                    vec3 actualNormal;
                    if(isUdeterminantZero) actualNormal=normal;
                    else actualNormal=TBN*normalTangentSpace;
                    vec3 pixelPoint=initialTriangle.p1*alphaPointTriangle+initialTriangle.p2*betaPointTriangle+initialTriangle.p3*gammaPointTriangle;
                    vec4 pointIntermediate1=cameraToGlobalMatrix*vec4({(float)x,(float)y,(float)z,1});
                    vec3 pointIntermediateActual=vec3({pointIntermediate1[0]/pointIntermediate1[3],pointIntermediate1[1]/pointIntermediate1[3],pointIntermediate1[2]/pointIntermediate1[3]});
                    // vec4 pointIntermediate2=vec4({pointIntermediateActual[0],pointIntermediateActual[1],pointIntermediateActual[2],1});
                    // vec4 pointPenultimate=globalToLightMatrix*pointIntermediate2;
                    // vec3 pointFinal=vec3({pointPenultimate[0]/pointPenultimate[3],pointPenultimate[1]/pointPenultimate[3],pointPenultimate[2]/pointPenultimate[3]});
                    // float xFinal=pointFinal[0];
                    // float yFinal=pointFinal[1];
                    // float zFinal=pointFinal[2];
                    float shadow=occulusions[x][y];
                    // float illumination=PhongReflectionModel::perPixelPhongReflectionCalculator(alpha,beta,shadow,lightSourceVec,camera,actualNormal,pixelPoint,specularTerm);
                    TGAColor color={(uint8_t)(shadow*255),(uint8_t)(shadow*255),(uint8_t)(shadow*255),255};
                    z_buffer[round(x)][round(y)]=z;
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}

void TriangleRasterization::ambient_occlusion_with_normals_triangle_rasterization(VecTriangle3d& triangle,VecTriangle3d& initialTriangle,
    std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,
    PhongReflectionModel::PhongReflectionModelParams& reflectionParams,TextureCoOrdinatesTraingle& textureCoOrdinatesTraingle
    ,TGAImage& specularImg,mat<4,4>& cameraToGlobalMatrix,std::vector<std::vector<std::vector<float>>>& occulusions,
    vector<vector<vec3>>& actualNormals,vector<vec3>& lightSourceLocations){
    float alpha=reflectionParams.alpha;
    float beta=reflectionParams.beta;
    vec3 lightSourceVec=reflectionParams.lightSourceVec;
    vec3 camera=reflectionParams.camera;
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
    vec3 tp1=textureCoOrdinatesTraingle.tp1;
    vec3 tp2=textureCoOrdinatesTraingle.tp2;
    vec3 tp3=textureCoOrdinatesTraingle.tp3;
    float x_min=round(min(min(p1[0],p2[0]),p3[0]));
    float x_max=round(max(max(p1[0],p2[0]),p3[0]));
    float y_min=round(min(min(p1[1],p2[1]),p3[1]));
    float y_max=round(max(max(p1[1],p2[1]),p3[1]));
    float z1=p1[2];
    float z2=p2[2];
    float z3=p3[2];
    float totalSignedArea=signedArea(triangle2d);
    if(abs(totalSignedArea)<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        if(x<=-0.5 || x>=width-0.5){
            // cout<<"hello:"<<x<<endl;
            continue;
        }
        for(int y=y_min;y<=y_max;y++){
            if(y<=-0.5 || y>=height-0.5){
                // cout<<"hello1:"<<x<<","<<y<<endl;
                continue;
            }
            VecTriangle3d pbc{vec3({(float)x,(float)y,0}),p2,p3};
            VecTriangle3d pca{vec3({(float)x,(float)y,0}),p3,p1};
            VecTriangle3d pab{vec3({(float)x,(float)y,0}),p1,p2};
            float alphaPointTriangle=signedArea(pbc)/totalSignedArea;
            float betaPointTriangle=signedArea(pca)/totalSignedArea;
            float gammaPointTriangle=signedArea(pab)/totalSignedArea;
            float z=alphaPointTriangle*z1+betaPointTriangle*z2+gammaPointTriangle*z3;
            vec3 textureCoOrdinates=tp1*alphaPointTriangle+tp2*betaPointTriangle+tp3*gammaPointTriangle;
            // vec3 normal=normals.normal1*alphaPointTriangle+normals.normal2*betaPointTriangle+normals.normal3*gammaPointTriangle;
            // if(normal.modulus()!=0) normal=normal/normal.modulus();
            // else normal=vec3({0,0,0});
            // TGAColor initialColor=colorsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            TGAColor specularsClr=specularImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            // TGAColor normalTangentSpaceClr=normalsTangentSpaceImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            // vec3 normalTangentSpaceNonUnit=vec3({(float)normalTangentSpaceClr.bgra[2],(float)normalTangentSpaceClr.bgra[1],(float)normalTangentSpaceClr.bgra[0]})*2/255-1;
            // vec3 normalTangentSpace;
            // if(normalTangentSpaceNonUnit.modulus()!=0) normalTangentSpace=normalTangentSpaceNonUnit/normalTangentSpaceNonUnit.modulus();
            // else normalTangentSpace=vec3({0,0,0});
            float specularTerm=(float)specularsClr.bgra[0]/255;
            // vec3 B=vec3({TB[0][1],TB[1][1],TB[2][1]});
            // if(B.modulus()!=0) B=B/B.modulus();
            // else B=vec3({0,0,0});
            // B=B-normal*(B.dotProduct(normal));
            // if(B.modulus()!=0) B=B/B.modulus();
            // else B=vec3({0,0,0});
            // vec3 T=B.vectorProduct(normal);
            // if(T.modulus()!=0) T=T/T.modulus();
            // else T=vec3({0,0,0});
            // mat<3,3> TBN=mat<3,3>({{T[0],B[0],normal[0]},{T[1],B[1],normal[1]},{T[2],B[2],normal[2]}});
            if(z_buffer[x][y]<z){
                if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)>=0){
                    vec3 actualNormal=actualNormals[x][y];
                    // if(isUdeterminantZero) actualNormal=normal;
                    // else actualNormal=TBN*normalTangentSpace;
                    vec3 pixelPoint=initialTriangle.p1*alphaPointTriangle+initialTriangle.p2*betaPointTriangle+initialTriangle.p3*gammaPointTriangle;
                    vec4 pointIntermediate1=cameraToGlobalMatrix*vec4({(float)x,(float)y,(float)z,1});
                    vec3 pointIntermediateActual=vec3({pointIntermediate1[0]/pointIntermediate1[3],pointIntermediate1[1]/pointIntermediate1[3],pointIntermediate1[2]/pointIntermediate1[3]});
                    // vec4 pointIntermediate2=vec4({pointIntermediateActual[0],pointIntermediateActual[1],pointIntermediateActual[2],1});
                    // vec4 pointPenultimate=globalToLightMatrix*pointIntermediate2;
                    // vec3 pointFinal=vec3({pointPenultimate[0]/pointPenultimate[3],pointPenultimate[1]/pointPenultimate[3],pointPenultimate[2]/pointPenultimate[3]});
                    // float xFinal=pointFinal[0];
                    // float yFinal=pointFinal[1];
                    // float zFinal=pointFinal[2];
                    float illumination=0;
                    for(int i=0;i<lightSourceLocations.size();i++){
                        vec3 lightSourceLocation1=lightSourceLocations[i];
                        float shadow=occulusions[x][y][i];
                        illumination+=PhongReflectionModel::perPixelPhongReflectionCalculator(alpha,beta,shadow,lightSourceLocation1,camera,actualNormal,pixelPoint,specularTerm);
                    }
                    illumination=illumination/(float)lightSourceLocations.size();
                    // illumination=clamp(illumination*2,0.0f,1.0f);
                    TGAColor color={(uint8_t)(illumination*255),(uint8_t)(illumination*255),(uint8_t)(illumination*255),255};
                    z_buffer[round(x)][round(y)]=z;
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}


void TriangleRasterization::SSAO_triangle_rasterization(VecTriangle3d& triangle,VecTriangle3d& initialTriangle,
    std::vector<std::vector<float>>& z_buffer,TGAImage& framebuffer,int width,int height,
    PhongReflectionModel::PhongReflectionModelParams& reflectionParams,TextureCoOrdinatesTraingle& textureCoOrdinatesTraingle
    ,TGAImage& specularImg,mat<4,4>& cameraToGlobalMatrix,std::vector<std::vector<float>>& occulusions,
    vector<vector<vec3>>& actualNormals){
    float alpha=reflectionParams.alpha;
    float beta=reflectionParams.beta;
    vec3 lightSourceVec=reflectionParams.lightSourceVec;
    vec3 camera=reflectionParams.camera;
    vec3 p1=triangle.p1;
    vec3 p2=triangle.p2;
    vec3 p3=triangle.p3;
    Triangle triangle2d{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
    vec3 tp1=textureCoOrdinatesTraingle.tp1;
    vec3 tp2=textureCoOrdinatesTraingle.tp2;
    vec3 tp3=textureCoOrdinatesTraingle.tp3;
    float x_min=round(min(min(p1[0],p2[0]),p3[0]));
    float x_max=round(max(max(p1[0],p2[0]),p3[0]));
    float y_min=round(min(min(p1[1],p2[1]),p3[1]));
    float y_max=round(max(max(p1[1],p2[1]),p3[1]));
    float z1=p1[2];
    float z2=p2[2];
    float z3=p3[2];
    float totalSignedArea=signedArea(triangle2d);
    if(abs(totalSignedArea)<epsilon) return;
    for(int x=x_min;x<=x_max;x++){
        if(x<=-0.5 || x>=width-0.5){
            // cout<<"hello:"<<x<<endl;
            continue;
        }
        for(int y=y_min;y<=y_max;y++){
            if(y<=-0.5 || y>=height-0.5){
                // cout<<"hello1:"<<x<<","<<y<<endl;
                continue;
            }
            VecTriangle3d pbc{vec3({(float)x,(float)y,0}),p2,p3};
            VecTriangle3d pca{vec3({(float)x,(float)y,0}),p3,p1};
            VecTriangle3d pab{vec3({(float)x,(float)y,0}),p1,p2};
            float alphaPointTriangle=signedArea(pbc)/totalSignedArea;
            float betaPointTriangle=signedArea(pca)/totalSignedArea;
            float gammaPointTriangle=signedArea(pab)/totalSignedArea;
            float z=alphaPointTriangle*z1+betaPointTriangle*z2+gammaPointTriangle*z3;
            vec3 textureCoOrdinates=tp1*alphaPointTriangle+tp2*betaPointTriangle+tp3*gammaPointTriangle;
            // vec3 normal=normals.normal1*alphaPointTriangle+normals.normal2*betaPointTriangle+normals.normal3*gammaPointTriangle;
            // if(normal.modulus()!=0) normal=normal/normal.modulus();
            // else normal=vec3({0,0,0});
            // TGAColor initialColor=colorsImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            TGAColor specularsClr=specularImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            // TGAColor normalTangentSpaceClr=normalsTangentSpaceImg.get((int)textureCoOrdinates[0],(int)textureCoOrdinates[1]);
            // vec3 normalTangentSpaceNonUnit=vec3({(float)normalTangentSpaceClr.bgra[2],(float)normalTangentSpaceClr.bgra[1],(float)normalTangentSpaceClr.bgra[0]})*2/255-1;
            // vec3 normalTangentSpace;
            // if(normalTangentSpaceNonUnit.modulus()!=0) normalTangentSpace=normalTangentSpaceNonUnit/normalTangentSpaceNonUnit.modulus();
            // else normalTangentSpace=vec3({0,0,0});
            float specularTerm=(float)specularsClr.bgra[0]/255;
            // vec3 B=vec3({TB[0][1],TB[1][1],TB[2][1]});
            // if(B.modulus()!=0) B=B/B.modulus();
            // else B=vec3({0,0,0});
            // B=B-normal*(B.dotProduct(normal));
            // if(B.modulus()!=0) B=B/B.modulus();
            // else B=vec3({0,0,0});
            // vec3 T=B.vectorProduct(normal);
            // if(T.modulus()!=0) T=T/T.modulus();
            // else T=vec3({0,0,0});
            // mat<3,3> TBN=mat<3,3>({{T[0],B[0],normal[0]},{T[1],B[1],normal[1]},{T[2],B[2],normal[2]}});
            if(z_buffer[x][y]<z){
                if(l1(p3[0],p3[1],triangle2d)*l1(x,y,triangle2d)>=0 && l2(p1[0],p1[1],triangle2d)*l2(x,y,triangle2d)>=0 && l3(p2[0],p2[1],triangle2d)*l3(x,y,triangle2d)>=0){
                    vec3 actualNormal=actualNormals[x][y];
                    // if(isUdeterminantZero) actualNormal=normal;
                    // else actualNormal=TBN*normalTangentSpace;
                    vec3 pixelPoint=initialTriangle.p1*alphaPointTriangle+initialTriangle.p2*betaPointTriangle+initialTriangle.p3*gammaPointTriangle;
                    vec4 pointIntermediate1=cameraToGlobalMatrix*vec4({(float)x,(float)y,(float)z,1});
                    vec3 pointIntermediateActual=vec3({pointIntermediate1[0]/pointIntermediate1[3],pointIntermediate1[1]/pointIntermediate1[3],pointIntermediate1[2]/pointIntermediate1[3]});
                    // vec4 pointIntermediate2=vec4({pointIntermediateActual[0],pointIntermediateActual[1],pointIntermediateActual[2],1});
                    // vec4 pointPenultimate=globalToLightMatrix*pointIntermediate2;
                    // vec3 pointFinal=vec3({pointPenultimate[0]/pointPenultimate[3],pointPenultimate[1]/pointPenultimate[3],pointPenultimate[2]/pointPenultimate[3]});
                    // float xFinal=pointFinal[0];
                    // float yFinal=pointFinal[1];
                    // float zFinal=pointFinal[2];
                    // float illumination=0;
                    float shadow=occulusions[x][y];
                    // illumination+=PhongReflectionModel::perPixelPhongReflectionCalculator(alpha,beta,shadow,lightSourceLocation1,camera,actualNormal,pixelPoint,specularTerm);
                    // illumination=clamp(illumination*2,0.0f,1.0f);
                    TGAColor color={(uint8_t)(shadow*255),(uint8_t)(shadow*255),(uint8_t)(shadow*255),255};
                    z_buffer[round(x)][round(y)]=z;
                    framebuffer.set(x,y,color);
                }
            }
        }
    }
}



pair<vector<point3d>,vector<TriangleVertexIndexes>> TriangleRasterization::parseObjFile(string filename,float width,float height){
    ifstream file(filename);
    string line;
    string xS,yS,zS;
    float x,y,z;
    float xScreen,yScreen,zScreen;
    string v1IndexS,v2IndexS,v3IndexS;
    int v1Index,v2Index,v3Index;
    vector<point3d> vertices;
    vector<TriangleVertexIndexes> triangleVertexIndexes;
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
            x=stof(xS);
            y=stof(yS);
            z=stof(zS);
            xScreen=(x+1)*(width-1)/2;
            yScreen=(y+1)*(height-1)/2;
            zScreen=(z+1)*(255-1)/2;
            vertices.push_back(point3d{xScreen,yScreen,zScreen});
            cout<<xScreen<<","<<yScreen<<","<<zScreen<<endl;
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
    return {vertices,triangleVertexIndexes};
}

std::pair<std::vector<vec3>,std::vector<TriangleVertexIndexes>> vecParseObjFileWithoutRescalingVertices(std::string filename,float width,float height){
    ifstream file(filename);
    string line;
    string xS,yS,zS;
    float x,y,z;
    float xScreen,yScreen,zScreen;
    string v1IndexS,v2IndexS,v3IndexS;
    int v1Index,v2Index,v3Index;
    vector<vec3> vertices;
    vector<TriangleVertexIndexes> triangleVertexIndexes;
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
            x=stof(xS);
            y=stof(yS);
            z=stof(zS);
            xScreen=(x+1)*(width-1)/2;
            yScreen=(y+1)*(height-1)/2;
            zScreen=(z+1)*(255-1)/2;
            vertices.push_back(vec3({xScreen,yScreen,zScreen}));
            cout<<xScreen<<","<<yScreen<<","<<zScreen<<endl;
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
    return {vertices,triangleVertexIndexes};
}



pair<vector<point3d>,vector<TriangleVertexIndexes>> TriangleRasterization::parseObjFileWithoutRescalingVertices(string filename,float width,float height){
    ifstream file(filename);
    string line;
    string xS,yS,zS;
    float x,y,z;
    string v1IndexS,v2IndexS,v3IndexS;
    int v1Index,v2Index,v3Index;
    vector<point3d> vertices;
    vector<TriangleVertexIndexes> triangleVertexIndexes;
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
            x=stof(xS);
            y=stof(yS);
            z=stof(zS);
            vertices.push_back(point3d{x,y,z});
            cout<<x<<","<<y<<","<<z<<endl;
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
    return {vertices,triangleVertexIndexes};
}


pair<vector<vec3>,vector<TriangleVertexIndexes>> TriangleRasterization::vecParseObjFileWithoutRescalingVertices(string filename,float width,float height){
    ifstream file(filename);
    string line;
    string xS,yS,zS;
    float x,y,z;
    string v1IndexS,v2IndexS,v3IndexS;
    int v1Index,v2Index,v3Index;
    vector<vec3> vertices;
    vector<TriangleVertexIndexes> triangleVertexIndexes;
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
            x=stof(xS);
            y=stof(yS);
            z=stof(zS);
            vertices.push_back(vec3({x,y,z}));
            cout<<x<<","<<y<<","<<z<<endl;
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
    return {vertices,triangleVertexIndexes};
}

Model TriangleRasterization::perPixelPhongReflectionModelvecParseObjFileWithoutRescalingVertices(string filename){
    ifstream file(filename);
    string line;
    string xS,yS,zS;
    float x,y,z;
    string v1IndexS,v2IndexS,v3IndexS,n1IndexS,n2IndexS,n3IndexS;
    int v1Index,v2Index,v3Index,n1Index,n2Index,n3Index;
    vector<vec3> vertices;
    vector<vec3> normals;
    vector<TriangleInfo> triangleInfo;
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
            x=stof(xS);
            y=stof(yS);
            z=stof(zS);
            vertices.push_back(vec3({x,y,z}));
            cout<<x<<","<<y<<","<<z<<endl;
        }
        else if(line[0]=='f'){
            int i=2;
            v1IndexS="";
            while(line[i]!='/'){
                v1IndexS+=line[i];
                i++;
            }
            i++;
            while(line[i]!='/') i++;
            i++;
            n1IndexS="";
            while(line[i]!=' '){
                n1IndexS+=line[i];
                i++;
            }
            i++;
            v2IndexS="";
            while(line[i]!='/'){
                v2IndexS+=line[i];
                i++;
            }
            i++;
            while(line[i]!='/') i++;
            i++;
            n2IndexS="";
            while(line[i]!=' '){
                n2IndexS+=line[i];
                i++;
            }
            i++;
            v3IndexS="";
            while(line[i]!='/'){
                v3IndexS+=line[i];
                i++;
            }
            i++;
            while(line[i]!='/') i++;
            i++;
            n3IndexS="";
            while(line[i]!=' '){
                n3IndexS+=line[i];
                i++;
            }
            cout<<"vIndexes:"<<v1IndexS<<","<<v2IndexS<<","<<v3IndexS<<"nIndexes:"<<n1IndexS<<","<<n2IndexS<<","<<n3IndexS<<endl;
            v1Index=stoi(v1IndexS);
            v2Index=stoi(v2IndexS);
            v3Index=stoi(v3IndexS);
            n1Index=stoi(n1IndexS);
            n2Index=stoi(n2IndexS);
            n3Index=stoi(n3IndexS);
            triangleInfo.push_back(TriangleInfo{v1Index,v2Index,v3Index,n1Index,n2Index,n3Index});
        }
        else if(line[0]=='v' && line[1]=='n'){
            int i=4;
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
            x=stof(xS);
            y=stof(yS);
            z=stof(zS);
            normals.push_back(vec3({x,y,z}));
            cout<<x<<","<<y<<","<<z<<endl;
        }
    }
    return {vertices,normals,triangleInfo};
}

ModelV2 TriangleRasterization::perPixelPhongReflectionModelWithNormalIndexesvecParseObjFileWithoutRescalingVertices(std::string filename){
    ifstream file(filename);
    string line;
    string xS,yS,zS;
    float x,y,z;
    string v1IndexS,v2IndexS,v3IndexS,n1IndexS,n2IndexS,n3IndexS,vt1IndexS,vt2IndexS,vt3IndexS;
    int v1Index,v2Index,v3Index,n1Index,n2Index,n3Index,vt1Index,vt2Index,vt3Index;
    vector<vec3> vertices;;
    vector<vec3> vnArr;
    vector<vec3> vtArr;
    vector<TriangleInfoV2> triangleInfo;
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
            x=stof(xS);
            y=stof(yS);
            z=stof(zS);
            vertices.push_back(vec3({x,y,z}));
            cout<<x<<","<<y<<","<<z<<endl;
        }
        else if(line[0]=='f'){
            int i=2;
            v1IndexS="";
            cout<<"line:"<<line<<endl;
            while(line[i]!='/'){
                v1IndexS+=line[i];
                i++;
            }
            i++;;
            vt1IndexS="";
            while(line[i]!='/'){
                vt1IndexS+=line[i];
                i++;
            }
            i++;
            n1IndexS="";
            while(line[i]!=' '){
                n1IndexS+=line[i];
                i++;
            }
            i++;
            v2IndexS="";
            while(line[i]!='/'){
                v2IndexS+=line[i];
                i++;
            }
            i++;
            vt2IndexS="";
            while(line[i]!='/'){
                vt2IndexS+=line[i];
                i++;
            }
            i++;
            n2IndexS="";
            while(line[i]!=' '){
                n2IndexS+=line[i];
                i++;
            }
            i++;
            v3IndexS="";
            while(line[i]!='/'){
                v3IndexS+=line[i];
                i++;
            }
            i++;
            vt3IndexS="";
            while(line[i]!='/'){
                vt3IndexS+=line[i];
                i++;
            }
            i++;
            n3IndexS="";
            while(line[i]!='\n'){
                n3IndexS+=line[i];
                i++;
            }
            cout<<"vIndexes:"<<v1IndexS<<","<<v2IndexS<<","<<v3IndexS<<"nIndexes:"<<n1IndexS<<","<<n2IndexS<<","<<n3IndexS<<"vtIndexes:"<<vt1IndexS<<","<<vt2IndexS<<","<<vt3IndexS<<endl;
            v1Index=stoi(v1IndexS);
            v2Index=stoi(v2IndexS);
            v3Index=stoi(v3IndexS);
            n1Index=stoi(n1IndexS);
            n2Index=stoi(n2IndexS);
            n3Index=stoi(n3IndexS);
            vt1Index=stoi(vt1IndexS);
            vt2Index=stoi(vt2IndexS);
            vt3Index=stoi(vt3IndexS);
            cout<<"hello"<<endl;
            triangleInfo.push_back(TriangleInfoV2{v1Index,v2Index,v3Index,vt1Index,vt2Index,vt3Index,n1Index,n2Index,n3Index});
        }
        else if(line[0]=='v' && line[1]=='n'){
            int i=4;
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
            x=stof(xS);
            y=stof(yS);
            z=stof(zS);
            vnArr.push_back(vec3({x,y,z}));
            cout<<x<<","<<y<<","<<z<<endl;
        }
        else if(line[0]=='v' && line[1]=='t'){
            int i=4;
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
            x=stof(xS);
            y=stof(yS);
            z=stof(zS);
            vtArr.push_back(vec3({x,y,z}));
            cout<<x<<","<<y<<","<<z<<endl;
        }
    }
    return {vertices,vnArr,vtArr,triangleInfo};
}


vector<vector<float>> TriangleRasterization::calculateLightZBuffer(std::vector<vec3>& vertices,vector<TriangleInfoV2>& triangleInfoArr, 
    mat<4,4>& globalToLightMatrix,int w,int h){
    float INF=1e6;
    vector<vector<float>> lightZBuffer(w+1,vector<float>(h+1,-INF));
    vector<vec3> verticesLightCoOrdinates(vertices.size(),vec3());
    // vec3 lightSourceLocation;
    // for(int i=1;i<INF;i++){
    //     lightSourceLocation=(vec3({0,0,0})-lightSourceVec)*i;
    //     if(lightSourceLocation[0]>1 && lightSourceLocation[1]>1 && lightSourceLocation[2]>1) break;
    // }
    for(int i=0;i<vertices.size();i++){
        vec4 verctices_i_intermediate=globalToLightMatrix*vec4({vertices[i][0],vertices[i][1],vertices[i][2],1});  
        verticesLightCoOrdinates[i]=vec3({verctices_i_intermediate[0]/verctices_i_intermediate[3],verctices_i_intermediate[1]/verctices_i_intermediate[3],verctices_i_intermediate[2]/verctices_i_intermediate[3]});

        // verticesLightCoOrdinates[i]=Camera::vertexPipelineForLightZunchanged(vertices[i],center,lightSourceLocation,w,h,x1,y1);
    }
    int i=0;
    for(TriangleInfoV2& triangleInfo:triangleInfoArr){
        std::cout << "\rCountdown:(calculateLightZBuffer) " << i <<"/"<<triangleInfoArr.size()<< "\033[K" << std::flush;
        const float epsilon=1e-6;
        int vertex1Index=triangleInfo.vertex1Index;
        int vertex2Index=triangleInfo.vertex2Index;
        int vertex3Index=triangleInfo.vertex3Index;
        vec3 p1=verticesLightCoOrdinates[vertex1Index-1];
        vec3 p2=verticesLightCoOrdinates[vertex2Index-1];
        vec3 p3=verticesLightCoOrdinates[vertex3Index-1];
        float x_min=min(p1[0],min(p2[0],p3[0]));
        float x_max=max(p1[0],max(p2[0],p3[0]));
        float y_min=min(p1[1],min(p2[1],p3[1]));
        float y_max=max(p1[1],max(p2[1],p3[1]));
        Triangle abc{point{p1[0],p1[1]},point{p2[0],p2[1]},point{p3[0],p3[1]}};
        float totalTriangleArea=signedArea(abc);
        if(abs(totalTriangleArea)<epsilon) continue;
        for(int x=x_min;x<=x_max;x++){
            if(x<=-0.5 || x>=w+0.5) continue;
            for(int y=y_min;y<=y_max;y++){
                Triangle pab{point{(float)x,(float)y},point{p1[0],p1[1]},point{p2[0],p2[1]}};
                Triangle pbc{point{(float)x,(float)y},point{p2[0],p2[1]},point{p3[0],p3[1]}};
                Triangle pca{point{(float)x,(float)y},point{p3[0],p3[1]},point{p1[0],p1[1]}};
                float alphaPointTriangle=signedArea(pbc)/totalTriangleArea;
                float betaPointTriangle=signedArea(pca)/totalTriangleArea;
                float gammaPointTriangle=signedArea(pab)/totalTriangleArea;
                float z=alphaPointTriangle*p1[2]+betaPointTriangle*p2[2]+gammaPointTriangle*p3[2];
                if(y<-0.5 || y>=h+0.5) continue;
                if(lightZBuffer[x][y]<z){
                    if(l1(p3[0],p3[1],abc)*l1(x,y,abc)>=0 && l2(p1[0],p1[1],abc)*l2(x,y,abc)>=0 && l3(p2[0],p2[1],abc)*l3(x,y,abc)>=0){
                        lightZBuffer[x][y]=z;
                    }
                }
            }
        }
        i++;
    }
    return lightZBuffer;
}
