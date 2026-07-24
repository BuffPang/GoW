#include "stdafx.h"

#ifdef __PVP_MATCH
#include "PvpMatch.h"
#include "DPDatabaseClient.h"
#include "DPSrvr.h"
#include "definePVPMatch.h"
#include "defineText.h"
#include "user.h"
#include "worldmng.h"
#include "DPCoreClient.h"

extern CDPSrvr g_DPSrvr;
extern CDPDatabaseClient g_dpDBClient;
extern CUserMng g_UserMng;
extern CWorldMng g_WorldMng;
extern CDPCoreClient g_DPCoreClient;

/********************************************************************************
***************************   CPVPMATCHMNG   ************************************
********************************************************************************/
CPvpMatchMng::CPvpMatchMng()
{
	//init
	m_mapMatches.clear();
	m_mapMatchProp.clear();
#ifdef __PVP_MATCH_REV
	m_vecEndTimeTable.clear();
	m_vecReqEntryTable.clear();
#endif // __PVP_MATCH_REV
	m_bOpen = false;
	m_nError = 0;
	m_dwIdCounter = 0;
	//init end
}
CPvpMatchMng::~CPvpMatchMng()
{
	//release reserved memory
	for( MATCH_LOOP )
	{
		SAFE_DELETE(it->second);
		it = m_mapMatches.erase(it);
	}
	//final cleanup
#ifdef __PVP_MATCH_REV
	for( map<DWORD,PVPMATCHPROP>::iterator it = m_mapMatchProp.begin(); it != m_mapMatchProp.end(); ++it )
	{
		for( unsigned i = 0; i < it->second.vecPositionSetting.size(); ++i )
			SAFE_DELETE(it->second.vecPositionSetting[i]);
	}
#endif
	m_mapMatches.clear();
	m_mapMatchProp.clear();
}
bool CPvpMatchMng::ValidateProp(PVPMATCHPROP &pvpProp)
{
#ifdef __PVP_MATCH_REV
	for( unsigned i = 0; i < pvpProp.vecPositionSetting.size(); ++i )
	{
		if( !g_WorldMng.GetWorld(pvpProp.vecPositionSetting[i]->dwWorldId) )
		{
			Error("CPvpMatchMng::ValidateProp() World (%d) == NULL -> invalid prop", pvpProp.vecPositionSetting[i]->dwWorldId);
			return false;
		}
	}
#else // __PVP_MATCH_REV
	if( g_WorldMng.GetWorld(pvpProp.dwWorldId) == NULL )
	{
		Error("CPvpMatchMng::ValidateProp() World == NULL -> invalid prop");
		return false;
	}
	if( pvpProp.nEndTime <= 0 )
	{
		Error("CPvpMatchMng::ValidateProp() End Time <= 0 -> invalid prop");
		return false;
	}
	if( pvpProp.nMaxLevel <= pvpProp.nMinLevel )
	{
		Error("CPvpMatchMng::ValidateProp() Max Level <= Min Level -> invalid prop");
		return false;
	}
	if( pvpProp.nReqEntryStart % 2 != 0 || pvpProp.nReqEntryStart > 16 || pvpProp.nReqEntryStart <= 0 )
	{
		Error("CPvpMatchMng::ValidateProp() Invalid required player count. Odd number, count > 16 or count <= 0 -> invalid prop");
		return false;
	}
#endif // __PVP_MATCH_REV
	return true;
}
BOOL CPvpMatchMng::Load()
{
	CScript s;
	if( !s.Load("pvpmatch.inc") )
		return FALSE;
	u_int nTemp;
	s.GetToken();
	while(s.tok != FINISHED)
	{
#ifdef __PVP_MATCH_REV
		if( s.Token == "REQ_ENTRY_TABLE" )
		{
			s.GetToken(); // {
			s.GetToken();
			while( s.Token != "}" )
			{
				nTemp = atoi(s.Token);
				m_vecReqEntryTable.push_back(nTemp);
				s.GetToken();
			}
		}else
		if( s.Token == "END_TIME_TABLE" )
		{
			s.GetToken(); // {
			s.GetToken();
			while( s.Token != "}" )
			{
				nTemp = atoi(s.Token);
				m_vecEndTimeTable.push_back(nTemp);
				s.GetToken();
			}
		}else
#endif // __PVP_MATCH_REV
		if( s.Token == "TYPE" )
		{
			DWORD dwType = s.GetNumber();
			PVPMATCHPROP pvpProp;
			s.GetToken(); // {
			s.GetToken();
			while(s.Token != "}")
			{
#ifdef __PVP_MATCH_REV
				if( s.Token == "POSITION_SETTING" )
				{
					PPOSITIONSETTING pSet = new POSITIONSETTING;
					s.GetToken(); // "{"
					s.GetToken();
					while( s.Token != "}" )
					{
						if( s.Token == "WORLD" )
						{
							pSet->dwWorldId = s.GetNumber();
						}else if( s.Token == "POSITION_BLUE" )
						{
							pSet->vPos[CPvpMatch::TEAM_BLUE].x = (float)s.GetNumber();
							pSet->vPos[CPvpMatch::TEAM_BLUE].y = (float)s.GetNumber();
							pSet->vPos[CPvpMatch::TEAM_BLUE].z = (float)s.GetNumber();
						}else if( s.Token == "POSITION_RED" )
						{
							pSet->vPos[CPvpMatch::TEAM_RED].x = (float)s.GetNumber();
							pSet->vPos[CPvpMatch::TEAM_RED].y = (float)s.GetNumber();
							pSet->vPos[CPvpMatch::TEAM_RED].z = (float)s.GetNumber();
						}else if( s.Token == "CONFIG_FILE" )
						{
							s.GetToken();
							pSet->strConfigFileName = s.Token;
						}
						s.GetToken();
					}
					pvpProp.vecPositionSetting.push_back(pSet);
				}
#else // __PVP_MATCH_REV
				if( s.Token == "MAX_LEVEL" )
				{
					pvpProp.nMaxLevel = s.GetNumber();
				}else if( s.Token == "MIN_LEVEL" )
				{
					pvpProp.nMinLevel = s.GetNumber();
				}else if( s.Token == "REQ_ENTRY_START" )
				{
					pvpProp.nReqEntryStart = s.GetNumber();
				}else if( s.Token == "END_TIME" )
				{
					pvpProp.nEndTime = s.GetNumber();
				}else if( s.Token == "WORLD" )
				{
					pvpProp.dwWorldId = s.GetNumber();
				}else if( s.Token == "POSITION_BLUE" )
				{
					pvpProp.vPos[CPvpMatch::TEAM_BLUE].x = (float)s.GetNumber();
					pvpProp.vPos[CPvpMatch::TEAM_BLUE].y = (float)s.GetNumber();
					pvpProp.vPos[CPvpMatch::TEAM_BLUE].z = (float)s.GetNumber();
				}else if( s.Token == "POSITION_RED" )
				{
					pvpProp.vPos[CPvpMatch::TEAM_RED].x = (float)s.GetNumber();
					pvpProp.vPos[CPvpMatch::TEAM_RED].y = (float)s.GetNumber();
					pvpProp.vPos[CPvpMatch::TEAM_RED].z = (float)s.GetNumber();
				}else if( s.Token == "CONFIG_FILE" )
				{
					s.GetToken();
					pvpProp.strConfigFileName = s.Token;
				}
#endif // __PVP_MATCH_REV
				s.GetToken();
			}
			if( ValidateProp(pvpProp) )
				m_mapMatchProp.insert(make_pair(dwType,pvpProp));
		}
		s.GetToken();
	}
	m_bOpen = true;
	return TRUE;
}
BOOL CPvpMatchMng::Process()
{
	if( !m_bOpen )
		return FALSE;
	for( MATCH_LOOP )
	{
		if( it->second->GetState() == CPvpMatch::STATE_EMPTY )
		{
			SAFE_DELETE(it->second);
			it = m_mapMatches.erase(it);
			it--;
		}else
			it->second->Process();
	}
	return TRUE;
}
void CPvpMatchMng::ProcessDead(CUser *pAttacker, CUser *pDead)
{
	CPvpMatch *pMatch = GetMatch(pAttacker->GetMatchId());
	if( pMatch )
		pMatch->ProcessDead(pAttacker,pDead);
	else
		pAttacker->SetMatchId(NULL_ID);
}
void CPvpMatchMng::ProcessNPCDie(CMover *pAttacker, DWORD dwObjDead)
{
	CPvpMatch *pMatch = GetMatch(pAttacker->GetMatchId());
	if( pMatch ) // no pvp match found with id of attacker
		pMatch->ProcessNPCDie(pAttacker,dwObjDead);
	else
		pAttacker->SetMatchId(NULL_ID);
}
DWORD CPvpMatchMng::IsPossibleMatchPlayer(u_long idPlayer) //lost connection refind match, returns match id
{
	for( MATCH_LOOP )
	{
		if( it->second->IsPossiblePlayer(idPlayer) )
		{
			return it->first; //represents match id
		}
	}
	return NULL_ID;
}
bool CPvpMatchMng::IsMatchLayer(DWORD dwWorld, int nLayer)
{
	CPvpMatch *pMatch = GetMatch((DWORD)nLayer);
	if( pMatch )
#ifdef __PVP_MATCH_REV
		if( pMatch->GetPositionSet()->dwWorldId == dwWorld )
#else // __PVP_MATCH_REV
		if( pMatch->GetProp()->dwWorldId == dwWorld )
#endif // __PVP_MATCH_REV
			return true;
	return false;
}
DWORD CPvpMatchMng::GenerateMatchId()
{
	return (++m_dwIdCounter);
}
#ifdef __PVP_MATCH_REV

void CPvpMatchMng::GetQueueingList(CAr & ar)
{
	u_long lOffset = ar.GetOffset();
	int nCount = 0;
	ar << (int)0;
	for( MATCH_LOOP )
	{
		if( it->second->GetState() == CPvpMatch::STATE_QUEUE
#ifdef __ARENA_SEASON
			&& it->second->GetType() != PVP_MATCH_ARENA 
#endif
			)
		{
			ar << it->first;
			ar << it->second->GetType();
			ar << it->second->GetEndTime() << it->second->GetReqEntryStart();
			ar << it->second->GetPositionSet()->dwWorldId << it->second->GetMinLv();
			ar << it->second->GetMaxLv() << it->second->GetSpace();
			nCount++;
		}
	}
	int nBufSize;
	LPBYTE lpBuf = ar.GetBuffer(&nBufSize);
	*(int*)(lpBuf + lOffset) = nCount;
}

CPvpMatch *CPvpMatchMng::AddMatch(CUser *pUser, DWORD dwMatchType, int nReqEntryStart, int nEndTime, int nMinLv, int nMaxLv, DWORD dwWorldId)
{
	bool bFound = false;
	CPvpMatch *pMatchNew = NULL;
	PPOSITIONSETTING pSet = NULL;
	for( unsigned i = 0; i < this->m_vecReqEntryTable.size(); ++i )
	{
		if( m_vecReqEntryTable[i] == (u_int)nReqEntryStart )
			bFound = true;
	}
	if( !bFound )
		return NULL;
	bFound = false;
	for( unsigned i = 0; i < m_vecEndTimeTable.size(); ++i )
	{
		if( m_vecEndTimeTable[i] == (u_int)nEndTime )
			bFound = true;
	}
	if( !bFound )
		return NULL;

	if( nMinLv < 1 )
		nMinLv = 1;
	if( nMinLv > MAX_CHARACTER_LEVEL )
		nMinLv = MAX_CHARACTER_LEVEL;
	if( nMinLv > pUser->GetLevel() || nMaxLv < pUser->GetLevel() )
		return NULL;

	map<DWORD,PVPMATCHPROP>::iterator it = m_mapMatchProp.find(dwMatchType);
	if( it == m_mapMatchProp.end() )
		return NULL;
	for( unsigned i = 0; i < it->second.vecPositionSetting.size(); ++i )
	{
		if( it->second.vecPositionSetting[i]->dwWorldId == dwWorldId )
		{
			pSet = it->second.vecPositionSetting[i];
			break;
		}
	}
	if( !pSet )
		return NULL;

	switch( dwMatchType )
	{
#ifdef __PVP_MATCH_TD
	case PVP_MATCH_TD:
		pMatchNew = new CPvpMatchTD();
		break;
#endif //__PVP_MATCH_TD
#ifdef __PVP_MATCH_HTL
	case PVP_MATCH_HTL:
		pMatchNew = new CPvpMatchHTL();
		break;
#endif //__PVP_MATCH_HTL
#ifdef __PVP_MATCH_CTF
	case PVP_MATCH_CTF:
		pMatchNew = new CPvpMatchCTF();
		break;
#endif
#ifdef __PVP_MATCH_DM
	case PVP_MATCH_DM:
		pMatchNew = new CPvpMatchDM();
		break;
#endif //__PVP_MATCH_DM
#ifdef __PVP_MATCH_LMS
	case PVP_MATCH_LMS:
		pMatchNew = new CPvpMatchLMS();
		break;
#endif //__PVP_MATCH_DM
	default:
		return NULL;
		break;
	}
	DWORD dwMatchId = GenerateMatchId();
	if( pMatchNew )
	{
		pMatchNew->SetType(dwMatchType);
		pMatchNew->SetMatchId(dwMatchId);
		pMatchNew->SetReqEntryStart(nReqEntryStart);
		pMatchNew->SetEndTime(nEndTime);
		pMatchNew->SetPositionSetting(pSet);
		pMatchNew->SetLevelRange(nMinLv, nMaxLv);
		pMatchNew->LoadProp();
		pMatchNew->CreateLinkMap((int)dwMatchId);
		if( pMatchNew->AddPlayer(pUser) )
		{
			pMatchNew->Queue();
			m_mapMatches.insert(make_pair(dwMatchId,pMatchNew));
		}else
		{
			SAFE_DELETE(pMatchNew);
		}
	}
	return pMatchNew;
}

bool CPvpMatchMng::AddPlayer(CUser *pUser, DWORD dwMatchId)
{
	CPvpMatch *pMatch = GetMatch(dwMatchId);
	if( !pMatch )
		return false;
	if( pMatch->GetState() != CPvpMatch::STATE_QUEUE )
		return false;
#ifdef __ARENA_SEASON
	if( pMatch->GetType() == PVP_MATCH_ARENA )
		return false;
#endif

	return pMatch->AddPlayer(pUser);
}

bool CPvpMatchMng::AddParty(CParty *pParty, DWORD dwMatchId)
{
	CPvpMatch *pMatch = GetMatch(dwMatchId);
	if( !pMatch )
		return false;
	if( pMatch->GetState() != CPvpMatch::STATE_QUEUE )
		return false;
#ifdef __ARENA_SEASON
	if( pMatch->GetType() == PVP_MATCH_ARENA )
		return false;
#endif

	return pMatch->AddParty(pParty);
}

void CPvpMatchMng::SerializeMatchCreateInfo(CAr & ar)
{
	ar << (int)m_vecReqEntryTable.size();
	for( unsigned i = 0; i < m_vecReqEntryTable.size(); ++i )
	{
		ar << m_vecReqEntryTable[i];
	}
	ar << (int)m_vecEndTimeTable.size();
	for( unsigned i = 0; i < m_vecEndTimeTable.size(); ++i )
	{
		ar << m_vecEndTimeTable[i];
	}
	
#ifdef __ARENA_SEASON
	ar << (int)(m_mapMatchProp.size() - 1);
#else
	ar << (int)m_mapMatchProp.size();
#endif

	for( map<DWORD,PVPMATCHPROP>::iterator it = m_mapMatchProp.begin(); it != m_mapMatchProp.end(); ++it )
	{
#ifdef __ARENA_SEASON
		if( it->first == PVP_MATCH_ARENA )
			continue;
#endif
		ar << it->first;
		ar << (int)it->second.vecPositionSetting.size();
		for( unsigned i = 0; i < it->second.vecPositionSetting.size(); ++i )
		{
			ar << it->second.vecPositionSetting[i]->dwWorldId;
		}
	}
}
#else // defined __PVP_MATCH_REV

CPvpMatch *CPvpMatchMng::FindQueueingMatch(DWORD dwMatchType)
{
	for( MATCH_LOOP )
		if( it->second->GetType() == dwMatchType && it->second->GetState() == CPvpMatch::STATE_QUEUE )
			return it->second;
	return NULL;
}
CPvpMatch *CPvpMatchMng::AddMatch(DWORD dwMatchType)
{
	CPvpMatch *matchNew = NULL;
	DWORD dwMatchId = GenerateMatchId();
	switch( dwMatchType )
	{
#ifdef __PVP_MATCH_TD
	case PVP_MATCH_TD:
		matchNew = new CPvpMatchTD();
		break;
#endif //__PVP_MATCH_TD
#ifdef __PVP_MATCH_HTL
	case PVP_MATCH_HTL:
		matchNew = new CPvpMatchHTL();
		break;
#endif //__PVP_MATCH_HTL
#ifdef __PVP_MATCH_CTF
	case PVP_MATCH_CTF:
		matchNew = new CPvpMatchCTF();
		break;
#endif
#ifdef __PVP_MATCH_DM
	case PVP_MATCH_DM:
		matchNew = new CPvpMatchDM();
		break;
#endif //__PVP_MATCH_DM
#ifdef __PVP_MATCH_LMS
	case PVP_MATCH_LMS:
		matchNew = new CPvpMatchLMS();
		break;
#endif //__PVP_MATCH_DM
	default:
		matchNew = new CPvpMatch();
		break;
	}
	if( matchNew )
	{
		matchNew->SetType(dwMatchType);
		matchNew->SetMatchId(dwMatchId);
		matchNew->LoadProp();
		matchNew->CreateLinkMap((int)dwMatchId);
		m_mapMatches.insert(make_pair<DWORD,CPvpMatch*>(dwMatchId,matchNew));
	}
	return matchNew;
}
PPVPMATCHPROP CPvpMatchMng::GetProp(DWORD dwMatchType)
{
	map<DWORD,PVPMATCHPROP>::iterator it = m_mapMatchProp.find(dwMatchType);
	if( it != m_mapMatchProp.end() )
		return &it->second;
	return NULL;
}
bool CPvpMatchMng::EntryAllowed( CUser *pUser, DWORD dwMatchType, bool bParty )
{
	PPVPMATCHPROP pMatchProp = GetProp(dwMatchType);
	if( !pMatchProp )
	{
		m_nError = TID_GAME_PVPMATCH_ERROR1;
		return false;
	}
	if( !g_WorldMng.GetWorld(pMatchProp->dwWorldId) )
	{
		m_nError = TID_GAME_PVPMATCH_ERROR2;
		return false;
	}
	if( pUser->GetLevel() < pMatchProp->nMinLevel || pUser->GetLevel() > pMatchProp->nMaxLevel )
	{
		if( bParty )
			m_nError = TID_GAME_PVPMATCH_ERROR5;
		else
			m_nError = TID_GAME_PVPMATCH_ERROR3;
		return false;
	}
	if( IsPossibleMatchPlayer(pUser->m_idPlayer) != NULL_ID )
	{
		if( bParty )
			m_nError = TID_GAME_PVPMATCH_ERROR6;
		else
			m_nError = TID_GAME_PVPMATCH_ERROR4;
		return false;
	}
	return true;
}
bool CPvpMatchMng::AddPlayer( CUser *pUser, DWORD dwMatchType )
{
	CPvpMatch *matchCur;
	if( !EntryAllowed(pUser,dwMatchType) )
		return false;
	if( ( matchCur = FindQueueingMatch(dwMatchType) ) != NULL )
	{
		if( matchCur->GetSpace() )
		{
			matchCur->AddPlayer(pUser);
			matchCur->UpdatePlayerCount();
			return true;
		}
	}
	matchCur = AddMatch(dwMatchType);
	if( matchCur )
	{
		matchCur->AddPlayer(pUser);
		matchCur->UpdatePlayerCount();
		matchCur->Queue();
		return true;
	}
	m_nError = TID_GAME_PVPMATCH_ERROR8;
	return false;
}
bool CPvpMatchMng::AddParty(CParty *pParty, DWORD dwMatchType)
{
	PPVPMATCHPROP pProp = GetProp(dwMatchType);
	if( pParty->GetSizeofMember() > pProp->nReqEntryStart / 2 )
	{
		m_nError = TID_GAME_PVPMATCH_ERROR7;
		return false;
	}
	for(int i = 0; i < pParty->GetSizeofMember(); ++i)
	{
		CUser *pUser = g_UserMng.GetUserByPlayerID(pParty->m_aMember[i].m_uPlayerId);
		if( IsValidObj(pUser) )
		{
			if( !EntryAllowed(pUser,dwMatchType) )
				return false;
		}
	}
	CPvpMatch *matchCur;
	if( ( matchCur = FindQueueingMatch(dwMatchType) ) != NULL )
	{
		int nSlot = 0;
		if( matchCur->GetFreePartySpace(&nSlot) >= pParty->GetSizeofMember() )
		{
			for(int i = 0; i < pParty->GetSizeofMember(); ++i)
			{
				CUser *pUser = g_UserMng.GetUserByPlayerID(pParty->m_aMember[i].m_uPlayerId);
				if( IsValidObj(pUser) )
					matchCur->AddPlayer(pUser, nSlot);
			}
			matchCur->UpdatePlayerCount();
			return true;
		}
	}
	matchCur = AddMatch(dwMatchType);
	if( matchCur )
	{
		for(int i = 0; i < pParty->GetSizeofMember(); ++i)
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(pParty->m_aMember[i].m_uPlayerId);
			if( IsValidObj(pUser) )
				matchCur->AddPlayer(pUser);
		}
		matchCur->UpdatePlayerCount();
		matchCur->Queue();
		return true;
	}
	m_nError = TID_GAME_PVPMATCH_ERROR8;
	return false;
}
#endif // defined __PVP_MATCH_REV

#ifdef __ARENA_SEASON
bool CPvpMatchMng::EnqueueArenaTeam(CParty *pParty)
{
	for( MATCH_LOOP )
	{
		if( it->second->GetState() == CPvpMatch::STATE_QUEUE && it->second->GetType() == PVP_MATCH_ARENA )
		{
			if( ((CPvpMatchArena*)it->second)->AddTeam(pParty) )
				return true;
		}
	}
	map<DWORD,PVPMATCHPROP>::iterator it2 = m_mapMatchProp.find((DWORD)PVP_MATCH_ARENA);
	if( it2 == m_mapMatchProp.end() || it2->second.vecPositionSetting.empty() )
		return false;
	int nIdx = xRandom(500000) % it2->second.vecPositionSetting.size();

	CPvpMatchArena *pMatch = new CPvpMatchArena();
	DWORD dwMatchId = GenerateMatchId();
	pMatch->SetType(PVP_MATCH_ARENA);
	pMatch->SetMatchId(dwMatchId);
	pMatch->SetPositionSetting(it2->second.vecPositionSetting[nIdx]);
	pMatch->CreateLinkMap((int)dwMatchId);
	if( pMatch->AddTeam(pParty) )
	{
		pMatch->Queue();
		m_mapMatches.insert(make_pair(dwMatchId,pMatch));
		return true;
	}
	SAFE_DELETE(pMatch);
	return false;
}
#endif

void CPvpMatchMng::RemovePlayer(CUser *pUser)
{
	DWORD dwMatchId = pUser->GetMatchId();
	CPvpMatch *pMatch = GetMatch(dwMatchId);
	if( pMatch )
	{
		pMatch->RemovePlayer(pUser);
		pUser->SetMatchId(NULL_ID);
		pUser->SetMatchType(PVP_MATCH_NONE);
	}
}
void CPvpMatchMng::RemoveMatch(DWORD dwMatchId)
{
	map<DWORD,CPvpMatch*>::iterator it = m_mapMatches.find(dwMatchId);
	if( it == m_mapMatches.end() )
		return;
	SAFE_DELETE(it->second);
	m_mapMatches.erase(it);
}
CPvpMatch *CPvpMatchMng::GetMatch(DWORD dwMatchId)
{
	map<DWORD,CPvpMatch*>::iterator it = m_mapMatches.find(dwMatchId);
	if( it == m_mapMatches.end() )
		return NULL;
	return it->second;
}
void CPvpMatchMng::OnEvent(CMover *pMover, DWORD dwId, DWORD dwMessage)
{
	CPvpMatch *pMatch;
	if( (pMatch = GetMatch(pMover->GetMatchId())) )
	{
		pMatch->OnEvent(pMover,dwId,dwMessage);
	}
}
int CPvpMatchMng::GetLastError()
{
	return m_nError;
}

/********************************************************************************
***************************   CPVPMATCH   ***************************************
********************************************************************************/


CPvpMatch::CPvpMatch()
{
	Init();
}
CPvpMatch::~CPvpMatch()
{
	Empty();
}
void CPvpMatch::Init()
{
	m_dwMatchType = NULL_ID;
	m_dwMatchId = NULL_ID;
	m_dwTickWait = NULL_ID;
	m_dwTickEnd = NULL_ID;
	m_nLayer = -1;
	m_nWinner = -1;
	m_nState = CPvpMatch::STATE_CREATE;
	m_mapPlayer[0].clear();
	m_mapPlayer[1].clear();
#ifdef __PVP_MATCH_REV
	m_nReqEntryStart = 0;
	m_nEndTime = 0;
	m_nMinLv = 0;
	m_nMaxLv = 0;
	m_pPositionSetting = NULL;
#endif
}
BOOL CPvpMatch::Process()
{
	switch( m_nState )
	{
	case CPvpMatch::STATE_QUEUE:
		return ProcessQueue();
		break;
	case CPvpMatch::STATE_START:
		return ProcessStart();
		break;
	/*case CPvpMatch::STATE_END:
		return ProcessEnd();
		break;*/
	case CPvpMatch::STATE_WAIT:
		return ProcessWait();
		break;
	}
	return TRUE;
}
BOOL CPvpMatch::ProcessQueue()
{
#ifndef __PVP_MATCH_REV // delete CUserMng::DestroyPlayer
	bool bChanged = false;
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			if( IsInvalidObj(pUser) )
			{
				it = m_mapPlayer[i].erase(it);
				--it;
				bChanged = true;
			}
		}
	}
	if( bChanged )
		UpdatePlayerCount();
#endif
	int nSizeMatch = (int)m_mapPlayer[0].size() + (int)m_mapPlayer[1].size();
#ifdef __PVP_MATCH_REV
	if( m_nReqEntryStart == nSizeMatch ) 
#else // __PVP_MATCH_REV
	if( GetProp()->nReqEntryStart == nSizeMatch ) 
#endif // __PVP_MATCH_REV
	{
		InitializeWaitState();
	}else if( nSizeMatch == 0 || m_mapPlayer[0].empty() && m_mapPlayer[1].empty() ){
		Empty();
	}
	return TRUE;
}
BOOL CPvpMatch::ProcessStart()
{
	ProcessRespawn();
	if(IsEndCondition())
		EndMatch();
	return TRUE;
}
BOOL CPvpMatch::ProcessEnd()
{
	CString strCaption = "";
	CString strTeleport = prj.GetText(TID_GAME_PVPMATCH_TELEBACK);
	if( GetWinner() == CPvpMatch::TEAM_BLUE )
		strCaption = prj.GetText(TID_GAME_PVPMATCH_BLUEWIN);
	else if( GetWinner() == CPvpMatch::TEAM_RED )
		strCaption = prj.GetText(TID_GAME_PVPMATCH_REDWIN);
	else if( GetWinner() == CPvpMatch::TEAM_BOTH )
		strCaption = prj.GetText(TID_GAME_PVPMATCH_DRAW);
	AddCaption(TEAM_BOTH,strCaption);
	AddCaption(TEAM_BOTH,strTeleport);
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj(pUser) )
			{
				if( pUser->IsDie() )
					Revive(it->second,pUser);
				pUser->Replace(g_uIdofMulti,pUser->m_idMarkingWorld,pUser->m_vMarkingPos,REPLACE_NORMAL,nDefaultLayer);
				pUser->SetMatchType(PVP_MATCH_NONE);
				pUser->SetMatchId(NULL_ID);
				pUser->SetMatchTeam(-1);
			}
		}
	}
	m_nState = CPvpMatch::STATE_EMPTY;
	return TRUE;
}
BOOL CPvpMatch::ProcessWait()
{
	if( g_tmCurrent > m_dwTickWait )
	{
		InitializeMatch();
	}
	return TRUE;
}
BOOL CPvpMatch::ProcessRespawn()
{
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj(pUser) )
			{
				if( pUser->IsDie() )
				{
					if( it->second->m_dwTickRespawn == NULL_ID )
					{
						it->second->m_dwTickRespawn = g_tmCurrent + SEC(PVP_MATCH_RESPAWN);
						pUser->AddMatchRespawnTime();
					}else if( it->second->m_dwTickRespawn < g_tmCurrent )
					{
						Revive(it->second, pUser);
						/*it->second->m_dwTickRespawn = NULL_ID;
						PPVPMATCHPROP pMatchProp = GetProp();
						pUser->Replace(g_uIdofMulti,pMatchProp->dwWorldId,pMatchProp->vPos[pUser->GetMatchTeam()],REPLACE_NORMAL,m_nLayer);*/
					}
				}
			}
		}
	}
	return TRUE;
}
void CPvpMatch::ProcessDead(CUser *pAttacker, CUser *pDead)
{
	PPVPMATCHDATA pAttackData, pDeadData;
	pAttackData = FindPlayerData( pAttacker->m_idPlayer );
	pDeadData = FindPlayerData( pDead->m_idPlayer );
	if( !pDeadData || !pAttackData )
	{
		Error("CPvpMatch::ProcessDead Invalid Attacker/Defender Player Data [Attacker][%d] [Defender][%d]",
					pAttacker->m_idPlayer, pDead->m_idPlayer);
		return;
	}
	if( pAttackData->nTeam == pDeadData->nTeam )
		Error("CPvpMatch::ProcessDead friendly fire [Attacker][%d] [Defender][%d]",
					pAttacker->m_idPlayer, pDead->m_idPlayer);
	pAttackData->nKills++;
	pAttackData->nSpree++;
	pDeadData->nDeads++;
	pDeadData->nSpree = 0;
	AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_PVPMATCH_KILL), pAttacker->GetName(), pDead->GetName());
	AddKillCount(pAttacker->m_idPlayer,pDead->m_idPlayer);
}
void CPvpMatch::InitializeWaitState()
{
	//set state
	SetState(CPvpMatch::STATE_WAIT);
	//set teams
	AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_PVPMATCH_TEAM));
	AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_PVPMATCH_TELETO));
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			it->second->nTeam = i;
			if( IsValidObj(pUser) )
			{
				pUser->SetMatchTeam(i);
				pUser->SetMarkingPos();
				TeleportToSpawn(pUser);
			}
		}
	}
	CreatePvpParty();
	//create wait time
	m_dwTickWait = g_tmCurrent + SEC(PVP_MATCH_START);
	AddData();
}
void CPvpMatch::InitializeMatch()
{
#ifndef __PVP_MATCH_REV
	PPVPMATCHPROP pMatchProp = GetProp();
#endif // __PVP_MATCH_REV
	//set state
	SetState(CPvpMatch::STATE_START);
	Spawn();
	//teleport to spawn points
	for( int i = 0; i < 2; ++i )
	{
		for(PLAYER_LOOP(i))
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj( pUser ) )
			{
#ifdef __PVP_MATCH_REV
				pUser->AddMatchEndTime(m_nEndTime);
#else // __PVP_MATCH_REV
				pUser->AddMatchEndTime(pMatchProp->nEndTime);
#endif // __PVP_MATCH_REV
				TeleportToSpawn(pUser);
			}
		}
	}
	AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_PVPMATCH_BEGIN),prj.m_szPvpMatch[m_dwMatchType]);
	//set end time
#ifdef __PVP_MATCH_REV
	m_dwTickEnd = g_tmCurrent + MIN(m_nEndTime);
#else // __PVP_MATCH_REV
	m_dwTickEnd = g_tmCurrent + MIN(pMatchProp->nEndTime);
#endif // __PVP_MATCH_REV
}
#ifndef __PVP_MATCH_REV
PPVPMATCHPROP CPvpMatch::GetProp()
{
	return CPvpMatchMng::Instance()->GetProp(m_dwMatchType);
}
#endif // __PVP_MATCH_REV
bool CPvpMatch::IsEndCondition()
{
	if( g_tmCurrent > m_dwTickEnd )
		return true;
	return false;
}
void CPvpMatch::EndMatch()
{
	SetState(CPvpMatch::STATE_END);
	ProcessEnd();
}
bool CPvpMatch::IsPossiblePlayer(u_long idPlayer)
{
	return (FindPlayerData(idPlayer) != NULL);
}
int CPvpMatch::GetTeam(u_long idPlayer)
{
	PPVPMATCHDATA pData = FindPlayerData(idPlayer);
	if( pData )
		return pData->nTeam;
	return -1;
}
void CPvpMatch::TeleportToSpawn(CUser *pUser)
{
#ifdef __PVP_MATCH_REV
	if( pUser->GetMatchTeam() == CPvpMatch::TEAM_BLUE || pUser->GetMatchTeam() == CPvpMatch::TEAM_RED )
	{
		D3DXVECTOR3 vPos = m_pPositionSetting->vPos[pUser->GetMatchTeam()];
		vPos.x += (float)xRandom(4) - 2.0f;
		vPos.z += (float)xRandom(4) - 2.0f;
		pUser->Replace(g_uIdofMulti,m_pPositionSetting->dwWorldId,vPos,REPLACE_NORMAL,m_nLayer);
	}
#else // __PVP_MATCH_REV
	PPVPMATCHPROP pMatchProp = GetProp();
	if( pUser->GetMatchTeam() == CPvpMatch::TEAM_BLUE || pUser->GetMatchTeam() == CPvpMatch::TEAM_RED )
	{
		D3DXVECTOR3 vPos = pMatchProp->vPos[pUser->GetMatchTeam()];
		vPos.x += (float)((int)(xRandom(5000000) % 21) - 10);
		vPos.z += (float)((int)(xRandom(5000000) % 21) - 10);
		pUser->Replace(g_uIdofMulti,pMatchProp->dwWorldId,vPos,REPLACE_NORMAL,m_nLayer);
	}
#endif // __PVP_MATCH_REV
	pUser->SetPointParam( DST_HP, pUser->GetMaxHitPoint());
	pUser->SetPointParam( DST_MP, pUser->GetMaxManaPoint() );
	pUser->SetPointParam( DST_FP, pUser->GetMaxFatiguePoint() );
}
#ifdef __PVP_MATCH_REV
bool CPvpMatch::IsEntryAllowed(CUser *pUser)
{
	if( pUser->GetLevel() < m_nMinLv || pUser->GetLevel() > m_nMaxLv )
	{
		pUser->AddMatchError(TID_GAME_PVPMATCH_ERROR3);
		return false;
	}
	if( pUser->GetMatchId() != NULL_ID )
	{
		pUser->AddMatchError(TID_GAME_PVPMATCH_ERROR4);
		return false;
	}
	return true;
}
bool CPvpMatch::AddParty(CParty *pParty)
{
	int nPlayerPerTeam = m_nReqEntryStart / 2;
	vector<CUser*> vecUserData;
	CUser *pTempUsr = NULL;
	CUser *pLeader = (CUser*)pParty->GetLeader();
	if( IsInvalidObj(pLeader) )
		return false;

	for( int i = 0; i < pParty->GetSizeofMember(); ++i )
	{
		pTempUsr = g_UserMng.GetUserByPlayerID(pParty->GetPlayerId(i));
		if( IsValidObj(pTempUsr) && IsEntryAllowed(pTempUsr) )
			vecUserData.push_back(pTempUsr);
	}
	if( (int)vecUserData.size() > nPlayerPerTeam || vecUserData.empty() )
	{
		pLeader->AddDefinedText(TID_GAME_PVPMATCH_ERROR9);
		return false;
	}
	int nSlot = -1;
	for( int i = 0; i < 2; ++i )
	{
		if( (int)m_mapPlayer[i].size() + (int)vecUserData.size() <= nPlayerPerTeam )
			nSlot = i;
	}
	if( nSlot == -1 )
	{
		pLeader->AddDefinedText(TID_GAME_PVPMATCH_ERROR10);
		return false;
	}
	pLeader->AddMatchError(-1);
	for( unsigned i = 0; i < vecUserData.size(); ++i )
	{
		pTempUsr = vecUserData[i];
		PPVPMATCHDATA pData = new PVPMATCHDATA;
		pData->m_dwTickRespawn = NULL_ID;
		pData->nTeam = nSlot;
		m_mapPlayer[nSlot].insert(make_pair(pTempUsr->m_idPlayer,pData));
		pTempUsr->SetMatchId(m_dwMatchId);
		pTempUsr->SetMatchType(m_dwMatchType);
		pTempUsr->AddMatchError(-3);
	}
	UpdatePlayerCount();
	return true;
}

bool CPvpMatch::AddPlayer(CUser *pUser)
#else // __PVP_MATCH_REV
bool CPvpMatch::AddPlayer(CUser *pUser, int nSlot)
#endif // __PVP_MATCH_REV
{
#ifdef __PVP_MATCH_REV
	int nPlayerPerTeam = m_nReqEntryStart / 2;
	int nSlot = -1;
	for( int i = 0; i < 2; ++i )
	{
		if( m_mapPlayer[i].size() < (unsigned)nPlayerPerTeam )
			nSlot = i;
	}
	if( nSlot == -1 )
	{
		pUser->AddMatchError(TID_GAME_PVPMATCH_ERROR8);
		return false;
	}

	if( !IsEntryAllowed(pUser) )
		return false;

	PPVPMATCHDATA pData = new PVPMATCHDATA;
	pData->m_dwTickRespawn = NULL_ID;
	pData->nTeam = nSlot;
	m_mapPlayer[nSlot].insert(make_pair(pUser->m_idPlayer,pData));

	pUser->AddMatchError(-1);
	UpdatePlayerCount();
#else // __PVP_MATCH_REV
	PPVPMATCHDATA pData = new PVPMATCHDATA;
	pData->m_dwTickRespawn = NULL_ID;
	int nPlayerPerTeam = GetProp()->nReqEntryStart / 2;
	pData->nTeam = -1;
	if( nSlot != -1 )
	{
		if( m_mapPlayer[nSlot].size() < (unsigned)nPlayerPerTeam )
			m_mapPlayer[nSlot].insert(make_pair(pUser->m_idPlayer,pData));
		else
			return false;
	}else{
		if( m_mapPlayer[0].size() < (unsigned)nPlayerPerTeam )
			m_mapPlayer[0].insert(make_pair(pUser->m_idPlayer,pData));
		else if( m_mapPlayer[1].size() < (unsigned)nPlayerPerTeam )
			m_mapPlayer[1].insert(make_pair(pUser->m_idPlayer,pData));
		else
			return false;
	}
#endif // __PVP_MATCH_REV
	pUser->SetMatchId(m_dwMatchId);
	pUser->SetMatchType(m_dwMatchType);
	return true;
}
void CPvpMatch::RemovePlayer(CUser *pUser)
{
	if( m_nState != CPvpMatch::STATE_QUEUE )
		return;
	map<u_long,PPVPMATCHDATA>::iterator it = m_mapPlayer[0].find(pUser->m_idPlayer);
	if( it == m_mapPlayer[0].end() )
	{
		it = m_mapPlayer[1].find( pUser->m_idPlayer );
		if( it == m_mapPlayer[1].end() )
			return;
		SAFE_DELETE(it->second);
		m_mapPlayer[1].erase(it);
		UpdatePlayerCount();
		return;
	}
	SAFE_DELETE(it->second);
	m_mapPlayer[0].erase(it);
	UpdatePlayerCount();
}
void CPvpMatch::Empty()
{
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			SAFE_DELETE(it->second);
		}
		m_mapPlayer[i].clear();
	}
	m_nState = CPvpMatch::STATE_EMPTY;
#ifdef __PVP_MATCH_REV
	CWorld *pTarget = g_WorldMng.GetWorld(m_pPositionSetting->dwWorldId);
#else // __PVP_MATCH_REV
	PPVPMATCHPROP pMatchProp = GetProp();
	CWorld *pTarget = g_WorldMng.GetWorld(pMatchProp->dwWorldId);
#endif // __PVP_MATCH_REV
	if( pTarget )
		pTarget->Invalidate(m_nLayer);
}
bool CPvpMatch::CreateLinkMap(int nLayer)
{
#ifdef __PVP_MATCH_REV
	CWorld *pTarget = g_WorldMng.GetWorld(m_pPositionSetting->dwWorldId);
#else
	PPVPMATCHPROP pMatchProp = GetProp();
	CWorld *pTarget = g_WorldMng.GetWorld(pMatchProp->dwWorldId);
#endif
	if( !pTarget ) return false;
	m_nLayer = nLayer;
	return(pTarget->CreateLayer(m_nLayer) == TRUE);
}
void CPvpMatch::AddCaption(int nTeam, LPCTSTR strCaption, ...)
{
	char lpString[1024]		= { 0,};
	CString strOut;
	va_list args;
	va_start(args, strCaption);
	_vsntprintf( lpString, 1024, strCaption, args );
	CString strTemp = prj.m_szPvpMatch[m_dwMatchType];
	strTemp.MakeUpper();
	strOut.Format("[%s] %s",strTemp, lpString);
	int nBegin = 0;
	int nEnd = TEAM_BOTH;
	if( nTeam == TEAM_BLUE )
		nEnd = 1;
	else if( nTeam == TEAM_RED )
		nBegin = 1;
	for( int i = nBegin; i < nEnd; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj(pUser) )
				pUser->AddCaption(strOut, nTeam);
		}
	}

	va_end(args);
}
#ifndef __PVP_MATCH_REV
int CPvpMatch::GetFreePartySpace(int *nSlot)
{
	PPVPMATCHPROP pMatchProp = GetProp();
	int nCount;
	if( m_mapPlayer[0].empty() )
	{
		*nSlot = 0;
		nCount = 0;
	}else if( m_mapPlayer[1].empty() )
	{
		*nSlot = 1;
		nCount = 0;
	}
	else
	{
		if( m_mapPlayer[0].size() > m_mapPlayer[1].size() )
		{
			nCount = m_mapPlayer[1].size();
			*nSlot = 1;
		}else{
			nCount = m_mapPlayer[0].size();
			*nSlot = 0;
		}
	}
	return ((pMatchProp->nReqEntryStart / 2) - nCount);
}
#endif // __PVP_MATCH_REV
int CPvpMatch::GetSpace()
{
#ifdef __PVP_MATCH_REV
	return (m_nReqEntryStart - m_mapPlayer[0].size() - m_mapPlayer[1].size());
#else // __PVP_MATCH_REV
	if( m_mapPlayer[1].empty() || m_mapPlayer[0].empty() )
		return GetProp()->nReqEntryStart / 2;
	return (GetProp()->nReqEntryStart - m_mapPlayer[0].size() - m_mapPlayer[1].size());
#endif // __PVP_MATCH_REV
}
PPVPMATCHDATA CPvpMatch::FindPlayerData(u_long idPlayer)
{
	for( int i = 0; i < 2; ++i )
	{
		map<u_long,PPVPMATCHDATA>::iterator it = m_mapPlayer[i].find(idPlayer);
		if( it != m_mapPlayer[i].end() )
			return it->second;
	}
	return NULL;
}
void CPvpMatch::UpdatePlayerCount()
{
	int nCount = 0;
	for(int i = 0; i < 2; ++i )
	{
		if( !m_mapPlayer[i].empty() )
			nCount += m_mapPlayer[i].size();
	}
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj(pUser) )
#ifdef __PVP_MATCH_REV
				pUser->AddPvpMatchPlayerCount(nCount, m_nReqEntryStart);
#else // __PVP_MATCH_REV
				pUser->AddPvpMatchPlayerCount(nCount, GetProp()->nReqEntryStart);
#endif // __PVP_MATCH_REV
		}
	}
}
void CPvpMatch::AddData(CUser *pUser)
{
	CAr ar;
	ar << NULL_ID << SNAPSHOTTYPE_PVPMATCH_GAME;
	Serialize(ar);
	if( pUser )
	{
		int nBufSize;
		LPBYTE lpBuf = ar.GetBuffer(&nBufSize);
		pUser->AddBlock(lpBuf,nBufSize);
	}
	else
	{
		AddBlock(ar);
	}
}
void CPvpMatch::Serialize(CAr &ar)
{
	ar << m_nState;
	if( m_nState == CPvpMatch::STATE_WAIT )
		ar << (DWORD)(m_dwTickWait-g_tmCurrent);
	else if( m_nState == CPvpMatch::STATE_START )
		ar << (DWORD)(m_dwTickEnd-g_tmCurrent);
	SerializePlayerData(ar);
}
void CPvpMatch::SerializePlayerData(CAr &ar)
{
	for( int i = 0; i < 2; ++i )
	{
		ar << (int)m_mapPlayer[i].size();
		for( PLAYER_LOOP(i) )
		{
			ar << it->first << it->second->nDeads << it->second->nKills << it->second->nTeam;
#ifdef __PVP_MATCH_FLAG
			ar << it->second->nBaseFlags << it->second->nBackFlags;
#endif
		}
	}
}
void CPvpMatch::AddKillCount(u_long idPlayerAttack, u_long idPlayerDead)
{
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj(pUser) )
				pUser->AddKillCount(idPlayerAttack,idPlayerDead);
		}
	}
}
void CPvpMatch::CreatePvpParty()
{
	PlayerData *pData = NULL;
	CUser *pTemp = NULL;
	BEFORESENDDUAL(ar,PACKETTYPE_PVPMATCH_CREATEPARTY,DPID_UNKNOWN,DPID_UNKNOWN);
#ifdef __PVP_MATCH_REV
	ar << m_nReqEntryStart;
#else // __PVP_MATCH_REV
	ar << GetProp()->nReqEntryStart;
#endif // __PVP_MATCH_REV
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			ar << it->first;
			pTemp = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj(pTemp) )
			{
				ar << pTemp->GetLevel() << pTemp->GetJob() << pTemp->GetSex();
			}else
			{
				pData = CPlayerDataCenter::GetInstance()->GetPlayerData(it->first);
				if( pData )
				{
					ar << (int)pData->data.nLevel << (int)pData->data.nJob << pData->data.nSex;
				}else
				{
					ar << (int)0 << (int)0 << (BYTE)0;
				}
			}
		}
	}
	SEND(ar,&g_DPCoreClient,DPID_SERVERPLAYER);
}
void CPvpMatch::Revive(PPVPMATCHDATA pData, CUser *pUser)
{
	pData->m_dwTickRespawn = NULL_ID;
	pUser->m_pActMover->ClearState();
	pUser->m_nDead = PROCESS_COUNT * 5;	
	TeleportToSpawn(pUser);
	g_UserMng.AddHdr( pUser, SNAPSHOTTYPE_REVIVAL );
}
void CPvpMatch::SetState(int nState)
{
	m_nState = nState;
	CAr ar;
	ar << NULL_ID << SNAPSHOTTYPE_PVPMATCH_STATE << nState;
	AddBlock(ar);
}
void CPvpMatch::AddBlock(CAr &ar)
{
	int nBufSize;
	LPBYTE lpBuf = ar.GetBuffer(&nBufSize);
	assert(lpBuf);
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj( pUser ) )
				pUser->AddBlock(lpBuf,nBufSize);
		}
	}
}

#ifdef __PVP_MATCH_DM

/********************************************************************************
***************************   CPVPMATCHDM   *************************************
********************************************************************************/

void CPvpMatchDM::EndMatch()
{
	int nEntireKills[2];
	for( int i = 0; i < 2; ++i )
	{
		nEntireKills[i] = 0;
		for( PLAYER_LOOP(i) )
		{
			nEntireKills[i] += it->second->nKills;
		}
	}
	if( nEntireKills[CPvpMatch::TEAM_BLUE] > nEntireKills[CPvpMatch::TEAM_RED] )
		m_nWinner = CPvpMatch::TEAM_BLUE;
	else if( nEntireKills[CPvpMatch::TEAM_BLUE] < nEntireKills[CPvpMatch::TEAM_RED] )
		m_nWinner = CPvpMatch::TEAM_RED;
	else
		m_nWinner = CPvpMatch::TEAM_BOTH;
	CPvpMatch::EndMatch();
}

#endif // __PVP_MATCH_DM

#ifdef __PVP_MATCH_LMS

/********************************************************************************
***************************   CPVPMATCHLMS   ************************************
********************************************************************************/
bool CPvpMatchLMS::IsEndCondition()
{
	bool bEnd[2];
	for( int i = 0; i < 2; ++i )
	{
		bEnd[i]= true;
		for( PLAYER_LOOP(i) )
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj(pUser) )
			{
				if( !pUser->IsDie() )
				{
					bEnd[i] = false;
				}
			}
		}
		if( bEnd[i] )
			return true;
	}
	return CPvpMatch::IsEndCondition();
}
void CPvpMatchLMS::EndMatch()
{
	int nCountAlive[2] = {0,};
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj(pUser) )
			{
				if( !pUser->IsDie() )
				{
					nCountAlive[i]++;
				}
			}
		}
	}
	if( nCountAlive[CPvpMatch::TEAM_BLUE] > nCountAlive[CPvpMatch::TEAM_RED] )
		m_nWinner = CPvpMatch::TEAM_BLUE;
	else if( nCountAlive[CPvpMatch::TEAM_BLUE] < nCountAlive[CPvpMatch::TEAM_RED] )
		m_nWinner = CPvpMatch::TEAM_RED;
	else
		m_nWinner = CPvpMatch::TEAM_BOTH;
	CPvpMatch::EndMatch();
}
BOOL CPvpMatchLMS::ProcessRespawn()
{
	return TRUE;
}
#endif // __PVP_MATCH_LMS
#ifdef __PVP_MATCH_TD

/********************************************************************************
***************************   CPVPMATCHTD   *************************************
********************************************************************************/
CPvpMatchTD::CPvpMatchTD()
{
	Init();
	m_vecTower.clear();
}
CPvpMatchTD::~CPvpMatchTD()
{
	for( unsigned i = 0; i < m_vecTower.size(); ++i )
	{
		SAFE_DELETE(m_vecTower[i]);
	}
	m_vecTower.clear();
}
void CPvpMatchTD::LoadProp()
{
	CScript s;
#ifdef __PVP_MATCH_REV
	CWorld *pWorld = g_WorldMng.GetWorld(m_pPositionSetting->dwWorldId);
#else // __PVP_MATCH_REV
	CWorld *pWorld = g_WorldMng.GetWorld(GetProp()->dwWorldId);
#endif // __PVP_MATCH_REV
	if( !pWorld )
	{
		Error("CPvpMatchTD::LoadProp() Welt nicht gefunden");
		return;
	}
#ifdef __PVP_MATCH_REV
	if( s.Load(m_pPositionSetting->strConfigFileName) == FALSE )
	{
		Error("Die Datei konnte nicht geladen werden -> %s", m_pPositionSetting->strConfigFileName);
		return;
	}
#else // __PVP_MATCH_REV
	if( s.Load(GetProp()->strConfigFileName) == FALSE )
	{
		Error("Die Datei konnte nicht geladen werden -> %s", GetProp()->strConfigFileName);
		return;
	}
#endif
	s.GetToken();
	while( s.tok != FINISHED )
	{
		if( s.Token == "TEAM" )
		{
			PTOWERDATA pData = new TOWERDATA();
			pData->nTeam = s.GetNumber();
			s.GetToken(); // {
			while( s.Token != "}" )
			{
				s.GetToken();
				if( s.Token == "POSITION" )
				{
					pData->vPos.x = (float)s.GetNumber();
					pData->vPos.y = (float)s.GetNumber();
					pData->vPos.z = (float)s.GetNumber();
				}else if( s.Token == "MONSTER" )
				{
					pData->dwMonsterId = s.GetNumber();
				}
			}
			if( pData->dwMonsterId != NULL_ID && (pData->nTeam == 0 || pData->nTeam == 1) && pWorld->VecInWorld(pData->vPos) )
				m_vecTower.push_back(pData);
			else
				SAFE_DELETE(pData);
		}
		s.GetToken();
	}
}
void CPvpMatchTD::ProcessNPCDie(CMover *pAttacker, DWORD dwObjid)
{
	PTOWERDATA pData = NULL;
	for( unsigned i = 0; i < m_vecTower.size(); ++i ) 
	{
		if( ((CMover*)m_vecTower[i]->pObj)->GetId() == dwObjid )
			pData = m_vecTower[i];
	}
	if( pData )
	{
		if( pData->nTeam != pAttacker->GetMatchTeam() && pData->bAlive )
		{
			pData->bAlive = false;
			AddCaption(pAttacker->GetMatchTeam(), prj.GetText(TID_GAME_TD_DESTROY_TEAM), pAttacker->GetName());
			AddCaption(pAttacker->GetMatchTeam() ^ 1, prj.GetText(TID_GAME_TD_DESTROY_ENEMY), pAttacker->GetName());
		}
	}
}
bool CPvpMatchTD::IsEndCondition()
{
	int nAliveTeam[2] = {0,0};
	for( unsigned i = 0; i < m_vecTower.size(); ++i )
	{
		if( m_vecTower[i]->bAlive )
			nAliveTeam[m_vecTower[i]->nTeam]++;
	}
	if( nAliveTeam[0] == 0 || nAliveTeam[1] == 0 )
		return true;
	return CPvpMatch::IsEndCondition();
}
void CPvpMatchTD::EndMatch()
{
	int nAliveTeam[2] = {0,0};
	for( unsigned i = 0; i < m_vecTower.size(); ++i )
	{
		if( m_vecTower[i]->bAlive )
			nAliveTeam[m_vecTower[i]->nTeam]++;
	}
	if( nAliveTeam[CPvpMatch::TEAM_BLUE] > nAliveTeam[CPvpMatch::TEAM_RED] )
		m_nWinner = CPvpMatch::TEAM_BLUE;
	else if( nAliveTeam[CPvpMatch::TEAM_BLUE] < nAliveTeam[CPvpMatch::TEAM_RED] )
		m_nWinner = CPvpMatch::TEAM_RED;
	else
		m_nWinner = CPvpMatch::TEAM_BOTH;
	CPvpMatch::EndMatch();
}
void CPvpMatchTD::Spawn()
{
#ifdef __PVP_MATCH_REV
	CWorld *pWorld = g_WorldMng.GetWorld(m_pPositionSetting->dwWorldId);
#else // __PVP_MATCH_REV
	CWorld *pWorld = g_WorldMng.GetWorld(GetProp()->dwWorldId);
#endif // __PVP_MATCH_REV
	if( !pWorld || !pWorld->m_linkMap.GetLinkMap( m_nLayer ) )
	{
		Error("CPvpMatchTD::Spawn() Welt nicht gefunden");
		return;
	}
	for( unsigned i = 0; i < m_vecTower.size(); ++i )
	{
		PTOWERDATA pData = m_vecTower[i];
		if( pData )
		{
			MoverProp* pMoverProp = prj.GetMoverPropEx( pData->dwMonsterId );
			if( pMoverProp )
			{
				CObj* pObj	= CreateObj( D3DDEVICE, OT_MOVER, pMoverProp->dwID );
				if( NULL == pObj )
				{
					Error("CPvpMatchTD::Spawn() Mover erstellung fehlgeschlagen");
					return;	
				}
				
				pObj->SetPos( pData->vPos );
				pObj->InitMotion( MTI_STAND );
				pObj->UpdateLocalMatrix();
				
				((CMover*)pObj)->m_bActiveAttack = FALSE;
				((CMover*)pObj)->SetMatchId(m_dwMatchId);
				((CMover*)pObj)->SetMatchTeam(pData->nTeam);
				((CMover*)pObj)->SetMatchType(m_dwMatchType);
				pWorld->AddObj( pObj, TRUE, m_nLayer );
				/*if( pData->nTeam == TEAM_BLUE )				doesn't work for npc's, must be set in propmover.txt.txt
					((CMover*)pObj)->SetName("Blue Tower");		(2 different mover!!)
				else
					((CMover*)pObj)->SetName("Red Tower");*/
				pData->pObj = pObj;
				pData->bAlive = true;
			}else
				Error("CPvpMatchTD::Spawn() Mover not prop");
		}
	}
}

#endif // __PVP_MATCH_TD

#ifdef __PVP_MATCH_FLAG

/********************************************************************************
***************************   CPvpMatchFLAG   ***********************************
********************************************************************************/
CPvpMatchFLAG::CPvpMatchFLAG()
{
	m_vecFlag.clear();
	Init();
}
CPvpMatchFLAG::~CPvpMatchFLAG()
{
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
	{
		SAFE_DELETE(m_vecFlag[i]);
	}
	m_vecFlag.clear();
}
void CPvpMatchFLAG::LoadProp()
{
	CScript s;
#ifdef __PVP_MATCH_REV
	CWorld *pWorld = g_WorldMng.GetWorld(m_pPositionSetting->dwWorldId);
#else // __PVP_MATCH_REV
	CWorld *pWorld = g_WorldMng.GetWorld(GetProp()->dwWorldId);
#endif // __PVP_MATCH_REV
	if( !pWorld )
	{
		Error("CPvpMatchFLAG::LoadProp() Welt nicht gefunden");
		return;
	}
#ifdef __PVP_MATCH_REV
	if( s.Load(m_pPositionSetting->strConfigFileName) == FALSE )
	{
		Error("CPvpMatchFLAG::LoadProp() Die Datei konnte nicht geladen/gefunden werden -> %s", m_pPositionSetting->strConfigFileName);
		return;
	}
#else // __PVP_MATCH_REV
	if( s.Load(GetProp()->strConfigFileName) == FALSE )
	{
		Error("CPvpMatchFLAG::LoadProp() Die Datei konnte nicht geladen/gefunden werden -> %s", GetProp()->strConfigFileName);
		return;
	}
#endif // __PVP_MATCH_REV
	s.GetToken();
	DWORD dwId = 0;
	while(s.tok != FINISHED)
	{
		if( s.Token == "TEAM" )
		{
			PFLAGDATA pData = new FLAGDATA;
			pData->nTeam = s.GetNumber();
			pData->dwInternId = dwId++;
			s.GetToken(); //{
			while(s.Token != "}")
			{
				s.GetToken();
				if( s.Token == "POSITION" )
				{
					pData->vPos.x = (float)s.GetNumber();
					pData->vPos.y = (float)s.GetNumber();
					pData->vPos.z = (float)s.GetNumber();
				}
			}
			if( pWorld->VecInWorld(pData->vPos) )
				m_vecFlag.push_back(pData);
			else
				SAFE_DELETE(pData);
		}else if( s.Token == "FLAG_BLUE" )
		{
			m_dwFlagCtrlId[0] = s.GetNumber();
		}else if( s.Token == "FLAG_RED" )
		{
			m_dwFlagCtrlId[1] = s.GetNumber();
		}
		s.GetToken();
	}
}
void CPvpMatchFLAG::Spawn()
{
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
		Spawn(m_vecFlag[i]);
}
void CPvpMatchFLAG::Spawn(PFLAGDATA pData)
{
#ifdef __PVP_MATCH_REV
	CWorld *pWorld = g_WorldMng.GetWorld(m_pPositionSetting->dwWorldId);
#else // __PVP_MATCH_REV
	CWorld *pWorld = g_WorldMng.GetWorld(GetProp()->dwWorldId);
#endif // __PVP_MATCH_REV
	if( !pWorld )
		return;
	if(pData->pCtrl)
	{
		pData->pCtrl->Delete();
		pData->pCtrl = NULL;
	}
	pData->pCtrl = (CCommonCtrl*)CreateObj(D3DDEVICE,OT_CTRL,m_dwFlagCtrlId[pData->nTeam]);
	if( !pData->pCtrl )
		return;
	pData->pCtrl->m_CtrlElem.m_dwSet = UA_MATCH_TEAM;
	pData->pCtrl->SetPos(pData->vPos);
	pData->pCtrl->SetAngle(100.0f);
	pData->pCtrl->AddItToGlobalId();
	pWorld->AddObj(pData->pCtrl,TRUE,m_nLayer);
}
void CPvpMatchFLAG::ProcessDead(CUser *pAttacker, CUser *pDead)
{
	CPvpMatch::ProcessDead(pAttacker,pDead);
	
	if( pDead->m_dwCtrlReadyId != NULL_ID )
	{
		CancelCoolTime(pDead);
	}
}
void CPvpMatchFLAG::Serialize(CAr &ar)
{
	CPvpMatch::Serialize(ar);
	SerializeFlagData(ar);
}
void CPvpMatchFLAG::SerializeFlagData(CAr &ar)
{
	ar << (int)m_vecFlag.size();
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
	{
		PFLAGDATA pData = m_vecFlag[i];
		ar << pData->nTeam << pData->vPos << pData->dwInternId;
	}
}
bool CPvpMatchFLAG::IsValidFlag(int nTeam, DWORD dwObjid)
{
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
	{
		if( m_vecFlag[i]->pCtrl )
		{
			if( m_vecFlag[i]->pCtrl->GetId() == dwObjid )
			{
				return ( m_vecFlag[i]->nTeam != nTeam );
			}
		}
	}
	return true;
}
void CPvpMatchFLAG::AddFlagCaption(int nTeam, CString strName)
{
	AddCaption(nTeam ^ 1, prj.GetText(TID_GAME_FLAG_ATTACK), strName);
}
void CPvpMatchFLAG::AddFlagCoolTime(CUser *pUser,DWORD objidCtrl, DWORD dwTime)
{
	DWORD dwInternId = NULL_ID;
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
	{
		if( m_vecFlag[i]->pCtrl )
		{
			if( m_vecFlag[i]->pCtrl->GetId() == objidCtrl )
			{
				dwInternId = m_vecFlag[i]->dwInternId;
			}
		}
	}
	if( dwInternId != NULL_ID )
	{
		CAr ar;
		ar << pUser->GetId() << SNAPSHOTTYPE_PVPMATCH_HTL_COOLTIME;
		ar << objidCtrl << dwTime << dwInternId;
		AddBlock(ar);
	}
}
void CPvpMatchFLAG::AddFlagCancelCoolTime(DWORD objidCtrl,DWORD objidMover,DWORD dwIntern)
{
	CAr ar;
	ar << objidMover << SNAPSHOTTYPE_PVPMATCH_HTL_CANCELCT;
	ar << objidCtrl << dwIntern;
	AddBlock(ar);
}
void CPvpMatchFLAG::CancelCoolTime(CMover *pMover)
{
	PFLAGDATA pData = NULL;
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
	{
		if( m_vecFlag[i]->pCtrl )
		{
			if( m_vecFlag[i]->pCtrl->GetId() == pMover->m_dwCtrlReadyId )
			{
				pData = m_vecFlag[i];
			}
		}
	}
	if( pData )
	{
		pMover->m_dwCtrlReadyTime = 0xffffffff;
		pMover->m_dwCtrlReadyId   = NULL_ID;
		pData->pCtrl->m_dwCtrlReadyTime = NULL_ID;
		AddFlagCancelCoolTime(pData->pCtrl->GetId(),pMover->GetId(),pData->dwInternId);
	}
}
void CPvpMatchFLAG::AddFlagPoints(u_long idPlayer, bool bBack)
{
	CAr ar;
	ar << (OBJID)idPlayer << SNAPSHOTTYPE_PVPMATCH_FLAG_ADDP;
	ar.Write(&bBack,sizeof(bBack));
	AddBlock(ar);
}

#ifdef __PVP_MATCH_HTL

/********************************************************************************
***************************   CPvpMatchHTL   ************************************
********************************************************************************/
CPvpMatchHTL::CPvpMatchHTL()
{
	m_vecFlag.clear();
	Init();
	m_dwTickUlti = NULL_ID;
}
bool CPvpMatchHTL::IsEndCondition()
{
	if( m_dwTickUlti < g_tmCurrent ) 
		return true;
	return CPvpMatch::IsEndCondition();
}
void CPvpMatchHTL::EndMatch()
{
	int nCount[2] = {0,0};
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
		nCount[m_vecFlag[i]->nTeam]++;
	if( nCount[TEAM_BLUE] > nCount[TEAM_RED] )
		m_nWinner = TEAM_BLUE;
	else if( nCount[TEAM_BLUE] < nCount[TEAM_RED] )
		m_nWinner = TEAM_RED;
	else
		m_nWinner = TEAM_BOTH;
	CPvpMatch::EndMatch();
}
void CPvpMatchHTL::OnEvent(CMover *pMover, DWORD dwId, DWORD dwMessage)
{
	PFLAGDATA pData = NULL;
	PPVPMATCHDATA pPlayerData = FindPlayerData(pMover->m_idPlayer);
	if( !pPlayerData )
		return;
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
		if( m_vecFlag[i]->pCtrl->GetId() == dwId )
			pData = m_vecFlag[i];
	if( !pData )
		return;
#ifdef __PVP_MATCH_REV
	CWorld *pWorld = g_WorldMng.GetWorld(m_pPositionSetting->dwWorldId);
#else // __PVP_MATCH_REV
	CWorld *pWorld = g_WorldMng.GetWorld(GetProp()->dwWorldId);
#endif // __PVP_MATCH_REV
	if( !pWorld )
	{
		Error("CPvpMatchHTL::OnEvent() No world data");
		return;
	}

	pData->nTeam = pMover->GetMatchTeam();
	Spawn(pData);
	AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_HTL_CONQUERED),pMover->GetName());
	AddFlagTeam(pData->dwInternId,pData->nTeam);
	AddFlagPoints(pMover->m_idPlayer);
	pPlayerData->nBaseFlags++;
	int nCount[2] = {0,0};
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
	{
		nCount[m_vecFlag[i]->nTeam]++;
	}
	DWORD dwOldTick = m_dwTickUlti;
	if( nCount[0] == 0 )
	{
		AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_HTL_REDCONQALL));
		AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_HTL_REDWARNING));
		m_dwTickUlti = g_tmCurrent + SEC(30);
	}else if( nCount[1] == 0 )
	{
		AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_HTL_BLUCONQALL));
		AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_HTL_BLUWARNING));
		m_dwTickUlti = g_tmCurrent + SEC(30);
	}else
		m_dwTickUlti = NULL_ID;
	if( m_dwTickUlti != dwOldTick )
		AddUltimatum();
}
void CPvpMatchHTL::AddFlagTeam(DWORD dwIntern,int nTeam)
{
	CAr ar;
	ar << NULL_ID << SNAPSHOTTYPE_PVPMATCH_HTL_FLAGTEAM;
	ar << dwIntern << nTeam;
	AddBlock(ar);
}
void CPvpMatchHTL::AddUltimatum()
{
	CAr ar;
	ar << NULL_ID << SNAPSHOTTYPE_PVPMATCH_HTL_ULTIMATUM;
	if( m_dwTickUlti == NULL_ID )
		ar << NULL_ID;
	else
		ar << (m_dwTickUlti - g_tmCurrent);
	AddBlock(ar);
}

#endif // __PVP_MATCH_HTL

#ifdef __PVP_MATCH_CTF

/********************************************************************************
***************************   CPvpMatchCTF   ************************************
********************************************************************************/
CPvpMatchCTF::CPvpMatchCTF()
{
	m_vecFlag.clear();
	Init();
	m_nTouchdown[0] = m_nTouchdown[1] = 0;
}
void CPvpMatchCTF::EndMatch()
{
	if( m_nTouchdown[TEAM_BLUE] > m_nTouchdown[TEAM_RED] )
		m_nWinner = TEAM_BLUE;
	else if( m_nTouchdown[TEAM_BLUE] < m_nTouchdown[TEAM_RED] )
		m_nWinner = TEAM_RED;
	else
		m_nWinner = TEAM_BOTH;
	CPvpMatchFLAG::EndMatch();
}
void CPvpMatchCTF::OnEvent(CMover *pMover, DWORD dwId, DWORD dwMessage)
{
	if( dwMessage == MESSAGE_CTRL_TEAM || dwMessage == MESSAGE_CTRL_DROP )
	{
		PFLAGDATA pData = NULL;
		PPVPMATCHDATA pPlayerData = FindPlayerData(pMover->m_idPlayer);
		if( !pPlayerData )
			return;
		for( unsigned i = 0; i < m_vecFlag.size(); ++i )
		{
			if( m_vecFlag[i]->pCtrl )
			{
				if( m_vecFlag[i]->pCtrl->GetId() == dwId )
				{
					pData = m_vecFlag[i];
					break;
				}
			}
		}
		if( pData )
		{
			if( dwMessage == MESSAGE_CTRL_DROP && pMover->GetMatchTeam() == pData->nTeam )
			{
				CPvpMatchFLAG::Spawn(pData);
				AddCaption(pData->nTeam,prj.GetText(TID_GAME_CTF_BACKBASE),pMover->GetName());
				AddFlagPoints(pMover->m_idPlayer,true);
				pPlayerData->nBackFlags++;
				return;
			}
			pMover->SetFlag(pData->dwInternId);
			if( pData->nTeam == TEAM_RED )
				AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_CTF_TAKERED),pMover->GetName());
			else
				AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_CTF_TAKEBLUE),pMover->GetName());
			pData->pCtrl->Delete();
			pData->pCtrl = NULL;
			AddMoverFlag(pMover);
		}
	}
}
void CPvpMatchCTF::ProcessDead(CUser *pAttacker, CUser *pDead)
{
	if(pDead->HasFlag())
	{
		PFLAGDATA pData = NULL;
		for( unsigned i = 0; i < m_vecFlag.size(); ++i )
			if( m_vecFlag[i]->dwInternId == pDead->GetFlag() )
				pData = m_vecFlag[i];
		if( pData )
		{
#ifdef __PVP_MATCH_REV
			CWorld *pWorld = g_WorldMng.GetWorld(m_pPositionSetting->dwWorldId);
#else // __PVP_MATCH_REV
			CWorld *pWorld = g_WorldMng.GetWorld(GetProp()->dwWorldId);
#endif // __PVP_MATCH_REV
			AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_CTF_DROPFLAG),pDead->GetName());
			pData->pCtrl = (CCommonCtrl*)CreateObj(D3DDEVICE,OT_CTRL,m_dwFlagCtrlId[pData->nTeam]);
			if( !pData->pCtrl )
			{
				Error("CPvpMatchCTF::ProcessDead() Failed to drop flag.");
				return;
			}
			pData->pCtrl->m_CtrlElem.m_dwSet = UA_MATCH_DROP;
			pData->dwData = g_tmCurrent + SEC(10);
			pData->pCtrl->SetPos(pDead->GetPos());
			pData->pCtrl->AddItToGlobalId();
			pWorld->AddObj(pData->pCtrl,TRUE,m_nLayer);
			AddFlagPosition(pData);
		}
		pDead->SetFlag(NULL_ID);
		AddMoverFlag((CMover*)pDead);
	}
	CPvpMatchFLAG::ProcessDead(pAttacker,pDead);
}
void CPvpMatchCTF::Spawn()
{
	CPvpMatchFLAG::Spawn();
	/*for( unsigned i = 0; i < m_vecFlag.size(); ++i )
		PFLAGDATA pData = m_vecFlag[i];*/
}
void CPvpMatchCTF::Serialize(CAr &ar)
{
	CPvpMatchFLAG::Serialize(ar);
	ar << m_nTouchdown[0] << m_nTouchdown[1];
	char chCount = 0;
	u_long lOffset = ar.GetOffset();
	ar << chCount;
	CUser *pTemp;
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			pTemp = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj(pTemp) )
			{
				if( pTemp->HasFlag() )
				{
					ar << pTemp->GetId();
					ar << pTemp->GetFlag();
					chCount++;
				}
			}
		}
	}
	int nBufSize;
	LPBYTE lpBuf = ar.GetBuffer(&nBufSize);
	*(char*)(lpBuf + lOffset) = chCount;
}
BOOL CPvpMatchCTF::ProcessRespawn()
{
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
	{
		PFLAGDATA pData = m_vecFlag[i];
		if( pData->dwData < g_tmCurrent )
		{
			pData->dwData = NULL_ID;
			CPvpMatchFLAG::Spawn(pData);
			AddFlagPosition(pData);
		}
	}
	return CPvpMatchFLAG::ProcessRespawn();
}
BOOL CPvpMatchCTF::ProcessStart()
{
	ProcessFlagPosition();
	return CPvpMatchFLAG::ProcessStart();
}
void CPvpMatchCTF::ProcessFlagPosition()
{
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			CUser *pUser = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj(pUser) )
			{
				if( pUser->HasFlag() )
				{
					for( unsigned i = 0; i < m_vecFlag.size(); ++i )
					{
						if( m_vecFlag[i]->pCtrl && m_vecFlag[i]->nTeam == pUser->GetMatchTeam() )
						{
							D3DXVECTOR3 vPos = m_vecFlag[i]->pCtrl->GetPos();
							CRect rectBase = CRect((int)vPos.x-10,(int)vPos.z-10,(int)vPos.x+10,(int)vPos.z+10);
							CPoint pt((int)pUser->GetPos().x,(int)pUser->GetPos().z);
							if( rectBase.PtInRect(pt) )
							{
								FlagToEnemiesBase(pUser);
							}
						}
					}
				}
			}
		}
	}
}
void CPvpMatchCTF::FlagToEnemiesBase(CUser *pUser)
{
	PFLAGDATA pData = NULL;
	PPVPMATCHDATA pPlayerData = FindPlayerData(pUser->m_idPlayer);
	if( !pPlayerData )
		return;
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
	{
		if( m_vecFlag[i]->dwInternId == pUser->GetFlag() )
			pData = m_vecFlag[i];
	}
	if( pData )
	{
		m_nTouchdown[pData->nTeam ^ 1]++;
		pUser->SetFlag(NULL_ID);
		pPlayerData->nBaseFlags++;
		AddMoverFlag((CMover*)pUser,TRUE);
		CPvpMatchFLAG::Spawn(pData);
		AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_CTF_ENEMYBASE),pUser->GetName());
		AddFlagPosition(pData);
	}
}
void CPvpMatchCTF::AddMoverFlag(CMover *pMover, BOOL bTouchDown)
{
	CAr ar;
	ar << pMover->GetId() << SNAPSHOTTYPE_PVPMATCH_CTF_FLAG;
	ar << pMover->GetFlag();
	ar << bTouchDown;
	AddBlock(ar);
}
void CPvpMatchCTF::AddFlagPosition(PFLAGDATA pData)
{
	CAr ar;
	ar << pData->dwInternId << SNAPSHOTTYPE_PVPMATCH_CTF_POS;
	ar << pData->pCtrl->GetPos();
	AddBlock(ar);
}

void CPvpMatchCTF::DropFlag(CUser *pUser)
{
	PFLAGDATA pData = NULL;
	for( unsigned i = 0; i < m_vecFlag.size(); ++i )
	{
		if( m_vecFlag[i]->dwInternId == pUser->GetFlag() )
		{
			pData = m_vecFlag[i];
			break;
		}
	}
	if( !pData )
		return;
	CPvpMatchFLAG::Spawn(pData);
	pUser->SetFlag(NULL_ID);
	AddFlagPosition(pData);
}

#endif

#endif // __PVP_MATCH_FLAG
#ifdef __ARENA_SEASON
CPvpMatchArena::CPvpMatchArena()
{
	m_nReqEntryStart = 4;
	m_nEndTime = 8;
	m_nMinLv = 1;
	m_nMaxLv = MAX_CHARACTER_LEVEL;
}
void CPvpMatchArena::EndMatch()
{
	CUser *pTemp = NULL;
	u_long idFirst = 0, idSecond = 0;
	vector<u_long> vecParticipant[2];
	for( int i = 0; i < 2; ++i )
	{
		for( PLAYER_LOOP(i) )
		{
			vecParticipant[i].push_back(it->first);
			pTemp = g_UserMng.GetUserByPlayerID(it->first);
			if( IsValidObj(pTemp) )
			{
				if( i == 0 )
					idFirst = pTemp->GetArenaTeam();
				else
					idSecond = pTemp->GetArenaTeam();
			}
		}
	}
	CArenaTeamMgr::Instance()->RecalculateRating(idFirst,idSecond,vecParticipant[0],vecParticipant[1],GetWinner());
	CPvpMatchLMS::EndMatch();
}
void CPvpMatchArena::RemovePlayer(CUser *pUser)
{
	map<u_long,PPVPMATCHDATA>::iterator it;
	for( int i = 0; i < 2; ++i )
	{
		it = m_mapPlayer[i].find(pUser->m_idPlayer);
		if( it != m_mapPlayer[i].end() )
		{
			AddCaption(TEAM_BOTH,prj.GetText(TID_GAME_ARENA_LEFT));
			for( it = m_mapPlayer[i].begin(); it != m_mapPlayer[i].end(); ++it )
			{
				pUser = g_UserMng.GetUserByPlayerID(it->first);
				if( IsValidObj(pUser) )
				{
					pUser->SetMatchId(NULL_ID);
					pUser->SetMatchType(PVP_MATCH_NONE);
				}
				SAFE_DELETE(it->second);
			}
			m_mapPlayer[i].clear();
			return;
		}
	}
}
bool CPvpMatchArena::AddTeam(CParty *pParty)
{
	CUser *pTemp = NULL;
	for( int i = 0; i < 2; ++i )
	{
		pTemp = g_UserMng.GetUserByPlayerID(pParty->GetPlayerId(i));
		if( IsInvalidObj(pTemp) || pTemp->GetMatchId() != NULL_ID )
			return false;
	}

	for( int i = 0; i < 2; ++i )
	{
		if( m_mapPlayer[i].empty() )
		{
			PPVPMATCHDATA pData = new PVPMATCHDATA;
			pData->m_dwTickRespawn = NULL_ID;
			pData->nTeam = i;
			m_mapPlayer[i].insert(make_pair(pParty->GetPlayerId(0),pData));
			pData = new PVPMATCHDATA;
			pData->m_dwTickRespawn = NULL_ID;
			pData->nTeam = i;
			m_mapPlayer[i].insert(make_pair(pParty->GetPlayerId(1),pData));

			for( int j = 0; j < 2; ++j )
			{
				pTemp = g_UserMng.GetUserByPlayerID(pParty->GetPlayerId(j));
				pTemp->AddMatchError(-2);
				pTemp->SetMatchId(m_dwMatchId);
				pTemp->SetMatchType(m_dwMatchType);
			}

			UpdatePlayerCount();
			return true;
		}
	}
	return false;
}
#endif
#endif // __PVP_MATCH