#pragma once

class CMissile;
class CMissileMgr
{
	SINGLE(CMissileMgr)

private:
	vector<CMissile*> m_vPool;
	const int POOL_SIZE = 100;

	vector<int> m_vFreeID;

public:
	void push_stack(int _idx);
	int pop_stack();

public:
	void init();

public:
	CMissile* GetMissile();
	void ReturnMissile(int _ID);
};

