#include "tgaimage.h"

int main(){
    TGAImage img;
    img.read_tga_file("/home/harsh/cube/tinyrenderer/obj/african_head/african_head_nm_tangent.tga");
    img.get(10,10);
    return 0;
}