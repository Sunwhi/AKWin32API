#include "CPrefab.h"
#include "CObject.h"

CPrefab::CPrefab()
	: m_pOriginObj{ nullptr }
{
}

CPrefab::~CPrefab()
{
}

void CPrefab::Save(wstring _strPath)
{
	FILE* pFile;
	_wfopen_s(&pFile, _strPath.c_str(), L"wb");
	assert(pFile);

	m_pOriginObj->SaveData(pFile);

	fclose(pFile);
}

void CPrefab::Load(wstring _strPath)
{
	FILE* pFile;
	_wfopen_s(&pFile, _strPath.c_str(), L"rb");
	assert(pFile);

	if (m_pOriginObj != nullptr)
	{
		delete m_pOriginObj;
	}
	m_pOriginObj = new CObject();

	m_pOriginObj->LoadData(pFile);

	fclose(pFile);
}
