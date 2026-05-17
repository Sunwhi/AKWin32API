#include "pch.h"
#include "CPathMgr.h"
#include "CCore.h"

CPathMgr::CPathMgr()
	: m_szContentPath{}, m_szRelativePath{}
{
}

CPathMgr::~CPathMgr()
{
}

void CPathMgr::init()
{
	GetCurrentDirectory(255, m_szContentPath);
	
	int len = (int)wcslen(m_szContentPath);

	for (int i = len - 1; i >= 0; i--)
	{
		if (m_szContentPath[i] == '\\')
		{
			m_szContentPath[i] = '\0';
			break;
		}
	}

	wcscat_s(m_szContentPath, 255, L"\\Output\\bin\\content2\\");
	m_szContentPath;
	//SetWindowText(CCore::GetInstance()->GetMainHwnd(), m_szContentPath);
}

wstring CPathMgr::GetRelativePath(const wchar_t* _filepath)
{
	wstring strFilePath = _filepath;
	wstring strContentPath = m_szContentPath;

	wstring strRelativePath = strFilePath.substr(strContentPath.length(), strFilePath.length() - strContentPath.length());

	return strRelativePath;
}

wstring CPathMgr::GetFileName(wstring& _strPath)
{
	wstring strFileName;

	size_t slashIdx = _strPath.find_last_of(L'\\');
	size_t dotIdx = _strPath.find_last_of(L'.');
	size_t filenameLen = dotIdx - slashIdx - 1;
	
	strFileName = _strPath.substr(slashIdx + 1, filenameLen);

	return strFileName;
}