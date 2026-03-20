#pragma once

class CAIComponent;
class CState
{
private:
	CAIComponent*			m_pAI;
	MON_STATE				m_eState;
	
public:
	virtual void Enter() = 0;
	virtual void Exit() = 0;

public:
	virtual CState* Clone() = 0;

public:
	CState(MON_STATE _eState);
	virtual ~CState();
};

