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

public:
	CObject* GetOwner() { return m_pOwner; }

public:
	CComponent();
	CComponent(CObject* _pOwner);
	virtual ~CComponent() {}
};

