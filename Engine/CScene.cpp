#include "pch.h"
#include "CScene.h"
#include "CObject.h"
#include "CSceneMgr.h"
#include "CComponent.h"
#include "CTile.h"
#include "CResMgr.h"
#include "CPathMgr.h"
#include "CCore.h"
#include "CUI.h"
#include "CPrefab.h"

CScene::CScene(SCENE_TYPE _eType)
	: m_eSceneType{ _eType }
{

	vector<CObject*>::iterator iter = m_arrObj->begin();
	for (; iter != m_arrObj->end(); iter++)
	{
		CObject* pObj = *iter;
	}
}

CScene::~CScene()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); j++)
		{
			delete m_arrObj[i][j];
		}
	}
}

void CScene::AddObject(CObject* _pObj, GROUP_TYPE _eType)
{
	_pObj->SetGroup(_eType);
	// m_arrObj 추가될 떄 SetAlive()
	_pObj->SetAlive();
	m_arrObj[(UINT)_eType].push_back(_pObj);
}

void CScene::start()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); j++)
		{
			m_arrObj[i][j]->start();
		}
	}
}

void CScene::update()
{
	//ClearDeadObj();
	update_objects();
	update_ui();
}

void CScene::finalupdate()
{
	finalupdate_objects();
	finalupdate_ui();
}

void CScene::render(HDC _dc)
{
	render_objects(_dc);
	render_ui(_dc);
}


void CScene::StoreLoadObj()
{
	for (size_t i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		vector<CObject*>& vec = m_arrObj[i];
		for (size_t j = 0; j < vec.size(); j++)
		{
			if (vec[j]->IsPersistent())
			{
				CSceneMgr::GetInstance()->PushLoadObject(vec[j]);
			}
		}
	}
}

void CScene::DeleteGroup(GROUP_TYPE _eGroup)
{
	vector<CObject*>& vecObj = m_arrObj[(int)_eGroup];

	for (size_t i = 0; i < vecObj.size(); i++)
	{
		vecObj[i]->DeleteObj();
	}
	vecObj.clear();
}

void CScene::DeleteObjSceneChange()
{
	for (size_t i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		vector<CObject*>& vec = m_arrObj[i];
		for (size_t j = 0; j < vec.size(); j++)
		{
			if (!vec[j]->IsPersistent())
			{
				vec[j]->DeleteObj();
			}
		}
		vec.clear();
	}
}

void CScene::ClearDeadObj()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		vector<CObject*>& vecObj = m_arrObj[i];
		vector<CObject*>::iterator iter = vecObj.begin();

		while (iter != vecObj.end())
		{
			if ((*iter)->IsDead())
			{
				iter = vecObj.erase(iter);
			}
			else
			{
				iter++;
			}
		}
	}
}

bool CScene::LoadStoredObj()
{
	bool bReturn = false;

	vector<CObject*>& vecObj = CSceneMgr::GetInstance()->GetVecLoadObjects();

	// 전 씬에서 가져올 Object들을 Load
	for (size_t i = 0; i < CSceneMgr::GetInstance()->GetVecLoadObjects().size(); i++)
	{
		vecObj[i]->OnSceneEnter();

		EvCreateObject(vecObj[i], vecObj[i]->GetGroup());

		bReturn = true;
	}
	CSceneMgr::GetInstance()->ClearLoadObjects();

	return bReturn;
}


void CScene::update_objects()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); j++)
		{
			if (m_arrObj[i][j] == nullptr || m_arrObj[i][j]->IsDead()) continue;

			m_arrObj[i][j]->update();
		}
	}
}

void CScene::finalupdate_objects()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); j++)
		{
			if (m_arrObj[i][j] != nullptr)
				m_arrObj[i][j]->finalupdate();
		}
	}
}

void CScene::render_objects(HDC _dc)
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		vector<CObject*>& vec = m_arrObj[i];
		for (int j = 0; j < vec.size(); j++)
		{
			if (!vec[j]->IsDead())
			{
				vec[j]->render(_dc);
			}
		}
	}
}

void CScene::update_ui()
{
	for (size_t i = 0; i < m_vecUI.size(); i++)
	{
		m_vecUI[i]->update();
	}
}

void CScene::finalupdate_ui()
{
	for (size_t i = 0; i < m_vecUI.size(); i++)
	{
		m_vecUI[i]->finalupdate();
	}
}

void CScene::render_ui(HDC _dc)
{
	for (size_t i = 0; i < m_vecUI.size(); i++)
	{
		m_vecUI[i]->render(_dc);
	}
}

//////////////////////////////////////////////
// Scene에 포함된 Object들의 data를 save,load
//////////////////////////////////////////////
void CScene::SaveSceneData(const wstring& _strRelativePath)
{
	wstring strPath = CPathMgr::GetInstance()->GetContentPath();
	strPath += _strRelativePath;
	FILE* pFile = nullptr;
	_wfopen_s(&pFile, strPath.c_str(), L"wb");
	assert(pFile);

	// TODO : Tag를 file에 써야함
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		// object 개수 저장
		size_t iObjSize = m_arrObj[i].size();
		fwrite(&iObjSize, sizeof(size_t), 1, pFile);

		vector<CObject*>::iterator iter = m_arrObj[i].begin();
		for (; iter != m_arrObj[i].end(); iter++)
		{
			CObject* pObj = *iter;

			wstring strPrefabKey = pObj->GetPrefabKey();
			bool bIsPrefab = (strPrefabKey != L"");
			fwrite(&bIsPrefab, sizeof(bool), 1, pFile);

			// Prefab으로부터 만들어진 object라면 위치정보만 새로 저장하고 return한다.
			// pos말고는 전부 Prefab과 똑같기 때문.
			if (bIsPrefab)
			{
				size_t iKeyLen = strPrefabKey.length();
				fwrite(&iKeyLen, sizeof(size_t), 1, pFile);
				fwrite(strPrefabKey.data(), sizeof(wchar_t), iKeyLen, pFile);

				Vec2 vPos = pObj->GetPos();
				fwrite(&vPos, sizeof(Vec2), 1, pFile);

				continue;
			}

			pObj->SaveData(pFile);
		}
	}

	fclose(pFile);
}

void CScene::LoadSceneData(const wstring& _strRelativePath)
{
	wstring strPath = CPathMgr::GetInstance()->GetContentPath();
	strPath += _strRelativePath;
	FILE* pFile = nullptr;
	_wfopen_s(&pFile, strPath.c_str(), L"rb");
	assert(pFile);

	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		size_t iObjSize = 0;
		fread(&iObjSize, sizeof(size_t), 1, pFile);

		for (size_t j = 0; j < iObjSize; j++)
		{
			CObject* pObj = nullptr;

			bool bIsPrefab = false;
			fread(&bIsPrefab, sizeof(bool), 1, pFile);

			// Prefab으로부터 만들어진 Object면 Instantiate한다.
			// Tool Scene에서 Pos만 따로 저장했으므로 Pos만 불러와서 저장
			if (bIsPrefab)
			{
				size_t iKeyLen = 0;
				fread(&iKeyLen, sizeof(size_t), 1, pFile);

				wchar_t szBuffer[256];
				wstring strPrefabKey;
				fread(szBuffer, sizeof(wchar_t), iKeyLen, pFile);
				szBuffer[iKeyLen] = L'\0';
				strPrefabKey = szBuffer;

				Vec2 vPos;
				fread(&vPos, sizeof(Vec2), 1, pFile);

				CPrefab* pPrefab = CResMgr::GetInstance()->LoadPrefab(strPrefabKey);
				pObj = pPrefab->Instantiate();

				// 복제된 Object도 prefab으로부터 왔음을 표시
				pObj->SetPrefabKey(strPrefabKey);

				pObj->SetPos(vPos);
			}
			// Prefab이 아닐 때만 LoadData 호출해서 채워넣음.
			else
			{
				pObj = new CObject();

				pObj->LoadData(pFile);
			}

			AddObject(pObj, (GROUP_TYPE)i);
		}
	}

	fclose(pFile);
}