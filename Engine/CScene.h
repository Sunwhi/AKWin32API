#pragma once

// 전방 선언
class CObject;
class CUI;
class CScene
{
private:
	vector<CObject*> m_arrObj[(UINT)GROUP_TYPE::END];	// 오브젝트를 저장 및 관리할 벡터를 그룹 개수만큼 선언
	vector<CUI*>	 m_vecUI;							// UI 저장 벡터
	SCENE_TYPE		 m_eSceneType;						// scene 타입
	wstring			 m_strName;							// Scene 이름

public:		
	const wstring& GetName()	{ return m_strName; }
	void SetName(const wstring& _strName) { m_strName = _strName; }
	
	
public:
	virtual void start();
	virtual void update();
	virtual void finalupdate();
	virtual void render(HDC _dc);

	virtual void Enter() = 0;	// 해당 씬에 진입시 호출
	virtual void Exit() = 0;	// 해당 씬 나올 때 호출

	// Scene에 포함된 object들을 순회하며 Save,Load한다.
	virtual void SaveSceneData(const wstring& _strRelativePath);
	virtual void LoadSceneData(const wstring& _strRelativePath);

public:
	void update_objects();
	void finalupdate_objects();
	void render_objects(HDC _dc);

	void update_ui();
	void finalupdate_ui();
	void render_ui(HDC _dc);


public:
	void AddObject(CObject* _pObj, GROUP_TYPE _eType);

	vector<CObject*>* GetObjArray() { return m_arrObj; }
	const vector<CObject*>& GetGroupObject(GROUP_TYPE _eType)
	{
		return	m_arrObj[(UINT)_eType];
	}

public:
	void AddUI(CUI* _pUI){	m_vecUI.push_back(_pUI);}
	vector<CUI*>& GetVecUI() { return m_vecUI; }

public:
	void StoreLoadObj();	// 다음 씬으로 가져갈 obj들 저장
	void DeleteGroup(GROUP_TYPE _eGroup);		// 특정 그룹의 obj들 삭제
	void DeleteObjSceneChange();	// 다음 씬 넘어가기전 삭제할 obj들 삭제
	void ClearDeadObj();	// dead한 object들을 array에서 뺀다.
	
	bool LoadStoredObj();	// 이전 씬에서 가져올 obj들 load

	SCENE_TYPE GetSceneType() { return m_eSceneType; }

public:
	CScene(SCENE_TYPE _eType);
	virtual ~CScene();
};

