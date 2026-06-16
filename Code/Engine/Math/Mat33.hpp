#pragma once

//-----------------------------------------------------------------------------------------------
struct Vec3;
struct Quaternion;

//-----------------------------------------------------------------------------------------------
struct Mat33 {
	enum { Ix, Iy, Iz, Jx, Jy, Jz, Kx, Ky, Kz };
	float m_values[9];

	Mat33();
	explicit Mat33(float const* nineValuesBasisMajor);
	explicit Mat33(Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D);

	static Mat33 const MakeOrientation(Quaternion const& q);
	static Mat33 const MakeSkewSymmetric(Vec3 const& vector);

	void Append(Mat33 const& appendThis); 
	void ScaleUniform(float uniformScale);
	void Invert();
	void Transpose();

	Vec3 const TransformVectorQuantity3D(Vec3 const& vectorQuantityXYZ) const;
	Mat33 const GetInverse() const;
	Mat33 const GetTranspose() const;
};