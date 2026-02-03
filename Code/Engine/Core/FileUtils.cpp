#include "Engine/Core/FileUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

//-----------------------------------------------------------------------------------------------
int FileReadToBuffer(std::vector<uint8_t>& outBuffer, const std::string& filename)
{
	FILE* file = nullptr;
	errno_t err = fopen_s(&file, filename.c_str(), "rb");
	if (err != 0 || file == nullptr) {
		GUARANTEE_OR_DIE(false, "Failed to open file or file not exist! -> " + filename);
		return -1;
	}
	fseek(file, 0, SEEK_END);
	size_t fileSize = ftell(file);
	rewind(file);
	outBuffer.resize(fileSize);
	size_t bytesRead = fread(outBuffer.data(), sizeof(uint8_t), fileSize, file);
	if (bytesRead != fileSize) {
		fclose(file);
		GUARANTEE_OR_DIE(false, "Failed to read whole file! -> " + filename);
		return -1;
	}
	fclose(file);
	return static_cast<int>(bytesRead);
}


//-----------------------------------------------------------------------------------------------
int FileReadToString(std::string& outString, const std::string& filename)
{
	std::vector<uint8_t> buffer;
	int bytesRead = FileReadToBuffer(buffer, filename);
	if (bytesRead <= 0) {
		return -1;
	}
	outString.assign(buffer.begin(), buffer.end());
	outString.push_back('\0');
	return bytesRead;
}