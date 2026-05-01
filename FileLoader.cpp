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
			std::string mtlFileName;
			ss >> mtlFileName;
			int mtlFolderPathSlashSplit = filePath.find_last_of('/');
			std::string mtlFolderPath = filePath.substr(0, mtlFolderPathSlashSplit + 1);
			mtlFilePath = mtlFolderPath + mtlFileName;
			
		}
		std::streampos currentPos = objFile.tellg();
		loadedProgress = (((float)currentPos / (float)fileSize) * 100);

		if (loadedProgress > previousProgress) {
			std::cout << loadedProgress << "% Loaded." << "\n";
			previousProgress = loadedProgress;
		}
	}
	std::string meshName = filePath.substr(filePath.find_last_of('/') + 1, filePath.find_last_of('.'));
	std::cout << meshName << "\n";
	//std::cout << "100% Loaded\n";
	std::cout << "Loading Done on model " << filePath << "!\n";
	Mesh m;

	m.name = meshName;
	m.vertexs = packedVertices;
	m.indices = packedIndices;
	m.material = FileLoader::LoadMTL(mtlFilePath);

	return m;
}

Material FileLoader::LoadMTL(const std::string& filePath) {
	std::ifstream mtlFile(filePath);
	if (!mtlFile.is_open()) {
		std::cout << "LOAD MTL ERROR: Unable To Open File at " << filePath << ". Possibly the directory is wrong.\n";
	}
	//Check if file is readable
	else if (!mtlFile.good()) {
		std::cout << "LOAD MTL ERROR: Unable to Read File " << filePath << "\n";
	}

	std::string tempStringStreamInput;
	std::string prefix;

	std::string texturePathString;
	bool map_KdFound = false;
	Material material;
	material.texture = new Texture2D();


	while(std::getline(mtlFile, tempStringStreamInput)){
		std::stringstream ss(tempStringStreamInput);
		ss >> prefix;
		if (prefix == "Ka"){
			ss >> material.ambient.r;
			ss >> material.ambient.g;
			ss >> material.ambient.b;
		}
		if (prefix == "Kd"){
			ss >> material.diffuse.r;
			ss >> material.diffuse.g;
			ss >> material.diffuse.b;
		}
		if (prefix == "Ks"){
			ss >> material.specular.r;
			ss >> material.specular.g;
			ss >> material.specular.b;
		}
		if (prefix == "Ns"){
			ss >> material.shininess;
		}
		if (prefix == "map_Kd"){
			map_KdFound = true;
			std::getline(ss, texturePathString);
			texturePathString.erase(0,1);
			std::cout << texturePathString << "\n";
		}
	}
	if (map_KdFound){
		std::ifstream textureFile(texturePathString);
		if (!textureFile.is_open()) {
			std::cout << "Texture File Not Found.\n";
			material.texture->LoadTexture("Textures/MISSING_TEXTURE.png");
		}
		else {
			std::cout << "Texture File Found\n";
			char* texturePath = texturePathString.data();
			material.texture->LoadTexture(texturePath);
		}
	}
	return material;
}