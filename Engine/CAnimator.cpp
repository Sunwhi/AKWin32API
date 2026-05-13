#include "pch.h"
#include "CAnimator.h"
#include "CObject.h"
#include "CAnimation.h"


CAnimator::CAnimator()
	:m_mapAnim{}, m_pCurAnim{}, m_bRepeat{ false }, m_iDir{ 1 }
{
	m_eCompType = COMP_TYPE::ANIMATOR;
}

CAnimator::CAnimator(const CAnimator& _other)
	: m_iDir{ _other.m_iDir }, m_bRepeat{ _other.m_bRepeat }
{
	m_eCompType = COMP_TYPE::ANIMATOR;

	// m_mapAnim 깊은복사
	auto iter = _other.m_mapAnim.begin();
	for (iter; iter != _other.m_mapAnim.end(); iter++)
	{
		wstring strKey = iter->first;
		CAnimation* pCloneAnim = new CAnimation(*iter->second);
		// 중요!!!
		pCloneAnim->SetAnimator(this);

		m_mapAnim[strKey] = pCloneAnim;
	}

	// new로 새로 만들면 안됨!!!!! 위에 map에 추가한 그 animation 연결!!!!!!!!
	if (_other.m_pCurAnim != nullptr)
	{
		wstring strKey = _other.m_pCurAnim->GetName();
		m_pCurAnim = m_mapAnim[strKey];
	}
}

CAnimator::~CAnimator()
{
	Safe_Delete_Map<wstring, CAnimation*>(m_mapAnim);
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

void CAnimator::SaveComponent(FILE* _pFile)
{
	// Map 저장
	size_t iMapSize = m_mapAnim.size();
	fwrite(&iMapSize, sizeof(size_t), 1, _pFile);

	auto iter = m_mapAnim.begin();
	for (iter; iter != m_mapAnim.end(); iter++)
	{
		wstring strKey = iter->first;
		size_t iKeyLen = strKey.length();
		fwrite(&iKeyLen, sizeof(size_t), 1, _pFile);

		fwrite(strKey.c_str(), sizeof(wchar_t), iKeyLen, _pFile);

		iter->second->Save(_pFile);
	}

	fwrite(&m_bRepeat, sizeof(bool), 1, _pFile);

	//// CurAnimation key저장
	//if (m_pCurAnim != nullptr)
	//{
	//	wstring strName = m_pCurAnim->GetName();
	//	size_t iNameLen = strName.length();
	//	fwrite(&iNameLen, sizeof(size_t), 1, _pFile);
	//	fwrite(strName.c_str(), sizeof(wchar_t), iNameLen, _pFile);
	//}
}

void CAnimator::LoadComponent(FILE* _pFile)
{
	auto iter = m_mapAnim.begin();
	for (iter; iter != m_mapAnim.end(); iter++)
	{
		delete iter->second;
	}
	m_mapAnim.clear();


	// Map 불러오기
	size_t iMapSize = 0;
	fread(&iMapSize, sizeof(size_t), 1, _pFile);

	for (size_t i = 0; i < iMapSize; i++)
	{
		size_t iKeyLen = 0;
		fread(&iKeyLen, sizeof(size_t), 1, _pFile);

		wchar_t szBuffer[256];
		fread(szBuffer, sizeof(wchar_t), iKeyLen, _pFile);
		szBuffer[iKeyLen] = L'\0';
		wstring strKey = szBuffer;

		CAnimation* pAnim = new CAnimation();
		pAnim->SetAnimator(this);
		pAnim->Load(_pFile);

		m_mapAnim[strKey] = pAnim;
	}

	fread(&m_bRepeat, sizeof(bool), 1, _pFile);


	//// CurAnimation 불러오기
	//wchar_t szKey[256];
	//size_t iKeyLen;
	//fread(&iKeyLen, sizeof(size_t), 1, _pFile);
	//fread(szKey, sizeof(wchar_t), iKeyLen, _pFile);
	//
	//iter = m_mapAnim.find(szKey);
	//m_pCurAnim = iter->second;

	m_iDir = 1;
	m_pCurAnim = nullptr;
}
