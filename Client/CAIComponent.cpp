#include "pch.h"
#include "CAIComponent.h"
#include "CState.h"

CAIComponent::CAIComponent(CObject* _pOwner)
	: CComponent(_pOwner, COMP_TYPE::AI),
	  m_pCurState{ nullptr }
{
}

CAIComponent::CAIComponent(const CAIComponent& _origin)
	: CComponent(_origin.m_pOwner, COMP_TYPE::AI)
	, m_pCurState{ _origin.m_pCurState }
{
	// const_iterator로 순회해야 함
	std::map<MON_STATE, CState*>::const_iterator iter = _origin.m_mapState.begin();
	for (; iter != _origin.m_mapState.end(); ++iter)
	{
		MON_STATE eState = iter->first;
		CState* pState = iter->second->Clone();

		m_mapState.insert(make_pair(eState, pState));	// 1번
		//m_mapState[eState] = pState;					// 2번
		//m_mapState.emplace(eState, pState);			// 3번
	}
}

CAIComponent::~CAIComponent()
{
	Safe_Delete_Map(m_mapState);
}

void CAIComponent::update()
{
	m_pCurState->update();
}

CComponent* CAIComponent::Clone()
{
	return new CAIComponent(*this);
}

void CAIComponent::AddState(CState* _pState)
{
	CState* pState = GetState(_pState->GetType());
	assert(!pState);

	m_mapState.insert(make_pair(_pState->GetType(), _pState));
	_pState->SetAI(this);
}

CState* CAIComponent::GetState(MON_STATE _eState)
{
	map<MON_STATE, CState*>::iterator iter =  m_mapState.find(_eState);
	if (iter != m_mapState.end())
		return iter->second;

	return nullptr;
}

void CAIComponent::SetCurState(MON_STATE _eState)
{
	m_pCurState = GetState(_eState);
	assert(m_pCurState);
}

void CAIComponent::ChangeState(MON_STATE _eState)
{
	CState* pState = GetState(_eState);
	assert(pState);
	assert(pState != m_pCurState);

	m_pCurState->Exit();

	m_pCurState = pState;

	m_pCurState->Enter();
}
