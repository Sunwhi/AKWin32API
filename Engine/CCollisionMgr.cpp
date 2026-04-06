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
			// 두 그룹이 충돌하는 그룹인가?
			if (m_arrCheck[irow] & (1 << icol))
			{
				CollisionGroupUpdate((GROUP_TYPE)irow, (GROUP_TYPE)icol);
			}
		}
	}
}

// 두 그룹 사이의 모든 오브젝트끼리 충돌 처리
void CCollisionMgr::CollisionGroupUpdate(GROUP_TYPE _eLeft, GROUP_TYPE _eRight)
{
	CScene* pCurScene = CSceneMgr::GetInstance()->GetCurScene();

	const vector<CObject*>& vecLeft = pCurScene->GetGroupObject(_eLeft);
	const vector<CObject*>& vecRight = pCurScene->GetGroupObject(_eRight);

	map<ULONGLONG, bool>::iterator iter;

	for (size_t i = 0; i < vecLeft.size(); i++)
	{

		CCollider* pLCollider = (CCollider*)vecLeft[i]->GetComponent(COMP_TYPE::COLLIDER);

		// 충돌체를 보유하지 않으면 패스
		if (pLCollider == nullptr)
		{
			continue;
		}

		for (size_t j = 0; j < vecRight.size(); j++)
		{

			CCollider* pRCollider = (CCollider*)vecRight[j]->GetComponent(COMP_TYPE::COLLIDER);

			// 충돌체를 보유하지 않거나 자기 자신과 충돌인 경우
			// 충돌체가 같은 경우 (X) / 자기 자신과 충돌인 경우 (O) 주석은 이해하기 쉽게
			if (pRCollider == nullptr || vecLeft[i] == vecRight[j])
			{
				continue;
			}

			// 두 충돌체 조합 아이디 생성
			C_ID uCID;
			uCID.iLeftID = pLCollider->GetID();
			uCID.iRightID = pRCollider->GetID();

			iter = m_mapColInfo.find(uCID.ID);

			// 아예 충돌한 적이 없는 경우(충돌정보 미등록)
			if(iter == m_mapColInfo.end())
			{
				m_mapColInfo.insert(make_pair(uCID.ID, false));
				iter = m_mapColInfo.find(uCID.ID);
			}

			if (IsCollision(pLCollider, pRCollider))
			{

				// 현재 충돌 중이다.

				// 전 프레임에도 충돌
   				if (iter->second)
				{

 					if (pLCollider->GetOwner()->IsDead() || pRCollider->GetOwner()->IsDead())
					{
						pLCollider->OnCollisionExit(pRCollider);
						pRCollider->OnCollisionExit(pLCollider);
						iter->second = false;
					}
					else
					{
						pLCollider->OnCollision(pRCollider);
						pRCollider->OnCollision(pLCollider);
					}

				}
				// 전 프레임에 충돌X
				else 
				{
					if (!pLCollider->GetOwner()->IsDead() && !pRCollider->GetOwner()->IsDead())
					{
						pLCollider->OnCollisionEnter(pRCollider);
						pRCollider->OnCollisionEnter(pLCollider);
						iter->second = true;
					}
				}
			}
			else
			{
				// 현재 충돌 중이지 않는다.

				// 전 프레임에선 충돌
				if (iter->second)
				{
					pLCollider->OnCollisionExit(pRCollider);
					pRCollider->OnCollisionExit(pLCollider);
					iter->second = false;
				}
			}
		}
	}
}

bool CCollisionMgr::IsCollision(CCollider* _pLeftCol, CCollider* _pRightCol)
{
	// AABB 충돌 체크
	Vec2 vLPos = _pLeftCol->GetFinalPos();
	Vec2 vRPos = _pRightCol->GetFinalPos();
	Vec2 vLScale = _pLeftCol->GetScale();
	Vec2 vRScale = _pRightCol->GetScale();

	if (abs(vLPos.x - vRPos.x) <= (vLScale.x / 2.f + vRScale.x / 2.f) &&
		abs(vLPos.y - vRPos.y) <= (vLScale.y / 2.f + vRScale.y / 2.f))
	{
		return true;
	}
	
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

