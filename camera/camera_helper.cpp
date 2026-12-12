#include "camera_helper.h"

point3d CameraHelper::rotateInZ(point3d vertex,float angle){
    float x=vertex.x;
    float y=vertex.y;
    float z=vertex.z;
    return point3d{x*sin(angle)-y*cos(angle),x*cos(angle)+y*sin(angle),z};
}

point3d CameraHelper::rotateInY(point3d vertex,float angle){
    float x=vertex.x;
    float y=vertex.y;
    float z=vertex.z;
    return point3d{z*sin(angle)-x*cos(angle),y,z*cos(angle)+x*sin(angle)};
}

point3d CameraHelper::centralProjection(point3d vertex,float c){
    return point3d{vertex.x/(1-vertex.z/c),vertex.y/(1-vertex.z/c),vertex.z/(1-vertex.z/c)};
}