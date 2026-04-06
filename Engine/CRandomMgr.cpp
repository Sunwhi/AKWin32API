#include "pch.h"
#include "CRandomMgr.h"

CRandomMgr::CRandomMgr()
	: m_Gen(std::random_device{}())
{
}
CRandomMgr::~CRandomMgr()
{

}