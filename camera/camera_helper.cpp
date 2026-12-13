#include "camera_helper.h"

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