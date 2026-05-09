#include "pch.h"
#include "CAnimation.h"
#include "CTexture.h"
#include "CAnimator.h"
#include "CObject.h"
#include "CTimeMgr.h"
#include "CCamera.h"
#include "CPathMgr.h"
#include "CResMgr.h"
#include "CSelectGDI.h"

CAnimation::CAnimation()
	: m_strName{}, m_pAnimator{}, m_vecFrm{}, m_pTex{}, m_iCurFrm{ 0 },
	m_fAcc{ 0 }, m_bFinish{ false }
{
}

CAnimation::CAnimation(const wstring& _strName, CAnimator* _pAnimator)
	: m_strName{ _strName }, m_pAnimator{ _pAnimator }, m_vecFrm{}, m_pTex{},
	m_iCurFrm{ 0 }, m_fAcc{ 0 }, m_bFinish{ false }
{
}

CAnimation::CAnimation(CAnimation& _origin)
	:m_strName{ _origin.m_strName }, m_pAnimator{ nullptr },m_pTex {_origin.m_pTex},
	m_iCurFrm{ 0 }, m_fAcc{ 0 }, m_bFinish{ false }, m_vecFrm{ _origin.m_vecFrm }
{
}

CAnimation::~CAnimation()
{
}

void CAnimation::SetFrame(int _iFrameId)
{
	m_fAcc = 0.f;
	m_iCurFrm = _iFrameId;
	m_bFinish = false;
}

void CAnimation::update()
{
	if (m_bFinish) return;

	m_fAcc += fDT;

	if (m_vecFrm[m_iCurFrm].fDuration < m_fAcc)
	{
		m_fAcc -= m_vecFrm[m_iCurFrm].fDuration;

		m_iCurFrm++;

		if (m_vecFrm.size() <= m_iCurFrm)
		{
			m_iCurFrm = 0;
			m_bFinish = true;
		}
	}
}

void CAnimation::render(HDC _dc)
{
	if (m_bFinish) return;

	CObject* pOwner = m_pAnimator->GetOwner();
	Vec2 vPos = pOwner->GetPos();
	vPos = vPos + m_vecFrm[m_iCurFrm].vOffset;

	vPos = CCamera::GetInstance()->GetRenderPos(vPos);

	int iDir = m_pAnimator->GetDir();

	// 가독성을 위해 크기를 미리 빼둡니다.
	int sliceW = (int)m_vecFrm[m_iCurFrm].vSliceSize.x;
	int sliceH = (int)m_vecFrm[m_iCurFrm].vSliceSize.y;

	int iDestX = (int)(vPos.x - sliceW / 2);
	int iDestY = (int)(vPos.y - sliceH / 2);

	// 1. 알파 블렌딩 옵션 설정 (매번 동일하므로 static으로 선언하면 더 빠릅니다)
	static BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };

	// 2. 방향에 따라 사용할 원본 DC와 소스 X 좌표 결정
	HDC hSrcDC = nullptr;
	int iSrcX = (int)m_vecFrm[m_iCurFrm].vLT.x;
	int iSrcY = (int)m_vecFrm[m_iCurFrm].vLT.y;

	if (iDir == 1) // 정방향 (오른쪽)
	{
		hSrcDC = m_pTex->GetDC(); // m_dc
	}
	else // 역방향 (왼쪽)
	{
		hSrcDC = m_pTex->GetRevDC(); // m_dc_Rev

		// [핵심] 뒤집힌 텍스처에서 해당 프레임의 위치를 다시 계산합니다.
		// 전체 가로 폭 - 원본 시작점 - 프레임 가로 폭
		int texWidth = m_pTex->GetWidth();
		iSrcX = texWidth - iSrcX - sliceW;
	}

	// 3. AlphaBlend 단 한 줄로 모든 렌더링 끝!
	// 임시 도화지 생성/파괴 로직이 사라져서 성능이 비약적으로 상승합니다.
	iDestX = iDestX - sliceW / 2 - 10.f;
	iDestY = iDestY - sliceH / 2 - 17.f;
	AlphaBlend(_dc
		, iDestX, iDestY
		, sliceW * 2.5f, sliceH * 2.f
		, hSrcDC
		, iSrcX, iSrcY
		, sliceW, sliceH
		, bf);
}

void CAnimation::Create(const wstring& _strAnimName, CTexture* _pTex, Vec2 _vLT, Vec2 _vSliceSize, Vec2 _vStep, Vec2 _vOffset, float _fDuration, int _iFrameCount)
{
	m_pTex = _pTex;

	tAnimFrm frm = {};
	frm.fDuration = _fDuration;
	frm.vSliceSize = _vSliceSize;
	m_vecFrm.reserve(_iFrameCount);
	SetName(_strAnimName);

	for (int i = 0; i < _iFrameCount; i++)
	{
		frm.vLT = _vLT + (_vStep * (float)i);
		frm.vOffset = _vOffset;

		m_vecFrm.push_back(frm);
	}
}


void CAnimation::Save(FILE* _pFile)
{
	// m_strName
	size_t iNameLen = m_strName.length();
	fwrite(&iNameLen, sizeof(size_t), 1, _pFile);
	fwrite(m_strName.c_str(), sizeof(wchar_t), iNameLen, _pFile);

	// Texture 있는 경우에만 저장하기
	bool bHasTex = (m_pTex != nullptr);
	fwrite(&bHasTex, sizeof(bool), 1, _pFile);

	if (bHasTex)
	{
		wstring& strKey = m_pTex->GetKey();
		size_t iKeyLen = strKey.length();
		fwrite(&iKeyLen, sizeof(size_t), 1, _pFile);
		fwrite(strKey.c_str(), sizeof(wchar_t), iKeyLen, _pFile);

		wstring& strRelativePath = m_pTex->GetRelativePath();
		size_t iPathLen = strRelativePath.length();
		fwrite(&iPathLen, sizeof(size_t), 1, _pFile);
		fwrite(strRelativePath.c_str(), sizeof(wchar_t), iPathLen, _pFile);
	}


	size_t iVecfrmSize = m_vecFrm.size();
	fwrite(&iVecfrmSize, sizeof(size_t), 1, _pFile);
	for (int i = 0; i < m_vecFrm.size(); i++)
	{
		tAnimFrm frm = m_vecFrm[i];

		fwrite(&frm.vLT, sizeof(Vec2), 1, _pFile);
		fwrite(&frm.vSliceSize, sizeof(Vec2), 1, _pFile);
		fwrite(&frm.vOffset, sizeof(Vec2), 1, _pFile);
		fwrite(&frm.fDuration, sizeof(float), 1, _pFile);
	}
}
void CAnimation::Load(FILE* _pFile)
{
	wchar_t strName[256];
	size_t iNameLen = 0;
	fread(&iNameLen, sizeof(size_t), 1, _pFile);
	fread(strName, sizeof(wchar_t), iNameLen, _pFile);
	strName[iNameLen] = L'\0';
	m_strName = strName;


	bool bHasTex = false;
	fread(&bHasTex, sizeof(bool), 1, _pFile);

	if (bHasTex)
	{
		wchar_t strKeyBuffer[256];
		size_t iKeyLen = 0;
		fread(&iKeyLen, sizeof(size_t), 1, _pFile);
		fread(strKeyBuffer, sizeof(wchar_t), iKeyLen, _pFile);
		strKeyBuffer[iKeyLen] = L'\0';
		wstring strKey = strKeyBuffer;

		wchar_t strPathBuffer[256];
		size_t iPathLen = 0;
		fread(&iPathLen, sizeof(size_t), 1, _pFile);
		fread(strPathBuffer, sizeof(wchar_t), iPathLen, _pFile);
		strPathBuffer[iPathLen] = L'\0';
		wstring strRelativePath = strPathBuffer;

		m_pTex = CResMgr::GetInstance()->LoadTexture(strKey, strRelativePath, RGB(255, 255, 255));
	}


	size_t iVecfrmSize = 0;
	fread(&iVecfrmSize, sizeof(size_t), 1, _pFile);
	// 빈공간 만들어두기
	m_vecFrm.resize(iVecfrmSize);

	for (int i = 0; i < iVecfrmSize; i++)
	{
		fread(&m_vecFrm[i].vLT, sizeof(Vec2), 1, _pFile);
		fread(&m_vecFrm[i].vSliceSize, sizeof(Vec2), 1, _pFile);
		fread(&m_vecFrm[i].vOffset, sizeof(Vec2), 1, _pFile);
		fread(&m_vecFrm[i].fDuration, sizeof(float), 1, _pFile);
	}

	m_iCurFrm = 0;
	m_fAcc = 0.f;
	m_bFinish = false;
}

void CAnimation::Save(const wstring& _strRelativePath)
{
	wstring strFilePath = CPathMgr::GetInstance()->GetContentPath();
	strFilePath += _strRelativePath;

	FILE* pFile = nullptr;
	
	_wfopen_s(&pFile, strFilePath.c_str(), L"wb");

	assert(pFile);
	
	string str = WStringToString(m_strName);
	fprintf_s(pFile, "%s", "[Animation 이름]\n");
	fprintf_s(pFile, "%s", str.c_str());
	fprintf_s(pFile, "\n\n");

	wstring wstrKey = m_pTex->GetKey();
	string strKey = WStringToString(wstrKey);
	wstring wstrPath = m_pTex->GetRelativePath();
	string strPath = WStringToString(wstrPath);
	fprintf_s(pFile, "%s", "[Texture의 Key, Path]\n");
	fprintf_s(pFile, "%s", strKey.c_str());
	fprintf_s(pFile, "\n");
	fprintf_s(pFile, "%s", strPath.c_str());
	fprintf_s(pFile, "\n\n");


	fprintf_s(pFile, "%s", "[Frame Count]\n");
	fprintf_s(pFile, "%d", (int)m_vecFrm.size());
	fprintf_s(pFile, "\n");

	for (int i = 0; i < m_vecFrm.size(); i++)
	{
		tAnimFrm frm = m_vecFrm[i];
		fprintf_s(pFile, "[");
		fprintf_s(pFile, "%d%s", i, "번째 Frame]\n");

		fprintf_s(pFile, "%s", "Left Top\n");
		fprintf_s(pFile, "%d %d", (int)frm.vLT.x, (int)frm.vLT.y);
		fprintf_s(pFile, "\n\n");

		fprintf_s(pFile, "%s", "Slice Size\n");
		fprintf_s(pFile, "%d %d", (int)frm.vSliceSize.x, (int)frm.vSliceSize.y);
		fprintf_s(pFile, "\n\n");
		
		fprintf_s(pFile, "%s", "Offset\n");
		fprintf_s(pFile, "%d %d", (int)frm.vOffset.x, (int)frm.vOffset.y);
		fprintf_s(pFile, "\n\n");

		fprintf_s(pFile, "%s", "Duration\n");
		fprintf_s(pFile, "%f", frm.fDuration);
		fprintf_s(pFile, "\n\n");
	}

	fclose(pFile);
}

void CAnimation::Load(const wstring& _strRelativePath, COLORREF _tTransparent)
{
	wstring strFilePath = CPathMgr::GetInstance()->GetContentPath();
	strFilePath += _strRelativePath;

	FILE* pFile = nullptr;

	_wfopen_s(&pFile, strFilePath.c_str(), L"rb");

	assert(pFile);

	int enter = 0;


	/////////////////////////////////////////
	// [Animation 이름]
	ReadString(pFile);
	m_strName = StringToWString(ReadString(pFile));


	// 빈 개행문자 처리
	ReadString(pFile);


	////////////////////////////////
	// [Texture의 key, path]
	ReadString(pFile);
	wstring wstrKey = StringToWString(ReadString(pFile));
	wstring wstrPath = StringToWString(ReadString(pFile));

	m_pTex = CResMgr::GetInstance()->LoadTexture(wstrKey, wstrPath, _tTransparent);


	ReadString(pFile);


	//////////////////////////////
	// [AnimFrm 정보]
	StringToWString(ReadString(pFile)); // [Frame Count]
	int iFrameCount = 0;
 	fscanf_s(pFile, "%d", &iFrameCount);

	ReadString(pFile);

	m_vecFrm.resize(iFrameCount);
	for (int i = 0; i < iFrameCount; i++)
	{
		while (true)
		{
			string str = ReadString(pFile);

			if (!strcmp(str.c_str(), "Left Top"))
			{
				fscanf_s(pFile, "%f", &m_vecFrm[i].vLT.x);
				fscanf_s(pFile, "%f", &m_vecFrm[i].vLT.y);
			}
			else if (!strcmp(str.c_str(), "Slice Size"))
			{
				fscanf_s(pFile, "%f", &m_vecFrm[i].vSliceSize.x);
				fscanf_s(pFile, "%f", &m_vecFrm[i].vSliceSize.y);
			}
			else if (!strcmp(str.c_str(), "Offset"))
			{
				fscanf_s(pFile, "%f", &m_vecFrm[i].vOffset.x);
				fscanf_s(pFile, "%f", &m_vecFrm[i].vOffset.y);
			}
			else if (!strcmp(str.c_str(), "Duration"))
			{
				fscanf_s(pFile, "%f", &m_vecFrm[i].fDuration);
				break;
			}
		}
	}


	fclose(pFile);
}


		//// [~번째 프레임]
		//ReadString(pFile); 

		//// Left Top
		//ReadString(pFile); 
		//fscanf_s(pFile, "%f", &m_vecFrm[i].vLT.x);
		//fscanf_s(pFile, "%f", &m_vecFrm[i].vLT.y);

		//ReadString(pFile);
		//ReadString(pFile);


		//// Slice Size
		//ReadString(pFile); 
		//fscanf_s(pFile, "%f", &m_vecFrm[i].vSliceSize.x);
		//fscanf_s(pFile, "%f", &m_vecFrm[i].vSliceSize.y);

		//ReadString(pFile);
		//ReadString(pFile);


		//// Offset
		//ReadString(pFile); 
		//fscanf_s(pFile, "%f", &m_vecFrm[i].vOffset.x);
		//fscanf_s(pFile, "%f", &m_vecFrm[i].vOffset.y);

		//ReadString(pFile);
		//ReadString(pFile);


		////Duration
		//ReadString(pFile); 
		//fscanf_s(pFile, "%f", &m_vecFrm[i].fDuration);

		//ReadString(pFile);
		//ReadString(pFile);
