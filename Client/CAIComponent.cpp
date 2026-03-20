#include "pch.h"
#include "CAIComponent.h"
#include "CState.h"

CAIComponent::CAIComponent(CObject* _pOwner)
	: CComponent(_pOwner),
	  m_eCurState{ MON_STATE::IDLE }
{
}

CAIComponent::CAIComponent(const CAIComponent& _origin)
	: CComponent(_origin.m_pOwner)
	, m_eCurState{ _origin.m_eCurState }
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

}

CComponent* CAIComponent::Clone()
{
	return new CAIComponent(*this);
}
