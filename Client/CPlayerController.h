#pragma once
#include "CComponent.h"

class CObject;
class CPlayerController :
	public CComponent
{

private:
	float m_fSpeed;

public:
	virtual void update() override;
	virtual CComponent* Clone() override;

public:
	CPlayerController(CObject* _pOwner, COMP_TYPE _eType, float _fSpeed);
};

