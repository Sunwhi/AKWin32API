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
};
CKeyMgr::CKeyMgr()
	:m_bKeyPressed{false}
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

		// Mouse 위치 계산
		POINT ptCursor;
		GetCursorPos(&ptCursor);
		ScreenToClient(CCore::GetInstance()->GetMainHwnd(), &ptCursor);

		m_vCurMousePos = ptCursor;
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
