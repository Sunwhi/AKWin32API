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
	void ResetFinish() { m_bFinish = false; }	// repeat 안하는 애니메이션의 경우 다음 호출을 대비해 finish를 false로

	tAnimFrm& GetFrame(int _iFrameIdx) { return m_vecFrm[_iFrameIdx]; }
	size_t GetMaxFrame() { return m_vecFrm.size(); }

	void SetAnimator(CAnimator* _pAnim) { m_pAnimator = _pAnim; }

	wstring& GetName() { return m_strName; }
	void SetName(const wstring& _strName) { m_strName = _strName; }

public:
	void update();
	void render(HDC _dc);

	void Create(const wstring& _strAnimName, CTexture* _pTex, Vec2 _vLT, Vec2 _vSliceSize, Vec2 _vStep, Vec2 _vOffset, float _fDuration, int _iFrameCount);

	void Save(const wstring& _strRelativePath);
	void Load(const wstring& _strRelativePath, COLORREF _tTransparent);

	void Save(FILE* _pFile);
	void Load(FILE* _pFile);

public:
	CAnimation();
	CAnimation(const wstring& _strName, CAnimator* _pAnimator);
	CAnimation(CAnimation& _origin);
	~CAnimation();

	friend class CAnimator;
};

