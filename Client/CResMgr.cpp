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
	auto iter = m_mapTex.begin();
	for (; iter != m_mapTex.end(); iter++)
	{
		delete iter->second;
	}
}

// 원하는 이미지 파일을 Texture 객체로 만들어 가져와 map에 저장한다. 계속해서 재활용
CTexture* CResMgr::LoadTexture(const wstring& _strKey, const wstring& _strRelativePath)
{
	CTexture* pTex = FindTexture(_strKey);

	if (pTex != nullptr)
	{
		return pTex;
	}

	auto iter = m_mapTex.find(_strKey);
	if (iter != m_mapTex.end())
	{
		return m_mapTex[_strKey];
	}

	pTex = new CTexture;

	wstring wstrFilePath = CPathMgr::GetInstance()->GetContentPath();
	wstrFilePath += _strRelativePath;

	pTex->Load(wstrFilePath);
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
		return iter->second;
	else
		return nullptr;
}
