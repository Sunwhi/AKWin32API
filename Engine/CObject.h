#pragma once
#include "CCamera.h"
#include "CScript.h"

class CComponent;
class CCollider;
class CObject
{
private:
	vector<CComponent*> m_arrComp[(UINT)COMP_TYPE::END];

private:
	Vec2		m_vPos;
	Vec2		m_vScale;
	
	bool		m_bIsAlive;
	bool		m_bPersistent;	// 씬 전환 시 유지 여부

	GROUP_TYPE	m_eGroup;

	wstring		m_strName;

	// 이 Object가 Prefab으로부터 instantiate된건가? Prefab과 일반 Object를 구분하기 위해 필요
	wstring		m_strPrefabKey;

public:
	void AddComponent(CComponent* _pComponent);

	// COMP_TYPE에 컴포넌트가 하나만 있을 때
	const CComponent* GetComponent(COMP_TYPE _eType) const
	{
		const vector<CComponent*>& vecComp = m_arrComp[(UINT)_eType];
		if (vecComp.empty()) return nullptr;
		if (vecComp.size() == 1) return vecComp[0];
		return nullptr;
	}
	// 수정 가능버전
	CComponent* GetComponent(COMP_TYPE _eType) 
	{
		const vector<CComponent*>& vecComp = m_arrComp[(UINT)_eType];
		if (vecComp.empty()) return nullptr;
		if (vecComp.size() == 1) return vecComp[0];
		return nullptr;
	}
	// component가 여러개 있을 때 idx로 골라온다.
	CComponent* GetComponent(COMP_TYPE _eType, int _iIdx)
	{
		const vector<CComponent*>& vecComp = m_arrComp[(UINT)_eType];
		return vecComp[_iIdx];
	}

	CComponent* GetScript(SCRIPT_TYPE _eType)
	{
		const vector<CComponent*>& vecScript = m_arrComp[(UINT)COMP_TYPE::SCRIPT];
		for (size_t i = 0; i < vecScript.size(); i++)
		{
			CComponent* pComp = vecScript[i];
			CScript* pScript = (CScript*)pComp;

			if (pScript->GetScriptType() == _eType) return pScript;
		}
		assert(nullptr);
		return nullptr;
	}
	vector<CComponent*>& GetComponentVec(COMP_TYPE _eType) { return m_arrComp[(UINT)_eType]; }

public:
	void SetPos(Vec2 _vPos) { m_vPos = _vPos; }
	void SetScale(Vec2 _vScale) { m_vScale = _vScale; }

	Vec2 GetPos() { return m_vPos; }
	Vec2 GetScale() { return m_vScale; }

	void SetAlive() { m_bIsAlive = true; }
	bool IsDead() { return !m_bIsAlive; }

	void SetName(const wstring& _strName) { m_strName = _strName; }
	wstring& GetName() { return m_strName; }

	GROUP_TYPE GetGroup() { return m_eGroup; }
	void SetGroup(GROUP_TYPE _eGroup) { m_eGroup = _eGroup; }

	void DontDestroyOnLoad() { m_bPersistent = true; }
	bool IsPersistent() { return m_bPersistent; }

	void OnSceneEnter();	// 새로운 씬 들어갈때 모든 컴포넌트 OnSceneEnter 호출


	void SetPrefabKey(wstring& _strKey) { m_strPrefabKey = _strKey; }
	wstring& GetPrefabKey() { return m_strPrefabKey; }

private:
	void SetDead() { m_bIsAlive = false; }

public:
	virtual void start() {}	// 씬 시작 직전에 호출
	virtual void update();
	virtual void finalupdate();
	virtual void render(HDC _dc);

	virtual void DeleteObj();

	virtual CObject* CloneObj();

public:
	virtual void OnCollision(CCollider* _pOther) {}
	virtual void OnCollisionEnter(CCollider* _pOther) {}
	virtual void OnCollisionExit(CCollider* _pOther) {}

public:
	virtual void SaveData(FILE* _pFile);
	virtual void LoadData(FILE* _pFile);

public:
	CObject();
	CObject(Vec2 _vPos, Vec2 _vScale);
	CObject(const CObject& _origin);
	virtual ~CObject();

	friend class CEventMgr;
};

