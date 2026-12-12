#pragma once
#include "../triangleHelpers.h"
#include<math.h>

struct CameraHelper{
    point3d rotateInZ(point3d vertex,float angle);
    point3d rotateInY(point3d vertex,float angle);
    point3d centralProjection(point3d vertex,float c);
};