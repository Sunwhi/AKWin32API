#include "pch.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CPathMgr.h"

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

	//auto iter = m_mapTex.find(_strKey);
	//if (iter != m_mapTex.end())
	//{
	//	return (CTexture*)m_mapTex[_strKey];
	//}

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
