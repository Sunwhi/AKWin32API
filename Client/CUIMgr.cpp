#include "pch.h"
#include "CUIMgr.h"
#include "CScene.h"
#include "CSceneMgr.h"
#include "CUI.h"
#include "CKeyMgr.h"

CUIMgr::CUIMgr()
{
}

CUIMgr::~CUIMgr()
{
}

void CUIMgr::update()
{
	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();
	vector<CObject*>& vecUI = pCurScene->GetGroupObject(GROUP_TYPE::UI);

	bool bLbtnTap = KEY_TAP(KEY::LBTN);
	bool bLbtnAway = KEY_AWAY(KEY::LBTN);
	
	for (size_t i = 0; i < vecUI.size(); i++)
	{
		CUI* pUI = static_cast<CUI*>(vecUI[i]);

		if (pUI->IsMouseOn())
		{
			pUI = GetTargetedUI(pUI);
		}

		if (pUI->IsMouseOn())
		{
			pUI->MouseOn();

			if (bLbtnTap)
			{
				pUI->MouseLbtnDown();
				pUI->m_bLbtnDown = true;
			}
			else if (bLbtnAway)
			{
				pUI->MouseLbtnUp();

				if (pUI->m_bLbtnDown)
				{
					pUI->MouseLbtnClicked();
				}
				pUI->m_bLbtnDown = false;
			}
		}
		else
		{
			if (bLbtnAway)
			{
				pUI->m_bLbtnDown = false;
			}
		}
	}
}

CUI* CUIMgr::GetTargetedUI(CUI* _pParentUI)
{
	// 1. 부모 UI 포함, 모든 자식들을 검사한다.
	// 2. 타겟 UI들 중, 더 우선순위가 높은 기준은 더 낮은 계층의 자식 UI 
	
	CUI* pTargetedUI = _pParentUI;
	vector<CUI*>& vecChild = _pParentUI->m_vecChildUI;

	for (size_t i = 0; i < vecChild.size(); i++)
	{
		if (vecChild[i]->IsMouseOn())
		{
			pTargetedUI = vecChild[i];
		}
	}

	return pTargetedUI;
}
