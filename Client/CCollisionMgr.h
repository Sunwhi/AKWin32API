#pragma once

class CCollider;

typedef union COLLISION_ID
{
	struct
	{
		UINT iLeftID;
		UINT iRightID;
	};
	ULONGLONG ID;
}C_ID;

class CCollisionMgr
{
	SINGLE(CCollisionMgr);

private:
	map<ULONGLONG, bool>	m_mapColInfo;// 충돌체 간의 이전 프레임 충돌 정보
	UINT					m_arrCheck[(UINT)GROUP_TYPE::END];	// 그룹 간의 충돌 처리 매트릭스

public:
	void init();
	void update();
	void CheckGroup(GROUP_TYPE _eLeft, GROUP_TYPE _eRight);
	void Reset()
	{
		memset(m_arrCheck, 0, sizeof(UINT) * (UINT)GROUP_TYPE::END);
	}
	void CollisionGroupUpdate(GROUP_TYPE _eLeft, GROUP_TYPE _eRight);
	bool IsCollision(CCollider* _pLeftCol, CCollider* _pRightCol);
};

