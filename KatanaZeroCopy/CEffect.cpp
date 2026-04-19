#include "pch.h"
#include "CEffect.h"
#include "CAnimator.h"
#include "CAnimation.h"
#include "CResMgr.h"

CEffect::CEffect()
	:CObject(), m_pAnimator{nullptr}
{
}

CEffect::CEffect(const wstring& _strAnimation, Vec2 _vPos, Vec2 _vScale, int _iDir)
	:CObject(_vPos,_vScale), m_pAnimator{nullptr}
{
	CAnimation* pAnim = nullptr;
	CAnimation* pAnim2 = nullptr;

	m_pAnimator = new CAnimator(this);
	m_pAnimator->SetDir(_iDir);

	CTexture* pTexJumpcloud = CResMgr::GetInstance()->LoadTexture(L"player_jumpcloud_anim", L"texture\\character\\player\\player_jumpcloud.png", RGB(255, 255, 255));
	CTexture* pTexLandcloud = CResMgr::GetInstance()->LoadTexture(L"player_landcloud_anim", L"texture\\character\\player\\player_landcloud.png", RGB(255, 255, 255));
	CTexture* pTexStompercloud = CResMgr::GetInstance()->LoadTexture(L"player_stompercloud_anim", L"texture\\character\\player\\player_stompercloud1.png", RGB(255, 255, 255));
	CTexture* pTexStompercloud2 = CResMgr::GetInstance()->LoadTexture(L"player_stompercloud2_anim", L"texture\\character\\player\\player_stompercloud2.png", RGB(255, 255, 255));

	m_pAnimator->CreateAnimation(L"player_jumpcloud", pTexJumpcloud, Vec2(0.f, 0.f), Vec2(32.f, 51.f), Vec2(32.f, 0.f), Vec2(0.f, 0.f), 0.1f, 4);
	m_pAnimator->CreateAnimation(L"player_landcloud", pTexLandcloud, Vec2(0.f, 0.f), Vec2(50.f, 14.f), Vec2(50.f, 0.f), Vec2(0.f, 0.f), 0.1f, 7);
	m_pAnimator->CreateAnimation(L"player_stompercloud1", pTexStompercloud, Vec2(0.f, 0.f), Vec2(56.f, 23.f), Vec2(56.f, 0.f), Vec2(0.f, 0.f), 0.04f, 10);
	m_pAnimator->CreateAnimation(L"player_stompercloud2", pTexStompercloud2, Vec2(0.f, 0.f), Vec2(56.f, 23.f), Vec2(56.f, 0.f), Vec2(0.f, 0.f), 0.04f, 10);

	//m_pAnimator->FindAnimation(L"player_jumpcloud")->Save(L"animation_data\\jumpcloud.anim");
	//m_pAnimator->FindAnimation(L"player_landcloud")->Save(L"animation_data\\landcloud.anim");
	//m_pAnimator->FindAnimation(L"player_stompercloud1")->Save(L"animation_data\\stompercloud1.anim");
	//m_pAnimator->FindAnimation(L"player_stompercloud2")->Save(L"animation_data\\stompercloud2.anim");

	//m_pAnimator->LoadAnimation(L"animation_data\\jumpcloud.anim", RGB(255, 255, 255));
	//m_pAnimator->LoadAnimation(L"animation_data\\landcloud.anim", RGB(255, 255, 255));
	//m_pAnimator->LoadAnimation(L"animation_data\\stompercloud1.anim", RGB(255, 255, 255));
	//m_pAnimator->LoadAnimation(L"animation_data\\stompercloud2.anim", RGB(255, 255, 255)s);

	// stompercloud 흩날리는 애니메이션 효과 주기
	pAnim = m_pAnimator->FindAnimation(L"player_stompercloud1");
	pAnim2 = m_pAnimator->FindAnimation(L"player_stompercloud2");

	for (int i = 0; i < 10; i++)
	{
		tAnimFrm& frame = pAnim->GetFrame(i);
		tAnimFrm& frame2 = pAnim2->GetFrame(i);

		if (_iDir == 1)
		{
			frame.vOffset.x = i * 2.f;
			frame2.vOffset.x = i * 2.5f;
		}
		else if (_iDir == -1)
		{
			frame.vOffset.x = i * -2.f;
			frame2.vOffset.x = i * -2.5f;
		}
	}

	pAnim = m_pAnimator->FindAnimation(_strAnimation);
	pAnim->SetName(_strAnimation);
	AddComponent(m_pAnimator);

	m_pAnimator->Play(_strAnimation, false);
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