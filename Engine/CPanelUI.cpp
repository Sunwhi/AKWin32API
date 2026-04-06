#include "pch.h"
#include "CPanelUI.h"
#include "CUI.h"
#include "CKeyMgr.h"
#include "CTimeMgr.h"
#include "CCamera.h"

CPanelUI::CPanelUI(bool _bCamAffected)
	: CUI(_bCamAffected), m_vDragStart{}, m_vMouseOffset{}
{
}

CPanelUI::~CPanelUI()
{
}

void CPanelUI::update()
{
	CUI::update();

	if (IsFocused())
	{
		Vec2 vCurPos = GetPos();
		Vec2 vDiff = MOUSE_POS - m_vDragStart;
		SetPos(vCurPos + vDiff); // 조금조금 한 프레임씩 더한다. 이번에 깔짝 움직인 만큼 더한다.

		m_vDragStart = MOUSE_POS;
		//vCurPos가 마우스와 같이 이동한 지점이 아니라 제일 처음의 위치이기 때문에 아래 SetPos를 수행했을 때 이동하지 않는다. 
		//Vec2 vDiff = m_vCurMousePos - vCurPos; 
	}
}

CObject* CPanelUI::CloneObj()
{
	return new CPanelUI(*this);
}

void CPanelUI::MouseOn()
{
}

void CPanelUI::MouseLbtnDown()
{
	CUI::MouseLbtnDown();
	m_vDragStart = MOUSE_POS;
}

void CPanelUI::MouseLbtnUp()
{
	CUI::MouseLbtnUp();
 }

void CPanelUI::MouseLbtnClicked()
{
}
