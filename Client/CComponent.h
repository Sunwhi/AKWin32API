#pragma once

class CObject;

class CComponent
{
protected:
	CObject*	m_pOwner;
	COMP_TYPE	m_eCompType;

public:
	virtual void update() {}
	virtual void finalupdate() {}
	virtual void render(HDC _dc) {}

	virtual void OnSceneEnter() {}

public:
	CObject* GetOwner() { return m_pOwner; }
	void SetOwner(CObject* _pObj) { m_pOwner = _pObj; }

	COMP_TYPE GetType() { return m_eCompType; }

public:
	virtual CComponent* Clone() = 0;

public:
	CComponent(CObject* _pOwner, COMP_TYPE _eType);
	virtual ~CComponent() {}
};

