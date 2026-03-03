#include "pch.h"
#include "CScene.h"
#include "CObject.h"

CScene::CScene()
{
}

CScene::~CScene()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); i++)
		{
			delete m_arrObj[i][j];
		}
	}
}

void CScene::update()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); j++)
		{
			if (m_arrObj[i][j] == nullptr) continue;
			m_arrObj[i][j]->update();
		}
	}


	// m_arrObj를 돌며, 비활성화 되어야 하는 오브젝트(isDead)들을 array에서 빼낸다.
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		vector<CObject*>& vec = m_arrObj[i];

		for (int j = vec.size() - 1; j >= 0; j--)
		{
			if (vec[j]->GetDead())
			{
				vec[j]->SetAlive();

				vec[j] = vec.back();
				vec.pop_back();

			}
		}
	}
}

void CScene::render(HDC _dc)
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; i++)
	{
		for (size_t j = 0; j < m_arrObj[i].size(); j++)
		{
			m_arrObj[i][j]->render(_dc);
		}
	}
}