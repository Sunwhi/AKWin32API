#pragma once

class CObject;

class CComponent
{
protected:
	CObject* m_pOwner;

public:
	virtual void update() {}
	virtual void finalupdate() {}
	virtual void render(HDC _dc) {}

	virtual void OnSceneEnter() {}

public:
	CObject* GetOwner() { return m_pOwner; }
	void SetOwner(CObject* _pObj) { m_pOwner = _pObj; }

public:
	virtual CComponent* Clone() = 0;

public:
	CComponent();
	CComponent(CObject* _pOwner);
	virtual ~CComponent() {}
};

