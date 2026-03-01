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
	CMovementComponent(CObject* _pOwner, float _fSpeed, float _fDir);
	virtual ~CMovementComponent();
};

