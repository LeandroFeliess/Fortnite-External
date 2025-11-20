#pragma once
#include <sstream>
#include <cmath>
#include <limits>
#include "Vector4D.hpp"

// Type definitions
typedef char int8;
typedef signed char sint8;
typedef unsigned char uint8;
typedef short int16;
typedef signed short sint16;
typedef unsigned short uint16;
typedef int int32;
typedef signed int sint32;
typedef unsigned int uint32;
typedef long long int64;
typedef long long sint64;
typedef unsigned long long uint64;

class Vector
{
public:
	float x, y, z;

	Vector(void)
	{
		Invalidate();
	}

	Vector(float X, float Y, float Z)
	{
		x = X;
		y = Y;
		z = Z;
	}

	Vector(const float* clr)
	{
		x = clr[0];
		y = clr[1];
		z = clr[2];
	}

	void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f)
	{
		x = ix; 
		y = iy; 
		z = iz;
	}

	bool IsValid() const
	{
		return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
	}

	void Invalidate()
	{
		x = y = z = std::numeric_limits<float>::infinity();
	}

	float& operator[](int i)
	{
		return ((float*)this)[i];
	}

	float operator[](int i) const
	{
		return ((float*)this)[i];
	}

	void Zero()
	{
		x = y = z = 0.0f;
	}

	bool operator==(const Vector& src) const
	{
		return (src.x == x) && (src.y == y) && (src.z == z);
	}

	bool operator!=(const Vector& src) const
	{
		return !(*this == src);
	}

	inline float Distance(const Vector& vector) const
	{
		return sqrt(
			(x - vector.x) * (x - vector.x) +
			(y - vector.y) * (y - vector.y) +
			(z - vector.z) * (z - vector.z));
	}

	Vector& operator+=(const Vector& v)
	{
		x += v.x; 
		y += v.y; 
		z += v.z;
		return *this;
	}

	Vector& operator-=(const Vector& v)
	{
		x -= v.x; 
		y -= v.y; 
		z -= v.z;
		return *this;
	}

	Vector& operator*=(float fl)
	{
		x *= fl;
		y *= fl;
		z *= fl;
		return *this;
	}

	Vector& operator*=(const Vector& v)
	{
		x *= v.x;
		y *= v.y;
		z *= v.z;
		return *this;
	}

	Vector& operator/=(float fl)
	{
		x /= fl;
		y /= fl;
		z /= fl;
		return *this;
	}

	Vector& operator+=(float fl)
	{
		x += fl;
		y += fl;
		z += fl;
		return *this;
	}

	Vector& operator-=(float fl)
	{
		x -= fl;
		y -= fl;
		z -= fl;
		return *this;
	}

	Vector operator+(const Vector& v) const
	{
		return Vector(x + v.x, y + v.y, z + v.z);
	}

	Vector operator-(const Vector& v) const
	{
		return Vector(x - v.x, y - v.y, z - v.z);
	}

	Vector operator*(float fl) const
	{
		return Vector(x * fl, y * fl, z * fl);
	}

	Vector operator*(const Vector& v) const
	{
		return Vector(x * v.x, y * v.y, z * v.z);
	}

	Vector operator/(float fl) const
	{
		return Vector(x / fl, y / fl, z / fl);
	}

	Vector operator+(float fl) const
	{
		return Vector(x + fl, y + fl, z + fl);
	}

	Vector operator-(float fl) const
	{
		return Vector(x - fl, y - fl, z - fl);
	}

	float Length() const
	{
		return sqrt(x * x + y * y + z * z);
	}

	float LengthSqr() const
	{
		return (x * x + y * y + z * z);
	}

	float DistTo(const Vector& vOther) const
	{
		Vector delta;
		delta.x = x - vOther.x;
		delta.y = y - vOther.y;
		delta.z = z - vOther.z;
		return delta.Length();
	}

	float DistToSqr(const Vector& vOther) const
	{
		Vector delta;
		delta.x = x - vOther.x;
		delta.y = y - vOther.y;
		delta.z = z - vOther.z;
		return delta.LengthSqr();
	}

	float Dot(const Vector& vOther) const
	{
		return (x * vOther.x + y * vOther.y + z * vOther.z);
	}

	Vector Cross(const Vector& vOther) const
	{
		return Vector(
			y * vOther.z - z * vOther.y,
			z * vOther.x - x * vOther.z,
			x * vOther.y - y * vOther.x);
	}

	Vector Normalize()
	{
		float length = Length();
		if (length > 0.0f)
		{
			*this /= length;
		}
		return *this;
	}
};
