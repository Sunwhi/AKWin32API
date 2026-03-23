#pragma once

class CScene;
class CObject;
class CPlayer;
class CSceneMgr
{
	SINGLE(CSceneMgr);

private:
	CScene*				m_arrScene[(UINT)SCENE_TYPE::LAST];
	CScene*				m_pCurScene;

	vector<CObject*>	m_vecLoadObjects;	// 씬 사이에 삭제되지 않고 로드 될 object들 저장
public:
	CScene* GetCurScene() { return m_pCurScene; }
	CPlayer* GetCurPlayer();

	vector<CObject*>& GetVecLoadObjects() { return m_vecLoadObjects; }
	void PushLoadObject(CObject* _pObj) { m_vecLoadObjects.push_back(_pObj); }
	CObject* PopLoadObject() 
	{ 
		CObject* pObj = m_vecLoadObjects.back();
		m_vecLoadObjects.pop_back();
		return pObj;
	}
	void ClearLoadObjects() { m_vecLoadObjects.clear(); }
private:
	void ChangeScene(SCENE_TYPE _eNext);

public:
	void Init();
	void update();
	void render(HDC _dc);

	friend class CEventMgr;
};

