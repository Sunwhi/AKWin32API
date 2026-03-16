#pragma once

class CUI;
class CUIMgr
{
	SINGLE(CUIMgr);

private:
	CUI* m_pTargetedUI;
	CUI* m_pFocusedUI;	// 마우스 왼쪽 버튼을 누르는 순간 조준되어 있던 UI (마우스 뗄 때까지 유지)
	CUI* m_pFocusedParentUI;

public:
	void update();

private:
	CUI* GetTargetedUI(CUI* _pParentUI);
	CUI* GetFocusedParent();
};

