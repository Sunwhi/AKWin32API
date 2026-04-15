#pragma once
#include "CComponent.h"

class CObject;
class CPlayerController :
	public CComponent
{

private:
	bool	m_bKeyPressed;  // 이동키가 눌리고 있나? Idle 상태 확인 위해

public:
	virtual void update() override;
	virtual CComponent* Clone() override;

	void update_move();
	void update_state();
	void update_skill();
	void update_KeyPressed();

public:
	bool IsAnyKeyPressed() { return m_bKeyPressed; }

public:
	CPlayerController(CObject* _pOwner, COMP_TYPE _eType, float _fSpeed);
};

