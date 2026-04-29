#pragma once

// 1. 프레임 동기화
// 동일 프레임 내에서 같은 키에 대해, 동일한 이벤트를 가져간다.

// 2. 키 입력 이벤트 처리
// tap, hold, away

enum class KEY_STATE
{
	NONE,	// 눌리지 않았고, 이전에도 눌리지 않은 상태
	TAP,	// 막 누른 시점
	HOLD,	// 누르고 있는 시점
	AWAY,	// 막 뗀 시점
};

enum class KEY
{
	UP,
	LEFT,
	RIGHT,
	DOWN,

	Q,
	W,
	E,
	R,
	T,
	A,
	S,
	D,
	F,
	G,
	Z,
	X,
	C,
	V,
	B,
	N,
	M,

	ALT,
	CTRL,
	LSHIFT,
	ENTER,
	SPACE,
	TAB,
	ESC,

	LBTN,
	RBTN,

	SCROLL,

	ZERO,
	ONE,
	TWO,
	THREE,
	FOUR,
	FIVE,
	SIX,
	SEVEN,
	EIGHT,
	NINE,

	LAST,
};

struct tKeyInfo
{
	//KEY			eKey;
	KEY_STATE	eKeyState;		// 키의 상태값
	bool		bPrevPush;		// 이전 프레임에서 눌렸는지 여부
};

class CKeyMgr
{
	SINGLE(CKeyMgr);

private:
	vector<tKeyInfo> m_vecKey; 
	Vec2			 m_vCurMousePos;
	bool			 m_bKeyPressed;	// 이번 프레임에 어떠한 키라도 눌린적 있는지 여부
	int				 m_iWheelDir; // 휠 방향 (+ : 위 / - : 아래)

public:
	void Init();
	void update();
	void ClearKeyState();
	KEY_STATE GetKeyState(KEY eKey) { return m_vecKey[(int)eKey].eKeyState; }
	Vec2 GetMousePos() const { return m_vCurMousePos; } 
	bool GetKeyPressed() const { return m_bKeyPressed; }

	int GetWheelDir() const { return m_iWheelDir; }
	void SetWheelDir(int _iDir) { m_iWheelDir = _iDir; }
};

