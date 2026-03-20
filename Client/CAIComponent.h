#pragma once
#include "CComponent.h"

class CMonster;
class CState;
class CAIComponent
	: public CComponent
{
private:
	map<MON_STATE, CState*>		m_mapState;
	MON_STATE					m_eCurState;

public:
	void update();

	virtual CComponent* Clone() override;

public:
	CAIComponent(CObject* _pOwner);
	CAIComponent(const CAIComponent& _origin);
	~CAIComponent();
};

