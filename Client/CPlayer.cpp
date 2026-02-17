#include "pch.h"
#include "CPlayer.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"


void CPlayer::update()
{
	Vec2 curPos = GetPos();
	if (KEY_HOLD(KEY::W))
	{
		curPos.y -= 200 * fDT;
	}
	if (KEY_HOLD(KEY::S))
	{
		curPos.y += 200 * fDT;
	}
	if (KEY_HOLD(KEY::A))
	{
		curPos.x -= 200 * fDT;
	}
	if (KEY_HOLD(KEY::D))
	{
		curPos.x += 200 * fDT;
	}
	if (KEY_TAP(KEY::SPACE))
	{
		CreateMissile();
	}
	SetPos(curPos);
}

void CPlayer::CreateMissile()
{

}
