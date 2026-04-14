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
	m_iCurFrm{ 2 }, m_fAcc{ 0 }, m_bFinish{ false }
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
			m_iCurFrm = -1;
			m_bFinish = true;
		}
	}
}

void CAnimation::render(HDC _dc)
{
	if (GetName() == L"player_jumpcloud")
	{
		int a = 3;
	}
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

	if (iDir == -1)
	{
		//  TransparentBlt의 한계를 극복하기 위한 '임시 도화지' 생성
		HDC hMemDC = CreateCompatibleDC(_dc);
		HBITMAP hMemBmp = CreateCompatibleBitmap(_dc, sliceW, sliceH);
		HBITMAP hOldBmp = (HBITMAP)SelectObject(hMemDC, hMemBmp);


		// [핵심 추가 코드] 캐릭터를 뒤집어 그리기 전에, 
		// 임시 도화지 전체를 투명화 색상인 흰색(RGB 255, 255, 255)으로 덮어버립니다!
		CSelectGDI gdi(hMemDC, BRUSH_TYPE::WHITE);
		PatBlt(hMemDC, 0, 0, sliceW, sliceH, PATCOPY); // 도화지에 페인트 붓기


		// 1. StretchBlt로 원본 -> 임시 DC (여기서 좌우 반전을 수행합니다!)
		// 출력 시작 X좌표를 오른쪽 끝(sliceW)으로 잡고, 너비를 음수(-sliceW)로 주어 거꾸로 찍어냅니다.
		StretchBlt(hMemDC
			, sliceW, 0
			, -sliceW, sliceH
			, m_pTex->GetDC()
			, (int)m_vecFrm[m_iCurFrm].vLT.x
			, (int)m_vecFrm[m_iCurFrm].vLT.y
			, sliceW, sliceH
			, SRCCOPY);


		// 2. TransparentBlt로 임시 DC -> 목적지 화면 (여기서 투명화를 수행합니다!)
		// 이미 반전된 이미지를 가져오므로 정방향처럼 그리기만 하면 됩니다.
		TransparentBlt(_dc
			, iDestX, iDestY
			, sliceW, sliceH
			, hMemDC
			, 0, 0
			, sliceW, sliceH
			, RGB(255, 0, 255));

		//  중요: 메모리 릭(Leak) 방지를 위해 쓰고 난 임시 도화지 파괴!
		SelectObject(hMemDC, hOldBmp);
		DeleteObject(hMemBmp);
		DeleteDC(hMemDC);
	}
	else
	{
		//  정방향(오른쪽/대기)일 때도 다이렉트로 그리지 않고 임시 도화지 필터를 거칩니다!
		HDC hMemDC = CreateCompatibleDC(_dc);
		HBITMAP hMemBmp = CreateCompatibleBitmap(_dc, sliceW, sliceH);
		HBITMAP hOldBmp = (HBITMAP)SelectObject(hMemDC, hMemBmp);

		// 1. BitBlt로 원본 -> 임시 DC (음수 너비 없이, 정방향으로 똑같이 복사)
		BitBlt(hMemDC
			, 0, 0
			, sliceW, sliceH
			, m_pTex->GetDC()
			, (int)m_vecFrm[m_iCurFrm].vLT.x
			, (int)m_vecFrm[m_iCurFrm].vLT.y
			, SRCCOPY);

		// 2. TransparentBlt로 임시 DC -> 목적지 화면 투명화 출력
		TransparentBlt(_dc
			, iDestX, iDestY
			, sliceW, sliceH
			, hMemDC
			, 0, 0
			, sliceW, sliceH
			, RGB(255, 0, 255));

		// 메모리 릭 방지
		SelectObject(hMemDC, hOldBmp);
		DeleteObject(hMemBmp);
		DeleteDC(hMemDC);
	}
}

void CAnimation::Create(CTexture* _pTex, Vec2 _vLT, Vec2 _vSliceSize, Vec2 _vStep, Vec2 _vOffset, float _fDuration, int _iFrameCount)
{
	m_pTex = _pTex;

	tAnimFrm frm = {};
	frm.fDuration = _fDuration;
	frm.vSliceSize = _vSliceSize;
	m_vecFrm.reserve(_iFrameCount);

	for (int i = 0; i < _iFrameCount; i++)
	{
		frm.vLT = _vLT + (_vStep * (float)i);
		frm.vOffset = _vOffset;

		m_vecFrm.push_back(frm);
	}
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
