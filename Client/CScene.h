#pragma once

// 전방 선언
class CObject;
class CScene
{
private:
	vector<CObject*> m_arrObj[(UINT)GROUP_TYPE::END]; // 오브젝트를 저장 및 관리할 벡터를 그룹 개수만큼 선언
	wstring			 m_strName; // Scene 이름

	Vec2			 m_vTileCount;

public:
	const wstring& GetName()	{ return m_strName; }
	void SetName(const wstring& _strName) { m_strName = _strName; }
	
	Vec2 GetTileCount() { return m_vTileCount; }
	void SetTileCount(Vec2 _vCount) { m_vTileCount = _vCount; }
	
public:
	virtual void start();
	virtual void update();
	virtual void finalupdate();
	virtual void render(HDC _dc);
	void render_tile(HDC _dc);

	virtual void Enter() = 0;	// 해당 씬에 진입시 호출
	virtual void Exit() = 0;	// 해당 씬 나올 때 호출

public:
	void AddObject(CObject* _pObj, GROUP_TYPE _eType);
	const vector<CObject*>& GetGroupObject(GROUP_TYPE _eType)
	{
		return	m_arrObj[(UINT)_eType];
	}
	vector<CObject*>& GetUIGroup()
	{
		return m_arrObj[(UINT)GROUP_TYPE::UI];
	}

	
	void CreateTile(UINT _iXCount, UINT _iYCount, int _iMaxTileIdx);
	void LoadTile(const wstring& _strRelativePath);

public:
	void StoreLoadObj();	// 다음 씬으로 가져갈 obj들 저장
	void DeleteGroup(GROUP_TYPE _eGroup);		// 특정 그룹의 obj들 삭제
	void DeleteObjSceneChange();	// 다음 씬 넘어가기전 삭제할 obj들 삭제
	void ClearDeadObj();	// dead한 object들을 array에서 뺀다.
	
	bool LoadStoredObj();	// 이전 씬에서 가져올 obj들 load

public:
	CScene();
	virtual ~CScene();
};

