#include "pch.h"
#include "CAnimator.h"
#include "CObject.h"
#include "CAnimation.h"


CAnimator::~CAnimator()
{
	Safe_Delete_Map<wstring, CAnimation*>(m_mapAnim);
}

CAnimator::CAnimator(CObject* _pOwner)
	: CComponent(_pOwner, COMP_TYPE::RENDER), m_mapAnim{}, m_pCurAnim{}, m_bRepeat{ false }, m_iDir{1}
{
}

CAnimator::CAnimator(const CAnimator& _other)
	:CComponent(_other.m_pOwner, COMP_TYPE::RENDER), m_iDir{ _other.m_iDir }
{
	m_mapAnim = _other.m_mapAnim;

	CAnimation* pAnim = new CAnimation(*_other.m_pCurAnim);
	m_pCurAnim = pAnim;

	m_bRepeat = _other.m_bRepeat;
}

void CAnimator::finalupdate()
{
	if (m_pCurAnim != nullptr)
	{
		m_pCurAnim->update();
		
		if (m_bRepeat && m_pCurAnim->IsFinish())
		{
			m_pCurAnim->SetFrame(0);
		}
	}
}

void CAnimator::render(HDC _dc)
{
	if(m_pCurAnim != nullptr)
	{
		m_pCurAnim->render(_dc);
	}
}

void CAnimator::CreateAnimation(const wstring& _strAnimName, CTexture* _pTex, Vec2 _vLT, Vec2 _vSliceSize,
	Vec2 _vStep, Vec2 _vOffset, float _fDuration, int _iFrameCount)
{
	CAnimation* pAnim = FindAnimation(_strAnimName);
	assert(pAnim == nullptr);
	
	pAnim = new CAnimation(_strAnimName, this);

	pAnim->Create(_strAnimName, _pTex, _vLT, _vSliceSize, _vStep, _vOffset, _fDuration, _iFrameCount);

	m_mapAnim.insert(make_pair(_strAnimName, pAnim));
}


CAnimation* CAnimator::FindAnimation(const wstring& _strName)
{
	map<wstring, CAnimation*>::iterator iter = m_mapAnim.find(_strName);

	if (iter == m_mapAnim.end())
	{
		return nullptr;
	}
	return iter->second;
}


void CAnimator::Play(const wstring& _strName, bool _bRepeat)
{
	m_bRepeat = _bRepeat;

	CAnimation* pAnim = FindAnimation(_strName);
	if (pAnim != nullptr)
	{
		m_pCurAnim = pAnim;
	}
}


void CAnimator::LoadAnimation(const wstring& _strRelativePath, COLORREF _tTransparent)
{
	CAnimation* pAnim = new CAnimation();
	pAnim->Load(_strRelativePath, _tTransparent);
	pAnim->SetAnimator(this);

	m_mapAnim.insert(make_pair(pAnim->GetName(), pAnim));
}

CComponent* CAnimator::Clone()
{
	return new CAnimator(*this);
}