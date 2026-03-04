#include "pch.h"
#include "CCollisionMgr.h"
#include "CSceneMgr.h"
#include "CScene.h"
#include "CObject.h"
#include "CCollider.h"

CCollisionMgr::CCollisionMgr()
	: m_arrCheck{}
{
}
CCollisionMgr::~CCollisionMgr()
{
}

// 충돌 오브젝트 검사해서 업데이트함.
void CCollisionMgr::update()
{
	for (UINT irow = 0; irow < (UINT)GROUP_TYPE::END; irow++)
	{
		for (UINT icol = irow; icol < (UINT)GROUP_TYPE::END; icol++)
		{
			if (m_arrCheck[irow] & (1 << icol))
			{
				CollisionGroupUpdate((GROUP_TYPE)irow, (GROUP_TYPE)icol);
			}
		}
	}
}

void CCollisionMgr::CollisionGroupUpdate(GROUP_TYPE _eLeft, GROUP_TYPE _eRight)
{
	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();
	const vector<CObject*>& vecLeft = pCurScene->GetGroupObject(_eLeft);
	const vector<CObject*>& vecRight = pCurScene->GetGroupObject(_eRight);

	for (size_t i = 0; i < vecLeft.size(); i++)
	{

		CCollider* pLCollider = vecLeft[i]->GetComponent<CCollider>();

		// 충돌체를 보유하지 않으면 패스
		if (pLCollider == nullptr)
		{
			continue;
		}

		for (size_t j = 0; j < vecRight.size(); j++)
		{

			CCollider* pRCollider = vecRight[i]->GetComponent<CCollider>();

			// 충돌체를 보유하지 않거나 자기 자신과 충돌인 경우
			// 충돌체가 같은 경우 (X) / 자기 자신과 충돌인 경우 (O) 주석은 이해하기 쉽게
			if (pRCollider == nullptr || vecLeft[i] == vecRight[j])
			{
				continue;
			}


			if (IsCollision(pLCollider, pRCollider))
			{

			}
			else
			{

			}
		}
	}
}

bool CCollisionMgr::IsCollision(CCollider* _pLeftCol, CCollider* _pRightCol)
{
	return false;
}

void CCollisionMgr::CheckGroup(GROUP_TYPE _eLeft, GROUP_TYPE _eRight)
{
	// 더 작은 값의 그룹 타입을 행으로,
	// 큰 값을 열(비트)로 사용
	int irow = (UINT)_eLeft;
	int icol = (UINT)_eRight;
	if (icol < irow)
	{
		irow = (UINT)_eRight;
		icol = (UINT)_eLeft;
	}
	
	if (m_arrCheck[irow] & (1 << icol))
	{
		// 이미 체크되어있을 때 해체
		m_arrCheck[irow] &= ~(1 << icol);
	}
	else
	{
		m_arrCheck[irow] |= (1 << icol);
	}
}

