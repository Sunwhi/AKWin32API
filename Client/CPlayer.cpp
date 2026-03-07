#include "pch.h"
#include "CPlayer.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CMissile.h"
#include "CScene.h"
#include "CSceneMgr.h"
#include "CPlayerMissile.h"
#include "CTexture.h"
#include "CPathMgr.h"
#include "CCore.h"
#include "CResMgr.h"
#include "CShootComponent.h"
#include "CObject.h"

//CObject* CPlayer::ObjClone()
//{
//	return new CPlayer(*this);
//}

CPlayer::CPlayer(Vec2 _vPos, Vec2 _vScale)
	: CObject(_vPos, _vScale)
{
}

CPlayer::~CPlayer()
{

}

