#include "pch.h"
#include "CBtnUI.h"
#include "CUI.h"

CBtnUI::CBtnUI(bool _bCamAffected)
	: CUI(_bCamAffected)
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
}