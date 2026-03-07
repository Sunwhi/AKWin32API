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

public:
	CComponent();
	CComponent(CObject* _pOwner);
	virtual ~CComponent() {}
};

