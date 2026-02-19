#include "pch.h"
#include "CPlayer.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CMissile.h"
#include "CScene.h"
#include "CSceneMgr.h"
#include "CPlayerMissile.h"
#include "CTexture.h"
#include "CPathMgr.h"
#include "CCore.h"
CPlayer::CPlayer()
	: m_pTex{nullptr}
{
	// Texture ·Îµù
	m_pTex = new CTexture;
	
	wstring wstrPath = CPathMgr::GetInstance()->GetContentPath();
	wstrPath += L"texture\\Naruto.bmp";
	m_pTex->Load(wstrPath);

}

CPlayer::~CPlayer()
{
	if(m_pTex != nullptr)
		delete m_pTex;
}

void CPlayer::update()
{
	Vec2 curPos = GetPos();
	if (KEY_HOLD(KEY::W))
	{
		curPos.y -= 200 * fDT;
	}
	if (KEY_HOLD(KEY::S))
	{
		curPos.y += 200 * fDT;
	}
	if (KEY_HOLD(KEY::A))
	{
		curPos.x -= 200 * fDT;
	}
	if (KEY_HOLD(KEY::D))
	{
		curPos.x += 200 * fDT;
	}
	if (KEY_TAP(KEY::SPACE))
	{
		CreateMissile();
	}
	SetPos(curPos);
}

void CPlayer::render(HDC _dc)
{
	int iWidth = m_pTex->Width();
	int iHeight = m_pTex->Height();

	Vec2 vPos = GetPos();

	/*BitBlt(_dc
		,(int)(vPos.x - (float)iWidth / 2), (int)(vPos.y - (float)iHeight / 2)
		,iWidth, iHeight
		,m_pTex->GetDC()
		,0, 0, SRCCOPY);*/

	TransparentBlt(_dc
		, (int)(vPos.x - (float)iWidth / 2), (int)(vPos.y - (float)iHeight / 2)
		, iWidth, iHeight
		, m_pTex->GetDC()
		, 0, 0
		,iWidth, iHeight
		,RGB(144,176,216));
}

void CPlayer::CreateMissile()
{
	CMissile* pMissile = new CPlayerMissile;
	pMissile->SetPos(Vec2(GetPos().x, GetPos().y - GetScale().y / 2));
	pMissile->SetScale(Vec2(15.f, 15.f));
	pMissile->SetSpeed(500.f);
	pMissile->SetDir(Vec2(5,3));
	CScene* curScene = CSceneMgr::GetInstance()->GetCurScene();
	curScene->AddObject(pMissile, GROUP_TYPE::MISSILE);
}
