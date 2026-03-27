#include "FileLoader.h"
Mesh FileLoader::LoadOBJ(const std::string& filePath) {
	std::ifstream objFile(filePath);
	if (!objFile.is_open()) {
		std::cout << "LOAD OBJ ERROR: Unable To Open File at " << filePath << ". Possibly the directory is wrong.\n";
		return Mesh();
	}
	else if (!objFile.good()) {
		std::cout << "LOAD OBJ ERROR: Unable to Read File " << filePath << "\n";
		return Mesh();
	}
	std::string prefix = "Prefix";

	std::string temp;

	std::vector<Vertex> vertexVector;
	std::vector<int> indiceVector;
	std::vector<Vector2> texCoordVector;

	Vertex tempVertex(Vector3::Zero);
	Vector2 tempTexCoord(0,0);
	int tempIndice = 0;
	int vertexCount = 0;
	int indiceCount = 0;
	int texCoordCount = 0;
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
		else if (prefix == "vt"){
			ss >> tempTexCoord.x;
			ss >> tempTexCoord.y;
			//std::cout << "x: " << tempTexCoord.x << " y: " << tempTexCoord.y <<"\n";
			vertexVector[texCoordCount].textureCoord = tempTexCoord;
		}
	}
	Mesh m;
	m.vertexs = vertexVector;
	m.indices = indiceVector;
	//m.textureCoordinates = texCoordVector;
	return m;
}
