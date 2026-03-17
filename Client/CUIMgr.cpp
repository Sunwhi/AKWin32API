#include "pch.h"
#include "CUIMgr.h"
#include "CScene.h"
#include "CSceneMgr.h"
#include "CUI.h"
#include "CKeyMgr.h"

CUIMgr::CUIMgr()
	: m_pFocusedUI{ nullptr }, m_pTargetedUI{ nullptr }, m_pFocusedParentUI{ nullptr }
{
}

CUIMgr::~CUIMgr()
{
}

void CUIMgr::update()
{
	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();
	const vector<CObject*>& vecUI = pCurScene->GetGroupObject(GROUP_TYPE::UI);

	bool bLbtnTap = KEY_TAP(KEY::LBTN);
	bool bLbtnAway = KEY_AWAY(KEY::LBTN);
	
	m_pFocusedParentUI = GetFocusedParent();
	if (m_pFocusedParentUI == nullptr) return;

	m_pTargetedUI = GetTargetedUI(m_pFocusedParentUI);

	if (m_pTargetedUI != nullptr)
	{
		m_pTargetedUI->MouseOn();

		if (bLbtnTap)
		{
			m_pTargetedUI->MouseLbtnDown();
			m_pFocusedUI = m_pTargetedUI;
		}
		else if (bLbtnAway)
		{
			m_pTargetedUI->MouseLbtnUp();

			if (m_pFocusedUI == m_pTargetedUI)
			{
				m_pTargetedUI->MouseLbtnClicked();
			}
			else
			{
				// 바깥에서 누르고 안에서 떼면 에러발생
				if (m_pFocusedUI != nullptr)
				{
					// 마우스 누르고 있던 UI랑 현재 버튼을 뗀 UI랑 다르면
					// 이전에 focused된 ui의 up 호출
					m_pFocusedUI->MouseLbtnUp();
				}
			}

			m_pFocusedUI = nullptr;
		}
	}
	else
	{
		// UI 밖에서 떼면 Focused 초기화, 모든 버튼 Up호출
		if (bLbtnAway)
		{

			// 바깥에서 눌렀다 바깥에서 떼면 에러발생
			if (m_pFocusedUI != nullptr)
			{
				// 누르고 있던 버튼의 Up 호출
				m_pFocusedUI->MouseLbtnUp();
			}

			// Focused 초기화
			m_pFocusedUI = nullptr;
			m_pTargetedUI = nullptr;
		}
	}

}

CUI* CUIMgr::GetTargetedUI(CUI* _pParentUI)
{
	// 1. 부모 UI 포함, 모든 자식들을 검사한다.
	CUI* pTargetUI = nullptr;

	static list<CUI*> queue;
	queue.clear();

	queue.push_back(_pParentUI);


	while (!queue.empty())
	{
		// 큐에서 데이터 하나 꺼내기
		CUI* pUI = queue.front();
		queue.pop_front();

		// 큐에서 꺼내온 UI가 Target인지 확인
		// 2. 타겟 UI들 중, 더 우선순위가 높은 기준은 더 낮은 계층의 자식 UI 
		if (pUI->IsMouseOn())
		{
			pTargetUI = pUI;
		}

		// 자식들을 queue뒤에 넣는다.
		const vector<CUI*>& vecChild = pUI->GetChildUI();
		if (!vecChild.empty())
		{
			for (size_t i = 0; i < vecChild.size(); i++)
			{
				queue.push_back(vecChild[i]);
			}
		}
	}

	return pTargetUI;
}

CUI* CUIMgr::GetFocusedParent()
{
	bool bLbtnTap = KEY_TAP(KEY::LBTN);

	if (!bLbtnTap) return nullptr;

	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();
	vector<CObject*>& vecUI =  pCurScene->GetUIGroup();

	CUI* pFocusedUI = m_pFocusedParentUI;

	vector<CObject*>::iterator target = vecUI.end();
	vector<CObject*>::iterator iter = vecUI.begin();

	for (; iter != vecUI.end(); iter++)
	{
		if (((CUI*)*iter)->IsMouseOn())
		{
			target = iter;
			pFocusedUI = (CUI*)*target;
		}
	}
	// 영역 밖이 눌렸을 때
	if (target == vecUI.end())
	{
		return nullptr;
	}

	vecUI.erase(target);
	vecUI.push_back((CObject*)pFocusedUI);


	return pFocusedUI;
}
