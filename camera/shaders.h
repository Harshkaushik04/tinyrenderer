#pragma once
#include "../triangleHelpers.h"
#include "vec.h"

struct SpecularsTextureCoOrdinatesTriangle{
    float s1;
    float s2;
    float s3;
};

namespace PhongReflectionModel{
    float phongReflectionCalculator(float alpha,float beta,float gamma,vec3 lightSourceVec,vec3 camera,VecTriangle3d triangle);
    float diffuseTerm(vec3 lightSourceVec,vec3 n);
    float specularTerm(vec3 v,vec3 n,vec3 lightSourceVec,int exponent);
    float perPixelPhongReflectionCalculator(float alpha,float beta,float gamma,vec3 lightSourceVec,vec3 camera,vec3 normal,vec3 point);
    float perPixelPhongReflectionCalculator(float alpha,float beta,vec3 lightSourceVec,vec3 camera,vec3 normal,vec3 point,float specularMultiplier);
    float perPixelPhongReflectionCalculator(float alpha,float beta,float shadow,vec3 lightSourceVec,vec3 camera,vec3 normal,vec3 point,float specularMultiplier);
    struct PhongReflectionModelParams{
        float alpha;
        float beta;
        float gamma;
        vec3 lightSourceVec;
        vec3 camera;
    };
};