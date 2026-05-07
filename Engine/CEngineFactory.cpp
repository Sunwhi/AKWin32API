#include "CEngineFactory.h"
#include "CStateMachine.h"
#include "CSpawnComponent.h"
#include "CDeleteComp.h"
#include "CMovementComponent.h"
#include "CStatComponent.h"
#include "CGravity.h"
#include "CRigidBody.h"
#include "CRenderComponent.h"
#include "CCollider.h"
#include "CScript.h"


CEngineFactory::CEngineFactory()
{
}

CEngineFactory::~CEngineFactory()
{
}

CComponent* CEngineFactory::CreateComponent(COMP_TYPE _eType)
{
	switch (_eType)
	{
	case COMP_TYPE::FSM:
		return new CStateMachine();
	case COMP_TYPE::SPAWN :
	case COMP_TYPE::DELETE_TYPE:
	case COMP_TYPE::MOVEMENT:
	case COMP_TYPE::STAT:
	case COMP_TYPE::GRAVITY:
	case COMP_TYPE::RIGIDBODY:
	case COMP_TYPE::RENDER:
	case COMP_TYPE::COLLIDER:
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

CState* CEngineFactory::CreateState(wstring _strKey)
{
	if (g_pCreateState != nullptr)
		return g_pCreateState(_strKey);
	return nullptr;
}
