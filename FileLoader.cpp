#include "FileLoader.h"
Mesh FileLoader::LoadOBJ(const std::string& filePath) {
	std::ifstream objFile(filePath);
	if (!objFile.is_open()) {
		std::cout << "LOAD OBJ ERROR: Unable To Open File. Possibly the directory is wrong.\n";
	}
	else if (!objFile.good()) {
		std::cout << "LOAD OBJ ERROR: Unable to Read File.\n";
	}
	std::string prefix = "Prefix";

	std::string temp;

	std::vector<Vertex> vertexVector;
	std::vector<int> indiceVector;
	Vertex tempVertex(Vector3::Zero);
	int tempIndice = 0;
	int vertexCount = 0;
	int indiceCount = 0;
	while (std::getline(objFile, temp)) {
		std::stringstream ss(temp);
		ss >> prefix;
		if (prefix == "v") { //if line is vertex data
			ss >> tempVertex.position.x;
			ss >> tempVertex.position.y;
			ss >> tempVertex.position.z;
			vertexVector.push_back(tempVertex);
			vertexCount++;
		}
		else if (prefix == "f") { //if line is face data
			std::string vert;
			for(int i = 0; i < 3; i++){
				ss >> vert;
				if (vert.find('/')){
					int slashPosition = vert.find('/');
					std::string vertexData = vert.substr(0, slashPosition);
					tempIndice = std::stoi(vertexData);
					indiceVector.push_back(tempIndice - 1);
				}
				else if (vert.find(' ')) {
					int slashPosition = vert.find(' ');
					std::string vertexData = vert.substr(0, slashPosition);
					tempIndice = std::stoi(vertexData);
					indiceVector.push_back(tempIndice - 1);
				}
				else {
					std::cout << "READ OBJ ERROR: Couldn't read face vertex data.\n";
				}
			}
		}
	}
	Mesh m;
	m.vertexs = vertexVector;
	m.indices = indiceVector;

	return m;
}
