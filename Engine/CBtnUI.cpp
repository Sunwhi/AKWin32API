#include "pch.h"
#include "CBtnUI.h"
#include "CUI.h"

CBtnUI::CBtnUI(bool _bCamAffected)
	: CUI(_bCamAffected), m_pFunc{}, m_param1{}, m_param2{}
	, m_pSceneFunc{}, m_pSceneInst{}
{
}

CBtnUI::~CBtnUI()
{
}

CObject* CBtnUI::CloneObj()
{
	return new CBtnUI(*this);
}

void CBtnUI::MouseOn()
{
}

void CBtnUI::MouseLbtnDown()
{
	CUI::MouseLbtnDown();
}

void CBtnUI::MouseLbtnUp()
{
	CUI::MouseLbtnUp();
}

void CBtnUI::MouseLbtnClicked()
{
	if (m_pFunc != nullptr)
	{
		m_pFunc(m_param1, m_param2);
	}

	if (m_pSceneFunc && m_pSceneInst)
	{
		(m_pSceneInst->*m_pSceneFunc)();
	}
}