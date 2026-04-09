#include "pch.h"
#include "CUI.h"
#include "CKeyMgr.h"
#include "CSelectGDI.h"
#include "CCore.h"

CUI::CUI(bool _bCamAffected)
	:m_vecChildUI{}, m_pParentUI{ nullptr }, m_bCamAffected{ _bCamAffected }
	, m_bMouseOn{false}, m_bFocused{false}
{
}

CUI::CUI(const CUI& _other)
	: CObject(_other),
	  m_pParentUI{ nullptr },
	  m_bCamAffected{ _other.m_bCamAffected }, 
	  m_bMouseOn{ false },
	  m_bFocused{ false }
{
	for (size_t i = 0; i < _other.m_vecChildUI.size(); i++)
	{
		CUI* pUI = (CUI*)_other.m_vecChildUI[i]->CloneObj();
		AddChildUI(pUI);
	}
}

CUI::~CUI()
{
	Safe_Delete_Vec(m_vecChildUI);
}

void CUI::update()
{
	update_child();
}

void CUI::finalupdate()
{
	CObject::finalupdate();

	// UI의 최종 좌표를 구한다.
	m_vFinalPos = GetPos();

	if (GetParent())
	{
		m_vFinalPos += GetParent()->m_vFinalPos;
	}

	MouseOnCheck();

	finalupdate_child();
}

void CUI::render(HDC _dc)
{
	Vec2 vPos = GetFinalPos();
	Vec2 vScale = GetScale();

	if (m_bCamAffected)
	{
		vPos = CCamera::GetInstance()->GetRenderPos(vPos);
	}

	if (m_bFocused)
	{
		CSelectGDI select(_dc, PEN_TYPE::GREEN);

		Rectangle(_dc
			, (int)(vPos.x)
			, (int)(vPos.y)
			, (int)(vPos.x + vScale.x)
			, (int)(vPos.y + vScale.y));
	}
	else
	{
		Rectangle(_dc
			, (int)(vPos.x)
			, (int)(vPos.y)
			, (int)(vPos.x + vScale.x)
			, (int)(vPos.y + vScale.y));
	}

	// child ui render
	render_child(_dc);
}

CObject* CUI::CloneObj()
{
	return new CUI(*this);
}

void CUI::update_child()
{
	for (size_t i = 0; i < m_vecChildUI.size(); i++)
	{
		if(m_vecChildUI[i] != nullptr)
			m_vecChildUI[i]->update();
	}
}

void CUI::render_child(HDC _dc)
{
	for (size_t i = 0; i < m_vecChildUI.size(); i++)
	{
		if (m_vecChildUI[i] != nullptr)
			m_vecChildUI[i]->render(_dc);
	}
}

void CUI::finalupdate_child()
{
	for (size_t i = 0; i < m_vecChildUI.size(); i++)
	{
		if (m_vecChildUI[i] != nullptr)
			m_vecChildUI[i]->finalupdate();
	}
}

void CUI::MouseOnCheck()
{
	Vec2 vMousePos = MOUSE_POS;
	//vMousePos = CCamera::GetInstance()->GetRealPos(vMousePos); // 마우스 좌표를 screen에 고정시켜야하므로 getrealpos 안됨
	Vec2 vPos = GetFinalPos();
	Vec2 vScale = GetScale();

	if (vMousePos.x >= vPos.x && vMousePos.x <= vPos.x + vScale.x
		&& vMousePos.y >= vPos.y && vMousePos.y <= vPos.y + vScale.y)
	{
		m_bMouseOn = true;
	}
	else
	{
		m_bMouseOn = false;
	}
}

void CUI::MouseOn()
{
}

void CUI::MouseLbtnDown()
{
	SetFocusUI(true);
}

void CUI::MouseLbtnUp()
{
	SetFocusUI(false);
}

void CUI::MouseLbtnClicked()
{
}