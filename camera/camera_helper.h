#pragma once
#include "../triangleHelpers.h"
#include "vec.h"

namespace Camera{
    point3d rotateInZ(point3d vertex,float angle);
    point3d rotateInY(point3d vertex,float angle);
    point3d centralProjection(point3d vertex,float c);
    mat<4,4> makeCameraTransformationMatrix(vec3 l,vec3 m,vec3 n,vec3 center);
    mat<4,4> makeCameraTransformationMatrix(vec3 eye,vec3 center);
    mat<4,4> makeCameraTransformationMatrix(vec3 eye,vec3 center,vec3 up);
    mat<4,4> makePerspectiveProjectionMatrix(vec3 eye,vec3 center);
    mat<4,4> makeViewPortTransformationMatrix(float w,float h,float x1,float y1);
    mat<4,4> makeViewPortTransformationZUnchangedMatrix(float w,float h,float x1,float y1);
    vec3 vertexPipeline(vec3 initialPoint,vec3 l,vec3 m,vec3 n,vec3 center,vec3 eye,float w,float h,float x1,float y1);
    vec3 vertexPipelineZunchanged(vec3 initialPoint,vec3 l,vec3 m,vec3 n,vec3 center,vec3 eye,float w,float h,float x1,float y1);
    vec3 vertexPipelineZunchanged(vec3 initialPoint,vec3 up,vec3 center,vec3 eye,float w,float h,float x1,float y1);
    vec3 vertexPipelineForLightZunchanged(vec3 initialPoint,vec3 center,vec3 lightSourceLocation,float w,float h,float x1,float y1);
};