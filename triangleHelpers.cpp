#include <cmath>
#include "triangleHelpers.h"
using namespace std;

void TriangleFunctions::make_line(point p1,point p2,TGAColor color,TGAImage& framebuffer){
    float slope=0;
    float INF=MAXFLOAT;
    if(p2.x-p1.x==0) slope=INF;
    else slope=(p2.y-p1.y)/(p2.x-p1.x);
    float c=p1.y-slope*p1.x;
    point alpha1;
    point alpha2;
    if(slope>0){
        if(p1.y>=p2.y){
            alpha1=p2;
            alpha2=p1;
        }
        else{
            alpha1=p1;
            alpha2=p2;
        }
    }
    else if(slope==0){
        if(p1.x>=p2.x){
            alpha1=p2;
            alpha2=p1;
        }
        else{
            alpha1=p1;
            alpha2=p2;
        }
    }
    else{
        if(p1.y>=p2.y){
            alpha1=p1;
            alpha2=p2;
        }
        else{
            alpha1=p2;
            alpha2=p1;
        }
    }
    float x1=alpha1.x;
    float y1=alpha1.y;
    if(slope==INF){
        while(y1<=alpha2.y){
            framebuffer.set(round(x1),round(y1),color);
            y1++;
        }
    }
    else if(slope==0){
        while(x1<=alpha2.x){
            framebuffer.set(round(x1),round(y1),color);
            x1++;
        }
    }
    else if(slope>0){
        while(x1<=alpha2.x && y1<=alpha2.y){
            framebuffer.set(round(x1),round(y1),color);
            x1++;
            float prev_y1=y1;
            y1=slope*x1+c;
            if(round(y1)<=round(prev_y1+1)) continue;
            else{
                //change to initial 
                x1--;
                y1=prev_y1;
                //now change
                y1++;
                x1=(y1-c)/slope;
            }
        }
    }
    else{ //slope<0
        while(x1<=alpha2.x && y1>=alpha2.y){
            framebuffer.set(round(x1),round(y1),color);
            x1++;
            float prev_y1=y1;
            y1=slope*x1+c;
            if(round(y1)>=round(prev_y1-1)) continue;
            else{
                //change to initial
                x1--;
                y1=prev_y1;
                //now change
                y1--;
                x1=(y1-c)/slope;
            }
        }
    }
    framebuffer.set(alpha2.x,alpha2.y,color);
}


void TriangleFunctions::make_triangle(point p1,point p2,point p3, TGAColor c1,TGAColor c2,TGAColor c3, TGAImage& framebuffer){
    // p1 => {x1,y1}
    // p2 => {x2,y2}
    // p3 => {x3,y3}
    // lets first make function for line
    make_line(p1,p2,c1,framebuffer);
    make_line(p2,p3,c2,framebuffer);
    make_line(p3,p1,c3,framebuffer);
}

vec3 VecTriangle3d::normalUnitVector(){ // CCW triangles in .obj
    vec3 edge1=p2-p1;
    vec3 edge2=p3-p2;
    return edge1.vectorProduct(edge2)/(edge1.modulus()*edge2.modulus());
}

vec3 VecTriangle3d::centroid(){
    return(this->p1+this->p2+this->p3)/3;
}

Triangle3d::Triangle3d(vec3 p1,vec3 p2,vec3 p3){
    this->p1=point3d({p1[0],p1[1],p1[2]});
    this->p2=point3d({p2[0],p2[1],p2[2]});
    this->p3=point3d({p3[0],p3[1],p3[2]});
}