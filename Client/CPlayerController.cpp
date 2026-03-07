#include "pch.h"
#include "CPlayerController.h"
#include "CObject.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CSpreadShoot.h"

void CPlayerController::update()
{
	Vec2 curPos = m_pOwner->GetPos();

	if (KEY_HOLD(KEY::W))
	{
		curPos.y -= m_fSpeed * fDT;
	}
	if (KEY_HOLD(KEY::S))
	{
		curPos.y += m_fSpeed * fDT;
	}
	if (KEY_HOLD(KEY::A))
	{
		curPos.x -= m_fSpeed * fDT;
	}
	if (KEY_HOLD(KEY::D))
	{
		curPos.x += m_fSpeed * fDT;
	}
	if (KEY_TAP(KEY::SPACE))
	{
		CSpreadShoot* pSS = m_pOwner->GetComponent<CSpreadShoot>();
		if (pSS != nullptr)
		{
			pSS->CreateMissile();
		}
	}

	m_pOwner->SetPos(curPos);
}

CComponent* CPlayerController::Clone()
{
	return new CPlayerController(*this);
}

CPlayerController::CPlayerController(CObject* _pOwner, float _fSpeed)
	: CComponent(_pOwner), m_fSpeed{ _fSpeed }
{

}
