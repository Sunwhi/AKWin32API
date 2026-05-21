// Client.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//
#include "pch.h"
#include "framework.h"
#include "Engine.h"
#include "CCore.h"
#include "CKeyMgr.h"
#include "Resource.h"
#include "CScene_Start.h"
#include "CScene_Tool.h"
#include "CSceneMgr.h"
#include "CScene_Stage1.h"
#include "CEngineFactory.h"
#include "CClientFactory.h"

#include "CPlayerScript.h"
#include "CCollider.h"
#include "CAnimator.h"
#include "CAnimation.h"
#include "CGravity.h"
#include "CStateMachine.h"
#include "CRigidBody.h"
#include "CResMgr.h"
#include "CPrefab.h"
#include "CPathMgr.h"

#define MAX_LOADSTRING 100

// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.
HWND g_hWnd;

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);



void CreatePlayerPrefab();
void LoadGameResources();

////////////
// Main 함수
////////////
int APIENTRY wWinMain(_In_ HINSTANCE hInstance, // 실행된 프로세스의 시작 주소, 가상 메모리 사용(모두 같은 가상 메모리 할당)
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    SetProcessDPIAware();

    // 메모리 릭(누수) 체크
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    //_crtBreakAlloc;

    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: 여기에 코드를 입력합니다.

    // 전역 문자열을 초기화합니다.
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_KATANAZEROCOPY, szWindowClass, MAX_LOADSTRING);

    // 윈도우 정보 등록
    MyRegisterClass(hInstance);

    // 애플리케이션 초기화를 수행합니다:
    // 윈도우 생성
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    // 단축키 테이블 정보 로딩
    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_KATANAZEROCOPY));

    MSG msg;

    if (FAILED(CCore::GetInstance()->Init(g_hWnd, POINT{ 1280,720 })))
    {
        MessageBox(nullptr, L"core init 실패!", L"확인", MB_OK);

        return FALSE;
    }


    // Factory 초기화
    // ScriptFactory를 CCompFactory에 등록(client를 engine에 등록)
    CClientFactory::Init();
    CEngineFactory::InitScript(&CClientFactory::CreateScript);
    CEngineFactory::InitState(&CClientFactory::CreateState);

    
    // Prefab 파일 저장
    //CreatePlayerPrefab();
    LoadGameResources();


    // Scene 등록 및 시작
    //CSceneMgr::GetInstance()->RegisterScene(SCENE_TYPE::START, new CScene_Start);
    CSceneMgr::GetInstance()->RegisterScene(SCENE_TYPE::STAGE_01, new CScene_Stage1);
    CSceneMgr::GetInstance()->RegisterScene(SCENE_TYPE::TOOL, new CScene_Tool);

    CScene* pToolScene = CSceneMgr::GetInstance()->GetScene(SCENE_TYPE::TOOL);
    CScene* pStage1 = CSceneMgr::GetInstance()->GetScene(SCENE_TYPE::STAGE_01);
    CSceneMgr::GetInstance()->SetCurScene(pStage1);

    pStage1->Enter();


    // 기본 메시지 루프입니다:

    // 발생한 message를 queue에서 &msg로 꺼내온다
    // GetMessage
    // 메세지 큐에서 메세지 확인 될 때까지 대기
    // msg.message == WM_QUIT인 경우 false를 반환 -> 프로그램 종료 (윈도우부터 해제하고 종료시켜야 함)

    // PeekMessage
    // 메시지 유무와 관계없이 반환
    // 메세지 큐에서 메세지를 확인한 경우 true, 메세지가 없는 경우 false를 반환한다.
    while (true)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (WM_QUIT == msg.message)
                break;

            if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }

        }
        // 메세지가 발생하지 않는 대부분의 시간
        else
        {
            // 메세지가 없는동안 호출
            // Game 코드 수행
            // 디자인 패턴(설계 유형)
            CCore::GetInstance()->progress();
        }
    }
    return (int)msg.wParam;
}

/*
* 1개 프로세스 내에 수만 개의 윈도우 창을 띄울 수 있습니다.

같은 클래스로 만든 창들은 동일한 WndProc을 공유하며, hWnd로 서로를 구분합니다.

기능이 아예 다른 창들은 **별도의 클래스와 별도의 WndProc**을 가집니다.
*/

/*
* 메시지 큐: 프로세스(스레드)마다 하나씩 있으며, 그 프로그램이 관리하는 모든 창의 메시지가 섞여 들어오는 공용 대기실입니다.

HWND: 그 섞여 있는 메시지들 중에서 **"이건 A창 거야", "이건 B창 거야"**라고 이름표를 붙여주는 식별자입니다.

WndProc: 배달된 메시지를 실제로 처리하는 작업대입니다. (같은 클래스라면 하나의 작업대에서 hwnd 이름표만 보고 여러 창의 일을 처리합니다.)
*/

//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDC_KATANAZEROCOPY));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_KATANAZEROCOPY);
    wcex.lpszClassName = szWindowClass; // 이 클래스(설계도)의 이름, key값
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
//   주석:
//
//        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
//        주 프로그램 창을 만든 다음 표시합니다.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

    // hWnd = kernel object의 ID 값
    g_hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

    if (!g_hWnd)
    {
        return FALSE;
    }

    ShowWindow(g_hWnd, nCmdShow);
    UpdateWindow(g_hWnd);

    return TRUE;
}

//
//  함수: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  용도: 주 창의 메시지를 처리합니다.
//
//  WM_COMMAND  - 애플리케이션 메뉴를 처리합니다.
//  WM_PAINT    - 주 창을 그립니다.
//  WM_DESTROY  - 종료 메시지를 게시하고 반환합니다.
//
//
INT_PTR CALLBACK TileCountProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        // 메뉴 선택을 구문 분석합니다:
        switch (wmId)
        {
        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case ID_MENU_TILE:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_TILE_COUNT), hWnd, TileCountProc);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        case ID_MENU_OPEN_PREFAB:
            // TODO : 시간되면 디커플링
            CScene_Tool* pToolScene = (CScene_Tool*)CSceneMgr::GetInstance()->GetScene(SCENE_TYPE::TOOL);
            pToolScene->LoadPrefabExOpen();
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;
    case WM_PAINT: // 무효화 영역(Invalidate)이 발생한 경우
    {
        PAINTSTRUCT ps;

        // Device Context 만들어서 ID를 반환
        // Device Context : 그림 그리기 위해 필요한 데이터 집합
        HDC hdc = BeginPaint(hWnd, &ps); // Device Context (그리기), hWnd가 도화지
        // DC의 목적지는 hWnd
        // DC의 펜은 기본펜(Black)
        // DC의 브러쉬는 기본 브러쉬(White)
        //hdc->unused = 10; 실제로 존재하지 않는 주소 hdc


        // 그리기 종료
        EndPaint(hWnd, &ps);
    }
    break;

    case WM_MOUSEWHEEL:
    {
        int iScroll = GET_WHEEL_DELTA_WPARAM(wParam);
        CKeyMgr::GetInstance()->SetWheelDir(iScroll);
    }
    break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;

}


// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

void CreatePlayerPrefab()
{
    CObject* pPlayerObj = new CObject();
    pPlayerObj->SetPos(Vec2(50.f, 1100.f));
    pPlayerObj->SetScale(Vec2(30.f, 30.f));
    pPlayerObj->SetGroup(GROUP_TYPE::PLAYER);
    
    pPlayerObj->DontDestroyOnLoad();
    pPlayerObj->SetName(L"Player");
    
    pPlayerObj->AddComponent(new CPlayerScript());
    
    CCollider* pColl = new CCollider();
    pColl->SetOffsetPos(Vec2(0.f, 0.f));
    pColl->SetScale(Vec2(35.f, 40.f));
    pPlayerObj->AddComponent(pColl);
    
    
    CAnimator* pAnimator = new CAnimator();
    
    //pAnimator->LoadAnimation(L"animation_data\\player_idle.anim", RGB(255, 255, 255));
    //pAnimator->LoadAnimation(L"animation_data\\player_idle_to_run.anim", RGB(255, 255, 255));
    //pAnimator->LoadAnimation(L"animation_data\\player_jump.anim", RGB(255, 255, 255));
    //pAnimator->LoadAnimation(L"animation_data\\player_fall.anim", RGB(255, 255, 255));
    //pAnimator->LoadAnimation(L"animation_data\\player_roll.anim", RGB(255, 255, 255));
    //pAnimator->LoadAnimation(L"animation_data\\player_run_to_idle.anim", RGB(255, 255, 255));
    //pAnimator->LoadAnimation(L"animation_data\\player_jump_to_land.anim", RGB(255, 255, 255));
    //pAnimator->LoadAnimation(L"animation_data\\player_run.anim", RGB(255, 255, 255));

    
    CTexture* pTexIdle = CResMgr::GetInstance()->LoadTexture(L"player_idle_anim", L"texture\\character\\player\\player_idle.png", RGB(255, 255, 255));
    CTexture* pTexIdleToRun = CResMgr::GetInstance()->LoadTexture(L"player_idle_to_run_anim", L"texture\\character\\player\\player_idle_to_run.png", RGB(255, 255, 255));
    CTexture* pTexRun = CResMgr::GetInstance()->LoadTexture(L"player_run_anim", L"texture\\character\\player\\player_run.png", RGB(255, 255, 255));
    CTexture* pTexJump = CResMgr::GetInstance()->LoadTexture(L"player_jump_anim", L"texture\\character\\player\\player_jump.png", RGB(255, 255, 255));
    CTexture* pTexFall = CResMgr::GetInstance()->LoadTexture(L"player_fall_anim", L"texture\\character\\player\\player_fall.png", RGB(255, 255, 255));
    CTexture* pTexRoll = CResMgr::GetInstance()->LoadTexture(L"player_roll_anim", L"texture\\character\\player\\player_roll.png", RGB(255, 255, 255));
    CTexture* pTexRunToIdle = CResMgr::GetInstance()->LoadTexture(L"player_run_to_idle_anim", L"texture\\character\\player\\player_run_to_idle.png", RGB(255, 255, 255));
    CTexture* pTexJumpToLand = CResMgr::GetInstance()->LoadTexture(L"player_jump_to_land_anim", L"texture\\character\\player\\player_jump_to_land.png", RGB(255, 255, 255));
    
    
    pAnimator->CreateAnimation(L"player_idle", pTexIdle, Vec2(0.f, 0.f), Vec2(36.f, 35.f), Vec2(36.f, 0.f), Vec2(0.f, 0.f), 0.1f, 11);
    pAnimator->CreateAnimation(L"player_idle_to_run", pTexIdleToRun, Vec2(0.f, 0.f), Vec2(44.f, 32.f), Vec2(44.f, 0.f), Vec2(0.f, 0.f), 0.04f, 4);
    pAnimator->CreateAnimation(L"player_run", pTexRun, Vec2(0.f, 0.f), Vec2(44.f, 32.f), Vec2(44.f, 0.f), Vec2(0.f, 0.f), 0.1f, 10);
    pAnimator->CreateAnimation(L"player_jump", pTexJump, Vec2(0.f, 0.f), Vec2(32.f, 42.f), Vec2(32.f, 0.f), Vec2(0.f, 0.f), 0.1f, 4);
    pAnimator->CreateAnimation(L"player_fall", pTexFall, Vec2(0.f, 0.f), Vec2(42.f, 48.f), Vec2(42.f, 0.f), Vec2(0.f, 0.f), 0.1f, 4);
    pAnimator->CreateAnimation(L"player_roll", pTexRoll, Vec2(0.f, 0.f), Vec2(48.f, 33.f), Vec2(48.f, 0.f), Vec2(0.f, 0.f), 0.05f, 7);
    pAnimator->CreateAnimation(L"player_run_to_idle", pTexRunToIdle, Vec2(0.f, 0.f), Vec2(52.f, 36.f), Vec2(52.f, 0.f), Vec2(0.f, 0.f), 0.08f, 5);
    pAnimator->CreateAnimation(L"player_jump_to_land", pTexJumpToLand, Vec2(0.f, 0.f), Vec2(34.f, 35.f), Vec2(34.f, 0.f), Vec2(0.f, 0.f), 0.02f, 5);
    

   //pAnimator->FindAnimation(L"player_idle")->Save(L"animation_data\\player_idle.anim");
   //pAnimator->FindAnimation(L"player_idle_to_run")->Save(L"animation_data\\player_idle_to_run.anim");
   //pAnimator->FindAnimation(L"player_run")->Save(L"animation_data\\player_run.anim");
   //pAnimator->FindAnimation(L"player_jump")->Save(L"animation_data\\player_jump.anim");
   //pAnimator->FindAnimation(L"player_fall")->Save(L"animation_data\\player_fall.anim");
   //pAnimator->FindAnimation(L"player_roll")->Save(L"animation_data\\player_roll.anim");
   //pAnimator->FindAnimation(L"player_run_to_idle")->Save(L"animation_data\\player_run_to_idle.anim");
   //pAnimator->FindAnimation(L"player_jump_to_land")->Save(L"animation_data\\player_jump_to_land.anim");

    
    pPlayerObj->AddComponent(pAnimator);
    
    
    CRigidBody* pRb = new CRigidBody();
    pPlayerObj->AddComponent(pRb);
    
    
    CGravity* pGrav = new CGravity();
    pGrav->SetGravityMag(1500.f);
    pPlayerObj->AddComponent(pGrav);
    
    
    CStateMachine* pFSM = new CStateMachine();
    pFSM->AddState(new CPlayerIdleState);
    pFSM->AddState(new CPlayerRunState);
    pFSM->AddState(new CPlayerJumpState);
    pFSM->AddState(new CPlayerLandState);
    pFSM->AddState(new CRunToIdleState);
    pFSM->AddState(new CIdleToRunState);
    pFSM->AddState(new CPlayerRollState);
    pPlayerObj->AddComponent(pFSM);
    pFSM->SetCurState(L"player_idle");
    


    // Prefab에 만들어둔 obj 등록
    CPrefab* pPlayerPrefab = new CPrefab();
    pPlayerPrefab->RegisterOriginObj(pPlayerObj);
    
    // prefab 저장
    wstring strPath = CPathMgr::GetInstance()->GetContentPath();
    strPath += L"prefab\\player.pref";
    wstring strRelativePath = CPathMgr::GetInstance()->GetRelativePath(strPath.c_str());

    pPlayerPrefab->Save(strRelativePath);
    
    delete pPlayerObj;
    delete pPlayerPrefab;
}

void LoadGameResources()
{
    wstring strPath = CPathMgr::GetInstance()->GetContentPath();
    strPath += L"prefab\\player.pref";
    wstring strRelativePath = CPathMgr::GetInstance()->GetRelativePath(strPath.c_str());

    // prefab 불러오기
    CPrefab* pPlayerPrefab = new CPrefab();

    pPlayerPrefab->Load(strRelativePath);

    // ResMgr map에 prefab 등록
    CResMgr::GetInstance()->RegisterPrefab(L"player", pPlayerPrefab);
}