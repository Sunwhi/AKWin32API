#pragma once

class CTimeMgr
{
	SINGLE(CTimeMgr);

private:
	LARGE_INTEGER	m_llPrevCount;
	LARGE_INTEGER	m_llCurCount;
	LARGE_INTEGER	m_llCurFreq;

	double			m_dDT;	// 프레임 사이의 시간 값
	double			m_dAcc;	// 1초 체크를 위한 누적 시간
	UINT			m_iCallCount;	// 함수 호출 회수 체크
	UINT			m_iFPS;		// 초당 호출 횟수

public:
	void Init();
	void update();
	void render(HDC _dc);

public:
	double GetDT()	{ return m_dDT; }
	float GetfDT() { return (float)m_dDT; }

};

