#include "pch.h"
#include "CAnimation.h"
#include "CTexture.h"
#include "CAnimator.h"
#include "CObject.h"
#include "CTimeMgr.h"
#include "CCamera.h"

CAnimation::CAnimation()
	: m_strName{}, m_pAnimator{}, m_vecFrm{}, m_pTex{}, m_iCurFrm{ 0 }, m_fAcc{ 0 }, m_bFinish{false}
{
}

CAnimation::CAnimation(const wstring& _strName, CAnimator* _pAnimator)
	: m_strName{ _strName }, m_pAnimator{ _pAnimator }, m_vecFrm{}, m_pTex{}, m_iCurFrm{ 2 }, m_fAcc{ 0 }, m_bFinish{ false }
{
}

CAnimation::~CAnimation()
{
}

void CAnimation::SetFrame(int _iFrameId)
{
	m_fAcc = 0.f;
	m_iCurFrm = _iFrameId;
	m_bFinish = false;
}

void CAnimation::update()
{
	if (m_bFinish) return;

	m_fAcc += fDT;

	if (m_vecFrm[m_iCurFrm].fDuration < m_fAcc)
	{
		m_fAcc -= m_vecFrm[m_iCurFrm].fDuration;

		m_iCurFrm++;

		if (m_vecFrm.size() <= m_iCurFrm)
		{
			m_iCurFrm = -1;
			m_bFinish = true;
		}
	}
}

void CAnimation::render(HDC _dc)
{
	if (m_bFinish) return;

	CObject* pOwner = m_pAnimator->GetOwner();
	Vec2 vPos = pOwner->GetPos();
	vPos = vPos + m_vecFrm[m_iCurFrm].vOffset;
	
	vPos = CCamera::GetInstance()->GetRenderPos(vPos);

	TransparentBlt(_dc
			, (int)(vPos.x - m_vecFrm[m_iCurFrm].vSliceSize.x / 2)
			, (int)(vPos.y - m_vecFrm[m_iCurFrm].vSliceSize.y / 2)
			, (int)m_vecFrm[m_iCurFrm].vSliceSize.x
			, (int)m_vecFrm[m_iCurFrm].vSliceSize.y
			, m_pTex->GetDC()
			, (int)m_vecFrm[m_iCurFrm].vLT.x
			, (int)m_vecFrm[m_iCurFrm].vLT.y
			, (int)m_vecFrm[m_iCurFrm].vSliceSize.x
			, (int)m_vecFrm[m_iCurFrm].vSliceSize.y
			, RGB(144, 176, 216));
}

void CAnimation::Create(CTexture* _pTex, Vec2 _vLT, Vec2 _vSliceSize, Vec2 _vStep, float _fDuration, int _iFrameCount)
{

	m_pTex = _pTex;

	tAnimFrm frm = {};
	frm.fDuration = _fDuration;
	frm.vSliceSize = _vSliceSize;
	m_vecFrm.reserve(_iFrameCount);

	for (int i = 0; i < _iFrameCount; i++)
	{
		frm.vLT = _vLT + (_vStep * (float)i);

		m_vecFrm.push_back(frm);
	}
}
