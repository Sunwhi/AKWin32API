#pragma once

class CObject;
class CTexture;

enum class CAM_EFFECT
{
	FADE_IN,
	FADE_OUT,
	NONE,
};

struct tCamEffect
{
	CAM_EFFECT	eCamEffect; // 카메라 효과
	float		fDuration;  // 카메라 효과 지속시간
	float		fAccTime;   // 누적시간
};

class CCamera
{
	SINGLE(CCamera)

private:
	Vec2			 m_vLookAt;			// 카메라가 보는 위치
	Vec2			 m_vCurLookAt;		// 이전 위치와 현재 위치 보정 위치
	Vec2			 m_vPrevLookAt;		// 이전 프레임에서 카메라가 보던 위치
	CObject*		 m_pTargetObj;		// 카메라 타겟 오브젝트
					 
	Vec2			 m_vDiff;			// 카메라 중앙위치와, 카메라 LookAt 간의 차이값
	float			 m_fMoveDIst;		// PrevLookAt에서부터 새로 찍은 LookAt까지 이동해야하는 거리
	float			 m_fTime;			// 몇초에 걸쳐서 카메라 이동
	float			 m_fStartSpeed;		// 이동 시작할 때 순간 속도
	float			 m_fSpeed;			// 카메라 이동 속도
	float			 m_fMoveAccTime;	// 누적 시간

	CTexture*		 m_pVeilTex;		// 가림막 텍스처

	list<tCamEffect> m_listCamEffect;	// 순차적으로 적용시킬 cameffect모음 list

public:
	// 카메라를 새로운 클릭 위치로 변경
	void SetLookAt(Vec2 _vLook)
	{ 
		m_vLookAt = _vLook; 
		m_fMoveDIst = (m_vLookAt - m_vPrevLookAt).GetLength();
		m_fStartSpeed = 2 * m_fMoveDIst / m_fTime;
		//m_fSpeed = 2 * m_fMoveDIst / m_fTime;
		m_fMoveAccTime = 0;
	}
	void SetCurLookAt(Vec2 _vLook) { m_vCurLookAt = _vLook; }
	void SetPrevLookAt(Vec2 _vLook) { m_vPrevLookAt = _vLook; }
	void SetTarget(CObject* _pTarget) {m_pTargetObj = _pTarget; } 

	Vec2 GetLookAt() { return m_vLookAt; }
	Vec2 GetCurLookAt() { return m_vCurLookAt; }
	Vec2 GetRenderPos(Vec2 _vObjPos) { return _vObjPos - m_vDiff; }
	Vec2 GetRealPos(Vec2 _vObjPos) { return _vObjPos + m_vDiff; }

	void FadeIn(float _fDuration)
	{
		tCamEffect t = {};
		t.eCamEffect = CAM_EFFECT::FADE_IN;
		t.fAccTime = 0.f;
		t.fDuration = _fDuration;

		m_listCamEffect.push_back(t);
	}
	void FadeOut(float _fDuration)
	{
		tCamEffect t = {};
		t.eCamEffect = CAM_EFFECT::FADE_OUT;
		t.fAccTime = 0.f;
		t.fDuration = _fDuration;

		m_listCamEffect.push_back(t);
	}

public:
	void init();
	void update();
	void render(HDC _dc);

private:
	void CalDiff();
};

