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

	~Vec2()
	{}
};