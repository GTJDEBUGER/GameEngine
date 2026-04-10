#pragma once
#include <string>
#include <vector>

//-----------------------------------------------------------------------------------------------
struct GlTF_Asset {
public:
	std::string m_version;
	std::string m_generator;
};

struct GlTF_Buffer {
public:
	std::string m_name;
	std::vector<unsigned char> m_data;
	std::string m_uri;
};

struct GlTF_BufferView {
public:
	std::string m_name;
	int m_bufferIndex;
	size_t m_byteOffset;
	size_t m_byteLength;
	size_t m_byteStride;
	int m_target;
};