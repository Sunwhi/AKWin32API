#include "pch.h"
#include "CEffect.h"
#include "CAnimator.h"
#include "CAnimation.h"
#include "CResMgr.h"

CEffect::CEffect()
	:CObject(), m_pAnimator{nullptr}
{
}

CEffect::CEffect(Vec2 _vPos, Vec2 _vScale)
	:CObject(_vPos,_vScale), m_pAnimator{nullptr}
{
	CTexture* pTexJumpcloud = CResMgr::GetInstance()->LoadTexture(L"player_jumpcloud_anim", L"texture\\character\\player\\player_jumpcloud.bmp", RGB(255, 0, 255));

	m_pAnimator = new CAnimator(this);

	m_pAnimator->CreateAnimation(L"player_jumpcloud", pTexJumpcloud, Vec2(0.f, 0.f), Vec2(32.f, 51.f), Vec2(32.f, 0.f), Vec2(0.f, 0.f), 0.1f, 4);
	CAnimation* pAnim = m_pAnimator->FindAnimation(L"player_jumpcloud");
	pAnim->SetName(L"player_jumpcloud");
	AddComponent(m_pAnimator);

	m_pAnimator->Play(L"player_jumpcloud", false);
}

CEffect::~CEffect()
{
}


void CEffect::update()
{
	CAnimation* pCurAnim = m_pAnimator->GetCurAnim();
	if (pCurAnim->IsFinish())
	{
		EvDeleteObject(this);
	}
}

CObject* CEffect::CloneObj()
{
	return new CEffect();
}