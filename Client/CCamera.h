#pragma once

class CObject;
class CTexture;

enum class CAM_EFFECT
{
	FADE_IN,
	FADE_OUT,
	NONE,
};
class CCamera
{
	SINGLE(CCamera)

private:
	Vec2		m_vLookAt;	// 카메라가 보는 위치
	Vec2		m_vCurLookAt; // 이전 위치와 현재 위치 보정 위치
	Vec2		m_vPrevLookAt; // 이전 프레임에서 카메라가 보던 위치
	CObject*	m_pTargetObj;	// 카메라 타겟 오브젝트

	Vec2		m_vDiff;		// 카메라 중앙위치와, 카메라 LookAt 간의 차이값
	float		m_fMoveDIst;	// PrevLookAt에서부터 새로 찍은 LookAt까지 이동해야하는 거리
	float		m_fTime;		// 몇초에 걸쳐서 카메라 이동
	float		m_fStartSpeed;	// 이동 시작할 때 순간 속도
	float		m_fSpeed;		// 카메라 이동 속도
	float		m_fMoveAccTime;		// 누적 시간


	CAM_EFFECT  m_eCamEffect;	// 카메라 효과
	CTexture*	m_pVeilTex;		// 가림막 텍스처
	float		m_fEffectDuration;    // 카메라 효과 지속시간
	float		m_fEffectAccTime;	// 누적시간
	float		m_fEffectSpeed;
	float		m_fAlpha;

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
		m_eCamEffect = CAM_EFFECT::FADE_IN;
		m_fEffectDuration = _fDuration;
		m_fEffectSpeed = 255 / _fDuration;
		m_fAlpha = 255.f;
		m_fEffectAccTime = 0.f;
	}
	void FadeOut(float _fDuration)
	{
		m_eCamEffect = CAM_EFFECT::FADE_OUT;
		m_fEffectDuration = _fDuration;
		m_fEffectSpeed = 255 / _fDuration;
		m_fAlpha = 0.f;
	}

public:
	void init();
	void update();
	void render(HDC _dc);

private:
	void CalDiff();
};

