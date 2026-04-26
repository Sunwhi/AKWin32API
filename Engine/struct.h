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
		float fLength = GetLength();
		x = x / fLength;
		y = y / fLength;

		return *this;
	}
	float Dot(const Vec2& _v) const 
	{
		return x * _v.x + y * _v.y;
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

	Vec2 operator-()
	{
		return Vec2(-x, -y);
	}
	Vec2 operator/(float _fDivide) const
	{
		return Vec2(x / _fDivide, y / _fDivide);
	}

	Vec2 operator+(const Vec2& _v) const
	{
		return Vec2(x + _v.x, y + _v.y);
	}

	Vec2 operator-(const Vec2& _v) const
	{
		return Vec2(x - _v.x, y - _v.y);
	}

	Vec2 operator*(float _iMul) const
	{
		return Vec2(x * _iMul, y * _iMul);
	}

	void operator*=(float _f)
	{
		x *= _f;
		y *= _f;
	}

	Vec2& operator+=(const Vec2& _v) 
	{
		this->x += _v.x;
		this->y += _v.y;
		return *this;
	}

	bool operator==(const Vec2& _v) const
	{
		return (x == _v.x) && (y == _v.y);
	}

	bool operator!=(const Vec2& _v) const
	{
		return (x != _v.x) || (y != _v.y);
	}
	~Vec2()
	{}
};

struct tTile
{
	int          iImgIdx = -1; // 비어있는 타일 기본값
	bool         bSolid = false;
};