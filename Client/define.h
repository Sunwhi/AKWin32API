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

enum class GROUP_TYPE
{
	DEFAULT,
	PLAYER,
	MISSILE,
	MONSTER,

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