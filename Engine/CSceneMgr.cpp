#include "pch.h"
#include "CSceneMgr.h"
#include "CScene.h"

CSceneMgr::CSceneMgr()
	: m_arrScene{ nullptr }, m_pCurScene{ nullptr }
{
}

CSceneMgr::~CSceneMgr()
{
	// 씬 전부 삭제
	for (UINT i = 0; i < (UINT)SCENE_TYPE::LAST; i++)
	{
		if (m_arrScene[i] != nullptr)
		{
			delete m_arrScene[i];
		}
	}
}

void CSceneMgr::update()
{
	m_pCurScene->update();
	m_pCurScene->finalupdate();
}

void CSceneMgr::render(HDC _dc)
{
	m_pCurScene->render(_dc);
}

CPlayer* CSceneMgr::GetCurPlayer()
{
	const vector<CObject*>& vecPlayer = CSceneMgr::GetInstance()->GetCurScene()->GetGroupObject(GROUP_TYPE::PLAYER);
	CPlayer* pPlayer = (CPlayer*)vecPlayer[0];
	return pPlayer;
}

void CSceneMgr::ChangeScene(SCENE_TYPE _eNext)
{
	m_pCurScene->Exit();

	m_pCurScene = m_arrScene[(UINT)_eNext];

	m_pCurScene->Enter();
}
