#include "pch.h"
#include "CObject.h"
#include "CKeyMgr.h"
#include "CTimeMgr.h"
#include "CComponent.h"
#include "CUI.h"
#include "CEngineFactory.h"
#include "CResMgr.h"
#include "CPrefab.h"

CObject::CObject()
	: m_vPos{}, m_vScale{}, m_arrComp{},
	  m_bIsAlive{ true }, m_bPersistent{ false }, m_eGroup {},
	m_strName{}, m_strPrefabKey{}
{
}

CObject::CObject(Vec2 _vPos, Vec2 _vScale)
	: m_vPos{ _vPos }, m_vScale{ _vScale }, 
	m_arrComp{}, m_bIsAlive{ true }, m_bPersistent{ false }, m_eGroup{},
	  m_strName{}, m_strPrefabKey{}
{
}

CObject::CObject(const CObject& _origin)
	: m_vPos{ _origin.m_vPos }, m_vScale{ _origin.m_vScale },
	m_bIsAlive{ true }, m_bPersistent{ _origin.m_bPersistent },
	m_eGroup{ _origin.m_eGroup }, m_strName{ _origin.m_strName },
	m_strPrefabKey{ _origin.m_strPrefabKey }
{
	for (size_t i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		CComponent* pComp;
		size_t size =_origin.m_arrComp[i].size();

		if (size == 1)
		{
			pComp = _origin.m_arrComp[i][0]->Clone();
			pComp->SetOwner(this);
			AddComponent(pComp);
		}
		else if (size > 1)
		{
			vector<CComponent*> vecComp = _origin.m_arrComp[i];
			for (size_t j = 0; j < vecComp.size(); j++)
			{
				pComp = vecComp[j]->Clone();
				pComp->SetOwner(this);
				AddComponent(pComp);
			}
		}
		
	}
}

CObject::~CObject()
{
	for (int i = 0; i < (UINT)COMP_TYPE::END; i++) 
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			delete vecComp[j];
		}
	}
}

void CObject::AddComponent(CComponent* _pComponent)
{
	// 주인 바꾸기!!
	_pComponent->SetOwner(this);

	m_arrComp[(UINT)_pComponent->GetType()].push_back(_pComponent);
}

void CObject::update()
{
	for (int i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			vecComp[j]->update();
		}
	}
}

void CObject::finalupdate()
{
	for (int i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			vecComp[j]->finalupdate();
		}
	}
}

void CObject::render(HDC _dc)
{
	for (int i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			vecComp[j]->render(_dc);
		}
	}
}

void CObject::DeleteObj()
{
	EvDeleteObject(this);
}

void CObject::OnSceneEnter()
{
	for (int i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			vecComp[j]->OnSceneEnter();
		}
	}
}

void CObject::SaveData(FILE* _pFile)
{
	///////////////////////
	// Object 저장
	///////////////////////
	fwrite(&m_vPos, sizeof(Vec2), 1, _pFile);


	// Prefab으로부터 만들어진 object라면 위치정보만 새로 저장
	bool bIsPrefab = (m_strPrefabKey != L"");
	fwrite(&bIsPrefab, sizeof(bool), 1, _pFile);

	if (bIsPrefab)
	{
		size_t iKeyLen = m_strPrefabKey.length();
		fwrite(&iKeyLen, sizeof(size_t), 1, _pFile);
		fwrite(m_strPrefabKey.data(), sizeof(wchar_t), iKeyLen, _pFile);

		return;
	}


	fwrite(&m_vScale, sizeof(Vec2), 1, _pFile);
	fwrite(&m_bPersistent, sizeof(bool), 1, _pFile);
	fwrite(&m_eGroup, sizeof(GROUP_TYPE), 1, _pFile);
	size_t iLen = m_strName.length();
	fwrite(&iLen, sizeof(size_t), 1, _pFile);
	fwrite(m_strName.c_str(), sizeof(wchar_t), iLen, _pFile);


	///////////////////////
	// Component 저장
	///////////////////////

	UINT iCompNum = 0;
	for (size_t i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		iCompNum += m_arrComp[i].size();
	}
	fwrite(&iCompNum, sizeof(UINT), 1, _pFile);

	for (UINT i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			CComponent* pComp = vecComp[j];
			COMP_TYPE eType = pComp->GetType();

			// Comp Type먼저 저장
			fwrite(&eType, sizeof(COMP_TYPE), 1, _pFile);

			if (eType == COMP_TYPE::SCRIPT)
			{
				CScript* pScript = (CScript*)pComp;
				SCRIPT_TYPE eScriptType = pScript->GetScriptType();

				fwrite(&eScriptType, sizeof(SCRIPT_TYPE), 1, _pFile);
			}

			pComp->SaveComponent(_pFile);
		}
	}
}

void CObject::LoadData(FILE* _pFile)
{
	/////////////////
	// Object 로드
	/////////////////

	fread(&m_vPos, sizeof(Vec2), 1, _pFile);


	bool bIsPrefab = false;
	fread(&bIsPrefab, sizeof(bool), 1, _pFile);

	if (bIsPrefab)
	{
		size_t iKeyLen = 0;
		fread(&iKeyLen, sizeof(size_t), 1, _pFile);

		wchar_t szBuffer[256];
		fread(szBuffer, sizeof(wchar_t), iKeyLen, _pFile);
		szBuffer[iKeyLen] = L'\0';
		m_strPrefabKey = szBuffer;

		CPrefab* pPrefab = CResMgr::GetInstance()->LoadPrefab(m_strPrefabKey);
		pPrefab
	}



	fread(&m_vScale, sizeof(Vec2), 1, _pFile);
	fread(&m_bPersistent, sizeof(bool), 1, _pFile);
	fread(&m_eGroup, sizeof(GROUP_TYPE), 1, _pFile);

	m_bIsAlive = true;

	size_t iLen = 0;
	fread(&iLen, sizeof(size_t), 1, _pFile);
	wchar_t szName[256];
	fread(szName, sizeof(wchar_t), iLen, _pFile);
	szName[iLen] = L'\0';
	m_strName = szName;



	///////////////////
	// Component 로드
	///////////////////

	UINT iCompNum = 0;
	fread(&iCompNum, sizeof(UINT), 1, _pFile);

	for (UINT i = 0; i < iCompNum; i++)
	{
		COMP_TYPE eType = COMP_TYPE::END;
		fread(&eType, sizeof(COMP_TYPE), 1, _pFile);

		CComponent* pComp = nullptr;
		if (eType == COMP_TYPE::SCRIPT)
		{
			SCRIPT_TYPE eScriptType = SCRIPT_TYPE::END;
			fread(&eScriptType, sizeof(SCRIPT_TYPE), 1, _pFile);

			pComp = CEngineFactory::CreateScript(eScriptType);
		}
		else
		{
			pComp = CEngineFactory::CreateComponent(eType);
		}

		if (pComp != nullptr)
		{
			pComp->LoadComponent(_pFile);
			AddComponent(pComp);
		}
	}
}

CObject* CObject::CloneObj()
{
	CObject* pNewObj = new CObject();
	pNewObj->m_vPos = m_vPos;
	pNewObj->m_vScale = m_vScale;
	pNewObj->m_bIsAlive = true;
	pNewObj->m_bPersistent = m_bPersistent;
	pNewObj->m_eGroup = m_eGroup;
	pNewObj->m_strName = m_strName;
	pNewObj->m_strPrefabKey = m_strPrefabKey;
	
	for (UINT i = 0; i < (UINT)COMP_TYPE::END; i++)
	{
		vector<CComponent*>& vecComp = m_arrComp[i];
		for (size_t j = 0; j < vecComp.size(); j++)
		{
			CComponent* pCopyComp = vecComp[j]->Clone();
			// 여기서 새로운 m_pOwner 설정
			pNewObj->AddComponent(pCopyComp);
		}
	}

	return pNewObj;
}