#include "pch.h"
#include "CPalleteUI.h"
#include "CTexture.h"
#include "CSelectGDI.h"
#include "CKeyMgr.h"
#include "CTimeMgr.h"
#include "CScene_Tool.h"
#include "CSceneMgr.h"
#include "CScene.h"

CPalleteUI::CPalleteUI(bool _bCamAffected)
	: CUI(_bCamAffected), m_pTex{ nullptr }, m_vScroll{}, m_iTileSize{ 36 }, m_iClickedIdx{ -1 }, m_eBGColor{ BACKGROUND_COLOR::WHITE }
{
}

CPalleteUI::~CPalleteUI()
{
}

void CPalleteUI::update()
{
	update_scroll();

	if (m_pTex != nullptr)
	{
		Vec2 vMousePos = MOUSE_POS;
		Vec2 vPos = GetFinalPos();
		Vec2 vRenderPos = GetRenderPos(vPos);
		Vec2 vScale = GetScale();
		int iTexWidth = m_pTex->GetWidth();
		int iTexHeight = m_pTex->GetHeight();

		if (IsMouseOn())
		{
			// 마우스 위치가 Texture의 안에 있을 때
			if (vMousePos.x > vRenderPos.x && vMousePos.x < vRenderPos.x + iTexWidth
				&& vMousePos.y > vRenderPos.y && vMousePos.y < vRenderPos.y + iTexHeight)
			{
				// Texture의 renderpos를 원점으로 잡았을 때 mouse의 위치가 어디인지로 계산한다.
				Vec2 vTexRelativeMousePos = vMousePos - vRenderPos;

				// 마우스 위치가 가리키는 Texture의 grid index
				int iXGridIdx = (int)vTexRelativeMousePos.x / m_iTileSize;
				int iYGridIdx = (int)vTexRelativeMousePos.y / m_iTileSize;

				int iXGridCount = iTexWidth / m_iTileSize;
				if (KEY_HOLD(KEY::LBTN) || KEY_TAP(KEY::RBTN))
				{
					m_iClickedIdx = iXGridCount * iYGridIdx + iXGridIdx;
				}
			}
		}
	}
}


void CPalleteUI::update_scroll()
{
	if (KEY_HOLD(KEY::LEFT))
	{
		m_vScroll.x -= 300.f * fDT;
	}
	if (KEY_HOLD(KEY::UP))
	{
		m_vScroll.y -= 300.f * fDT;
	}
	if (KEY_HOLD(KEY::RIGHT))
	{
		m_vScroll.x += 300.f * fDT;
	}
	if (KEY_HOLD(KEY::DOWN))
	{
		m_vScroll.y += 300.f * fDT;
	}

	if (KEY_TAP(KEY::B))
	{
		m_eBGColor = BACKGROUND_COLOR::BLACK;
	}
	if (KEY_TAP(KEY::N))
	{
		m_eBGColor = BACKGROUND_COLOR::WHITE;
	}
}

void CPalleteUI::render(HDC _dc)
{
	if (m_eBGColor == BACKGROUND_COLOR::BLACK)
	{
		CSelectGDI gdi(_dc, BRUSH_TYPE::BLACK);
		CUI::render(_dc);
	}
	else if (m_eBGColor == BACKGROUND_COLOR::WHITE)
	{
		CSelectGDI gdi(_dc, BRUSH_TYPE::WHITE);
		CUI::render(_dc);
	}

	if (m_pTex != nullptr)
	{
		wstring& path = m_pTex->GetRelativePath();
		/////////////////
		// Texture 그리기
		/////////////////
		static BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
		Vec2 vPos = GetFinalPos();
		Vec2 vScale = GetScale();

		// clip 범위. 이 안쪽만 그린다.
		HRGN hRgn = CreateRectRgn((int)vPos.x, (int)vPos.y, (int)vPos.x + (int)vScale.x, (int)vPos.y + (int)vScale.y);
		SelectClipRgn(_dc, hRgn);

		vPos = GetRenderPos(vPos);
		int iWidth = m_pTex->GetWidth();
		int iHeight = m_pTex->GetHeight();
		AlphaBlend(_dc
			, (int)vPos.x, (int)vPos.y, iWidth, iHeight
			, m_pTex->GetDC()
			, 0, 0, iWidth, iHeight
			, bf);


		/////////////
		// Grid그리기
		/////////////
		CSelectGDI gdi = CSelectGDI(_dc, PEN_TYPE::SOFTBLUE);
		CSelectGDI gdi2 = CSelectGDI(_dc, BRUSH_TYPE::HOLLOW);
		
		int iXGrid = m_pTex->GetWidth() / m_iTileSize;
		int iYGrid = m_pTex->GetHeight() / m_iTileSize;
		
		for (int i = 0; i < iXGrid; i++)
		{
			for (int j = 0; j < iYGrid; j++)
			{
				Rectangle(_dc,
					(int)vPos.x + i * m_iTileSize,
					(int)vPos.y + j * m_iTileSize,
					(int)vPos.x + (i + 1) * m_iTileSize,
					(int)vPos.y + (j + 1) * m_iTileSize);
			}
		}

		SelectClipRgn(_dc, nullptr);
		DeleteObject(hRgn);
	}
}

CUI* CPalleteUI::CloneObj()
{
    return nullptr;
}

