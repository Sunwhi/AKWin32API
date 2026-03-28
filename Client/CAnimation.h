#pragma once

struct tAnimFrm
{
	Vec2 vLT;
	Vec2 vSliceSize;
	Vec2 vOffset;
	float fDuration;
};
class CAnimator;
class CTexture;
class CAnimation
{
private:
	wstring				m_strName;
	CAnimator*			m_pAnimator;
	CTexture*			m_pTex;			// Animation이 사용하는 texture

	vector<tAnimFrm>	m_vecFrm;		// 프레임 별 정보 모은 vector
	int					m_iCurFrm;		// 현재 프레임

	float				m_fAcc;			// 시간 누적

	bool				m_bFinish;		// Animation이 끝났는가

public:
	bool IsFinish() { return m_bFinish; }
	void SetFrame(int _iFrameIdx);

	tAnimFrm& GetFrame(int _iFrameIdx) { return m_vecFrm[_iFrameIdx]; }
	size_t GetMaxFrame() { return m_vecFrm.size(); }

public:
	void update();
	void render(HDC _dc);

	void Create(CTexture* _pTex, Vec2 _vLT, Vec2 _vSliceSize, Vec2 _vStep, Vec2 _vOffset, float _fDuration, int _iFrameCount);
	void Save(const wstring& _strRelativePath);
	void Load(const wstring& _strRelativePath);

public:
	CAnimation();
	CAnimation(const wstring& _strName, CAnimator* _pAnimator);
	~CAnimation();
};

