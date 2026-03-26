#include "pch.h"
#include "CAnimation.h"
#include "CTexture.h"
#include "CAnimator.h"
#include "CObject.h"
#include "CTimeMgr.h"
#include "CCamera.h"
#include "CPathMgr.h"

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
			, RGB(144, 176, 216));

		//  중요: 메모리 릭(Leak) 방지를 위해 쓰고 난 임시 도화지 파괴!
		SelectObject(hMemDC, hOldBmp);
		DeleteObject(hMemBmp);
		DeleteDC(hMemDC);
	}
	else
	{
		// 정방향일 때는 성능을 위해 1번에 처리
		TransparentBlt(_dc
			, iDestX, iDestY
			, sliceW, sliceH
			, m_pTex->GetDC()
			, (int)m_vecFrm[m_iCurFrm].vLT.x
			, (int)m_vecFrm[m_iCurFrm].vLT.y
			, sliceW, sliceH
			, RGB(144, 176, 216));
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
	
	// Animation의 이름을 저장
	m_strName;
	const wchar_t* pstrName;
	m_strName.length();
	wchar_t pstrNameStore;
	vector<wchar_t> vecName;
	for (size_t i = 0; i < m_strName.length(); i++)
	{
		vecName.push_back(m_strName[i]);
	}
	size_t len = m_strName.length();


	wstring				m_strName;
	CAnimator* m_pAnimator;
	CTexture* m_pTex;			// Animation이 사용하는 texture

	vector<tAnimFrm>	m_vecFrm;		// 프레임 별 정보 모은 vector
	int					m_iCurFrm;		// 현재 프레임

	float				m_fAcc;			// 시간 누적

	bool				m_bFinish;		// Animation이 끝났는가

	fclose(pFile);
}
