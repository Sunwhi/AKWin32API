#pragma once
#include "CComponent.h"

class CObject;
class CMovementComponent
	: public CComponent
{

protected:
	float       m_fSpeed;
	float		m_fDir;

public:
	CMovementComponent(CObject* _pOwner, COMP_TYPE _eType, float _fSpeed, float _fDir);
	virtual ~CMovementComponent();
};

