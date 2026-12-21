#include "shaders.h"
#include<iostream>

float PhongReflectionModel::diffuseTerm(vec3 lightSourceVec,vec3 n){
    vec3 l=vec3({0,0,0})-lightSourceVec;
    float ans=l.dotProduct(n)/(l.modulus()*n.modulus());
    if(ans<0) return 0;
    return ans;
}

float PhongReflectionModel::specularTerm(vec3 v,vec3 n,vec3 lightSourceVec,int exponent){
    vec3 r=lightSourceVec-n*2*n.dotProduct(lightSourceVec);
    float ans=pow(r.dotProduct(v)/(r.modulus()*v.modulus()),exponent);
    if(ans<0) return 0;
    return ans;
}

float PhongReflectionModel::specularTerm(vec3 v,vec3 n,vec3 lightSourceLocation,vec3 point,int exponent){
    vec3 lightSourceVec=point-lightSourceLocation;
    vec3 r=lightSourceVec-n*2*n.dotProduct(lightSourceVec);
    float ans=pow(r.dotProduct(v)/(r.modulus()*v.modulus()),exponent);
    if(ans<0) return 0;
    return ans;
}


float PhongReflectionModel::phongReflectionCalculator(float alpha,float beta,float gamma,vec3 lightSourceVec,vec3 camera,VecTriangle3d triangle){
    vec3 v=camera-triangle.centroid();
    vec3 n=triangle.normalUnitVector();
    float diffuseTerm1=diffuseTerm(lightSourceVec,n);
    float specularTerm1=specularTerm(v,n,lightSourceVec,35);
    // std::cout<<"ambient term:"<<alpha<<",diffuse term:"<<diffuseTerm1<<",specularTerm:"<<specularTerm1<<std::endl;
    return (alpha+beta*diffuseTerm1+gamma*specularTerm1);
}

float PhongReflectionModel::perPixelPhongReflectionCalculator(float alpha,float beta,float gamma,vec3 lightSourceVec,vec3 camera,vec3 normal,vec3 point){
    vec3 v=camera-point;
    float diffuseTerm1=diffuseTerm(lightSourceVec,normal);
    float specularTerm1=specularTerm(v,normal,lightSourceVec,35);
    // std::cout<<"ambient term:"<<alpha<<",diffuse term:"<<diffuseTerm1<<",specularTerm:"<<specularTerm1<<std::endl;
    return (alpha+beta*diffuseTerm1+gamma*specularTerm1);
}

float PhongReflectionModel::perPixelPhongReflectionCalculator(float alpha,float beta,vec3 lightSourceVec,vec3 camera,vec3 normal,vec3 point,float specularMultiplier){
    vec3 v=camera-point;
    float diffuseTerm1=diffuseTerm(lightSourceVec,normal);
    float specularTerm1=specularTerm(v,normal,lightSourceVec,35);
    // std::cout<<"ambient term:"<<alpha<<",diffuse term:"<<diffuseTerm1<<",specularTerm:"<<specularTerm1<<std::endl;
    return (alpha+beta*diffuseTerm1+specularTerm1*specularMultiplier);
}

float PhongReflectionModel::perPixelPhongReflectionCalculator(float alpha,float beta,float shadow,vec3 lightSourceLocation,vec3 camera,vec3 normal,vec3 point,float specularMultiplier){
    vec3 v=camera-point;
    vec3 lightSourceVec=point-lightSourceLocation;
    float diffuseTerm1=diffuseTerm(lightSourceVec,normal);
    float specularTerm1=specularTerm(v,normal,lightSourceVec,35);
    // std::cout<<"ambient term:"<<alpha<<",diffuse term:"<<diffuseTerm1<<",specularTerm:"<<specularTerm1<<std::endl;
    return (alpha+shadow*(beta*diffuseTerm1+specularTerm1*specularMultiplier));
}