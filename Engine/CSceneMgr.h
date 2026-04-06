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
	CScene* GetScene(SCENE_TYPE _eType) 
	{ 
		CScene* pScene = m_arrScene[(UINT)_eType];
		assert(pScene);
		return pScene;
	}
	CScene* GetCurScene() { assert(m_pCurScene); return m_pCurScene; }
	void SetCurScene(CScene* _pScene) { m_pCurScene = _pScene; }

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


	void RegisterScene(SCENE_TYPE _eSceneType, CScene* _pAddScene) { m_arrScene[(UINT)_eSceneType] = _pAddScene; }

private:
	void ChangeScene(SCENE_TYPE _eNext);

public:
	void update();
	void render(HDC _dc);

	friend class CEventMgr;
};

