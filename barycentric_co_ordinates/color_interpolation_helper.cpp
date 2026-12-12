#include "color_interpolation_helper.h"
#include<bits/stdc++.h>
using namespace std;

const float epsilon=1e-5f;

float signedArea(Triangle triangle){
    point p1=triangle.p1;
    point p2=triangle.p2;
    point p3=triangle.p3;
    float signedArea=(p1.x*(p2.y-p3.y)-p2.x*(p1.y-p3.y)+p3.x*(p1.y-p2.y))/2;
    return signedArea;
}

float unSignedArea(Triangle triangle){
    point p1=triangle.p1;
    point p2=triangle.p2;
    point p3=triangle.p3;
    float signedArea=(p1.x*(p2.y-p3.y)-p2.x*(p1.y-p3.y)+p3.x*(p1.y-p2.y))/2;
    return abs(signedArea);
}

void TriangleRasterizationHelper::colorInterpolatedRasterization(Triangle triangle,TGAColor color1,TGAColor color2,TGAColor color3,TGAImage& framebuffer){
    point p1=triangle.p1;
    point p2=triangle.p2;
    point p3=triangle.p3;
    float x_min=round(min(min(p1.x,p2.x),p3.x));
    float x_max=round(max(max(p1.x,p2.x),p3.x));
    float y_min=round(min(min(p1.y,p2.y),p3.y));
    float y_max=round(max(max(p1.y,p2.y),p3.y));
    float totalSignedArea=signedArea(triangle);
    TriangleRasterizationFunctions triangle_rasterization_functions;
    for(int x=x_min;x<=x_max;x++){
        for(int y=y_min;y<=y_max;y++){
            if(triangle_rasterization_functions.l1(p3.x,p3.y,triangle)*triangle_rasterization_functions.l1(x,y,triangle)<epsilon && triangle_rasterization_functions.l2(p1.x,p1.y,triangle)*triangle_rasterization_functions.l2(x,y,triangle)<epsilon && triangle_rasterization_functions.l3(p2.x,p2.y,triangle)*triangle_rasterization_functions.l3(x,y,triangle)<epsilon) return;
            else if(triangle_rasterization_functions.l1(p3.x,p3.y,triangle)*triangle_rasterization_functions.l1(x,y,triangle)>=0 && triangle_rasterization_functions.l2(p1.x,p1.y,triangle)*triangle_rasterization_functions.l2(x,y,triangle)>=0 && triangle_rasterization_functions.l3(p2.x,p2.y,triangle)*triangle_rasterization_functions.l3(x,y,triangle)>=0){
                Triangle pbc{point{(float)x,(float)y},p2,p3};
                Triangle pca{point{(float)x,(float)y},p3,p1};
                Triangle pab{point{(float)x,(float)y},p1,p2};
                float alpha=signedArea(pbc)/totalSignedArea;
                float beta=signedArea(pca)/totalSignedArea;
                float gamma=signedArea(pab)/totalSignedArea;
                TGAColor color={(uint8_t)(alpha*color1[0]+beta*color2[0]+gamma*color3[0]),(uint8_t)(alpha*color1[1]+beta*color2[1]+gamma*color3[1]),(uint8_t)(alpha*color1[2]+beta*color2[2]+gamma*color3[2]),(uint8_t)(alpha*color1[3]+beta*color2[3]+gamma*color3[3])};
                framebuffer.set(x,y,color);
            }
        }
    }
}

void TriangleRasterizationHelper::colorInterpolatedWireframeRasterization(Triangle triangle,TGAColor color1,TGAColor color2,TGAColor color3,float wireframeWidthParameter,TGAImage& framebuffer){
        point p1=triangle.p1;
    point p2=triangle.p2;
    point p3=triangle.p3;
    float x_min=round(min(min(p1.x,p2.x),p3.x));
    float x_max=round(max(max(p1.x,p2.x),p3.x));
    float y_min=round(min(min(p1.y,p2.y),p3.y));
    float y_max=round(max(max(p1.y,p2.y),p3.y));
    float totalSignedArea=signedArea(triangle);
    TriangleRasterizationFunctions triangle_rasterization_functions;
    for(int x=x_min;x<=x_max;x++){
        for(int y=y_min;y<=y_max;y++){
            if(triangle_rasterization_functions.l1(p3.x,p3.y,triangle)*triangle_rasterization_functions.l1(x,y,triangle)<epsilon && triangle_rasterization_functions.l2(p1.x,p1.y,triangle)*triangle_rasterization_functions.l2(x,y,triangle)<epsilon && triangle_rasterization_functions.l3(p2.x,p2.y,triangle)*triangle_rasterization_functions.l3(x,y,triangle)<epsilon) return;
            else if(triangle_rasterization_functions.l1(p3.x,p3.y,triangle)*triangle_rasterization_functions.l1(x,y,triangle)>=0 && triangle_rasterization_functions.l2(p1.x,p1.y,triangle)*triangle_rasterization_functions.l2(x,y,triangle)>=0 && triangle_rasterization_functions.l3(p2.x,p2.y,triangle)*triangle_rasterization_functions.l3(x,y,triangle)>=0){
                Triangle pbc{point{(float)x,(float)y},p2,p3};
                Triangle pca{point{(float)x,(float)y},p3,p1};
                Triangle pab{point{(float)x,(float)y},p1,p2};
                float alpha=signedArea(pbc)/totalSignedArea;
                float beta=signedArea(pca)/totalSignedArea;
                float gamma=signedArea(pab)/totalSignedArea;
                TGAColor color;
                if(alpha>wireframeWidthParameter && beta>wireframeWidthParameter && gamma>wireframeWidthParameter) color={0,0,0,0};
                else color={(uint8_t)(alpha*color1[0]+beta*color2[0]+gamma*color3[0]),(uint8_t)(alpha*color1[1]+beta*color2[1]+gamma*color3[1]),(uint8_t)(alpha*color1[2]+beta*color2[2]+gamma*color3[2]),(uint8_t)(alpha*color1[3]+beta*color2[3]+gamma*color3[3])};
                framebuffer.set(x,y,color);
            }
        }
    }
}