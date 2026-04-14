#include "pch.h"
//#include "CScene_Start.h"
//#include "CObject.h"
//#include "CPlayer.h"
//#include "CMonster.h"
//#include "CCore.h"
//#include "CMonsterLR.h"
//#include "CRandomMgr.h"
//#include "CMonsterWave.h"
//#include "CMonsterCircle.h"
//#include "CLRComponent.h"
//#include "CTexComponent.h"
//#include "CCircleComponent.h"
//#include "CWaveComponent.h"
//#include "CSpreadShoot.h"
//#include "CPlayerController.h"
//#include "CMonsterFactory.h"
//#include "CSpawnComponent.h"
//#include "CCollider.h"
//#include "CCollisionMgr.h"
//#include "CSceneMgr.h"
//#include "CKeyMgr.h"
//#include "CAnimator.h"
//#include "CAnimation.h"
//#include "CCamera.h"
//#include "CGameObject.h"
//#include "CSelectGDI.h"
//#include "CTimeMgr.h"
//#include "CRigidBody.h"
//#include "CGround.h"
//#include "CSound.h"
//#include "CSoundMgr.h"
//#include "CResMgr.h"
//
//CScene_Start::CScene_Start()
//	: m_bForceOn{}, m_vCenterPos{}, m_fCurRadius{ 0.f }, m_fMaxRadius{ 200.f }, m_fForce{ 200.f }
//{
//}
//
//CScene_Start::~CScene_Start()
//{
//}
//
//
//void CScene_Start::update()
//{
//	CScene::update();
//
//
//	// 마우스 클릭으로 Force 나타내기
//	if (KEY_HOLD(KEY::LBTN))
//	{
//		m_bForceOn = true;
//		CreateForce();
//	}
//	else
//	{
//		m_bForceOn = false;
//		m_fCurRadius = 0.f;
//	}
//
//	for (size_t i = 0; i < (UINT)GROUP_TYPE::END; i++)
//	{
//		const vector<CObject*>& vecObj = GetGroupObject((GROUP_TYPE)i);
//		for (size_t j = 0; j < vecObj.size(); j++)
//		{
//			CRigidBody* pRb = static_cast<CRigidBody*>(vecObj[j]->GetComponent(COMP_TYPE::RIGIDBODY));
//			if (m_bForceOn && pRb)
//			{
//				Vec2 vDiff = vecObj[j]->GetPos() - m_vCenterPos;
//				Vec2 vDir = vDiff;
//				vDir.SetNormalized();
//				if(vDiff.GetLength() < m_fMaxRadius)
//				{
//					float fRatio = 1.f - (vDiff.GetLength() / m_fMaxRadius);
//					pRb->AddForce(vDir * m_fForce * fRatio);
//				}
//			}
//		}
//	}
//
//
//
//	if (KEY_TAP(KEY::ENTER))
//	{
//		EvChangeScene(SCENE_TYPE::TOOL);
//	}
//
//	/*if (KEY_TAP(KEY::LBTN))
//	{
//		Vec2 vMousePos = MOUSE_POS;
//		Vec2 vLookAt = CCamera::GetInstance()->GetRealPos(vMousePos);
//		CCamera::GetInstance()->SetLookAt(vLookAt);
//	}*/
//}
//
//void CScene_Start::render(HDC _dc)
//{
//	CScene::render(_dc);
//
//	if (m_bForceOn)
//	{
//		m_fCurRadius += 200.f * fDT;
//		if (m_fMaxRadius < m_fCurRadius)
//		{
//			m_fCurRadius = 0.f;
//		}
//
//		CSelectGDI gdi(_dc, BRUSH_TYPE::HOLLOW);
//		CSelectGDI gdi2(_dc, PEN_TYPE::GREEN);
//		
//		Vec2 vCenterPos = CCamera::GetInstance()->GetRenderPos(m_vCenterPos);
//		Ellipse(_dc,
//			(int)(vCenterPos.x - m_fCurRadius),
//			(int)(vCenterPos.y - m_fCurRadius),
//			(int)(vCenterPos.x + m_fCurRadius),
//			(int)(vCenterPos.y + m_fCurRadius));
//	}
//}
//
//void CScene_Start::Enter()
//{
//	CCore::GetInstance()->DivideMenu();
//
//	if (!LoadStoredObj())
//	{
//		// Player Object 추가
//		Vec2 vPos(640.f, 200.f);
//		Vec2 vScale(50.f, 50.f);
//		CPlayer* pPlayer = new CPlayer(vPos, vScale);
//		//CCamera::GetInstance()->SetTarget(pPlayer);
//	}
//
//	
//	m_tSpawnerInfo arrInfo[] =
//	{
//		//{MON_TYPE::FIX, Vec2(640.f, 300.f), Vec2(), 1},
//		//{MON_TYPE::FIX, Vec2(640.f, 340.f), Vec2(), 1},
//		{MON_TYPE::WAVE, Vec2(), Vec2(-25.f,200.f), 3},
//		{MON_TYPE::LR, Vec2(0.f,200.f), Vec2(640.f, 0.f), 1},
//		{MON_TYPE::CIRCLE, Vec2(), Vec2(320.f, 320.f), 2},
//		{MON_TYPE::CIRCLE, Vec2(), Vec2(960.f, 320.f), 2},
//	};
//
//	for (int i = 0; i < sizeof(arrInfo) / sizeof(m_tSpawnerInfo); i++)
//	{
//		CObject* pSpawner = new CGameObject(arrInfo[i].vPos, Vec2(50.f, 50.f));
//		pSpawner->AddComponent(new CSpawnComponent(pSpawner, arrInfo[i].eMonType, arrInfo[i].vCenterPos, arrInfo[i].iMaxNum));
//		//EvCreateObject(pSpawner, GROUP_TYPE::SPAWNER);
//		AddObject(pSpawner, GROUP_TYPE::SPAWNER);
//	}
//
//
//	// 땅 물체 배치
//	CGround* pGround = new CGround();
//	pGround->SetPos(Vec2(640.f, 400.f));
//	pGround->SetScale(Vec2(400.f, 60.f));
// 	//EvCreateObject(pGround, GROUP_TYPE::GROUND);
//	AddObject(pGround, GROUP_TYPE::GROUND);
//
//	// 충돌 지정
//	// Player그룹과 Monster그룹 간의 충돌체크
//	CCollisionMgr::GetInstance()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::MONSTER);
//	CCollisionMgr::GetInstance()->CheckGroup(GROUP_TYPE::P_MISSILE, GROUP_TYPE::MONSTER);
//	CCollisionMgr::GetInstance()->CheckGroup(GROUP_TYPE::PLAYER, GROUP_TYPE::GROUND);
//
//	// Camera LookAt 지정
//	Vec2 vResolution = CCore::GetInstance()->GetResolution();
//	Vec2 vInitLook = vResolution / 2;
//	CCamera::GetInstance()->SetLookAt(vInitLook);
//	CCamera::GetInstance()->SetCurLookAt(vInitLook);
//	//CCamera::GetInstance()->SetPrevLookAt(vInitLook);
//
//	CCamera::GetInstance()->FadeIn(1.f);
//
//	// 바로 m_arrObj를 통해 오브젝트들의 start를 호출해야하므로, 위의 object들은 AddObject를 해야한다.
//	// Event로 미루면 start에서 비어있는 m_arrObj 배열을 순환한다.
//	CScene::start(); 
//
//
//	CSound* pSound = CResMgr::GetInstance()->LoadSound(L"TestBGM", L"sound\\TestBGM.wav");
//	pSound->PlayBGM(true);
//	pSound->SetVolume(50.f);
//}
//
//void CScene_Start::Exit()
//{
//	StoreLoadObj();
//	DeleteObjSceneChange();
//	CCollisionMgr::GetInstance()->Reset();
//}
//
//void CScene_Start::CreateForce()
//{
//	m_vCenterPos = CCamera::GetInstance()->GetRealPos(MOUSE_POS);
//}
