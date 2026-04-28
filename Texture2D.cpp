#include "Texture2D.h"

Texture2D::Texture2D() {
    
}

bool Texture2D::LoadTexture(const char* path) {
	unsigned char* tempTextureData = stbi_load(path, &textureWidth, &textureHeight, &textureChannels, 0);
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);
	int channels = GL_RGB;
	switch(textureChannels){
	case 1:
	{ 
		GL_RED;
		break;
	}
	case 3:
	{
		channels = GL_RGB;
		break;
	}
	case 4:
	{
		channels = GL_RGBA;
		break;
	}
	}
	glTexImage2D(GL_TEXTURE_2D, 0, channels, textureWidth, textureHeight, 0, channels, GL_UNSIGNED_BYTE, tempTextureData);

	gluBuild2DMipmaps(GL_TEXTURE_2D, channels, textureWidth, textureHeight, channels, GL_UNSIGNED_BYTE, tempTextureData);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	stbi_image_free(tempTextureData);
	return true;
}
