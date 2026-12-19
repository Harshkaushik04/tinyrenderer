#include "camera_helper.h"
#include<vector>
#include<iostream>
using namespace std;

point3d Camera::rotateInZ(point3d vertex,float angle){
    float x=vertex.x;
    float y=vertex.y;
    float z=vertex.z;
    return point3d{x*cos(angle)-y*sin(angle),x*sin(angle)+y*cos(angle),z};
}

point3d Camera::rotateInY(point3d vertex,float angle){
    float x=vertex.x;
    float y=vertex.y;
    float z=vertex.z;
    return point3d{z*sin(angle)+x*cos(angle),y,z*cos(angle)-x*sin(angle)};
}

point3d Camera::centralProjection(point3d vertex,float c){
    float x=vertex.x;
    float y=vertex.y;
    float z=vertex.z;
    return point3d{x/(1-z/c),y/(1-z/c),z/(1-z/c)};
}

mat<4,4> Camera::makeCameraTransformationMatrix(vec3 l,vec3 m,vec3 n,vec3 center){
    mat<4,4> mat1=mat<4,4>({{l[0],l[1],l[2],0},{m[0],m[1],m[2],0},{n[0],n[1],n[2],0},{0,0,0,1}});
    mat<4,4> mat2=mat<4,4>({{1,0,0,-center[0]},{0,1,0,-center[1]},{0,0,1,-center[2]},{0,0,0,1}});
    return mat1*mat2;
}

mat<4,4> Camera::makeCameraTransformationMatrix(vec3 eye,vec3 center){
    vec3 n=(eye-center)/(eye-center).modulus();
    vec3 up;
    const float epsilon=1e-6f;
    if(abs(n[0])>epsilon) up=vec3({-(n[1]+n[2])/n[0],1,1});
    else if(abs(n[1])>epsilon) up=vec3({1,-(n[0]+n[2])/n[1],1});
    else if(abs(n[2]>epsilon)) up=vec3({1,1,-(n[0]+n[1])/n[2]});
    else up=vec3({1,0,0});
    if(abs(up.modulus())>epsilon) up=up/up.modulus();
    vec3 lIntermediate=up.vectorProduct(n);
    vec3 l;
    if(abs(lIntermediate.modulus())>0) l=lIntermediate/lIntermediate.modulus();
    else l=lIntermediate;
    vec3 mIntermediate=n.vectorProduct(l);
    vec3 m;
    if(abs(mIntermediate.modulus()>0)) m=mIntermediate/mIntermediate.modulus();
    else m=mIntermediate;
    mat<4,4> mat1=mat<4,4>({{l[0],l[1],l[2],0},{m[0],m[1],m[2],0},{n[0],n[1],n[2],0},{0,0,0,1}});
    mat<4,4> mat2=mat<4,4>({{1,0,0,-center[0]},{0,1,0,-center[1]},{0,0,1,-center[2]},{0,0,0,1}});
    return mat1*mat2;
}

mat<4,4> Camera::makeCameraTransformationMatrix(vec3 eye,vec3 center,vec3 up){
    const float epsilon=1e-6f;
    vec3 n=(eye-center)/(eye-center).modulus();
    if(abs(up.modulus())>epsilon) up=up/up.modulus();
    vec3 lIntermediate=up.vectorProduct(n);
    vec3 l;
    if(abs(lIntermediate.modulus())>0) l=lIntermediate/lIntermediate.modulus();
    else l=lIntermediate;
    vec3 mIntermediate=n.vectorProduct(l);
    vec3 m;
    if(abs(mIntermediate.modulus()>0)) m=mIntermediate/mIntermediate.modulus();
    else m=mIntermediate;
    mat<4,4> mat1=mat<4,4>({{l[0],l[1],l[2],0},{m[0],m[1],m[2],0},{n[0],n[1],n[2],0},{0,0,0,1}});
    mat<4,4> mat2=mat<4,4>({{1,0,0,-center[0]},{0,1,0,-center[1]},{0,0,1,-center[2]},{0,0,0,1}});
    return mat1*mat2;
}

mat<4,4> Camera::makePerspectiveProjectionMatrix(vec3 eye,vec3 center){
    float f=eye.distance(center);
    return mat<4,4>({{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,-1/f,1}});
}

mat<4,4> Camera::makeViewPortTransformationMatrix(float w,float h,float x1,float y1){
    return mat<4,4>({{w/2,0,0,w/2+x1},{0,h/2,0,h/2+y1},{0,0,255.0f/2.0f,255.0f/2.0f},{0,0,0,1}});
}

mat<4,4> Camera::makeViewPortTransformationZUnchangedMatrix(float w,float h,float x1,float y1){
    return mat<4,4>({{w/2,0,0,w/2+x1},{0,h/2,0,h/2+y1},{0,0,1,0},{0,0,0,1}});
}


vec3 Camera::vertexPipeline(vec3 initialPoint,vec3 l,vec3 m,vec3 n,vec3 center,vec3 eye,float w,float h,float x1,float y1){
    mat<4,4> finalMatrix=makeViewPortTransformationMatrix(w,h,x1,y1)*makePerspectiveProjectionMatrix(eye,center)*makeCameraTransformationMatrix(l,m,n,center);
    vec4 point=vec<4>({initialPoint[0],initialPoint[1],initialPoint[2],1});
    vec<4> ans=finalMatrix*point;
    return vec3({ans[0]/ans[3],ans[1]/ans[3],ans[2]/ans[3]});
}

vec3 Camera::vertexPipelineZunchanged(vec3 initialPoint,vec3 l,vec3 m,vec3 n,vec3 center,vec3 eye,float w,float h,float x1,float y1){
    mat<4,4> finalMatrix=makeViewPortTransformationZUnchangedMatrix(w,h,x1,y1)*makePerspectiveProjectionMatrix(eye,center)*makeCameraTransformationMatrix(l,m,n,center);
    vec4 point=vec<4>({initialPoint[0],initialPoint[1],initialPoint[2],1});
    vec<4> ans=finalMatrix*point;
    return vec3({ans[0]/ans[3],ans[1]/ans[3],ans[2]/ans[3]});
}

vec3 Camera::vertexPipelineZunchanged(vec3 initialPoint,vec3 up,vec3 center,vec3 eye,float w,float h,float x1,float y1){
    vec3 n=(eye-center)/(eye-center).modulus();
    vec3 lIntermediate=up.vectorProduct(n);
    vec3 l=lIntermediate/lIntermediate.modulus();
    vec3 mIntermediate=n.vectorProduct(l);
    vec3 m=mIntermediate/mIntermediate.modulus();
    mat<4,4> finalMatrix=makeViewPortTransformationZUnchangedMatrix(w,h,x1,y1)*makePerspectiveProjectionMatrix(eye,center)*makeCameraTransformationMatrix(l,m,n,center);
    vec4 point=vec<4>({initialPoint[0],initialPoint[1],initialPoint[2],1});
    vec<4> ans=finalMatrix*point;
    return vec3({ans[0]/ans[3],ans[1]/ans[3],ans[2]/ans[3]});
}

vec3 Camera::vertexPipelineForLightZunchanged(vec3 initialPoint,vec3 center,vec3 lightSourceLocation,float w,float h,float x1,float y1){
    const float epsilon=1e-6f;
    vec3 n=(lightSourceLocation-center)/(lightSourceLocation-center).modulus();
    vec3 upIntermediate,up;
    if(abs(n[2])>epsilon) upIntermediate=vec3({1,1,-(n[0]+n[1])/n[2]});
    else if(abs(n[1])>epsilon) upIntermediate=vec3({1,-(n[0]+n[2])/n[1],1});
    else if(abs(n[0])>epsilon) upIntermediate=vec3({-(n[1]+n[2])/n[0],1,1});
    else upIntermediate=vec3({1,0,0});
    if(abs(upIntermediate.modulus())>epsilon) up=upIntermediate/upIntermediate.modulus();
    else up=upIntermediate;
    vec3 lIntermediate=up.vectorProduct(n);
    vec3 l;
    if(abs(lIntermediate.modulus())>0) l=lIntermediate/lIntermediate.modulus();
    else l=lIntermediate;
    vec3 mIntermediate=n.vectorProduct(l);
    vec3 m;
    if(abs(mIntermediate.modulus())>epsilon) m=mIntermediate/mIntermediate.modulus();
    else m=mIntermediate;
    mat<4,4> finalMatrix=makeViewPortTransformationZUnchangedMatrix(w,h,x1,y1)*makeCameraTransformationMatrix(l,m,n,center); //makePerspectiveProjectionMatrix(lightSourceLocation,center) = identity matrix for f->infinity
    vec4 point=vec<4>({initialPoint[0],initialPoint[1],initialPoint[2],1});
    vec<4> ans=finalMatrix*point;
    return vec3({ans[0]/ans[3],ans[1]/ans[3],ans[2]/ans[3]});
}