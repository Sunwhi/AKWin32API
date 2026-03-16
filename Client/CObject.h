#pragma once

#include "CCamera.h"

class CComponent;
class CCollider;
class CObject
{

private:
	vector<CComponent*> m_vecComponent;

private:
	Vec2		m_vPos;
	Vec2		m_vScale;
	
	bool		m_bIsAlive;
	bool		m_bPersistent;	// 씬 전환 시 유지 여부

	GROUP_TYPE	m_eGroup;

	wstring		m_strName;

public:
	void AddComponent(CComponent* _pComponent);

	template<typename T>
	T* GetComponent()
	{
		for (size_t i = 0; i < m_vecComponent.size(); i++)
		{
			CComponent* pBase = m_vecComponent[i];
			T* pComponent = dynamic_cast<T*>(pBase);
			if (pComponent != nullptr)
				return pComponent;
		}
		return nullptr;
	}

public:
	void SetPos(Vec2 _vPos) { m_vPos = _vPos; }
	void SetScale(Vec2 _vScale) { m_vScale = _vScale; }

	Vec2 GetPos() { return m_vPos; }
	Vec2 GetScale() { return m_vScale; }

	void SetAlive() { m_bIsAlive = true; }
	bool IsDead() { return !m_bIsAlive; }

	void SetName(const wstring& _strName) { m_strName = _strName; }
	wstring& GetName() { return m_strName; }

	GROUP_TYPE GetGroup() { return m_eGroup; }
	void SetGroup(GROUP_TYPE _eGroup) { m_eGroup = _eGroup; }

	void DontDestroyOnLoad() { m_bPersistent = true; }
	bool IsPersistent() { return m_bPersistent; }

	vector<CComponent*>& GetComponentVec() { return m_vecComponent; }
	void OnSceneEnter();	// 새로운 씬 들어갈때 모든 컴포넌트 OnSceneEnter 호출

private:
	void SetDead() { m_bIsAlive = false; }

public:
	virtual void update();
	virtual void finalupdate();
	virtual void render(HDC _dc);

	virtual void DeleteObj();

	virtual CObject* CloneObj() = 0;
public:
	virtual void OnCollision(CCollider* _pOther) {}
	virtual void OnCollisionEnter(CCollider* _pOther) {}
	virtual void OnCollisionExit(CCollider* _pOther) {}

public:
	CObject();
	CObject(Vec2 _vPos, Vec2 _vScale);
	CObject(const CObject& _origin);
	virtual ~CObject();

	friend class CEventMgr;
};

