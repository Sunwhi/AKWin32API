#pragma once

class CAIComponent;
class CAIComponent;
class CState
{
private:
	CAIComponent*			m_pAI;
	MON_STATE				m_eState;
	
public:
	virtual void update() = 0;
	virtual void Enter() = 0;
	virtual void Exit() = 0;

public:
	virtual CState* Clone() = 0;
	
	MON_STATE GetType() { return m_eState; }
	CAIComponent* GetAI() { return m_pAI; }
	void SetAI(CAIComponent* _pAI) { m_pAI = _pAI; }

public:
	CState(MON_STATE _eState);
	virtual ~CState();
};

