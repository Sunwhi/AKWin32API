#include "pch.h"
#include "CStateMachine.h"
#include "CState.h"
#include "CEngineFactory.h"

CStateMachine::CStateMachine()
	: m_pCurState{ nullptr }
{
	m_eCompType = COMP_TYPE::FSM;
}

CStateMachine::CStateMachine(const CStateMachine& _origin)
	: m_pCurState{ nullptr }
{
	m_eCompType = COMP_TYPE::FSM;

	// const_iterator로 순회해야 함
	std::map<wstring, CState*>::const_iterator iter = _origin.m_mapState.begin();
	for (; iter != _origin.m_mapState.end(); ++iter)
	{
		wstring eState = iter->first;
		// 여기서 얕은 복사로 Prefab의 FSM 주소를 가지고 있는 PlayerState들이 복사된다.
		CState* pState = iter->second->Clone();
		// 여기서 직접 설정함으로써 Prefab이 아닌 새롭게 instantiate한 Player Obj 속 FSM 주소를 가져야한다.
		pState->SetFSM(this);
		

		m_mapState.insert(make_pair(eState, pState));	// 1번
		//m_mapState[eState] = pState;					// 2번
		//m_mapState.emplace(eState, pState);			// 3번
	}

	// 2. 현재 상태 포인터 연결 (얕은 복사 금지, 내 맵에서 찾아서 연결)
	if (_origin.m_pCurState != nullptr)
	{
		m_pCurState = m_mapState[_origin.m_pCurState->GetStateName()];
	}
}

CStateMachine::~CStateMachine()
{
	Safe_Delete_Map(m_mapState);
}

void CStateMachine::update()
{
	if (m_pCurState != nullptr)
	{
		m_pCurState->update();
	}
}

CComponent* CStateMachine::Clone()
{
	return new CStateMachine(*this);
}

void CStateMachine::AddState(CState* _pState)
{
	CState* pState = GetState(_pState->GetStateName());
	assert(!pState);

	m_mapState.insert(make_pair(_pState->GetStateName(), _pState));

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

void CStateMachine::SaveComponent(FILE* _pFile)
{
	// Map 저장
	// 몇개?
	size_t iSize = m_mapState.size();	
	fwrite(&iSize, sizeof(size_t), 1, _pFile);	

	// Key 저장
	auto iter = m_mapState.begin();
	for (iter; iter != m_mapState.end(); iter++)
	{
		// map에 들어있는 key값
		wstring strKey = iter->first;

		// 문자열 길이 저장
		size_t iKeyLen = strKey.length();
		fwrite(&iKeyLen, sizeof(size_t), 1, _pFile);

		fwrite(strKey.c_str(), sizeof(wchar_t), iKeyLen, _pFile);
	}
}

void CStateMachine::LoadComponent(FILE* _pFile)
{
	// 기존 map의 state* heap 파일 지우기
	auto iter = m_mapState.begin();
	for (iter; iter != m_mapState.end(); iter++)
	{
		if (iter->second != nullptr)
		{
			delete iter->second;
		}
	}
	m_mapState.clear();
	m_pCurState = nullptr;



	// Map 불러오기
	size_t iSize = 0;
	fread(&iSize, sizeof(size_t), 1, _pFile);

	for (size_t i = 0; i < iSize; i++)
	{
		size_t iKeyLen = 0;
		fread(&iKeyLen, sizeof(size_t), 1, _pFile);

		wstring strKey;
		wchar_t szBuffer[256];
		fread(szBuffer, sizeof(wchar_t), iKeyLen, _pFile);
		szBuffer[iKeyLen] = '\0';
		strKey = szBuffer;

		CState* pState = CEngineFactory::CreateState(strKey);
		assert(pState);

		if (pState != nullptr)
		{
			pState->SetFSM(this);
			m_mapState[strKey] = pState;
		}
	}

	m_pCurState = nullptr;//GetState(L"player_idle");
}