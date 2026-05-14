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

//////////////////////////////////
// Object의 data를 save,load
//////////////////////////////////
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
		vector<CObject*>::iterator iter = m_arrObj[i].begin();
		for (; iter != m_arrObj[i].end(); iter++)
		{
			CObject* pObj = *iter;

			GROUP_TYPE eGroup = pObj->GetGroup();
			fwrite(&eGroup, sizeof(GROUP_TYPE), 1, pFile);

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

	while (true)
	{
		GROUP_TYPE eGroup;
		fread(&eGroup, sizeof(GROUP_TYPE), 1, pFile);

		CObject* pObj;

		switch (eGroup)
		{
		case GROUP_TYPE::TILEMAP:
			//pObj = new CTileMap();
			break;
		case GROUP_TYPE::GROUND:
			break;
		case GROUP_TYPE::MONSTER:
			break;
		case GROUP_TYPE::EFFECT:
			break;
		case GROUP_TYPE::PLAYER:
			break;
		case GROUP_TYPE::SPAWNER:
			break;
		case GROUP_TYPE::END:
			break;
		default:
			break;
		}

		pObj->LoadData(pFile);
	}

	fclose(pFile);
}