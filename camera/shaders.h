#pragma once
#include "../triangleHelpers.h"
#include "vec.h"

namespace PhongReflectionModel{
    float phongReflectionCalculator(float alpha,float beta,float gamma,vec3 lightSourceVec,vec3 camera,VecTriangle3d triangle);
    float diffuseTerm(vec3 lightSourceVec,vec3 n);
    float specularTerm(vec3 v,vec3 n,vec3 lightSourceVec);
};