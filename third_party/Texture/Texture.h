#pragma once

#include<iostream>
#include<string>

#include"stb_image.h"
#include<glad/glad.h>

class Texture {
public:
    unsigned int id;
    Texture(const std::string path,bool png) {
        glGenTextures(1,&id);
        glBindTexture(GL_TEXTURE_2D,id);

        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_MIRRORED_REPEAT);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_MIRRORED_REPEAT);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);

        stbi_set_flip_vertically_on_load(true);

        int width,height,channels;
        unsigned char* data = stbi_load(path.c_str(),&width,&height,&channels,0);
        if (data) {
            if (png) {
                glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,width,height,0,GL_RGBA,GL_UNSIGNED_BYTE,data);
            }else {
                glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,width,height,0,GL_RGB,GL_UNSIGNED_BYTE,data);
            }
            glGenerateMipmap(GL_TEXTURE_2D);
        }else {
            std::cout<<"Failed to load texture with path : "<<path<<std::endl;
        }
        stbi_image_free(data);
    }
    void Use(int slot) {
        glActiveTexture(GL_TEXTURE0+slot);
        glBindTexture(GL_TEXTURE_2D,id);
    }
};