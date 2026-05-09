#pragma once

class CStateMachine;
class CState
{
protected:
	CStateMachine*			m_pFSM;
	wstring					m_strStateName;
	
public:
	virtual void update() = 0;
	virtual void Enter() = 0;
	virtual void Exit() {};

public:
	virtual CState* Clone() = 0;
	
	wstring& GetStateName() { return m_strStateName; }
	CStateMachine* GetFSM() { return m_pFSM; }
	void SetFSM(CStateMachine* _pAI) { m_pFSM = _pAI; }

public:
	CState(const wstring& _strState);
	virtual ~CState();
};

