#pragma once
#include <random>
class CRandomMgr
{
	SINGLE(CRandomMgr);

private:
	std::mt19937 m_Gen;

public:

	int GetInt(int _min, int _max)
	{
		std::uniform_int_distribution<int> dist(_min, _max);
		return dist(m_Gen);
	}
	float GetFloat(float _min, float _max)
	{
		std::uniform_real_distribution<float> dist(_min, _max);
		return dist(m_Gen);
	}
	std::mt19937& GetGen() { return m_Gen; }
};

