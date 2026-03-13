#include "pch.h"
#include "CScene.h"
#include "CObject.h"
#include "CSceneMgr.h"
#include "CComponent.h"
#include "CTile.h"
#include "CResMgr.h"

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
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); j++)
		{
			if (m_arrObj[i][j] == nullptr || m_arrObj[i][j]->IsDead()) continue;
			m_arrObj[i][j]->update();
		}
	}


	//// m_arrObj를 돌며, 비활성화 되어야 하는 오브젝트(isDead)들을 array에서 삭제한다.
	//for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	//{
	//	vector<CObject*>& vec = m_arrObj[i];

	//	for (int j = (int)vec.size() - 1; j >= 0; j--)
	//	{
	//		if (vec[j]->GetDead())
	//		{
	//			if ((i != (UINT)GROUP_TYPE::M_MISSILE) && (i != (UINT)GROUP_TYPE::P_MISSILE))
	//			{
	//				// 메모리 풀을 사용하는 미사일이 아니면 힙에서 삭제
	//				delete vec[j];
	//			}

	//			vec[j] = vec.back();
	//			vec.pop_back();

	//		}
	//	}
	//}
}

void CScene::finalupdate()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); j++)
		{
			if (m_arrObj[i][j] == nullptr) continue;
			m_arrObj[i][j]->finalupdate();
		}
	}
}

void CScene::render(HDC _dc)
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		vector<CObject*>& vec = m_arrObj[i];
		for (int j = (int)vec.size() - 1; j >= 0; j--)
		{
			// Dead면 Obj vector에서 뺀다. Swap and Pop
			if (vec[j]->IsDead())
			{
				vec[j] = vec.back();
				vec.pop_back();
			}
			else
			{
				vec[j]->render(_dc);
			}
		}
	}
}

void CScene::CreateTile(UINT _iXCount, UINT _iYCount, int _iMaxTileIdx)
{
	CTexture* pTileTex = CResMgr::GetInstance()->LoadTexture(L"Tile", L"texture\\tile\\tilemap1.bmp");

	m_vTileCount = Vec2((float)_iXCount, (float)_iYCount);
	
	for (UINT i = 0; i < _iYCount; i++)
	{
		for (UINT j = 0; j < _iXCount; j++)
		{
			CTile* pTile = new CTile();
			pTile->SetPos(Vec2((float)j * TILE_SIZE, (float)i * TILE_SIZE));
			pTile->SetTexture(pTileTex);
			pTile->SetMaxIdx(_iMaxTileIdx);

			EvCreateObject(pTile, GROUP_TYPE::TILE);
		}
	}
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
