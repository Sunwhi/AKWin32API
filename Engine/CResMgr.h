#pragma once

class CTexture;
class CRes;
class CSound;
class CPrefab;
class CResMgr
{
	SINGLE(CResMgr);

private:
	map<wstring, CRes*>		m_mapTex;
	map<wstring, CSound*>	m_mapSound;
	map<wstring, CPrefab*>		m_mapPrefab;

public:
	CTexture* LoadTexture(const wstring& _strKey, const wstring& _strRelativePath, COLORREF _tTransparentRGB);
	CTexture* FindTexture(const wstring& _strKey);
	CTexture* CreateTexture(const wstring& _strKey, UINT iWidth, UINT iHeight);

	CSound* LoadSound(const wstring& _strKey, const wstring& _strRelativePath);
	CSound* FindSound(const wstring& _strKey);
	//CSound* CreateSound(const wstring& _strKey);

	void RegisterPrefab(const wstring& _strKey, CPrefab* _pPrefab);
	CPrefab* LoadPrefab(const wstring& _strKey);
};

