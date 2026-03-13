#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>

#include "Vertex.h"
#include "Mesh.h"
namespace FileLoader {
	Mesh LoadOBJ(const std::string& filePath);
}
