#include "pch.h"
#include "CStateMachine.h"
#include "CState.h"

CStateMachine::CStateMachine(CObject* _pOwner)
	: CComponent(_pOwner, COMP_TYPE::FSM),
	  m_pCurState{ nullptr }
{
}

CStateMachine::CStateMachine(const CStateMachine& _origin)
	: CComponent(_origin.m_pOwner, COMP_TYPE::FSM)
	, m_pCurState{ _origin.m_pCurState }
{
	// const_iterator로 순회해야 함
	std::map<wstring, CState*>::const_iterator iter = _origin.m_mapState.begin();
	for (; iter != _origin.m_mapState.end(); ++iter)
	{
		wstring eState = iter->first;
		CState* pState = iter->second->Clone();

		m_mapState.insert(make_pair(eState, pState));	// 1번
		//m_mapState[eState] = pState;					// 2번
		//m_mapState.emplace(eState, pState);			// 3번
	}
}

CStateMachine::~CStateMachine()
{
	Safe_Delete_Map(m_mapState);
}

void CStateMachine::update()
{
	m_pCurState->update();
}

CComponent* CStateMachine::Clone()
{
	return new CStateMachine(*this);
}

void CStateMachine::AddState(CState* _pState)
{
	CState* pState = GetState(_pState->GetStateStr());
	assert(!pState);

	m_mapState.insert(make_pair(_pState->GetStateStr(), _pState));
	_pState->SetFSM(this);
}

CState* CStateMachine::GetState(const wstring& _strState)
{
	map<wstring, CState*>::iterator iter =  m_mapState.find(_strState);
	if (iter != m_mapState.end())
		return iter->second;

	return nullptr;
}

void CStateMachine::SetCurState(const wstring& _strState)
{
	m_pCurState = GetState(_strState);
	assert(m_pCurState);

	m_pCurState->Enter();
}

void CStateMachine::ChangeState(const wstring& _strState)
{
	CState* pState = GetState(_strState);
	assert(pState);
	
	// state가 바뀌었다.
	if (pState != m_pCurState)
	{
		m_pCurState->Exit();

		m_pCurState = pState;

		m_pCurState->Enter();
	}
 }
