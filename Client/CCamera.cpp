#include "pch.h"
#include "CCamera.h"
#include "CObject.h"
#include "CCore.h"
#include "CKeyMgr.h"
#include "CTimeMgr.h"

CCamera::CCamera()
	: m_vLookAt{}, m_vCurLookAt{}, m_vPrevLookAt{},
	  m_pTargetObj{}, m_vDiff{}, m_fAccTime{ 0 }, m_fMoveDIst{ 0 },
	  m_fTime{ 1.f }, m_fSpeed{ 0 }, m_fStartSpeed{ 0 }
{

}
CCamera::~CCamera()
{

}

void CCamera::update()
{
	if (m_pTargetObj)
	{
		if (m_pTargetObj->IsDead())
		{
			m_pTargetObj = nullptr;
		}
		{
			m_vLookAt = m_pTargetObj->GetPos();
		}
	}
	// 화면 중앙좌표와 카메라 LookAt 좌표간의 차이값 계산
	CalDiff();
}

void CCamera::CalDiff()
{

	//Vec2 vLookDir = m_vLookAt - m_vPrevLookAt;
	// m_vLookAt이 바뀌었을 때만 이동 수행
	if (m_vLookAt != m_vCurLookAt)
	{
		m_fAccTime += fDT;
		m_fSpeed = ((-1) * m_fStartSpeed / m_fTime) * m_fAccTime + m_fStartSpeed;
		if (m_fTime < m_fAccTime)
		{
			m_vCurLookAt = m_vLookAt;
		}
		else
		{
			Vec2 vLookDir = m_vLookAt - m_vPrevLookAt;
			m_vCurLookAt = m_vPrevLookAt + vLookDir.SetNormalized() * m_fSpeed * fDT;
		}
	}

	Vec2 vResolution = CCore::GetInstance()->GetResolution();
	Vec2 vCenter = vResolution / 2;
	m_vDiff = m_vCurLookAt - vCenter;
	m_vPrevLookAt = m_vCurLookAt; 

}
	//if (fDistance != 0)
	//{	
	//	// ====================
	//	// 1. 시간으로 막는방법
	//	// ====================
	//	m_fAcc += fDT;

	//	if (fTime < m_fAcc)
	//	{
	//		m_vCurLookAt = m_vLookAt;
	//		m_fAcc = 0;
	//		m_fMoveDIst = 0;
	//	}
	//	else
	//	{
	//		m_vCurLookAt = m_vPrevLookAt + vLookDir.SetNormalized() * fSpeed * fDT;
	//	}

		// ==================
		// 2. 거리로 막는 방법
		// ==================ㅍ
		/*Vec2 vNorm = vLookDir.SetNormalized();
		float fMoveDist = 500.f * fDT;

		if (fLen < fMoveDist)
		{
			m_vCurLookAt = m_vLookAt;
		}
		else
		{
			m_vCurLookAt = m_vPrevLookAt + vNorm * fMoveDist;
		}*/


