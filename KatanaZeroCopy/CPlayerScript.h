#pragma once
#include "CComponent.h"
#include "CScript.h"
class CObject;
class CPlayerScript :
	public CScript
{
private:
	bool	m_bKeyPressed;  // 이동키가 눌리고 있나? Idle 상태 확인 위해

public:
	virtual void update() override;
	virtual CComponent* Clone() override;

	virtual void SaveComponent(FILE* _pFile) override;
	virtual void LoadComponent(FILE* _pFile) override;


public:
	void update_KeyPressed();
	void update_tile_collide();
	void floor_tile_collide();
	void wall_tile_collide();

public:
	bool IsAnyKeyPressed() { return m_bKeyPressed; }

public:
	CPlayerScript();
	~CPlayerScript();
};

