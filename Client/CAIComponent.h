#pragma once
#include "CComponent.h"

class CMonster;
class CState;
class CAIComponent
	: public CComponent
{
private:
	map<MON_STATE, CState*>		m_mapState;
	CState*						m_pCurState;

public:
	void update();
	virtual CComponent* Clone() override;

public:
	void AddState(CState* _pState);
	CState* GetState(MON_STATE _eState);

	void SetCurState(MON_STATE _eState);
	
	void ChangeState(MON_STATE _eState);

public:
	CAIComponent(CObject* _pOwner);
	CAIComponent(const CAIComponent& _origin);
	~CAIComponent();
};

