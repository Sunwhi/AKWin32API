#pragma once
#include "CComponent.h"

class CMonster;
class CState;
class CStateMachine
	: public CComponent
{
private:
	map<wstring, CState*>		m_mapState;
	CState*						m_pCurState;

public:
	void update();
	virtual CComponent* Clone() override;

public:
	void AddState(CState* _pState);
	CState* GetState(const wstring& _eState);

	void SetCurState(const wstring& _eState);
	CState* GetCurState() { return m_pCurState; }
	
	void ChangeState(const wstring& _eState);

public:
	CStateMachine(CObject* _pOwner);
	CStateMachine(const CStateMachine& _origin);
	~CStateMachine();
};

