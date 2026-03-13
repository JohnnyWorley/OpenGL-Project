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

	while (std::getline(objFile, temp)) {
		std::stringstream ss(temp);
		ss >> prefix;
		if (prefix == "v") {
			ss >> tempVertex.position.x;
			ss >> tempVertex.position.y;
			ss >> tempVertex.position.z;
			vertexVector.push_back(tempVertex);
			vertexCount++;
		}
		else if (prefix == "f") {
			
			std::string tempFString;
			tempFString = ss.str();
			std::cout << tempFString << "\n";
			std::replace(tempFString.begin(), tempFString.end(), '/', ' ');
			ss.clear();
			ss << tempFString;
			

			ss >> tempIndice;
			indiceVector.push_back(tempIndice - 1);
			ss >> tempIndice;	
			indiceVector.push_back(tempIndice - 1);
			ss >> tempIndice;
			indiceVector.push_back(tempIndice - 1);
		}
		//std::cout << tempVertex.position;
		
	}
	Mesh m;
	m.vertexs = vertexVector;
	m.indices = indiceVector;

	return m;
}
