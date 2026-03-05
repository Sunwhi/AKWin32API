#pragma once

// 전방 선언
class CObject;
class CScene
{
private:
	vector<CObject*> m_arrObj[(UINT)GROUP_TYPE::END]; // 오브젝트를 저장 및 관리할 벡터를 그룹 개수만큼 선언
	wstring			 m_strName; // Scene 이름

public:
	const wstring& GetName()	{ return m_strName; }
	void SetName(const wstring& _strName) { m_strName = _strName; }

	virtual void update();
	virtual void finalupdate();
	virtual void render(HDC _dc);

	virtual void Enter() = 0;	// 해당 씬에 진입시 호출
	virtual void Exit() = 0;	// 해당 씬 나올 때 호출

public:
	void AddObject(CObject* _pObj, GROUP_TYPE _eType);
	const vector<CObject*>& GetGroupObject(GROUP_TYPE _eType)
	{
		return	m_arrObj[(UINT)_eType];
	}
public:
	CScene();
	virtual ~CScene();
};

