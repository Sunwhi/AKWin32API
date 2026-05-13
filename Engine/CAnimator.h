#pragma once
#include "CComponent.h"
#include "CRenderComponent.h"

class CObject;
class CAnimation;
class CTexture;
class CAnimator :
    public CRenderComponent
{
private:
    map<wstring, CAnimation*>   m_mapAnim;      // 모든 애니메이션
    CAnimation*                 m_pCurAnim;     // 현재 재생중인 애니메이션
    bool                        m_bRepeat;      // 반복 재생 여부
    int                         m_iDir;         // 좌우 방향

public:
    void CreateAnimation(const wstring& _strAnimName, CTexture* _pTex, Vec2 _vLT, Vec2 _vSliceSize, 
                        Vec2 _vStep, Vec2 _vOffset, float _fDuration, int _iFrameCount);
    
    CAnimation* FindAnimation(const wstring& _strName);

    void Play(const wstring& _strName, bool _bRepeat);

    void LoadAnimation(const wstring& _strRelativePath, COLORREF _tTransparent);

public:
    int GetDir() { return m_iDir; }
    void SetDir(int _iDir) { m_iDir = _iDir; }

    CAnimation* GetCurAnim() { return m_pCurAnim; }
    void SetCurAnim(CAnimation* _pAnim) { m_pCurAnim = _pAnim; }

public:
    virtual void render(HDC _dc) override;
    virtual void finalupdate() override;
    virtual CComponent* Clone() override;

    virtual void SaveComponent(FILE* _pFile) override;
    virtual void LoadComponent(FILE* _pFile) override;

public:
    CAnimator();
    CAnimator(const CAnimator& _other);
    ~CAnimator();
};

