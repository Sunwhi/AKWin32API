#include "pch.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CPathMgr.h"
#include "CSound.h"
#include "CSoundMgr.h"

CResMgr::CResMgr()
	: m_mapTex{}
{
}

CResMgr::~CResMgr()
{
	Safe_Delete_Map<wstring, CRes*>(m_mapTex);
}

// 원하는 이미지 파일을 Texture 객체로 만들어 가져와 map에 저장한다. 계속해서 재활용
CTexture* CResMgr::LoadTexture(const wstring& _strKey, const wstring& _strRelativePath, COLORREF _tTransparentRGB)
{
	CTexture* pTex = FindTexture(_strKey);

	if (pTex != nullptr)
	{
		return pTex;
	}

	pTex = new CTexture;

	wstring wstrFilePath = CPathMgr::GetInstance()->GetContentPath();
	wstrFilePath += _strRelativePath;

	pTex->Load(wstrFilePath, _tTransparentRGB);
	pTex->SetKey(_strKey);
	pTex->SetRelativePath(_strRelativePath);

	m_mapTex.insert(make_pair(_strKey, pTex));


	return pTex;
}

CTexture* CResMgr::FindTexture(const wstring& _strKey)
{
	//map<wstring, CTexture*>::iterator iter = m_mapTex.find(_strKey);
	auto iter = m_mapTex.find(_strKey);

	if (iter != m_mapTex.end())
		return (CTexture*)iter->second;
	else
		return nullptr;
}

CTexture* CResMgr::CreateTexture(const wstring& _strKey, UINT iWidth, UINT iHeight)
{
	CTexture* pTex = FindTexture(_strKey);

	if (pTex != nullptr)
	{
		return pTex;
	}

	pTex = new CTexture;

	pTex->Create(iWidth, iHeight);
	pTex->SetKey(_strKey);

	m_mapTex.insert(make_pair(_strKey, pTex));

	return pTex;
}

CSound* CResMgr::LoadSound(const wstring& _strKey, const wstring& _strRelativePath)
{
	CSound* pSound = FindSound(_strKey);
	if (pSound != nullptr)
		return pSound;

	pSound = new CSound;

	wstring strPath = CPathMgr::GetInstance()->GetContentPath();
	strPath += _strRelativePath;

	pSound->Load(strPath);

	pSound->SetKey(_strKey);
	pSound->SetRelativePath(_strRelativePath);

	m_mapSound.insert(make_pair(_strKey, pSound));

	return pSound;
}

CSound* CResMgr::FindSound(const wstring& _strKey)
{
	map<wstring, CSound*>::iterator iter = m_mapSound.find(_strKey);
	if (iter == m_mapSound.end())
	{
		return nullptr;
	}
	else
	{
		return iter->second;
	}
}

//CSound* CResMgr::CreateSound(const wstring& _strKey)
//{
//	CSound* pSound = FindSound(_strKey);
//
//	if (pSound != nullptr)
//	{
//		return pSound;
//	}
//
//	pSound = new CSound;
//
//	pSound->SetKey(_strKey);
//
//	m_mapSound.insert(make_pair(_strKey, pSound));
//
//	return pSound;
//}

void CResMgr::RegisterPrefab(const wstring& _strKey, CPrefab* _pPrefab)
{
	m_mapPrefab[_strKey] = _pPrefab;
}

CPrefab* CResMgr::LoadPrefab(const wstring& _strKey)
{
	auto iter = m_mapPrefab.begin();
	iter = m_mapPrefab.find(_strKey);

	if (iter != m_mapPrefab.end())
	{
		return iter->second;
	}
	return nullptr;
}
