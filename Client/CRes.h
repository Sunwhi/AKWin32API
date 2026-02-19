#pragma once
class CRes
{
private:
	wstring m_wstrKey;			 // 리소스 키
	wstring m_wstrRelativePath;	 // 리소스 경로

public:
	void SetKey(wstring& _strKey) { m_wstrKey = _strKey; }
	void SetRelativePath(wstring& _strPath) { m_wstrRelativePath = _strPath; }

	wstring& GetKey() { return m_wstrKey; }
	wstring& GetRelativePath() { return m_wstrRelativePath; }

public:
	CRes();
	~CRes();
};

