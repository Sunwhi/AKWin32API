#include "pch.h"
#include "CCamera.h"
#include "CObject.h"
#include "CCore.h"
#include "CKeyMgr.h"
#include "CTimeMgr.h"
#include "CResMgr.h"
#include "CTexture.h"

CCamera::CCamera()
	: m_vLookAt{}, m_vCurLookAt{},
	m_pTargetObj{}, m_vDiff{}, m_fMoveDIst{ 0 }, m_fMoveAccTime{ 0 },
	m_fTime{ 1.f }, m_fSpeed{ 0 }, m_fStartSpeed{ 0 },
	m_pVeilTex{ nullptr }
{

}
CCamera::~CCamera()
{

}

void CCamera::init()
{
	Vec2 vResolution = CCore::GetInstance()->GetResolution();

	m_pVeilTex = CResMgr::GetInstance()->CreateTexture(L"VeilTex", (UINT)vResolution.x, (UINT)vResolution.y);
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

void CCamera::render(HDC _dc)
{
	if (m_listCamEffect.empty())
		return;

	tCamEffect& tEffect = m_listCamEffect.front();


	float fRatio = 0.f;
	float fAlpha = 255.f;

	tEffect.fAccTime += fDT;
	fRatio = tEffect.fAccTime / tEffect.fDuration;

	if (fRatio < 0.f)
		fRatio = 0.f;
	if (fRatio > 1.f)
		fRatio = 1.f;

	if (tEffect.eCamEffect == CAM_EFFECT::FADE_IN)
	{
		fAlpha = 255.f * (1 - fRatio);
	}

	if (tEffect.eCamEffect == CAM_EFFECT::FADE_OUT)
	{
		fAlpha = 255.f * fRatio;
	}


	BLENDFUNCTION bf = {};

	bf.BlendOp = AC_SRC_OVER;
	bf.BlendFlags = 0;
	bf.AlphaFormat = 0;
	bf.SourceConstantAlpha = (int)fAlpha;

	AlphaBlend(_dc
		, 0, 0
		, m_pVeilTex->GetWidth()
		, m_pVeilTex->GetHeight()
		, m_pVeilTex->GetDC()
		, 0, 0
		, m_pVeilTex->GetWidth()
		, m_pVeilTex->GetHeight()
		, bf);


	if (tEffect.fDuration < tEffect.fAccTime)
	{
		m_listCamEffect.pop_front();
		return;
	}
}

void CCamera::CalDiff()
{
	float fDistance = 0.f;
	if(m_vLookAt != m_vCurLookAt)	fDistance = (m_vLookAt - m_vCurLookAt).GetLength();

	// m_vLookAt이 바뀌었을 때만 이동 수행
	if (fDistance > 0.001f) //m_vLookAt != m_vCurLookAt 부동소수점끼리 비교연산 금물
	{
		m_fMoveAccTime += fDT;

		// y = -x + a 형태로 속도를 계산한다. 서서히 느려짐.
		m_fSpeed = ((-1) * m_fStartSpeed / m_fTime) * m_fMoveAccTime + m_fStartSpeed;
		// 속도 음수 방어
		if (m_fSpeed < 0.f) m_fSpeed = 0.f;

		// 시간 지나면 강제로 맞춘다.
		if (m_fTime < m_fMoveAccTime)
		{
			m_vCurLookAt = m_vLookAt;
		}
		else
		{
			Vec2 vLookDir = m_vLookAt - m_vCurLookAt;
			m_vCurLookAt = m_vCurLookAt + vLookDir.SetNormalized() * m_fSpeed * fDT;
		}
	}
	else
	{
		m_vCurLookAt = m_vLookAt;
		m_fMoveAccTime = 0.f;
	}

	Vec2 vResolution = CCore::GetInstance()->GetResolution();
	Vec2 vCenter = vResolution / 2;
	m_vDiff = m_vCurLookAt - vCenter;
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


