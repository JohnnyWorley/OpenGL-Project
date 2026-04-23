#include "FileLoader.h"


//what you are about to read might be the single most confusing thing I have worked with in my time as a programmer
//i have attempted to comment it adequately
//i dont even know dude

/// <summary>
/// Loads an OBJ File from a given path.
/// </summary>
/// <param name="filePath">Path to find the OBJ from.</param>
/// <returns>Mesh with OBJ Data.</returns>
Mesh FileLoader::LoadOBJ(const std::string& filePath) {
	std::ifstream objFile(filePath);
	
	std::string mtlFilePath;

	int fileSize = 0;
	int count = 0;

	int loadedProgress = 0;
	int previousProgress = 0;

	//Check if there is a file with given name at given directory
	if (!objFile.is_open()) {
		std::cout << "LOAD OBJ ERROR: Unable To Open File at " << filePath << ". Possibly the directory is wrong.\n";
		return Mesh();
	}
	//Check if file is readable
	else if (!objFile.good()) {
		std::cout << "LOAD OBJ ERROR: Unable to Read File " << filePath << "\n";
		return Mesh();
	}
	objFile.seekg(0, std::ios::end);
	fileSize = (int)objFile.tellg();
	std::cout << "File Size of " << filePath << ": " << (fileSize >> 10) << " kilobytes.\n";
	objFile.seekg(0, std::ios::beg);
	std::string prefix = "Prefix";

	std::string temp;

	std::vector<Vertex> vertexVector;
	std::vector<unsigned int> indiceVector;
	std::vector<Vector2> texCoordVector;
	std::vector<unsigned int> texCoordIndiceVector;
	std::vector<unsigned int> normalsIndiceVector;
	std::vector<Vector3> normalsVector;
	std::vector<Vertex> packedVertices;
	std::vector<unsigned int> packedIndices;


	Vertex tempVertex(Vector3::Zero);
	Vector2 tempTexCoord(0, 0);
	Vector3 tempNormal;

	while (std::getline(objFile, temp)) {
		std::stringstream ss(temp);
		ss >> prefix;
		if (prefix == "v") { //if line is vertex data
			ss >> tempVertex.position.x;
			ss >> tempVertex.position.y;
			ss >> tempVertex.position.z;
			vertexVector.push_back(tempVertex);
		}
		else if (prefix == "f") { //if line is face data
			std::string vert;
			for (int i = 0; i < 3; i++) {
				std::string vertexData, textureData, normalData;

				std::getline(ss, vertexData, '/');
				std::getline(ss, textureData, '/');
				std::getline(ss, normalData, ' ');

				int vIndex = std::stoi(vertexData) - 1;
				int tIndex = std::stoi(textureData) - 1;
				int nIndex = std::stoi(normalData) - 1;

				Vertex v;
				v.position = vertexVector[vIndex].position;
				v.textureCoord = texCoordVector[tIndex];
				v.textureCoord.y = -v.textureCoord.y;
				v.normal = normalsVector[nIndex];


				packedVertices.push_back(v);
				packedIndices.push_back(packedVertices.size() - 1);
			}
		}
		else if (prefix == "vt") {
			ss >> tempTexCoord.x;
			ss >> tempTexCoord.y;
			//std::cout << "x: " << tempTexCoord.x << " y: " << tempTexCoord.y <<"\n";
			texCoordVector.push_back(tempTexCoord);
		}
		else if (prefix == "vn"){
			ss >> tempNormal.x;
			ss >> tempNormal.y;
			ss >> tempNormal.z;
			normalsVector.push_back(tempNormal);

		}
		else if (prefix == "mtllib") {
			std::string name;
			ss >> name;
			std::cout << "MTL File Name: " << name << "\n";
		}
		std::streampos currentPos = objFile.tellg();
		loadedProgress = (((float)currentPos / (float)fileSize) * 100);

		if (loadedProgress > previousProgress) {
			std::cout << loadedProgress << "% Loaded." << "\n";
			previousProgress = loadedProgress;
		}
	}
	
	//std::cout << "100% Loaded\n";
	std::cout << "Loading Done on model " << filePath << "!\n";
	Mesh m;


	m.vertexs = packedVertices;
	m.indices = packedIndices;

	return m;
}
