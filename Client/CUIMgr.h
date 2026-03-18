#pragma once

class CUI;
class CUIMgr
{
	SINGLE(CUIMgr);

private:
	CUI* m_pTargetedUI;
	CUI* m_pFocusedChildUI;	// 마우스 왼쪽 버튼을 누르는 순간 조준되어 있던 UI (마우스 뗄 때까지 유지)

	CUI* m_pFocusedParentUI;

public:
	void update();	
	void SetFocusedParent(CUI* _pUI);
	void Clear();	// 씬 전환이 되면 멤버 변수들을 초기화해줘야 한다.

private:
	CUI* GetTargetedUI(CUI* _pParentUI);
	CUI* GetFocusedParent();

};

