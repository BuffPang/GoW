#include "stdafx.h"
#include "misc.h"
#include "SpawnEngine.h"
#ifdef __WORLDSERVER
#include "worldmng.h"
#include "User.h"
extern	CUserMng	g_UserMng;
extern CWorldMng   g_WorldMng;
#include "dpcoreclient.h"
extern	CDPCoreClient	g_DPCoreClient;
#endif

#ifdef __ALCHEMY

CSpawnEngine::CSpawnEngine()
{

}
CSpawnEngine::~CSpawnEngine()
{

}
CPvPLayer* CSpawnEngine::GetInstance()
{
	static CSpawnEngine g_SpawnEngine;
	return &g_SpawnEngine;	
}
void CSpawnEngine::LoadScript()
{
	/*
	CLuaBase	lua;
	DWORD dwctrlIndex = 0;//ne Blume?
	CCommonCtrl* pCtrl = CreateObj( D3DDEVICE, OT_CTRL, dwctrlIndex );
	pCtrl->SetPos( D3DXVECTOR3(0,0,0) );
	pCtrl->
	m_ctrlVec.push_back( pCtrl );
	m_ctrlTime.push_back( NULL_ID );
	*/
}
void CSpawnEngine::Process()
{
	/*
	for( int i=0;i<m_ctrlVec.size();i++ )
	{
		if( m_ctrlVec.at(i)->IsDelete() && m_ctrlTime.at(i) == NULL_ID )
			m_ctrlTime.at(i) = m_dwWaitTime;
		else if( m_ctrlVec.at(i)->IsDelete() && m_ctrlTime.at(i) == NULL )
		{
			//create new spawn
			m_ctrlTime.at(i) = NULL_ID;
		}
		else if( m_ctrlVec.at(i)->IsDelete() )
			m_ctrlTime.at(i)--;	
	}
	*/
}
#endif