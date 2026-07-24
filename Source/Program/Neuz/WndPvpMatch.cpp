#include "StdAfx.h"

#ifdef __PVP_MATCH

#include "WndPvpMatch.h"
#include "DPClient.h"
#include "definePVPMatch.h"
#include "defineText.h"

#include "ResData.h"
#include "party.h"

#include <fstream>

extern CDPClient g_DPlay;
extern CParty g_Party;

int CWndPvpMatchQueue::m_nMaxPlayer = 0;

/* Match ranking window
 * Window Id:	APP_PVP_MATCH_RANKING
 * Controls:	WIDC_BUTTON1	=	Txt Dump
 * Class:		CWndPvpMatchRanking
 * Implementation by WurstbrotQT
 */
CWndPvpMatchRanking::CWndPvpMatchRanking()
{
	m_pvecData = NULL;
}
void CWndPvpMatchRanking::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	if( (m_bFlagMatch = g_pPlayer->GetMatchType() == PVP_MATCH_CTF || g_pPlayer->GetMatchType() == PVP_MATCH_HTL) )
	{
		CRect rect = GetWndRect();
		rect.right += 35;
		SetWndRect(rect);
	}

	MoveParentCenter();

	m_pvecData = &g_WndMng.m_pWndWorld->m_vecPvpData;
}
BOOL CWndPvpMatchRanking::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( nID == WIDC_BUTTON1 )
		TxtDump();
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}
BOOL CWndPvpMatchRanking::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_PVP_MATCH_RANKING,0,0,pWndParent);
}
void CWndPvpMatchRanking::OnDestroy()
{
	g_WndMng.m_pWndWorld->EmptyMatchData();
}
void CWndPvpMatchRanking::OnDraw(C2DRender *p2DRender)
{
	if( m_pvecData )
	{
		CString strTemp;
		CSize szText = p2DRender->GetFont()->GetTextExtent("0.00");
		int nGapY = szText.cy + 5;
		int x = 10;
		int y = 10;

		p2DRender->TextOut(x,y,"#",PVP_MATCH_COLORTEXT);
		p2DRender->TextOut(x+1,y,"#",PVP_MATCH_COLORTEXT);
		x += 20;
		p2DRender->TextOut(x,y,prj.GetText(TID_GAME_PVPMATCH_RANKING1),PVP_MATCH_COLORTEXT);
		p2DRender->TextOut(x+1,y,prj.GetText(TID_GAME_PVPMATCH_RANKING1),PVP_MATCH_COLORTEXT);
		x += 100;
		p2DRender->TextOut(x,y,prj.GetText(TID_GAME_PVPMATCH_RANKING2),PVP_MATCH_COLORTEXT);
		p2DRender->TextOut(x+1,y,prj.GetText(TID_GAME_PVPMATCH_RANKING2),PVP_MATCH_COLORTEXT);
		x += 20;
		p2DRender->TextOut(x,y,prj.GetText(TID_GAME_PVPMATCH_RANKING3),PVP_MATCH_COLORTEXT);
		p2DRender->TextOut(x+1,y,prj.GetText(TID_GAME_PVPMATCH_RANKING3),PVP_MATCH_COLORTEXT);
		x += 20;
		p2DRender->TextOut(x,y,prj.GetText(TID_GAME_PVPMATCH_RANKING4),PVP_MATCH_COLORTEXT);
		p2DRender->TextOut(x+1,y,prj.GetText(TID_GAME_PVPMATCH_RANKING4),PVP_MATCH_COLORTEXT);
		if( m_bFlagMatch )
		{
			x += 30;
			p2DRender->TextOut(x,y,prj.GetText(TID_GAME_PVPMATCH_RANKING5),PVP_MATCH_COLORTEXT);
			p2DRender->TextOut(x+1,y,prj.GetText(TID_GAME_PVPMATCH_RANKING5),PVP_MATCH_COLORTEXT);
		}
		y += nGapY;
		bool bRenderSelf = false;
		int nOldKills = -1;
		for( unsigned i = 0; i < m_pvecData->size(); ++i )
		{
			bool bI = false;
			PPVPMATCHDATA pData = m_pvecData->at(i);
			DWORD dwRankColor = PVP_MATCH_COLORRANK;
			DWORD dwPlayerColor = (pData->nTeam == 0 ? PVP_MATCH_COLORBLUE : PVP_MATCH_COLORRED);
			x = 10;
			if( pData->idPlayer == g_pPlayer->m_idPlayer )
			{
				dwPlayerColor = PVP_MATCH_COLORPLAYER;
				bI = true;
			}
			if( i > 9 && !bI )
			{
				if( bRenderSelf )
					break;
				continue;
			}else if( i > 9 && bI )
			{
				p2DRender->TextOut(x,y,"...",PVP_MATCH_COLORTEXT);
				y += nGapY;
			}
			if( i == 0 )
				dwRankColor = PVP_MATCH_COLORGOLD; //gold
			else if( i == 1 )
				dwRankColor = PVP_MATCH_COLORSILVER; //silver
			else if( i == 2 )
				dwRankColor = PVP_MATCH_COLORBRONZE; //bronze

			if( nOldKills != pData->nKills )
			{
				strTemp.Format("%d.", i+1);
				nOldKills = pData->nKills;
				p2DRender->TextOut(x,y,strTemp,dwRankColor);
			}
			x += 20;
			p2DRender->TextOut(x,y,CPlayerDataCenter::GetInstance()->GetPlayerString(pData->idPlayer),dwPlayerColor); // FFB90F
			x += 100;
			strTemp.Format("%d",pData->nKills);
			p2DRender->TextOut(x,y,strTemp,PVP_MATCH_COLORTEXT);
			x += 20;
			strTemp.Format("%d",pData->nDeads);
			p2DRender->TextOut(x,y,strTemp,PVP_MATCH_COLORTEXT);
			x += 20;
			float fRatio = (float)pData->nKills;
			if( pData->nDeads > 0 )
				fRatio /= (float)pData->nDeads;
			strTemp.Format("%0.2f",fRatio);
			p2DRender->TextOut(x,y,strTemp,PVP_MATCH_COLORTEXT);
			if( m_bFlagMatch )
			{
				x += 35;
				if( g_pPlayer->GetMatchType() == PVP_MATCH_CTF )
					strTemp.Format("%d/%d",pData->nBaseFlags,pData->nBackFlags);
				else
					strTemp.Format("%d",pData->nBaseFlags);
				p2DRender->TextOut(x,y,strTemp,PVP_MATCH_COLORTEXT);
			}
			y += nGapY;
			if( pData->idPlayer == g_pPlayer->m_idPlayer )
			{
				bRenderSelf = true;
			}
		}
	}
}
void CWndPvpMatchRanking::TxtDump()
{
	char szDate[10] = {0, };
	SYSTEMTIME	time;
	GetLocalTime( &time );
	_stprintf( szDate, "_%d%02d%02d%02d", time.wYear, time.wMonth, time.wDay, time.wSecond );
	CreateDirectory( "Match\\", NULL );
	CString strFileName;
	strFileName.Format("Match\\Match%s.txt",szDate);
	ofstream ioOut;
	ioOut.open(strFileName,ios_base::out);
	if( !ioOut.is_open() )
	{
		g_WndMng.PutDefinedString(TID_GAME_PVPMATCH_ERRORIO);
		return;
	}
	CString strTemp;
	ioOut << "#\t" << prj.GetText(TID_GAME_PVPMATCH_RANKING1) << "\t\t" << prj.GetText(TID_GAME_PVPMATCH_RANKING2) << "\t" << prj.GetText(TID_GAME_PVPMATCH_RANKING3) << "\t" << prj.GetText(TID_GAME_PVPMATCH_RANKING4) << endl;
	for( unsigned i = 0; i < m_pvecData->size(); ++i )
	{
		PPVPMATCHDATA pData = m_pvecData->at(i);
		float fRatio = (float)pData->nKills;
		if( pData->nDeads > 0 )
			fRatio /= (float)pData->nDeads;
		strTemp.Format("%d\t%s\t\t%d\t%d\t%0.2f", i+1, CPlayerDataCenter::GetInstance()->GetPlayerString(pData->idPlayer),pData->nKills,pData->nDeads,fRatio);
		ioOut << strTemp << endl;
	}
	strTemp.Format(prj.GetText(TID_GAME_PVPMATCH_RANKDMP), strFileName);
	g_WndMng.PutString(strTemp);
	ioOut.flush();
	ioOut.close();
}

/* Match queue window
 * Window Id:	APP_PVP_MATCH_QUEUE
 * Controls:	WIDC_BUTTON1	=	Cancel
 * Class:		CWndPvpMatchQueue
 * Implementation by WurstbrotQT
 */
CWndPvpMatchQueue::CWndPvpMatchQueue()
{
	m_nPointCount = 0;
	m_tmTimeOut = g_tmCurrent + 750;
}
BOOL CWndPvpMatchQueue::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_PVP_MATCH_QUEUE,0,0,pWndParent);
}
void CWndPvpMatchQueue::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	MoveParentCenter();
}
BOOL CWndPvpMatchQueue::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( nID == WIDC_BUTTON1 )
	{
		g_DPlay.SendCancelPvpMatch();
		Destroy();
	}
	return  CWndNeuz::OnChildNotify(message,nID,pLResult);
}
void CWndPvpMatchQueue::OnDraw(C2DRender *p2DRender)
{
	CD3DFont* pOldFont = p2DRender->GetFont();
	p2DRender->SetFont( CWndBase::m_Theme.m_pFontText );
	CRect drawRect = GetClientRect();
	CString strText;
	if( g_WndMng.m_pWndWorld->GetMatchPlayerCount() )
		strText.Format(prj.GetText(TID_GAME_PVPMATCH_QUEUEING), g_WndMng.m_pWndWorld->GetMatchPlayerCount(), CWndPvpMatchQueue::m_nMaxPlayer );
	else
		strText = prj.GetText(TID_GAME_PVPMATCH_PENDING);
	CPoint ptRender(drawRect.left+drawRect.Width()/2-p2DRender->GetFont()->GetTextExtent(strText).cx/2,drawRect.top+drawRect.Height()/2-p2DRender->GetFont()->GetTextExtent(strText).cy);
	for( int i = 0; i <= m_nPointCount % 3; ++i )
		strText += ".";
	p2DRender->TextOut(ptRender.x,ptRender.y,strText,PVP_MATCH_COLORTEXT);
	p2DRender->TextOut(ptRender.x+1,ptRender.y,strText,PVP_MATCH_COLORTEXT);

	p2DRender->SetFont(pOldFont);
}
BOOL CWndPvpMatchQueue::Process()
{
	if( (DWORD)m_tmTimeOut < g_tmCurrent )
	{
		m_tmTimeOut = g_tmCurrent + 750;
		m_nPointCount++;
	}
	return TRUE;
}

#ifdef __PVP_MATCH_REV

BOOL CWndPvpMatchCreate::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_PVPMATCHCREATE,0,0,pWndParent);
	return TRUE;
}

void CWndPvpMatchCreate::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pComboType = (CWndComboBox*)GetDlgItem(WIDC_COMBOBOX1);
	m_pComboTime = (CWndComboBox*)GetDlgItem(WIDC_COMBOBOX2);
	m_pComboWorld = (CWndComboBox*)GetDlgItem(WIDC_COMBOBOX4);
	m_pComboPlayer = (CWndComboBox*)GetDlgItem(WIDC_COMBOBOX3);
	m_pEditMinLv = (CWndEdit*)GetDlgItem(WIDC_EDIT1);
	m_pEditMaxLv = (CWndEdit*)GetDlgItem(WIDC_EDIT2);

	m_pEditMinLv->SetMaxStringNumber(3);
	m_pEditMinLv->AddWndStyle(EBS_NUMBER);
	m_pEditMaxLv->SetMaxStringNumber(3);
	m_pEditMaxLv->AddWndStyle(EBS_NUMBER);

	g_DPlay.SendGetPvpMatchData();

	MoveParentCenter();
}

BOOL CWndPvpMatchCreate::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	switch( nID )
	{
	case WIDC_BUTTON1:
		{
			if( m_pComboType->GetCurSel() == -1 || m_pComboTime->GetCurSel() == -1 || m_pComboPlayer->GetCurSel() == -1 || m_pComboWorld->GetCurSel() == -1 )
				return FALSE;

			DWORD dwType = m_pComboType->GetSelectedItemData();
			int nDuration = m_pComboTime->GetSelectedItemData();
			int nPlayer = m_pComboPlayer->GetSelectedItemData();
			DWORD dwWorld = m_pComboWorld->GetSelectedItemData();
			int nMinLevel = atoi(m_pEditMinLv->GetString());
			int nMaxLevel = atoi(m_pEditMaxLv->GetString());

			if( nMinLevel < 1 )
				nMinLevel = 1;
			if( nMaxLevel > MAX_CHARACTER_LEVEL )
				nMaxLevel = MAX_CHARACTER_LEVEL;

			if( nMinLevel <= g_pPlayer->GetLevel() && nMaxLevel >= g_pPlayer->GetLevel() )
			{
				g_DPlay.SendCreatePvpMatch(dwType,nDuration,nPlayer,dwWorld,nMinLevel,nMaxLevel);
			}
		}
		break;
	case WIDC_COMBOBOX1:
		{
			if( message == WNM_SELCHANGE )
			{
				m_pComboWorld->ResetContent();
				int nSel = m_pComboType->GetCurSel();
				if( nSel != -1 )
				{
					DWORD dwType = m_pComboType->GetSelectedItemData();
					map<DWORD,vector<DWORD> >::iterator it = m_mapAvailableWorlds.find(dwType);
					if( it != m_mapAvailableWorlds.end() )
					{
						int nIdx = 0;
						for( unsigned i = 0; i < it->second.size(); ++i )
						{
							if( g_WorldMng.GetWorldStruct(it->second[i]) )
							{
								nIdx = m_pComboWorld->AddString(g_WorldMng.GetWorldStruct(it->second[i])->m_szWorldName);
								m_pComboWorld->SetItemData(nIdx,it->second[i]);
							}
						}
						m_pComboWorld->SetCurSel(0);
					}
				}
			}
		}
		break;
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}

void CWndPvpMatchCreate::SerializeMatchData(CAr & ar)
{
	int nCount;
	int nIdx;
	DWORD dwType, dwWorld;
	u_int nTemp;
	CString strBuff;
	m_pComboType->ResetContent();
	m_pComboTime->ResetContent();
	m_pComboWorld->ResetContent();
	m_pComboPlayer->ResetContent();
	m_pEditMinLv->ResetString();
	m_pEditMaxLv->ResetString();
	m_mapAvailableWorlds.clear();

	ar >> nCount;
	for( int i = 0; i < nCount; ++i )
	{
		ar >> nTemp;
		strBuff.Format("%d %s",nTemp, prj.GetText(TID_GAME_PVPMATCH_RANKING1));
		nIdx = m_pComboPlayer->AddString(strBuff);
		m_pComboPlayer->SetItemData(nIdx,nTemp);
	}
	m_pComboPlayer->SetCurSel(0);

	ar >> nCount;
	for( int i = 0; i < nCount; ++i )
	{
		ar >> nTemp;
		strBuff.Format(prj.GetText(TID_GAME_MINUTES),nTemp);
		nIdx = m_pComboTime->AddString(strBuff);
		m_pComboTime->SetItemData(nIdx,nTemp);
	}
	m_pComboTime->SetCurSel(0);

	ar >> nCount;
	for( int i = 0; i < nCount; ++i )
	{
		vector<DWORD> vecWorlds;
		vecWorlds.clear();
		ar >> dwType;
		ar >> nTemp;

		nIdx = m_pComboType->AddString(prj.m_szPvpMatch[dwType]);
		m_pComboType->SetItemData(nIdx,dwType);
		for( int i = 0; i < (int)nTemp; ++i )
		{
			ar >> dwWorld;
			vecWorlds.push_back(dwWorld);
		}
		m_mapAvailableWorlds.insert(make_pair(dwType,vecWorlds));
	}
	m_pComboType->SetCurSel(0);
	dwType = m_pComboType->GetItemData(0);

	map<DWORD,vector<DWORD> >::iterator it = m_mapAvailableWorlds.find(dwType);
	if( it != m_mapAvailableWorlds.end() )
	{
		for( unsigned i = 0; i < it->second.size(); ++i )
		{
			if( g_WorldMng.GetWorldStruct(it->second[i]) )
			{
				nIdx = m_pComboWorld->AddString(g_WorldMng.GetWorldStruct(it->second[i])->m_szWorldName);
				m_pComboWorld->SetItemData(nIdx,it->second[i]);
			}
		}
		m_pComboWorld->SetCurSel(0);
	}

	int nMinLv = g_pPlayer->GetLevel() - 5;
	int nMaxLv = g_pPlayer->GetLevel() + 5;
	if( nMinLv < 1 )
		nMinLv = 1;
	if( nMaxLv > MAX_CHARACTER_LEVEL )
		nMaxLv = MAX_CHARACTER_LEVEL;
	strBuff.Format("%d",nMinLv);
	m_pEditMinLv->SetString(strBuff);
	strBuff.Format("%d",nMaxLv);
	m_pEditMaxLv->SetString(strBuff);
}

CWndPvpMatch::CWndPvpMatch()
{
	m_vecQueueing.clear();
	m_bUpperCase = false;
	m_pWndCreateMatch = NULL;
}

CWndPvpMatch::~CWndPvpMatch()
{
	Clear();
	SAFE_DELETE(m_pWndCreateMatch);
}

BOOL CWndPvpMatch::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_PVPMATCHCP,0,0,pWndParent);
}

void CWndPvpMatch::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pListQueueing = (CWndListBox*)GetDlgItem(WIDC_LISTBOX1);
	m_pBtnJoin = (CWndButton*)GetDlgItem(WIDC_BUTTON6);
	m_pBtnJoin->EnableWindow(FALSE);
	m_pBtnJoinAsParty = (CWndButton*)GetDlgItem(WIDC_BUTTON9);
	
	g_DPlay.SendGetQueueingMatches();

	MoveParentCenter();
}

bool SortByTypeUpper(PPVPMATCHPROP a, PPVPMATCHPROP b)
{
	std::string strLeft = prj.m_szPvpMatch[a->dwType];
	std::string strRight = prj.m_szPvpMatch[b->dwType];
	return (strLeft > strRight);
}
bool SortByTypeLower(PPVPMATCHPROP a, PPVPMATCHPROP b)
{
	std::string strLeft = prj.m_szPvpMatch[a->dwType];
	std::string strRight = prj.m_szPvpMatch[b->dwType];
	return (strLeft < strRight);
}

bool SortByWorldUpper(PPVPMATCHPROP a, PPVPMATCHPROP b)
{
	std::string strLeft = g_WorldMng.GetWorldStruct(a->dwWorldId)->m_szWorldName;
	std::string strRight = g_WorldMng.GetWorldStruct(b->dwWorldId)->m_szWorldName;
	return (strLeft > strRight);
}
bool SortByWorldLower(PPVPMATCHPROP a, PPVPMATCHPROP b)
{
	std::string strLeft = g_WorldMng.GetWorldStruct(a->dwWorldId)->m_szWorldName;
	std::string strRight = g_WorldMng.GetWorldStruct(b->dwWorldId)->m_szWorldName;
	return (strLeft < strRight);
}

bool SortByTimeUpper(PPVPMATCHPROP a, PPVPMATCHPROP b)
{
	return (a->nEndTime > b->nEndTime);
}
bool SortByTimeLower(PPVPMATCHPROP a, PPVPMATCHPROP b)
{
	return (a->nEndTime < b->nEndTime);
}

bool SortByPlayerUpper(PPVPMATCHPROP a, PPVPMATCHPROP b)
{
	return (a->nReqEntryStart > b->nReqEntryStart);
}
bool SortByPlayerLower(PPVPMATCHPROP a, PPVPMATCHPROP b)
{
	return (a->nReqEntryStart < b->nReqEntryStart);
}

bool SortByLevelUpper(PPVPMATCHPROP a, PPVPMATCHPROP b)
{
	return (a->nMinLevel > b->nMinLevel);
}
bool SortByLevelLower(PPVPMATCHPROP a, PPVPMATCHPROP b)
{
	return (a->nMinLevel < b->nMinLevel);
}

BOOL CWndPvpMatch::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	switch( nID )
	{
	case WIDC_LISTBOX1:
		{
			if( message == WNM_SELCHANGE )
			{
				m_pBtnJoin->EnableWindow( m_pListQueueing->GetCurSel() != -1 );
			}
		}
		break;
	case WIDC_BUTTON1:
		{
			m_bUpperCase = !m_bUpperCase;
			if( m_bUpperCase )
				std::sort(m_vecQueueing.begin(),m_vecQueueing.end(), SortByTypeUpper );
			else
				std::sort(m_vecQueueing.begin(),m_vecQueueing.end(), SortByTypeLower );
		}
		break;
	case WIDC_BUTTON2:
		{
			m_bUpperCase = !m_bUpperCase;
			if( m_bUpperCase )
				std::sort(m_vecQueueing.begin(),m_vecQueueing.end(), SortByWorldUpper );
			else
				std::sort(m_vecQueueing.begin(),m_vecQueueing.end(), SortByWorldLower );
		}
		break;
	case WIDC_BUTTON3:
		{
			m_bUpperCase = !m_bUpperCase;
			if( m_bUpperCase )
				std::sort(m_vecQueueing.begin(),m_vecQueueing.end(), SortByTimeUpper );
			else
				std::sort(m_vecQueueing.begin(),m_vecQueueing.end(), SortByTimeLower );
		}
		break;
	case WIDC_BUTTON4:
		{
			m_bUpperCase = !m_bUpperCase;
			if( m_bUpperCase )
				std::sort(m_vecQueueing.begin(),m_vecQueueing.end(), SortByPlayerUpper );
			else
				std::sort(m_vecQueueing.begin(),m_vecQueueing.end(), SortByPlayerLower );
		}
		break;
	case WIDC_BUTTON5:
		{
			m_bUpperCase = !m_bUpperCase;
			if( m_bUpperCase )
				std::sort(m_vecQueueing.begin(),m_vecQueueing.end(), SortByLevelUpper );
			else
				std::sort(m_vecQueueing.begin(),m_vecQueueing.end(), SortByLevelLower );
		}
		break;
	case WIDC_BUTTON6:
		{
			if( m_pListQueueing->GetItemData(m_pListQueueing->GetCurSel()) == -1 )
				return FALSE;
			g_DPlay.SendJoinPvpMatch(m_vecQueueing[m_pListQueueing->GetCurSel()]->dwMatchId,FALSE);
		}
		break;
	case WIDC_BUTTON7:
		{
			SAFE_DELETE(m_pWndCreateMatch);
			m_pWndCreateMatch = new CWndPvpMatchCreate();
			m_pWndCreateMatch->Initialize(this);
		}
		break;
	case WIDC_BUTTON8:
		{
			g_DPlay.SendGetQueueingMatches();
		}
		break;
	case WIDC_BUTTON9:
		{
			if( m_pListQueueing->GetItemData(m_pListQueueing->GetCurSel()) == -1 )
				return FALSE;
			PPVPMATCHPROP pProp = m_vecQueueing[m_pListQueueing->GetCurSel()];
			if( pProp )
			{
				if( g_Party.GetSizeofMember() > 1 && g_Party.IsLeader(g_pPlayer->m_idPlayer) )
				{
					int nPlayerPerTeam = pProp->nReqEntryStart / 2;
					if( nPlayerPerTeam < pProp->nPlayerCount )
					{
						nPlayerPerTeam -= (pProp->nPlayerCount - nPlayerPerTeam);
					}
					if( g_Party.GetSizeofMember() >= nPlayerPerTeam )
					{
						g_DPlay.SendJoinPvpMatch(pProp->dwMatchId,TRUE);
					}else
						g_WndMng.PutDefinedString(TID_GAME_PVPMATCH_ERROR9);
				}
			}
		}
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}

BOOL CWndPvpMatch::Process()
{
	bool bPartyandLeader = (g_Party.GetSizeofMember() > 1 && g_Party.IsLeader(g_pPlayer->m_idPlayer) && m_pListQueueing->GetCurSel() != -1);
	if( bPartyandLeader != m_pBtnJoinAsParty->m_bEnable )
		m_pBtnJoinAsParty->EnableWindow(bPartyandLeader);
	return TRUE;
}

void CWndPvpMatch::SerializeQueueingMatches(CAr & ar)
{
	Clear();
	int nSize;
	PPVPMATCHPROP pProp = NULL;
	ar >> nSize;
	m_pListQueueing->ResetContent();
	m_pBtnJoin->EnableWindow(FALSE);
	for( int i = 0; i < nSize; ++i )
	{
		pProp = new PVPMATCHPROP;
		ar >> pProp->dwMatchId >> pProp->dwType >> pProp->nEndTime >> pProp->nReqEntryStart >> pProp->dwWorldId;
		ar >> pProp->nMinLevel >> pProp->nMaxLevel >> pProp->nPlayerCount;
		m_pListQueueing->AddString("");
		pProp->nPlayerCount = pProp->nReqEntryStart - pProp->nPlayerCount;
		m_vecQueueing.push_back(pProp);
	}
}

void CWndPvpMatch::Clear()
{
	for( unsigned i = 0; i < m_vecQueueing.size(); ++i )
		SAFE_DELETE(m_vecQueueing[i]);
	m_vecQueueing.clear();
}

#else // __PVP_MATCH_REV
/* Match registration window
 * Window Id:	APP_PVP_MATCH
 * Controls:	WIDC_LISTBOX1	=	Type List
 *				WIDC_CUSTOM1	=	Detail Render Control
 *				//Buttons Start
 *				WIDC_BUTTON1	=	Join
 *				WIDC_BUTTON2	=	Join As Party
 * Class:		CWndPvpMatch
 * Implementation by WurstbrotQT
 */
CWndPvpMatch::CWndPvpMatch()
{
	m_nSelIdx = -1;
	m_pProp = NULL;
}
BOOL CWndPvpMatch::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_PVP_MATCH,0,0,pWndParent);
}
void CWndPvpMatch::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pListTypes		=	(CWndListBox*)GetDlgItem(WIDC_LISTBOX1);
	m_pBtnJoin			=	(CWndButton*)GetDlgItem(WIDC_BUTTON1);
	m_pBtnJoinAsParty	=	(CWndButton*)GetDlgItem(WIDC_BUTTON2);
	m_pRenderCtrl		=	GetWndCtrl(WIDC_CUSTOM1);

	for( int i = 0; i < PVP_MATCH_MAX; ++i )
		m_pListTypes->AddString(prj.m_szPvpMatch[i]);

	m_pBtnJoin->EnableWindow(FALSE);
	m_pBtnJoinAsParty->EnableWindow(FALSE);
	

	MoveParentCenter();
}
BOOL CWndPvpMatch::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	bool bJoin = false;
	switch( nID )
	{
	case WIDC_BUTTON1:
		{
			if( m_nSelIdx != -1 )
			{
				g_DPlay.SendJoinPvpMatch(m_nSelIdx,FALSE);
				CWndPvpMatchQueue::m_nMaxPlayer = m_pProp->nReqEntryStart;
				bJoin = true;
			}
		}
		break;
	case WIDC_BUTTON2:
		{
			if( m_nSelIdx != -1 )
			{
				if( g_Party.FindMember(g_pPlayer->m_idPlayer) != -1 )
				{
					if( g_Party.IsLeader(g_pPlayer->m_idPlayer) )
					{
						g_DPlay.SendJoinPvpMatch(m_nSelIdx,TRUE);
						bJoin = true;
					}
				}
			}
		}
		break;
	case WIDC_LISTBOX1:
		{
			if( message == WNM_SELCHANGE )
			{
				m_nSelIdx = m_pListTypes->GetCurSel();
				SAFE_DELETE(m_pProp);
				g_DPlay.SendGetPvpMatchData(m_nSelIdx);
				if( m_nSelIdx != -1 )
				{
					m_pBtnJoin->EnableWindow();
					m_pBtnJoinAsParty->EnableWindow();
				}else
				{
					m_pBtnJoin->EnableWindow(FALSE);
					m_pBtnJoinAsParty->EnableWindow(FALSE);
				}
			}
		}
		break;
	}
	if( bJoin )
	{
		SAFE_DELETE(g_WndMng.m_pWndPvpMatchQueue);
		g_WndMng.m_pWndPvpMatchQueue = new CWndPvpMatchQueue;
		g_WndMng.m_pWndPvpMatchQueue->Initialize();
		//CWndPvpMatchQueue::m_nMaxPlayer = m_pProp->nReqEntryStart;
		Destroy();
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}
void CWndPvpMatch::OnDraw(C2DRender *p2DRender)
{
	if( m_nSelIdx != -1 )
	{
		CD3DFont* pOldFont = p2DRender->GetFont();
		p2DRender->SetFont( CWndBase::m_Theme.m_pFontText );
		CRect drawRect = m_pRenderCtrl->rect;
		CPoint pt;
		if( !m_pProp )
		{
			CString strText = prj.GetText(TID_GAME_PVPMATCH_GETDATA);
			pt.x = drawRect.left + drawRect.Width() / 2 - p2DRender->m_pFont->GetTextExtent(strText).cx / 2;
			pt.y = drawRect.top + drawRect.Height() / 2 - p2DRender->m_pFont->GetTextExtent(strText).cy / 2;
			p2DRender->TextOut(pt.x,pt.y,strText,PVP_MATCH_COLORTEXT);
		}else{
			CString strTemp;
			pt.y = drawRect.top + 5;
			pt.x = drawRect.left + 5;
			p2DRender->TextOut(pt.x,pt.y,prj.m_szPvpMatch[m_nSelIdx],0xFFFFFFFF);
			p2DRender->TextOut(pt.x+1,pt.y,prj.m_szPvpMatch[m_nSelIdx],0xFFFFFFFF);
			pt.y += 40;
			p2DRender->TextOut(pt.x,pt.y,prj.GetText(TID_GAME_PVPMATCH_PLACE),PVP_MATCH_COLORTEXT);
			pt.x += 110;
			p2DRender->TextOut(pt.x,pt.y,g_WorldMng.GetWorldStruct(m_pProp->dwWorldId)->m_szWorldName,PVP_MATCH_COLORTEXT);
			pt.y += 30;
			pt.x = drawRect.left + 5;
			p2DRender->TextOut(pt.x,pt.y,prj.GetText(TID_GAME_PVPMATCH_LEVELA),PVP_MATCH_COLORTEXT);
			pt.x += 110;
			strTemp.Format("%d~%d", m_pProp->nMinLevel,m_pProp->nMaxLevel);
			p2DRender->TextOut(pt.x,pt.y,strTemp,PVP_MATCH_COLORTEXT);
			pt.y += 30;
			pt.x = drawRect.left + 5;
			p2DRender->TextOut(pt.x,pt.y,prj.GetText(TID_GAME_PVPMATCH_PLAYER),PVP_MATCH_COLORTEXT);
			pt.x += 110;
			strTemp.Format("%d",m_pProp->nReqEntryStart);
			p2DRender->TextOut(pt.x,pt.y,strTemp,PVP_MATCH_COLORTEXT);
			pt.y += 30;
			pt.x = drawRect.left + 5;
			p2DRender->TextOut(pt.x,pt.y,prj.GetText(TID_GAME_PVPMATCH_TIME),PVP_MATCH_COLORTEXT);
			pt.x += 110;
			strTemp.Format(prj.GetText(TID_GAME_PVPMATCH_TIMEF),m_pProp->nEndTime);
			p2DRender->TextOut(pt.x,pt.y,strTemp,PVP_MATCH_COLORTEXT);

		}
		p2DRender->SetFont(pOldFont);
	}
}
void CWndPvpMatch::SerializeMatchData(CAr &ar)
{
	SAFE_DELETE(m_pProp);
	m_pProp = new PVPMATCHPROP;
	ar >> m_pProp->dwWorldId >> m_pProp->nEndTime >> m_pProp->nMaxLevel;
	ar >> m_pProp->nMinLevel >> m_pProp->nReqEntryStart;
}
#endif // __PVP_MATCH_REV
#endif //__PVP_MATCH

#ifdef __ARENA_SEASON

CWndCreateArenaTeam::CWndCreateArenaTeam()
{

}

BOOL CWndCreateArenaTeam::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_CREATEARENATEAM,0,0,pWndParent);
}

void CWndCreateArenaTeam::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pEditName = (CWndEdit*)GetDlgItem(WIDC_EDIT1);
	m_pEditName->SetMaxStringNumber(32);
	CWndText *m_pEditInfo = (CWndText*)GetDlgItem(WIDC_EDIT2);
	m_pEditInfo->SetString(prj.GetText(TID_GAME_ARENA_CREATEINFO));
	MoveParentCenter();
}

BOOL CWndCreateArenaTeam::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( nID == WIDC_BUTTON1 )
	{
		if( g_Party.GetSizeofMember() != 2 )
			return FALSE;
		if( !g_Party.IsLeader(g_pPlayer->m_idPlayer) )
			return FALSE;
		if( !strlen(m_pEditName->GetString()) || strlen(m_pEditName->GetString()) > 32 )
			return FALSE;
		g_DPlay.SendAddArenaTeam(m_pEditName->GetString());
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}

#ifdef __PVP_INFO
BOOL CWndTeamInviteConfirm::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( nID == IDYES )
	{
		g_DPlay.SendConfirmArenaInvite(FALSE);
		Destroy();
	}
	else if( nID == IDNO || nID == WTBID_CLOSE )
	{
		g_DPlay.SendConfirmArenaInvite(TRUE);
		Destroy();
	}
	return TRUE;
}
CWndListTeam::CWndListTeam()
{
	CWndListBox::CWndListBox();
	m_pArenaTeam = NULL;
}
void CWndListTeam::OnDraw(C2DRender *p2DRender)
{
	if( m_pArenaTeam )
	{
		PlayerData *pData = NULL;
		m_nFontHeight = GetFontHeight() + m_nLineSpace;
		CPoint pt(3,3);
		pt.y -= m_nFontHeight * m_wndScrollBar.GetScrollPos();
		for( unsigned i = 0; i < m_pArenaTeam->m_vecMember.size(); ++i )
		{
			pData = CPlayerDataCenter::GetInstance()->GetPlayerData(m_pArenaTeam->m_vecMember[i]->idPlayer,TRUE);
			if( pData )
			{
				DWORD dwColor = 0xFFFFFFFF;
				if( pData->data.uLogin == 0 )
					dwColor = 0xFFD0D0D0;
				p2DRender->TextOut(pt.x,pt.y,pData->szPlayer,dwColor);
			}
			pt.y += m_nFontHeight;
		}
		int nPage = GetClientRect().Height() / m_nFontHeight;
		int nRange = (int)m_pArenaTeam->m_vecMember.size();

		m_wndScrollBar.SetVisible( TRUE );
		m_wndScrollBar.SetScrollRange( 0, nRange );
		m_wndScrollBar.SetScrollPage( nPage );
	}
}
void CWndListTeam::SetArenaTeam(PARENATEAM pArenaTeam)
{
	m_pArenaTeam = pArenaTeam;
	ResetContent();
	if( m_pArenaTeam )
	{
		for( unsigned i = 0; i < m_pArenaTeam->m_vecMember.size(); ++i )
			AddString("");
	}
}
CWndArenaTeam::CWndArenaTeam()
{
	m_pArenaTeam = NULL;
}

CWndArenaTeam::~CWndArenaTeam()
{
	SetTeam(NULL);
}

BOOL CWndArenaTeam::Initialize(CWndBase *pWndParent, DWORD dwStyle) 
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_ARENASTAT,0,0,pWndParent);
}

void CWndArenaTeam::OnInitialUpdate()
{
	bool bSelf = false;

	CWndNeuz::OnInitialUpdate();

	if( !m_pArenaTeam )
	{
		if( (m_pArenaTeam = g_pArenaTeam) != NULL )
			bSelf = true;
	}
	if( !bSelf )
	{
		((CWndButton*)GetDlgItem(WIDC_BUTTON1))->SetVisible(FALSE);
	}
	if( m_pArenaTeam )
	{
		vector<PDVer> vecPData;
		for( unsigned i = 0; i < m_pArenaTeam->m_vecMember.size(); ++i )
		{
			PDVer ver;
			ver.idPlayer = m_pArenaTeam->m_vecMember[i]->idPlayer;
			ver.nVer = 0;
			vecPData.push_back(ver);
		}
		g_DPlay.SendQueryPlayerData(vecPData);
	}
	m_wndListTeam.Create(WBS_VSCROLL | WLBS_NOSEL,CRect(24,124,204,200),this,WIDC_LISTBOX1);
	m_wndListTeam.m_bTile = TRUE;
	m_wndListTeam.m_strTexture = "WndEditTile00.tga";
	m_wndListTeam.SetArenaTeam(m_pArenaTeam);
}

void CWndArenaTeam::OnDraw(C2DRender *p2DRender)
{
	CWndNeuz::OnDraw(p2DRender);
	if( m_pArenaTeam )
	{
		int x, y, xPaint;
		CString strBuff;
		PlayerData *pPlayerData = NULL;
		
		x = 126 + p2DRender->m_pFont->GetTextExtent("00000").cx;
		y = 27;// + (p2DRender->m_pFont->GetTextExtent("0").cy / 2);

		strBuff.Format("%d",m_pArenaTeam->m_nPoints);
		p2DRender->TextOut(xPaint = x - p2DRender->m_pFont->GetTextExtent(strBuff).cx,y,strBuff);

		y += 36;
		strBuff.Format("%d",m_pArenaTeam->m_nMatchesWon);
		p2DRender->TextOut(xPaint = x - p2DRender->m_pFont->GetTextExtent(strBuff).cx,y,strBuff);

		y += 36;
		strBuff.Format("%d",m_pArenaTeam->m_nMatchesLost);
		p2DRender->TextOut(xPaint = x - p2DRender->m_pFont->GetTextExtent(strBuff).cx,y,strBuff);

		/*if( pPlayerData = CPlayerDataCenter::GetInstance()->GetPlayerData(m_pArenaTeam->m_vecMember[0]) )
			RenderPlayer(p2DRender,30,136,pPlayerData);
		if( pPlayerData = CPlayerDataCenter::GetInstance()->GetPlayerData(m_pArenaTeam->m_vecMember[1]) )
			RenderPlayer(p2DRender,30,160,pPlayerData);*/
	}
}

BOOL CWndArenaTeam::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( nID == WIDC_BUTTON1 )
	{
		if( m_pArenaTeam == g_pArenaTeam )
		{
			CWndConfirm *pWndConfirm = new CWndConfirm();
			pWndConfirm->SetText(TID_GAME_ARENA_CONFDELETE);
			pWndConfirm->Initialize(this);
		}
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}

BOOL CWndArenaTeam::OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase)
{
	if( nID == IDYES )
	{
		if( m_pArenaTeam == g_pArenaTeam )
		{
			g_DPlay.SendLeaveArenaTeam();
		}
	}
	return TRUE;
}

void CWndArenaTeam::SetTeam(PARENATEAM pTeam)
{
	if( m_pArenaTeam != g_pArenaTeam )
		SAFE_DELETE(m_pArenaTeam);
	if( g_pArenaTeam == NULL || pTeam != g_pArenaTeam )
		((CWndButton*)GetDlgItem(WIDC_BUTTON1))->SetVisible(FALSE);

	m_pArenaTeam = pTeam;
	m_wndListTeam.SetArenaTeam(m_pArenaTeam);
}

void CWndArenaTeam::RenderPlayer(C2DRender *p2DRender, int x, int y, PlayerData *pPlayerData)
{
	DWORD dwColor = 0xFFFFFFFF;
	if( pPlayerData->data.uLogin <= 0 )
		dwColor = 0xFFD0D0D0;
	p2DRender->TextOut(x,y,pPlayerData->szPlayer,dwColor);
}
void CWndArenaTeam::DeleteArenaTeam()
{
	if( m_pArenaTeam == g_pArenaTeam )
	{
		m_pArenaTeam = NULL;
		m_wndListTeam.SetArenaTeam(NULL);
	}
}
#endif // __PVP_INFO
#endif // __ARENA_SEASON

#ifdef __PVP_INFO
CWndPvpGeneralInfo::CWndPvpGeneralInfo()
{
	m_pMover = NULL;
}

BOOL CWndPvpGeneralInfo::Initialize(CWndBase *pWndParent,DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_GENPVPSTAT,0,0,pWndParent);
}

void CWndPvpGeneralInfo::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
}

void CWndPvpGeneralInfo::OnDraw(C2DRender *p2DRender)
{
	CWndNeuz::OnDraw(p2DRender);
	if( m_pMover )
	{
		int x, y, xPaint;
		float fRatio = 1.0f;
		CString strBuff;
		
		x = 126 + p2DRender->m_pFont->GetTextExtent("00000").cx;
		y = 27;

		strBuff.Format("%d",m_pMover->GetPvpKills());
		p2DRender->TextOut(xPaint = x - p2DRender->m_pFont->GetTextExtent(strBuff).cx,y,strBuff);

		y += 36;
		strBuff.Format("%d",m_pMover->GetPvpDeads());
		p2DRender->TextOut(xPaint = x - p2DRender->m_pFont->GetTextExtent(strBuff).cx,y,strBuff);

		y += 36;
		if( m_pMover->GetPvpDeads() == 0 )
			fRatio = (float)m_pMover->GetPvpKills();
		else
			fRatio = (float)m_pMover->GetPvpKills() / (float)m_pMover->GetPvpDeads();

		strBuff.Format("%0.2f",fRatio);
		p2DRender->TextOut(xPaint = x - p2DRender->m_pFont->GetTextExtent(strBuff).cx,y,strBuff);

#ifdef __ARENA_SEASON
		if( g_pPlayer == m_pMover )
		{
			y += 36;
			strBuff.Format("%s:",prj.GetText(TID_GAME_ARENAPOINT));

			p2DRender->TextOut(20,y,strBuff,D3DCOLOR_ARGB(255,246,204,77));
			p2DRender->TextOut(21,y,strBuff,D3DCOLOR_ARGB(255,246,204,77));

			strBuff.Format("%d",g_pPlayer->GetArenaPoints());
			p2DRender->TextOut(xPaint = x - p2DRender->m_pFont->GetTextExtent(strBuff).cx,y,strBuff);
		}
#endif
	}
}

void CWndPvpGeneralInfo::SetMover(CMover *pMover)
{
	m_pMover = pMover;
}

CWndPvpInfo::CWndPvpInfo()
{
	m_pMover = NULL;
#ifdef __ARENA_SEASON
	m_pArenaTeam = NULL;
#endif
}
BOOL CWndPvpInfo::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_PVPSTAT,0,0,pWndParent);
}
void CWndPvpInfo::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pTabs = (CWndTabCtrl*)GetDlgItem(WIDC_TABCTRL1);
	
	CRect rect = GetClientRect();
	rect.left = 5;
	rect.top = 15;

	m_wndPvpGeneralInfo.Create(WBS_CHILD | WBS_NOFRAME , rect, m_pTabs, APP_GENPVPSTAT);
	m_wndPvpGeneralInfo.AddWndStyle(WBS_NODRAWFRAME);
#ifdef __ARENA_SEASON
	m_wndArenaTeam.Create(WBS_CHILD | WBS_NOFRAME , rect, m_pTabs, APP_ARENASTAT);
	m_wndArenaTeam.AddWndStyle(WBS_NODRAWFRAME);
#endif // __ARENA_SEASON

	WTCITEM tabTabItem;

	tabTabItem.mask = WTCIF_TEXT | WTCIF_PARAM;
	tabTabItem.pszText = prj.GetText(TID_APP_PVP);
	tabTabItem.pWndBase = &m_wndPvpGeneralInfo;
	m_pTabs->InsertItem( 0, &tabTabItem );
	
#ifdef __ARENA_SEASON
	tabTabItem.pszText = prj.GetText(TID_GAME_ARENA);
	tabTabItem.pWndBase = &m_wndArenaTeam;
	m_pTabs->InsertItem( 1, &tabTabItem );
#endif // __ARENA_SEASON
	m_pTabs->SetCurSel( 0 );

	MoveParentCenter();
}

BOOL CWndPvpInfo::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( message == WNM_SELCHANGE && nID == WIDC_TABCTRL1 )
	{
		ResetTitle();
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}

void CWndPvpInfo::SetMover(CMover *pMover)
{
	m_pMover = pMover;
	m_wndPvpGeneralInfo.SetMover(pMover);
	ResetTitle();
}

void CWndPvpInfo::ResetTitle()
{
#ifdef __ARENA_SEASON
	if( m_pTabs->GetCurSel() == 1 )
	{
		if( m_pArenaTeam )
			m_strTitle.Format("%s - %s", GetWndApplet()->strTitle, m_pArenaTeam->m_szName);
		else
			m_strTitle = GetWndApplet()->strTitle;
	}else
#endif
	{
		if( m_pMover )
			m_strTitle.Format("%s - %s", GetWndApplet()->strTitle, m_pMover->GetName());
		else
			m_strTitle = GetWndApplet()->strTitle;
	}
}

#ifdef __ARENA_SEASON
void CWndPvpInfo::SetArenaTeam(PARENATEAM pTeam)
{
	m_pArenaTeam = pTeam;
	m_wndArenaTeam.SetTeam(pTeam);
	ResetTitle();
}
void CWndPvpInfo::DeleteArenaTeam()
{
	m_wndArenaTeam.DeleteArenaTeam();
	if( m_pArenaTeam == g_pArenaTeam )
		m_pArenaTeam = NULL;
	ResetTitle();
}
#endif // __ARENA_SEASON
#endif // __PVP_INFO