#pragma once
#include <assert.h>

struct Vec2
{
	float x;
	float y;

	float GetLength()
	{
		return sqrt(x * x + y * y);
	}
	Vec2& SetNormalized()
	{
		assert(GetLength() != 0);

		x = x / GetLength();
		y = y / GetLength();

		return *this;
	}
	Vec2() 
		: x(0.f), y(0.f)
	{}

	Vec2(float _x, float _y)
		: x(_x), y(_y)
	{}

	Vec2(long _x, long _y)
		: x((float)_x), y((float)_y)
	{}

	Vec2(int _x, int _y) 
		: x((float)_x), y((float)_y)
	{}

	Vec2(const POINT& _point)
	{
		x = (float)_point.x;
		y = (float)_point.y;
	}

	Vec2 operator/(float _fDivide) const
	{
		return Vec2(x / _fDivide, y / _fDivide);
	}

	Vec2 operator+(const Vec2& _v) const
	{
		return Vec2(x + _v.x, y + _v.y);
	}

	Vec2 operator*(int _iMul) const
	{
		return Vec2(x * _iMul, y * _iMul);
	}

	~Vec2()
	{}
};