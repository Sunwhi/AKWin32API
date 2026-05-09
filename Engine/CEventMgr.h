#pragma once

//class CMissile;
struct tEvent
{
	EVENT_TYPE		eEven;
	DWORD_PTR		lParam;
	DWORD_PTR		rParam;
	wstring			strParam;
};

class CEventMgr
{
	SINGLE(CEventMgr)

private:
	vector<tEvent>		 m_vecEvent;
	vector<CObject*>	 m_vecDead;
	vector<CUI*>		 m_vecDeadUI;
	//vector<CMissile*>	 m_vecPool;

private:
	void Execute(const tEvent& _eve);

public:
	void update();

public:
	void AddEvent(const tEvent& _eve) { m_vecEvent.push_back(_eve); }
};

