#include "pch.h"
#include "CKeyMgr.h"
#include "CCore.h"

int g_arrVK[(int)KEY::LAST] =
{
	VK_UP,//UP,
	VK_LEFT,//LEFT,
	VK_RIGHT,//RIGHT,
	VK_DOWN,//DOWN,
	
	'Q',
	'W',
	'E',
	'R',
	'T',
	'A',
	'S',
	'D',
	'F',
	'G',
	'Z',
	'X',
	'C',
	'V',
	'B',
	'N',
	'M',
	
	VK_MENU,//ALT,
	VK_CONTROL,//CTRL,
	VK_LSHIFT,//LSHIFT,
	VK_RETURN,//ENTER,
	VK_SPACE,//SPACE,
	VK_TAB,//TAB,
	VK_ESCAPE,//ESC,

	VK_LBUTTON,//좌 클릭
	VK_RBUTTON,//우 클릭

	VK_SCROLL,//스크롤
	
	VK_NUMPAD0,
	VK_NUMPAD1,
	VK_NUMPAD2,
	VK_NUMPAD3,
	VK_NUMPAD4,
	VK_NUMPAD5,
	VK_NUMPAD6,
	VK_NUMPAD7,
	VK_NUMPAD8,
	VK_NUMPAD9,
};
CKeyMgr::CKeyMgr()
	:m_bKeyPressed{ false }, m_iWheelDir{ 1 }
{
}
CKeyMgr::~CKeyMgr()
{

}
void CKeyMgr::Init()
{
	for (int i = 0; i < (int)KEY::LAST; i++)
	{
		m_vecKey.push_back(tKeyInfo{ KEY_STATE::NONE, false });
	}

}
void CKeyMgr::update()
{
	//HWND hMainWnd = CCore::GetInstance()->GetMainWindow();
	HWND hWnd = GetFocus();
	m_bKeyPressed = false;

	if (hWnd != nullptr)
	{
		for (int i = 0; i < (int)KEY::LAST; i++)
		{
			// 눌려있을 때
			if (GetAsyncKeyState(g_arrVK[i]) & 0x8000)
			{
				m_bKeyPressed = true;

				if (m_vecKey[i].bPrevPush)
				{
					m_vecKey[i].eKeyState = KEY_STATE::HOLD;
				}
				else
				{
					m_vecKey[i].eKeyState = KEY_STATE::TAP;
				}

				m_vecKey[i].bPrevPush = true;
			}
			// 눌려 있지 않을 때
			else
			{
				if (m_vecKey[i].bPrevPush)
				{
					m_vecKey[i].eKeyState = KEY_STATE::AWAY;
				}
				else
				{
					m_vecKey[i].eKeyState = KEY_STATE::NONE;
				}

				m_vecKey[i].bPrevPush = false;
			}
		}

		// 1. 윈도우 창 기준 순수 마우스 좌표 얻기
		POINT pt = {};
		GetCursorPos(&pt);
		ScreenToClient(CCore::GetInstance()->GetMainHwnd(), &pt);

		// 2. 타이틀 바와 테두리를 제외한 '순수 윈도우 도화지(Client Rect)' 크기 구하기
		RECT rt = {};
		GetClientRect(CCore::GetInstance()->GetMainHwnd(), &rt);
		float fClientWidth = (float)(rt.right - rt.left);
		float fClientHeight = (float)(rt.bottom - rt.top);

		// 3. 엔진 내부의 진짜 도화지(Backbuffer) 크기 구하기
		Vec2 vResolution = CCore::GetInstance()->GetResolution();

		// 4. 물리적 화면과 논리적 화면의 '오차 비율' 계산 (가장 중요 )
		// (만약 Client 넓이가 1920이고 Resolution이 1920이면 fRatioX는 딱 1.0이 됩니다)
		float fRatioX = vResolution.x / fClientWidth;
		float fRatioY = vResolution.y / fClientHeight;

		// 5. 마우스 좌표에 비율을 곱해서 엔진 내부 좌표계로 완벽히 동기화!
		m_vCurMousePos.x = (float)pt.x * fRatioX;
		m_vCurMousePos.y = (float)pt.y * fRatioY;
	}
	else
	{
		for (int i = 0; i < (int)KEY::LAST; i++)
		{
			m_vecKey[i].bPrevPush = false;

			if (m_vecKey[i].eKeyState == KEY_STATE::TAP || m_vecKey[i].eKeyState == KEY_STATE::HOLD)
			{
				m_vecKey[i].eKeyState = KEY_STATE::AWAY;
			}
			else if (m_vecKey[i].eKeyState == KEY_STATE::AWAY)
			{
				m_vecKey[i].eKeyState = KEY_STATE::NONE;
			}
		}
	}

}

// wheel dir 초기화
void CKeyMgr::ClearKeyState()
{
	m_iWheelDir = 0;
}
