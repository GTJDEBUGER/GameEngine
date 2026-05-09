#pragma once
#include "Engine/Math/IntVec3.hpp"
#include <string>

//------------------------------------------------------------------------------------------------
struct ID3D11Texture3D;
struct ID3D11ShaderResourceView;

//------------------------------------------------------------------------------------------------
class Texture3D
{
	friend class Renderer; // Only the Renderer can create new Texture3D objects!

private:
	Texture3D(); // can't instantiate directly; must ask Renderer to do it for you
	Texture3D(Texture3D const& copy) = delete; // No copying allowed!  This represents GPU memory.
	~Texture3D();

public:
	IntVec3			   GetDimensions() const { return m_dimensions; }
	std::string const& GetImageFilePath() const { return m_name; }

protected:
	std::string			      m_name;			// Can't be char const* -- store a copy, in case it was temporary
	IntVec3				      m_dimensions;

	ID3D11Texture3D*          m_texture = nullptr;
	ID3D11ShaderResourceView* m_shaderResourceView = nullptr;
};