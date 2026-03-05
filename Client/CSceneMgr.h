#pragma once

class CScene;

class CSceneMgr
{
	SINGLE(CSceneMgr);

private:
	CScene* m_arrScene[(UINT)SCENE_TYPE::LAST];
	CScene* m_pCurScene;

public:
	CScene* GetCurScene() { return m_pCurScene; }

private:
	void ChangeScene(SCENE_TYPE _eNext);

public:
	void Init();
	void update();
	void render(HDC _dc);

	friend class CEventMgr;
};

