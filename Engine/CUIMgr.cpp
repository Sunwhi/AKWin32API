#include "pch.h"
#include "CUIMgr.h"
#include "CScene.h"
#include "CSceneMgr.h"
#include "CUI.h"
#include "CKeyMgr.h"

CUIMgr::CUIMgr()
	: m_pFocusedChildUI{ nullptr }, m_pTargetedUI{ nullptr }, m_pFocusedParentUI{ nullptr }
{
}

CUIMgr::~CUIMgr()
{
}

void CUIMgr::update()
{
	bool bLbtnTap = KEY_TAP(KEY::LBTN);
	bool bLbtnAway = KEY_AWAY(KEY::LBTN);
	
	// 가장 부모 UI들중 현재 누르고 있는 UI를 가장 앞으로 가져온다.
	m_pFocusedParentUI = GetFocusedParent();
	if (m_pFocusedParentUI == nullptr) return;

	// 자식 UI 중 마우스가 올라가 있는 가장 자식을 가져온다.
	m_pTargetedUI = GetTargetedUI(m_pFocusedParentUI);

	if (m_pTargetedUI != nullptr)
	{
		m_pTargetedUI->MouseOn();

		if (bLbtnTap)
		{
			m_pTargetedUI->MouseLbtnDown();
			m_pFocusedChildUI = m_pTargetedUI;
		}
		else if (bLbtnAway)
		{
			m_pTargetedUI->MouseLbtnUp();

			if (m_pFocusedChildUI == m_pTargetedUI)
			{
				m_pTargetedUI->MouseLbtnClicked();
			}
			else
			{
				// 바깥에서 누르고 안에서 떼면 에러발생
				if (m_pFocusedChildUI != nullptr)
				{
					// 마우스 누르고 있던 UI랑 현재 버튼을 뗀 UI랑 다르면
					// 이전에 focused된 ui의 up 호출
					m_pFocusedChildUI->MouseLbtnUp();
				}
			}

			m_pFocusedChildUI = nullptr;
		}
	}
	else
	{
		// UI 밖에서 떼면 Focused 초기화, 모든 버튼 Up호출
		if (bLbtnAway)
		{

			// 바깥에서 눌렀다 바깥에서 떼면 에러발생
			if (m_pFocusedChildUI != nullptr)
			{
				// 누르고 있던 버튼의 Up 호출
				m_pFocusedChildUI->MouseLbtnUp();
			}

			// Focused 초기화
			m_pFocusedChildUI = nullptr;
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

	// 씬 전환시 clear해주지 않으면 존재하지 않는 m_pFocusedParentUI를 반환한다.
	CUI* pFocusedUI = m_pFocusedParentUI;

	if (!bLbtnTap) return pFocusedUI;

	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();
	vector<CObject*>& vecUI =  pCurScene->GetUIGroup();

	vector<CObject*>::iterator target = vecUI.end();
	vector<CObject*>::iterator iter = vecUI.begin();

	for (; iter != vecUI.end(); iter++)
	{
		if (((CUI*)*iter)->IsMouseOn())
		{
			target = iter;
		}
	}

	// 영역 밖이 눌렸을 때
	if (target == vecUI.end())
	{
		return nullptr;
	} 

	pFocusedUI = (CUI*)*target;

	vecUI.erase(target);
	vecUI.push_back(pFocusedUI);

	return pFocusedUI;
}

void CUIMgr::SetFocusedParent(CUI* _pUI)
{
	if (_pUI == nullptr || m_pFocusedParentUI == _pUI)
	{
		m_pFocusedParentUI = _pUI;
		return;
	}

	m_pFocusedParentUI = _pUI;

	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();
	vector<CObject*>& vecObj = pCurScene->GetUIGroup();

	vector<CObject*>::iterator iter = vecObj.begin();

	for (; iter != vecObj.end(); iter++)
	{
		if ((CUI*)(*iter) == _pUI)
		{
			break;
		}
	}

	vecObj.erase(iter);
	vecObj.push_back(m_pFocusedParentUI);
}

void CUIMgr::Clear()
{
	m_pFocusedChildUI = nullptr;
	m_pFocusedParentUI = nullptr;
	m_pTargetedUI = nullptr;
}
