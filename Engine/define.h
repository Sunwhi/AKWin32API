#pragma once

// Singleton ¸ÅÅ©·Î
#define SINGLE(type)public:\
						static type* GetInstance()\
						{\
							static type mgr;\
							return &mgr;\
						}\
					private:\
						type();\
						~type();

#define fDT CTimeMgr::GetInstance()->GetfDT();
#define DT	CTimeMgr::GetInstance()->GetDT();

#define KEY_CHECK(key, state)	CKeyMgr::GetInstance()->GetKeyState(key) == state

#define KEY_HOLD(key)	KEY_CHECK(key, KEY_STATE::HOLD)
#define KEY_TAP(key)	KEY_CHECK(key, KEY_STATE::TAP)
#define KEY_AWAY(key)	KEY_CHECK(key, KEY_STATE::AWAY)
#define KEY_NONE(key)	KEY_CHECK(key, KEY_STATE::NONE)
#define MOUSE_POS	CKeyMgr::GetInstance()->GetMousePos()

#define PI 3.1415926

#define TILE_SIZE 64


enum class GROUP_TYPE
{
	DEFAULT,
	TILEMAP,
	GROUND,
	MONSTER,
	EFFECT,
	PLAYER,
	SPAWNER,
	P_MISSILE,
	M_MISSILE,

	END = 32
};

enum class SCENE_TYPE
{
	TOOL,
	START,
	STAGE_01,
	STAGE_02,

	LAST,
};

enum class MON_TYPE
{
	FIX,
	LR,
	CIRCLE,
	WAVE,
};

enum class BRUSH_TYPE
{
	HOLLOW,
	BLACK,
	WHITE,
	RED,
	END,
};

enum class PEN_TYPE
{
	RED,
	SOFTRED,
	GREEN,
	SOFTGREEN,
	BLUE,
	SOFTBLUE,
	END,
};

enum class EVENT_TYPE
{
	CREATE_OBJECT,
	DELETE_OBJECT,
	CREATE_UI,
	DELETE_UI,
	RETURN_POOL,
	SCENE_CHANGE,
	CHANGE_AI_STATE,

	END,
};

enum class COMP_TYPE
{
	FSM,
	SPAWN,
	SHOOT,
	DELETE_TYPE,
	MOVEMENT,
	STAT,
	GRAVITY,
	RIGIDBODY,
	RENDER,
	COLLIDER,
	SCRIPT,
	END,
};

enum class SCRIPT_TYPE
{
	PLAYER_CONTROLLER
};