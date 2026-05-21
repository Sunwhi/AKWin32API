#include "CEngineFactory.h"
#include "CStateMachine.h"
#include "CGravity.h"
#include "CRigidBody.h"
#include "CCollider.h"
#include "CScript.h"
#include "CSpriteRenderer.h"
#include "CAnimator.h"
#include "CTileMap.h"

SCRIPT_FACTORY_FUNC CEngineFactory::g_pCreateScript;
STATE_FACTORY_FUNC	CEngineFactory::g_pCreateState;

CEngineFactory::CEngineFactory()
{
}

CEngineFactory::~CEngineFactory()
{
}

// Object에 달린 component들 Load할 때 사용	
CComponent* CEngineFactory::CreateComponent(COMP_TYPE _eType)
{
	switch (_eType)
	{
	case COMP_TYPE::FSM:
		return new CStateMachine();
	case COMP_TYPE::GRAVITY:
		return new CGravity();
	case COMP_TYPE::RIGIDBODY:
		return new CRigidBody();
	case COMP_TYPE::COLLIDER:
		return new CCollider();
	case COMP_TYPE::TILEMAP:
		return new CTileMap();
	case COMP_TYPE::ANIMATOR:
		return new CAnimator();
	case COMP_TYPE::SPRITE_RENDERER:
		return new CSpriteRenderer();
	default:
		break;
	}
}

CComponent* CEngineFactory::CreateScript(SCRIPT_TYPE _eType)
{
	if(g_pCreateScript != nullptr)	
		return g_pCreateScript(_eType);

	return nullptr;
}

// FSM 포인터 멤버변수인 map에 value값을 Load해내기 위해서 새로 CreateState해야함.
CState* CEngineFactory::CreateState(wstring _strKey)
{
	if (g_pCreateState != nullptr)
		return g_pCreateState(_strKey);
	return nullptr;
}
