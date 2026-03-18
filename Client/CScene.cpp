#include "pch.h"
#include "CScene.h"
#include "CObject.h"
#include "CSceneMgr.h"
#include "CComponent.h"
#include "CTile.h"
#include "CResMgr.h"
#include "CPathMgr.h"

CScene::CScene()
	:	m_vTileCount{}
{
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

void CScene::update()
{
	//ClearDeadObj();

	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); j++)
		{
			if (m_arrObj[i][j] == nullptr || m_arrObj[i][j]->IsDead()) continue;

			m_arrObj[i][j]->update();
		}
	}
}

void CScene::finalupdate()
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

void CScene::render(HDC _dc)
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

void CScene::CreateTile(UINT _iXCount, UINT _iYCount, int _iMaxTileIdx)
{
	// 이전에 있던 Tile group을 삭제하고 새로 만든다.
	DeleteGroup(GROUP_TYPE::TILE);

	CTexture* pTileTex = CResMgr::GetInstance()->LoadTexture(L"Tile", L"texture\\tile\\tilemap1.bmp", RGB(255,255,255));

	SetTileCount(Vec2((float)_iXCount, (float)_iYCount));
	
	for (UINT i = 0; i < _iYCount; i++)
	{
		for (UINT j = 0; j < _iXCount; j++)
		{
			CTile* pTile = new CTile();
			pTile->SetPos(Vec2((float)j * TILE_SIZE, (float)i * TILE_SIZE));
			pTile->SetTexture(pTileTex);
			pTile->SetMaxIdx(_iMaxTileIdx);

			AddObject(pTile, GROUP_TYPE::TILE);
			//EvCreateObject(pTile, GROUP_TYPE::TILE); event에서 추가를 하기 때문에 load에서 grouptype::tile을 곧바로 못 받아온다.
		}
	}
}

void CScene::LoadTile(const wstring& _strRelativePath)
{
	wstring strPath = CPathMgr::GetInstance()->GetContentPath();
	strPath += _strRelativePath;

	// 커널 오브젝트
	FILE* pFile = nullptr;

	_wfopen_s(&pFile, strPath.c_str(), L"rb");
	assert(pFile);

	// 데이터 불러오기
	UINT iXCount = 0;
	UINT iYCount = 0;

	fread(&iXCount, sizeof(UINT), 1, pFile);
	fread(&iYCount, sizeof(UINT), 1, pFile);

	// 불러온 개수에 맞게 EmptyTile들 만들어두기
	CreateTile(iXCount, iYCount, 5);

	// 만들어진 타일 개별로 필요한 정보를 불러오게 함.
	const vector<CObject*>& vecTile = GetGroupObject(GROUP_TYPE::TILE);
	for (size_t i = 0; i < vecTile.size(); i++)
	{
		((CTile*)vecTile[i])->LoadTile(pFile);
	}

	fclose(pFile);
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
