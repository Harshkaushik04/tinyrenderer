#include<bits/stdc++.h>
#include "triangle_rasterization_helper.h"
using namespace std;

const float epsilon=1e-5f;

float TriangleRasterizationFunctions::l1(float x,float y,Triangle triangle){
    point p1=triangle.p1;
    point p2=triangle.p2;
    float slope;
    if(p2.x==p1.x) return(x-p1.x);
    else slope=(p2.y-p1.y)/(p2.x-p1.x);
    if(slope==0) return y-p1.y;
    float c=p1.y-slope*p1.x;
    return(y-slope*x-c);
}

float TriangleRasterizationFunctions::l2(float x,float y,Triangle triangle){
    point p2=triangle.p2;
    point p3=triangle.p3;
    float slope;
    if(p3.x==p2.x) return(x-p2.x);
    else slope=(p3.y-p2.y)/(p3.x-p2.x);
    if(slope==0) return y-p2.y;
    float c=p2.y-slope*p2.x;
    return(y-slope*x-c);
}


float TriangleRasterizationFunctions::l3(float x,float y,Triangle triangle){
    point p1=triangle.p1;
    point p3=triangle.p3;
    float slope;
    if(p3.x==p1.x) return(x-p1.x);
    else slope=(p3.y-p1.y)/(p3.x-p1.x);
    if(slope==0) return y-p1.y;
    float c=p1.y-slope*p1.x;
    return(y-slope*x-c);
}

bool TriangleRasterizationFunctions::isSignedAreaPositive(Triangle triangle){
    point p1=triangle.p1;
    point p2=triangle.p2;
    point p3=triangle.p3;
    float signedArea=(p1.x*(p2.y-p3.y)-p2.x*(p1.y-p3.y)+p3.x*(p1.y-p2.y))/2;
    return (signedArea>0);
}

void TriangleRasterizationFunctions::triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer){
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

void TriangleRasterizationFunctions::improved_triangle_rasterization(Triangle triangle,TGAColor color,TGAImage& framebuffer){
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