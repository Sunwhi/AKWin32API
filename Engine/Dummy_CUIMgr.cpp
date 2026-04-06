// 강의 코드 저장용
//#include "_CUIMgr.h"
//#include "pch.h"
//#include "CUIMgr.h"
//#include "CScene.h"
//#include "CSceneMgr.h"
//#include "CUI.h"
//#include "CKeyMgr.h"
//
//CUIMgr::CUIMgr()
//{
//}
//
//CUIMgr::~CUIMgr()
//{
//}
//
//void CUIMgr::update()
//{
//	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();
//	vector<CObject*>& vecUI = pCurScene->GetGroupObject(GROUP_TYPE::UI);
//
//	bool bLbtnTap = KEY_TAP(KEY::LBTN);
//	bool bLbtnAway = KEY_AWAY(KEY::LBTN);
//
//	for (size_t i = 0; i < vecUI.size(); i++)
//	{
//		CUI* pUI = static_cast<CUI*>(vecUI[i]);
//
//		pUI = GetTargetedUI(pUI);
//
//		if (pUI != nullptr)
//		{
//			pUI->MouseOn();
//
//			if (bLbtnTap)
//			{
//				pUI->MouseLbtnDown();
//				pUI->m_bLbtnDown = true;
//			}
//			else if (bLbtnAway)
//			{
//				pUI->MouseLbtnUp();
//
//				if (pUI->m_bLbtnDown)
//				{
//					pUI->MouseLbtnClicked();
//				}
//
//				// 왼쪽 버튼 떼면, 눌렸던 체크를 다시 해제한다.
//				pUI->m_bLbtnDown = false;
//			}
//		}
//	}
//}
//
//CUI* CUIMgr::GetTargetedUI(CUI* _pParentUI)
//{
//	bool bLbtnAway = KEY_AWAY(KEY::LBTN);
//
//	// 1. 부모 UI 포함, 모든 자식들을 검사한다.
//	CUI* pTargetUI = nullptr;
//
//	static list<CUI*> queue;
//	static vector<CUI*> vecNoneTarget;
//	queue.clear();
//	vecNoneTarget.clear();
//
//	queue.push_back(_pParentUI);
//
//
//	while (!queue.empty())
//	{
//		// 큐에서 데이터 하나 꺼내기
//		CUI* pUI = queue.front();
//		queue.pop_front();
//
//		// 큐에서 꺼내온 UI가 Target인지 확인
//		// 2. 타겟 UI들 중, 더 우선순위가 높은 기준은 더 낮은 계층의 자식 UI 
//		if (pUI->IsMouseOn())
//		{
//			if (pTargetUI != nullptr)
//			{
//				if (bLbtnAway)
//					pTargetUI->m_bLbtnDown = false;
//			}
//
//			pTargetUI = pUI;
//		}
//		else
//		{
//			vecNoneTarget.push_back(pUI);
//		}
//
//		const vector<CUI*>& vecChild = pUI->GetChildUI();
//		if (!vecChild.empty())
//		{
//			for (size_t i = 0; i < vecChild.size(); i++)
//			{
//				queue.push_back(vecChild[i]);
//			}
//		}
//	}
//
//	if (bLbtnAway)
//	{
//		for (size_t i = 0; i < vecNoneTarget.size(); i++)
//		{
//			vecNoneTarget[i]->m_bLbtnDown = false;
//		}
//	}
//
//	return pTargetUI;
//}
