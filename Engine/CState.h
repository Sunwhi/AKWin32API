#pragma once

class CStateMachine;
class CState
{
private:
	CStateMachine*			m_pFSM;
	wstring					m_strState;
	
public:
	virtual void update() = 0;
	virtual void Enter() = 0;
	virtual void Exit() = 0;

public:
	virtual CState* Clone() = 0;
	
	wstring& GetStateStr() { return m_strState; }
	CStateMachine* GetFSM() { return m_pFSM; }
	void SetFSM(CStateMachine* _pAI) { m_pFSM = _pAI; }

public:
	CState(const wstring& _strState);
	virtual ~CState();
};

