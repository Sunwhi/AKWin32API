#include "pch.h"
#include "CCamera.h"
#include "CObject.h"
#include "CCore.h"
#include "CKeyMgr.h"
#include "CTimeMgr.h"
#include "CResMgr.h"
#include "CTexture.h"

CCamera::CCamera()
	: m_vLookAt{}, m_vCurLookAt{}, m_vPrevLookAt{},
	m_pTargetObj{}, m_vDiff{}, m_fMoveDIst{ 0 }, m_fMoveAccTime{ 0 },
	m_fTime{ 1.f }, m_fSpeed{ 0 }, m_fStartSpeed{ 0 },
	m_eCamEffect{ CAM_EFFECT::NONE }, m_pVeilTex{ nullptr }
	, m_fEffectAccTime{ 0 }, m_fAlpha{ 0 }, m_fEffectDuration{ 0 },
	m_fEffectSpeed{ 0 }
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
	Vec2 vResolution = CCore::GetInstance()->GetResolution();

	BLENDFUNCTION bf = {};

	bf.BlendOp = AC_SRC_OVER;
	bf.BlendFlags = 0;
	bf.AlphaFormat = AC_SRC_ALPHA;
	//bf.SourceConstantAlpha = 255;

	m_fEffectAccTime += fDT;
	if (m_fEffectAccTime < m_fEffectDuration)
	{
		if (m_eCamEffect == CAM_EFFECT::FADE_IN)
		{
			m_fAlpha -= m_fEffectSpeed * fDT;
		}
	}
	
	bf.SourceConstantAlpha = m_fAlpha;

	AlphaBlend(_dc
		, 0, 0
		, vResolution.x
		, vResolution.y
		, m_pVeilTex->GetDC()
		, 0, 0, vResolution.x, vResolution.y
		, bf);
}

void CCamera::CalDiff()
{

	//Vec2 vLookDir = m_vLookAt - m_vPrevLookAt;
	// m_vLookAt이 바뀌었을 때만 이동 수행
	if (m_vLookAt != m_vCurLookAt)
	{
		m_fMoveAccTime += fDT;

		// y = -x + a 형태로 속도를 계산한다. 서서히 느려짐.
		m_fSpeed = ((-1) * m_fStartSpeed / m_fTime) * m_fMoveAccTime + m_fStartSpeed;
		if (m_fTime < m_fMoveAccTime)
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


