#include "pch.h"
#include "CTimeMgr.h"
#include <iostream>
#include "CCore.h"

CTimeMgr::CTimeMgr()
	: m_llCurCount{}, m_llPrevCount{}, m_llCurFreq{}, m_dDT{ 0. }, m_iCallCount{ 0 }, m_iFPS{ 0 }
{
}
CTimeMgr::~CTimeMgr()
{
}

void CTimeMgr::Init()
{
	// 시작 카운트
	QueryPerformanceCounter(&m_llPrevCount);

	// 초당 카운트 횟수
	QueryPerformanceFrequency(&m_llCurFreq);
}

// 이 함수를 들어올 때마다 1프레임으로 센다.
void CTimeMgr::update()
{
	QueryPerformanceCounter(&m_llCurCount);

	// 이전 프레임과 현재 프레임 카운팅 값의 차이를 구한다.
	// 1프레임이 몇초 걸렸는가?
	m_dDT = (double)(m_llCurCount.QuadPart - m_llPrevCount.QuadPart) / (double)m_llCurFreq.QuadPart;

	// 이전 카운트 값을 현재 카운트 값으로 갱신(다음 번에 계산을 위해서)
	m_llPrevCount = m_llCurCount;

#ifdef _DEBUG
	if (m_dDT > 1.f / 60.f)
	{
		m_dDT = 1.f / 60.f;
	}

#endif // _DEBUG

}

void CTimeMgr::render(HDC _dc)
{
	// 1초 카운트
	m_dAcc += m_dDT; // DT 누적
	// 프레임 세기
	m_iCallCount++;

	if (m_dAcc >= 1.f)
	{
		m_iFPS = m_iCallCount;

		m_iCallCount = 0;
		m_dAcc -= 1.0f;

		wchar_t szBuffer[255] = {};
		swprintf_s(szBuffer, L"FPS : %d, dDT : %f", m_iFPS, m_dDT);
		SetWindowText(CCore::GetInstance()->GetMainHwnd(), szBuffer);
	}
}

