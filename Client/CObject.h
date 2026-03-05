#pragma once

class CComponent;
class CCollider;
class CObject
{

private:
	vector<CComponent*> m_vComponent;

private:
	Vec2		m_vPos;
	Vec2		m_vScale;
	
	bool		m_bIsAlive;

	GROUP_TYPE	m_eGroup;

public:
	void AddComponent(CComponent* _pComponent);

	template<typename T>
	T* GetComponent()
	{
		for (size_t i = 0; i < m_vComponent.size(); i++)
		{
			CComponent* pBase = m_vComponent[i];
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
	bool GetDead() { return !m_bIsAlive; }


	GROUP_TYPE GetGroup() { return m_eGroup; }
	void SetGroup(GROUP_TYPE _eGroup) { m_eGroup = _eGroup; }

private:
	void SetDead() { m_bIsAlive = false; }

public:
	virtual void update();
	virtual void finalupdate() final;
	virtual void render(HDC _dc);

public:
	virtual void OnCollision(CCollider* _pOther) {}
	virtual void OnCollisionEnter(CCollider* _pOther) {}
	virtual void OnCollisionExit(CCollider* _pOther) {}

public:
	CObject();
	CObject(Vec2 _vPos, Vec2 _vScale);
	virtual ~CObject();

	friend class CEventMgr;
};

