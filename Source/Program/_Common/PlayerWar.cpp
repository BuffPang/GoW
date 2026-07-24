#include "stdafx.h"
#include "defineText.h"
#include "defineobj.h"
#include "PlayerWar.h"
#include "playerdata.h"
#include "defineSound.h"
#include <windows.h> 
#include <stdio.h>
#include "resdata.h"
#ifdef __PLAYER_WAR
#ifdef __WORLDSERVER
#include "stdio.h"
#include "debug.h"
#include "DPSrvr.h"
#include "..\_aiinterface\AIPet.h"
#include "DPDatabaseClient.h"
#include "dpcoreclient.h"
#include "WorldMng.h"
#include "User.h"
#include "..\_Common\Ship.h"
#ifdef __SYS_TICKET
#include "ticket.h"
#endif
extern	CDPDatabaseClient	g_dpDBClient;
extern	CDPCoreClient		g_DPCoreClient;
extern	CDPSrvr		g_DPSrvr;
extern	CWorldMng	g_WorldMng;
extern	CUserMng	g_UserMng;
#endif //__WORLDSERVER

#define FOR_MAXWARPLAYER for( u_int i=0; i<m_vecWarPlayers.size(); i++) {
#define END_MAXWARPLAYER }

#ifndef __DBSERVER
bool CompType_Points( WAR_PLAYER& first, WAR_PLAYER& second )
{
	if( first.m_nPoints > second.m_nPoints )
		return true;
	else
		return false;
}
#endif
CPlayerWar::CPlayerWar()
{
#ifdef __WORLDSERVER
	m_dwWaitTime = 0;
	idLeader = 0;
	m_nState = -1;
	m_dwUserWaitTime = 0;

	vPos[0] = D3DXVECTOR3( 720.0f, 101.0f, 726.0f );
	vPos[1] = D3DXVECTOR3( 722.0f, 101.0f, 817.0f );
	vPos[2] = D3DXVECTOR3( 774.0f, 101.0f, 882.0f );
	vPos[3] = D3DXVECTOR3( 868.0f, 101.0f, 839.0f );
	vPos[4] = D3DXVECTOR3( 922.0f, 101.0f, 779.0f );
	vPos[5] = D3DXVECTOR3( 876.0f, 101.0f, 715.0f );
	vPos[6] = D3DXVECTOR3( 755.0f, 101.0f, 686.0f );
	vPos[7] = D3DXVECTOR3( 753.0f, 101.0f, 763.0f );
	vPos[8] = D3DXVECTOR3( 829.0f, 101.0f, 776.0f );

	// wurstbrotqt 14-06-14
	m_bMsg = false;
	m_bWar = false;
#endif
}

CPlayerWar::~CPlayerWar()
{

}
#ifndef __DBSERVER
int CPlayerWar::GetState() 
{ 
	return m_nState; 
}
void CPlayerWar::SetState( int nState )
{ 
	m_nState = nState; 
}

BOOL CPlayerWar::RemoveSiegeUser( u_long idPlayer )
{
	//vector<WAR_PLAYER>::iterator it = m_vecWarPlayers.begin();
	FOR_MAXWARPLAYER
		if( idPlayer == m_vecWarPlayers.at( i ).m_idPlayer )
		{
			m_vecWarPlayers.erase( m_vecWarPlayers.begin()+i );
			//m_vecWarPlayers.erase( it );
			return TRUE;
		}
	END_MAXWARPLAYER
	return FALSE;
}

BOOL CPlayerWar::CheckUsers( u_long idPlayer, BOOL bRemove )
{
	int nCount = 0;
	FOR_MAXWARPLAYER
		if( m_vecWarPlayers[i].m_idPlayer == idPlayer )
		{
			nCount++;
			if( nCount > 1 )
			{
				if( bRemove )
				{
					if( RemoveSiegeUser( idPlayer ) != TRUE )
					{
						Error("CPlayerWar::CheckUsers cant remove player [%s]", m_vecWarPlayers[i].m_szName );
						return FALSE;
					}
				}
				else
				{
					Error("CPlayerWar::CheckUsers user %s, id %d" , m_vecWarPlayers[i].m_szName, m_vecWarPlayers[i].m_idPlayer );
					return FALSE;
				}
			}
		}
	END_MAXWARPLAYER

		return TRUE;
}

#ifdef __CLIENT
void CPlayerWar::Paint( C2DRender* p2DRender )
{
	if( g_pPlayer && g_pPlayer->GetWorld() && g_pPlayer->GetWorld()->GetID() == WI_WORLD_RHYOS && GetState() != -1 )
	{
		SortUsers();
		int x = g_Option.m_nResWidth-282;
		int y = 215;
		p2DRender->RenderFillRect( CRect( g_Option.m_nResWidth-282, 176, g_Option.m_nResWidth-8,  g_Option.m_nResHeight-410 ), D3DCOLOR_ARGB( 80, 0, 0, 0 ), D3DCOLOR_ARGB( 80, 0, 0, 0 ), D3DCOLOR_ARGB( 10, 0, 0, 0 ), D3DCOLOR_ARGB( 10, 0, 0, 0 ));		
		DWORD dwNameColor = D3DCOLOR_TEMP( 210, 255, 255, 250 ); 
		DWORD dwKillColor = D3DCOLOR_TEMP( 255, 0, 0, 170 ); 
		p2DRender->TextOut( x+15, y-13, "#", 0xFF32cd32 );
		p2DRender->TextOut( x+48, y-13, "Points", 0xFF32cd32 );
		p2DRender->TextOut( x+125, y-13, "Name",  0xFF32cd32 );
		p2DRender->TextOut( x+195, y-13, "Kills", 0xFF32cd32 ); 
		p2DRender->TextOut( x+225, y-13, "Deaths", 0xFF32cd32 );
		p2DRender->TextOut( x+10, y-10, "____________________________________________", 0xFF32cd32 );

		for( u_int i =0; i<m_vecWarPlayers.size(); i++  )
		{
			if( i>15 )
				break;

			int nNameLen = strlen( m_vecWarPlayers[i].m_szName );
			if( nNameLen < 3 )
				return;

			if( nNameLen > 11 )
			{
				m_vecWarPlayers[i].m_szName[11] = '.';
				m_vecWarPlayers[i].m_szName[12] = '.';
				m_vecWarPlayers[i].m_szName[13] = '\0';
				m_vecWarPlayers[i].m_szName[14] = '\0';
				m_vecWarPlayers[i].m_szName[15] = '\0';
				m_vecWarPlayers[i].m_szName[16] = '\0';
			}
			p2DRender->TextOut( x+205, y+5 , m_vecWarPlayers[i].m_nKills, dwKillColor );
			p2DRender->TextOut( x+235, y+5, m_vecWarPlayers[i].m_nDeaths, 0xFF00bfff );
			p2DRender->TextOut( x+12, y+5, i+1, 0xFF32cd32 );	
			p2DRender->TextOut( x+105, y+5, m_vecWarPlayers[i].m_szName, dwNameColor );
			p2DRender->TextOut( x+60, y+5,m_vecWarPlayers[i].m_nPoints, 0xFF32cd32 );
			y = y+13;
		}
	}
}

void CPlayerWar::PaintTime( C2DRender* p2DRender )
{
	CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );
	if( pWndWorld )
	{
		if( pWndWorld->m_dwPlayerSiegeTime > 0 && GetState() != -1 )
		{
			CD3DFont* pOldFont = g_Neuz.m_2DRender.GetFont();
			g_Neuz.m_2DRender.SetFont( CWndBase::m_Theme.m_pFontGuildCombatText );

			CTimeSpan ct( (( pWndWorld->m_dwPlayerSiegeTime - GetTickCount()) / 1000) );
			char sMsg[256] = { 0 };		
			if(  GetState() == OPEN_STATE )
				sprintf( sMsg, "Battle begins in: %d:%.2d", ct.GetMinutes(), ct.GetSeconds() );
			else
			if( GetState() == WAR_STATE )
				sprintf( sMsg, "Battle ends in: %d:%.2d", ct.GetMinutes(), ct.GetSeconds() );

			if( ct.GetHours() <=0 && ct.GetMinutes() <=0 && ct.GetSeconds() <=0 )
				pWndWorld->m_dwPlayerSiegeTime = 0;

			int nX = pWndWorld->m_rectWindow.Width() / 2;
			int nY = 110;
			CSize cSize = p2DRender->m_pFont->GetTextExtent( sMsg );
			nX -= (cSize.cx / 2);
			p2DRender->TextOut( nX, nY, sMsg, 0xffffffff, 0xff000000 );
			g_Neuz.m_2DRender.SetFont( pOldFont );		
		}
	}
}
#endif

void CPlayerWar::SortUsers()
{
	std::sort( m_vecWarPlayers.begin(), m_vecWarPlayers.end(), CompType_Points );
}

#ifdef __WORLDSERVER
WAR_PLAYER CPlayerWar::GetUser( u_long idPlayer )
{
	WAR_PLAYER pPlayer;
	if( m_vecWarPlayers.size() > NULL )
	{
		FOR_MAXWARPLAYER
			if( m_vecWarPlayers[i].m_idPlayer == idPlayer )
			{
				pPlayer = m_vecWarPlayers[i];
				break;
			}
		END_MAXWARPLAYER
	}
	return pPlayer;
}

SIEGE_RANK CPlayerWar::GetRankingUser( u_long idPlayer )
{
	SIEGE_RANK player;
	for( u_int i= 0;i<m_vecRankSiege.size(); i++ )
	{
		if( idPlayer == m_vecRankSiege[i].uidPlayer )
		{
			player = m_vecRankSiege[i];
			break;
		}
	}
	return player;
}

void CPlayerWar::UpdateUser( u_long idPlayer, WAR_PLAYER pPlayer )
{
	FOR_MAXWARPLAYER
		if( m_vecWarPlayers[i].m_idPlayer == idPlayer )
			m_vecWarPlayers[i] = pPlayer;
	END_MAXWARPLAYER
}
void CPlayerWar::NewUser( u_long idPlayer )
{
	CUser* pUser = g_UserMng.GetUserByPlayerID( idPlayer );
	if( IsValidObj( pUser ) )
	{
		if( CheckUsers( pUser->m_idPlayer , FALSE ) != TRUE )
		{
			pUser->AddText("You are already registered.");
			return;
		}
		else
		if( (u_int)WARINFO.m_nMaxWarPlayers >= m_vecWarPlayers.size() && !pUser->IsSiegeUser() )
		{
			WAR_PLAYER pPlayer;
			pPlayer.m_idPlayer = idPlayer;
			pPlayer.m_nDeaths = 0;
			pPlayer.m_nKills = 0;
			pPlayer.m_nPoints= 0;
			pPlayer.m_nJob = pUser->GetJob();
			pPlayer.m_dwRespawnTime = 10;
			lstrcpy( pPlayer.m_szName, pUser->GetName() );
			m_vecWarPlayers.push_back( pPlayer );
			pUser->SetRegister( TRUE );
			g_UserMng.AddClientUpdate( 0 );
		}
	}
}

BOOL CPlayerWar::CheckJob( CUser* pUser )
{
	/*
	for( int i =1; i <MAX_JOBS; i++ )
	{
		if( pUser->GetJob() == WARINFO.m_nJoinJob[i] )
			return TRUE;
	}
	*/
	return TRUE;
}

BOOL CPlayerWar::CheckIP( CUser* pUser )
{
	/*
	for( DWORD i=0; i<m_vecWarPlayers.size(); i++ )
	{
		if( lstrcmp( pUser->m_playAccount.lpAddr, g_UserMng.GetUserByPlayerID( m_vecWarPlayers[i].m_idPlayer )->m_playAccount.lpAddr ) )
		{
			Error("[Player Siege]: User %s tried to join 2x ", pUser->GetName() );
			return FALSE;
		}
	}
	*/
	return TRUE;
}

void CPlayerWar::ProcessJoinWar()
{
	CString str;
	DWORD dwWaitTime = 0;
	FOR_MAXWARPLAYER
		CUser* pUser = g_UserMng.GetUserByPlayerID( m_vecWarPlayers[i].m_idPlayer );
		if( IsValidObj( pUser ) )
		{
			WAR_PLAYER pDef = GetUser( m_vecWarPlayers[i].m_idPlayer );
			if( pDef.m_idPlayer <= NULL )
				return;

			if( pDef.m_dwRespawnTime == 10 )
				pDef.m_dwRespawnTime = ::GetCurrentTime() + SEC( WARINFO.m_nRespawnTime );

			if( pUser->GetWorld()->m_dwWorldID == WI_WORLD_RHYOS && pUser->GetSiegeFightState() != TRUE )
			{
				dwWaitTime = pDef.m_dwRespawnTime - GetTickCount();
				dwWaitTime /= 1000;
				str.Format("%d seconds to respawn! ", dwWaitTime );
				if( dwWaitTime < 100 )
					pUser->AddText( str );

				if( pDef.m_dwRespawnTime < ::GetCurrentTime() && pDef.m_dwRespawnTime != NULL  )
				{
					pDef.m_dwRespawnTime = 0;
					pUser->REPLACE( g_uIdofMulti, WI_WORLD_RHYOS, vPos[xRandom( 0, 8 )], REPLACE_FORCE, nDefaultLayer );
					pUser->SetFightState( TRUE );
					UpdateUser( pDef.m_idPlayer, pDef );
				}
			}
		}
	END_MAXWARPLAYER
}

void CPlayerWar::Process()
{
	if( g_uKey == 101 )
	{
		if( GetNextWar() != FALSE )
			OpenWar();	

		switch( m_nState )
		{
			case OPEN_STATE:
			{
				if( m_dwWaitTime < ::GetCurrentTime() )
				{
					m_dwWaitTime = ::GetCurrentTime() + MIN( WARINFO.m_nWaitTime );
					g_DPCoreClient.SendSystem( "The FFA-Mode was started, all registered players can now join." );
					sprintf( szMsg, "The battle starts in %d minute(s). ", WARINFO.m_nWaitTime );
					g_DPCoreClient.SendSystem( szMsg );
					g_UserMng.AddClientUpdate( 0 );
					FOR_MAXWARPLAYER
						CUser* pUser = g_UserMng.GetUserByPlayerID( m_vecWarPlayers[i].m_idPlayer );
						if( IsValidObj( pUser ) )
						{
							CheckUsers( pUser->m_idPlayer, TRUE );
							pUser->SetFightState( FALSE );
							//pUser->REPLACE( g_uIdofMulti, WI_WORLD_BLOODYRAIN, D3DXVECTOR3( 273.0f, 160.0f, 170.0f ), REPLACE_NORMAL, nDefaultLayer ); // spawn stelle
							pUser->AddWarTime( m_dwWaitTime - GetTickCount(), OPEN_STATE );
						}
					END_MAXWARPLAYER
					SetState( WAR_STATE );
				}
			}
			break;
			case WAR_STATE:
			{
				if( m_dwWaitTime < ::GetCurrentTime() )
				{
					m_dwWaitTime = ::GetCurrentTime() + MIN( WARINFO.m_nFightTime );
					g_UserMng.AddClientUpdate( 0 );
					FOR_MAXWARPLAYER
						CUser* pUser = g_UserMng.GetUserByPlayerID( m_vecWarPlayers[i].m_idPlayer );
						if( IsValidObj( pUser ) )
						{
							if( pUser->GetWorld()->GetID() == WI_WORLD_RHYOS )
							{
								pUser->REPLACE( g_uIdofMulti, WI_WORLD_RHYOS, vPos[xRandom( 0, 8 )], REPLACE_FORCE, nDefaultLayer );
								pUser->SetFightState( TRUE );
								pUser->AddWarTime( m_dwWaitTime - GetTickCount(), GetState() );
								pUser->AddText("GOOOOO!!!!!!");
							}
						}
					END_MAXWARPLAYER
					SetState( CLOSE_STATE );
				}
			}
			break;
			case CLOSE_STATE:
			{
				if( m_vecWarPlayers.size() < (u_int)WARINFO.m_nMinWarPlayers )
					EndWar();
				else
				if( m_dwWaitTime < ::GetCurrentTime() )
					EndWar();

				ProcessJoinWar();
			}
			break;
			case -1:
				return;
		}
	}
}
void CPlayerWar::EndWar()
{
	SetState( -1 );
	if( IsValidObj( g_UserMng.GetUserByPlayerID( idLeader ) ))
	{
		if( idLeader > 0 )
		{
			WAR_PLAYER pLeader = GetUser( idLeader );
//			g_dpDBClient.SetNewMVP( idLeader );
			if( pLeader.m_idPlayer )
				sprintf( szMsg, "The FFA-Mode is over. The new MVP is: %s", pLeader.m_szName );
		}
		else
			sprintf( szMsg, "The FFA-Mode is over, today there is no MVP." );
	}
	TeleportAllUser( CLOSE_STATE );
	g_dpDBClient.SaveWarPlayers();
	g_DPCoreClient.SendSystem( szMsg );
	m_vecWarPlayers.clear();
	g_UserMng.AddClientUpdate( 0 );
	g_dpDBClient.LoadSiegeRanking();
	idLeader = 0;
}

void CPlayerWar::OpenWar()
{
	if( g_uKey == 101 )
	{
		if( m_vecWarPlayers.size() >= (u_int)WARINFO.m_nMinWarPlayers )
		{
			m_dwWaitTime = ::GetCurrentTime();
			SetState( OPEN_STATE );
		}
		else
			g_DPCoreClient.SendSystem("Not enough players were registered for the FFA-Mode.");
	}
}

BOOL CPlayerWar::LoadScript( LPCSTR lpszFileName )
{
	CScript s;
	if( !s.Load( lpszFileName ) )
		return FALSE;

	while( s.tok != FINISHED )
	{
		// wurstbrotqt 14-06-14
		if( s.Token == "Time" )
		{
			WAR_TIME time;
			time.nHour = (short)s.GetNumber();
			time.nMin = (short)s.GetNumber();
			WARINFO.vecTime.push_back(time);
		}
		/*
		if( s.Token == _T("Hour") )
		{
			WARINFO.m_nHour[0] = s.GetNumber();
			if( WARINFO.m_nHour[0] < 0 || WARINFO.m_nHour[0] > 24 )
			{
				Error( "CPlayerWar::LoadScript() Hour = %d", WARINFO.m_nHour[0] );
				return FALSE;
			}
		}
		else if( s.Token == _T("Minute") )
		{
			WARINFO.m_nMin[0] = s.GetNumber();
			if( WARINFO.m_nMin[0] < 0 || WARINFO.m_nMin[0] > 59 )
			{
				Error( "CPlayerWar::LoadScript() Minute = %d", WARINFO.m_nMin[0] );
				return FALSE;
			}
		}
		else
		if( s.Token == _T("Hour1") )
		{
			WARINFO.m_nHour[1] = s.GetNumber();
			if( WARINFO.m_nHour[1] < 0 || WARINFO.m_nHour[1] > 24 )
			{
				Error( "CPlayerWar::LoadScript() Hour = %d", WARINFO.m_nHour[1] );
				return FALSE;
			}
		}
		else if( s.Token == _T("Minute1") )
		{
			WARINFO.m_nMin[1] = s.GetNumber();
			if( WARINFO.m_nMin[1] < 0 || WARINFO.m_nMin[1] > 59 )
			{
				Error( "CPlayerWar::LoadScript() Minute = %d", WARINFO.m_nMin[1] );
				return FALSE;
			}
		}
		else
		if( s.Token == _T("Hour2") )
		{
			WARINFO.m_nHour[2] = s.GetNumber();
			if( WARINFO.m_nHour[2] < 0 || WARINFO.m_nHour[2] > 24 )
			{
				Error( "CPlayerWar::LoadScript() Hour = %d", WARINFO.m_nHour[2] );
				return FALSE;
			}
		}
		else if( s.Token == _T("Minute2") )
		{
			WARINFO.m_nMin[2] = s.GetNumber();
			if( WARINFO.m_nMin[2] < 0 || WARINFO.m_nMin[2] > 59 )
			{
				Error( "CPlayerWar::LoadScript() Minute = %d", WARINFO.m_nMin[2] );
				return FALSE;
			}
		}*/
		else if( s.Token == _T("WaitTime") )
		{
			WARINFO.m_nWaitTime  = s.GetNumber();
			if( WARINFO.m_nWaitTime  < 0 || WARINFO.m_nWaitTime  > 59 )
			{
				Error( "CPlayerWar::LoadScript() nWaitTime = %d", WARINFO.m_nWaitTime  );
				return FALSE;
			}
		}
		else if( s.Token == _T("FightTime") )
		{
			WARINFO.m_nFightTime = s.GetNumber();
			if( WARINFO.m_nFightTime < 0 || WARINFO.m_nFightTime > 59 )
			{
				Error( "CPlayerWar::LoadScript() FightTime = %d", WARINFO.m_nFightTime );
				return FALSE;
			}
		}
		else if( s.Token == _T("MinPlayerLevel") )
			WARINFO.m_nMinPlayerLevel = s.GetNumber();
		else if( s.Token == _T("MaxPlayerLevel") )
			WARINFO.m_nMaxPlayerLevel = s.GetNumber();
		else if( s.Token == _T("ItemID") )
		{
			WARINFO.m_dwItemID = s.GetNumber();
			if( WARINFO.m_dwItemID <= 0 )
			{
				Error(" [ Player Siege ]: Reward Item (ItemID) is not valid! ");
				return FALSE;
			}
		}
		else if( s.Token == _T("ItemNum") )
		{
			WARINFO.m_nNum = s.GetNumber();
			if( WARINFO.m_nNum <= 0 )
			{
				Error(" [ Player Siege ]: ItemNum is not valid! ");
				return FALSE;
			}
		}
		else if( s.Token == _T("MIN_PLAYERS") )
		{
			WARINFO.m_nMinWarPlayers = s.GetNumber();
			if( WARINFO.m_nMinWarPlayers <= 0 )
			{
				Error(" [ Player Siege ]: MIN_PLAYERS %d!", WARINFO.m_nMinWarPlayers);
				return FALSE;
			}
		}
		else if( s.Token == _T("MAX_PLAYERS") )
		{
			WARINFO.m_nMaxWarPlayers = s.GetNumber();
			if( WARINFO.m_nMaxWarPlayers <= 0 )
			{
				Error(" [ Player Siege ]: MAX_PLAYERS %d!", WARINFO.m_nMaxWarPlayers );
				return FALSE;
			}
		}
		else if( s.Token == _T("RespawnTime") )
		{
			WARINFO.m_nRespawnTime = s.GetNumber();
			if( WARINFO.m_nRespawnTime <= 0 )
			{
				Error(" [ Player Siege ]: m_nRespawnTime %d!", WARINFO.m_nRespawnTime );
				return FALSE;
			}
		}
		/*else if( s.Token == _T("PlayerLifes") )
		{
			WARINFO.m_nPlayerLifes = s.GetNumber();
			if( WARINFO.m_nPlayerLifes <= 0 )
			{
				Error(" [ Player Siege ]: m_nPlayerLifes %d!", WARINFO.m_nPlayerLifes );
				return FALSE;
			}
		}*/
		/*else if( s.Token == _T("JoinJob") ) 
		{
			int nCount = 1;
			s.GetToken();
			while( *s.token != '}' )
			{
				if( nCount > MAX_JOBS )
					return FALSE;

				WARINFO.m_nJoinJob[nCount] = s.GetNumber();
				if( WARINFO.m_nJoinJob[nCount] > MAX_JOB || WARINFO.m_nJoinJob[nCount] < JOB_VAGRANT   )
				{
					Error(" [ Player Siege ]: m_nJoinJob %d!", WARINFO.m_nJoinJob[nCount] );
					return FALSE;
				}
				nCount++;
			}
		}*/
		s.GetToken();
	}	

	return TRUE;
}

void CPlayerWar::TeleportAllUser( int nState )
{
	FOR_MAXWARPLAYER
		CUser* pUser = g_UserMng.GetUserByPlayerID( m_vecWarPlayers[i].m_idPlayer );
		if( IsValidObj( pUser ) )
		{
			if( pUser->GetWorld()->GetID() == WI_WORLD_RHYOS )
				pUser->REPLACE( g_uIdofMulti, WI_WORLD_MADRIGAL, D3DXVECTOR3( 6968.0f, 0, 3328.8f ), REPLACE_NORMAL, nDefaultLayer );

			if( nState == CLOSE_STATE )
			{
				if( pUser->GetWorld()->GetID() == WI_WORLD_RHYOS )
				{
					pUser->SetFightState( FALSE );
					pUser->REPLACE( g_uIdofMulti, WI_WORLD_MADRIGAL, D3DXVECTOR3( 6968.0f, 0, 3328.8f ), REPLACE_NORMAL, nDefaultLayer );
					pUser->SetRegister( FALSE ); 
					pUser->AddWarTime( 0, GetState() );
				}
			}
		}
	END_MAXWARPLAYER
}

BOOL CPlayerWar::GetNextWar()
{
	CTime tCurrentTime = CTime::GetCurrentTime();
	int nHour; 
	int nMin;  
	// wurstbrotqt 14-06-14
	for( unsigned i = 0; i < WARINFO.vecTime.size(); ++i )
	//for( int i=0; i<3; i++ )
	{
		nHour = WARINFO.vecTime[i].nHour - tCurrentTime.GetHour();
		nMin = WARINFO.vecTime[i].nMin - tCurrentTime.GetMinute();
		/*
		nHour = WARINFO.m_nHour[i] - tCurrentTime.GetHour();
		nMin = WARINFO.m_nMin[i] - tCurrentTime.GetMinute();
		*/

		if( nHour == 0 && nMin == 10 && !m_bMsg ) // wbqt 14-06-14
		{
			g_DPCoreClient.SendSystem( "FFA-Mode (Each vs. Each) starts in 10 minutes!" );

			m_bMsg = true;
			m_bWar = false;
			return FALSE;
		}
		if( nHour == 0 && nMin == 0 && !m_bWar ) // wbqt 14-06-14
		{
			m_bMsg = false;
			m_bWar = true;
#ifdef __TIMER
			g_UserMng.AddNextPlayerSiege(GetNextPlayerWarTime());
#endif
			return TRUE;
		}
	}

	return FALSE;

}
BOOL CPlayerWar::IsLeader( u_long idPlayer )
{
	if( idPlayer == idLeader )
		return TRUE;
	else
		return FALSE;

	return FALSE;
}

void CPlayerWar::RejoinSiegeFight( CUser* pUser )
{
	if( pUser->GetWorld()->GetID() == WI_WORLD_RHYOS )
	{
		pUser->SetFightState( TRUE );
		pUser->REPLACE( g_uIdofMulti, WI_WORLD_RHYOS, vPos[xRandom( 0, 8 )], REPLACE_NORMAL, nDefaultLayer );
	}
}

void CPlayerWar::Kill( CUser* pAttacker, CUser* pDefender )
{
	if( IsValidObj( pAttacker ) && IsValidObj( pDefender ) )
	{
		WAR_PLAYER pAtk = GetUser( pAttacker->m_idPlayer );
		WAR_PLAYER pDef = GetUser( pDefender->m_idPlayer );
		if( pAtk.m_idPlayer <= NULL || pDef.m_idPlayer <= NULL )
			return;

		if( pAtk.m_idPlayer == pDef.m_idPlayer )
			return;

		pDef.m_dwRespawnTime = ::GetCurrentTime() + SEC( WARINFO.m_nRespawnTime );
		pAtk.m_nKills++;
		pDef.m_nDeaths++;
		pAtk.m_nPoints++;

		sprintf( szMsg, "%s killed %s", pAtk.m_szName, pDef.m_szName );
		int nNum = WARINFO.m_nNum;
		WAR_PLAYER pLeader = GetUser( idLeader );
		if( idLeader <= 0 )
		{
			sprintf( szMsg, "%s killed %s. FIRST BLOOD!", pAtk.m_szName, pDef.m_szName );
			pAtk.m_nPoints +=3;
			idLeader = pAtk.m_idPlayer;
			nNum +=3;
		}
		else
		{
			if( pLeader.m_idPlayer <= NULL )
				return;

			if( pAtk.m_nPoints > pLeader.m_nPoints && !IsLeader( pAtk.m_idPlayer ) )
			{
				if( idLeader <= 0 )
					sprintf( szMsg, "%s killed %s. FIRST BLOOD!", pAtk.m_szName, pDef.m_szName );
				else
					sprintf( szMsg, "The leading player is: %s.", pAtk.m_szName );

				pAtk.m_nPoints +=3;
				idLeader = pAtk.m_idPlayer;
				nNum +=3;
			}
			else
			{
				if( IsLeader( pDef.m_idPlayer ) )
				{
					if( pAtk.m_nPoints+2 > pLeader.m_nPoints && !IsLeader( pAtk.m_idPlayer ) )
					{
						idLeader = pAtk.m_idPlayer;
						sprintf( szMsg, "The leading player is: %s!", pAtk.m_szName );
						nNum +=3;
						pAtk.m_nPoints +=3;
					}
					else
					{
						sprintf( szMsg, "%s killed the leading player ( %s )", pAtk.m_szName, pDef.m_szName );
						nNum +=2;
						pAtk.m_nPoints +=2;
					}
				}
			}
		}

		g_UserMng.AddWorldMsg( WI_WORLD_RHYOS, szMsg );
		CreateItem( pAttacker, nNum );
		SortUsers();
		UpdateUser( pAtk.m_idPlayer, pAtk );
		UpdateUser( pDef.m_idPlayer, pDef );
		TeleportToWaitArea( pDefender );
		g_UserMng.AddClientUpdate( 0 );
	}
}

BOOL CPlayerWar::CreateItem( CUser* pAttacker, int nNum )
{
	CItemElem item;
	item.m_dwItemId = WARINFO.m_dwItemID;
	item.m_nItemNum = nNum;
	if( pAttacker->m_Inventory.GetEmptyCount() > 0 )
	{
		if( pAttacker->CreateItem( &item ) )
		{
			sprintf( szMsg, "You have %dx %s be given.", item.m_nItemNum, item.GetProp()->szName );
			pAttacker->AddText( szMsg );
			return TRUE;
		}
		else
			return FALSE;
	}
	else
	{
		g_dpDBClient.SendQueryPostMail( pAttacker->m_idPlayer, 0, item, 0 , "Siege Reward", "" ); 
		return TRUE;
	}
	
}
void CPlayerWar::TeleportToWaitArea( CUser* pDefender )
{
	if( IsValidObj( pDefender ) )
	{
		if( pDefender->GetWorld()->GetID() == WI_WORLD_RHYOS )
		{
			WAR_PLAYER pPlayer = GetUser( pDefender->m_idPlayer );
			if( pPlayer.m_idPlayer <= NULL )
				return;

			if( pPlayer.m_nDeaths <= 0  )
			{
				pDefender->SetFightState( FALSE );
				pDefender->REPLACE( g_uIdofMulti, WI_WORLD_RHYOS, D3DXVECTOR3( 1761.0f, 100.0f, 1837.0f ), REPLACE_NORMAL, nDefaultLayer );
			}
			else
			{
				pDefender->SetFightState( FALSE );
				pDefender->REPLACE( g_uIdofMulti, WI_WORLD_RHYOS, D3DXVECTOR3( 1761.0f, 100.0f, 1837.0f ), REPLACE_NORMAL, nDefaultLayer );
				pDefender->AddText("Prepare yourself.");
				//pDefender->AddSiegeEnterWindow( FALSE, WARINFO.m_nRespawnTime );
			}
		}
	}
	//pDefender->REPLACE( g_uIdofMulti, WI_WORLD_BLOODYRAIN, vPos[xRandom(10)], REPLACE_NORMAL, nDefaultLayer );
}

BOOL CPlayerWar::IsSiegeUser( u_long idPlayer )
{
	FOR_MAXWARPLAYER
		if( m_vecWarPlayers[i].m_idPlayer == idPlayer )
			return TRUE;
	END_MAXWARPLAYER

		return FALSE;
}

#ifdef __TIMER
DWORD CPlayerWar::GetNextPlayerWarTime()
{
	CTime tmNow = CTime::GetCurrentTime();
	DWORD dwNext = 0;
	unsigned nIndex = NULL_ID;
	for( unsigned i = 0; i < WARINFO.vecTime.size(); ++i )
	{
		bool bValid = false;
		if( WARINFO.vecTime[i].nHour >= tmNow.GetHour() )
		{
			bValid = true;
			if( WARINFO.vecTime[i].nHour == tmNow.GetHour() )
			{
				if( WARINFO.vecTime[i].nMin <= tmNow.GetMinute() )
				{
					bValid = false;
				}
			}
		}
		if( bValid )
		{
			if( nIndex == NULL_ID )
				nIndex = i;
			else
			{
				if( WARINFO.vecTime[i].nHour < WARINFO.vecTime[nIndex].nHour )
				{
					nIndex = i;
				}else if( WARINFO.vecTime[i].nHour == WARINFO.vecTime[nIndex].nHour )
				{
					if( WARINFO.vecTime[i].nMin < WARINFO.vecTime[nIndex].nMin )
					{
						nIndex = i;
					}
				}
			}
		}
	}

	if( nIndex == NULL_ID )
	{
		// no playersiege this day? no worries, there'll be another one tomorrow!
		for( unsigned i = 0; i < WARINFO.vecTime.size(); ++ i )
		{
			if( nIndex == NULL_ID )
				nIndex = 0;
			else
			{
				if( WARINFO.vecTime[i].nHour < WARINFO.vecTime[nIndex].nHour )
					nIndex = i;
				else if( WARINFO.vecTime[i].nHour == WARINFO.vecTime[nIndex].nHour )
				{
					if( WARINFO.vecTime[i].nMin < WARINFO.vecTime[nIndex].nMin )
						nIndex = i;
				}
			}
		}
	}

	if( nIndex != NULL_ID )
	{
		int nHoursUntilNextPS = WARINFO.vecTime[nIndex].nHour - tmNow.GetHour();
		int nMinutesUntilNextPS = WARINFO.vecTime[nIndex].nMin - tmNow.GetMinute();
		if( nMinutesUntilNextPS < 0 )
		{
			nMinutesUntilNextPS += 60;
			nHoursUntilNextPS--;
		}
		if( nHoursUntilNextPS < 0 ) // oh no, tomorrow
		{
			nHoursUntilNextPS += 24;
		}
		dwNext = nHoursUntilNextPS * 3600000 + MIN(nMinutesUntilNextPS);
	}else
	{
		// still no valid game? whoooooot, maybe the configuration file is empty?
	}
	return dwNext;
}
#endif // __TIMER
#endif // __DBSERVER
#endif // __WORLDSERVER
CPlayerWar g_War;
#endif