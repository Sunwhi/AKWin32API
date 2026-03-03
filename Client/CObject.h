#pragma once

class CComponent;
class CObject
{

private:
	vector<CComponent*> m_vComponent;

private:
	Vec2	 m_vPos;
	Vec2	 m_vScale;
	
	bool	 m_bIsDead = false;
public:
	void AddComponent(CComponent* _pComponent);

	template<typename T>
	T* GetComponent()
	{
		for (size_t i = 0; i < m_vComponent.size(); i++)
		{
			T* pComponent = dynamic_cast<T*>(m_vComponent[i]);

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

	void SetDead() { m_bIsDead = true; }
	void SetAlive() { m_bIsDead = false; }
	bool GetDead() { return m_bIsDead; }

public:
	virtual void update();
	virtual void finalupdate() final;
	virtual void render(HDC _dc);

public:
	CObject();
	CObject(Vec2 _vPos, Vec2 _vScale);
	virtual ~CObject();
};

