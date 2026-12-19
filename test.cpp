#include "tgaimage.h"
#include<iostream>

int main(){
    TGAImage img;
    img.read_tga_file("/home/harsh/cube/tinyrenderer/obj/diablo3_pose/diablo3_pose.obj");
    std::cout<<img.findBpp()<<std::endl;
    return 0;
}