#include "stdafx.h"
#include "dpcoreclient.h"
#include "dpdatabaseclient.h"
#include "dpsrvr.h"
#include "user.h"
#include "Project.h"
#include <windows.h>
#include <stdio.h>
#include <wininet.h>
extern	CUserMng			g_UserMng;
extern CDPDatabaseClient g_dpDBClient;
#ifdef __MADRIGAL_GIFT_POINT	
// Generates random number between min and max, inclusive.
int randombtwxy(unsigned long minn, unsigned long maxx)
{
    unsigned long range, result, cutoff;
 
    if (minn >= maxx)
        return minn; // only one outcome possible, or invalid parameters
	//Fix random > RAND_MAX returning avg
	if(minn > RAND_MAX || maxx > RAND_MAX)
		return (minn+maxx)/2;
    range = maxx-minn+1;
    cutoff = (RAND_MAX / range) * range;
 
    // Rejection method, to be statistically unbiased.
    do 
	{
        result = rand();
    } while (result >= cutoff);
 
    return result % range + minn;
}
//Start Manager
BOOL CProject::LoadMadrigalGift() //
{
	CScript s;
	if( s.Load("MadrigalGiftItem.csv") == FALSE )
		return FALSE;
	DWORD dwNum = s.GetNumber();
	m_vecGift.clear();
	while( s.tok != FINISHED )
	{	
		GIFTPROP *prop = new GIFTPROP(); 
		s.GetToken();
		s.GetToken();
		if( s.Token == "MASTER" )
			prop->dwJobType = JTYPE_MASTER;
		else if( s.Token == "HERO" )
			prop->dwJobType = JTYPE_HERO;
		else if( s.Token == "LEGEND_HERO" )
			prop->dwJobType = JTYPE_LEGEND_HERO;
		s.GetToken();
		prop->nLevelMin = s.GetNumber();s.GetToken();
		prop->nLevelMax = s.GetNumber();s.GetToken();
		prop->dwItemId = s.GetNumber();s.GetToken();
		prop->dwProb = s.GetNumber();s.GetToken();
		prop->dwItemCountMin = s.GetNumber();s.GetToken();
		prop->dwItemCountMax = s.GetNumber();
		m_vecGift.push_back(prop);
		dwNum = s.GetNumber();
	}
	s.Free();
	if( s.Load("MadrigalGiftPoint.txt") == FALSE )
		return FALSE;
	DWORD dw = s.GetNumber();
	m_dwMadrigalGiftLoginPerMin = s.GetNumber();
	s.Free();
	if( s.Load("MadrigalGiftSet.txt") == FALSE )
		return FALSE;
	DWORD dwGrade = s.GetNumber();
	while( s.tok != FINISHED )
	{
		if( dwGrade > MAX_RANK_GIFT || dwGrade < 0 )
		{
			Error( "MadrigalGiftSet.txt dwGrade not valid");
			return FALSE;
		}
		m_rgMadrigalGiftExp[dwGrade].dwGradePointMin = s.GetNumber();
		m_rgMadrigalGiftExp[dwGrade].dwGradePointMax = s.GetNumber();
		m_rgMadrigalGiftExp[dwGrade].dwMadrigalAddLevel = s.GetNumber();
		dwGrade = s.GetNumber();
	}
	s.Free();
	return TRUE;
}

bool CProject::PayMadrigalGift(CUser *pUser)
{
	int nRank;
	if( (nRank = pUser->GetMadrigalGiftRank()) == 0 )
		return false;
	ASSERT(nRank > 3);
	GIFTEXP *pAdd = &m_rgMadrigalGiftExp[nRank];
	int nLevel = pAdd->dwMadrigalAddLevel + pUser->GetLevel();
	DWORD dwJType = JTYPE_BASE;
	BOOL bSuccess = FALSE;
	if( pUser->IsMaster() )
		dwJType = JTYPE_MASTER;
	else if( pUser->IsHero() )
		dwJType = JTYPE_HERO;
	else if( pUser->IsLegendHero() )
		dwJType = JTYPE_LEGEND_HERO;
	for(unsigned i = 0; i < m_vecGift.size(); ++i)
	{
		if( m_vecGift[i]->dwJobType == dwJType )
		{
			if( nLevel <= m_vecGift[i]->nLevelMax && nLevel >= m_vecGift[i]->nLevelMin )
			{
				if( xRandom(10000) <= m_vecGift[i]->dwProb )
				{
					DWORD dwCount = xRandom(m_vecGift[i]->dwItemCountMin, m_vecGift[i]->dwItemCountMax);
					if( m_vecGift[i]->dwItemId == II_GOLD_SEED1 )
					{
						if( (UINT)(pUser->GetGold() + dwCount) < INT_MAX )
						{
							if(pUser->AddGold(dwCount))
							{
								char szGold[12];
								sprintf(szGold, "%d", dwCount);
								pUser->AddDefinedText(TID_MMI_MADRIGALGIFT_TEXT11, szGold);
								return true;
							}
						}
					}else{
						CItemElem itemElem;
						itemElem.m_nItemNum = (int)dwCount;
						itemElem.m_dwItemId = m_vecGift[i]->dwItemId;
						if( pUser->CreateItem(&itemElem) )
							return true;
					}
					pUser->AddDefinedText(TID_MMI_MADRIGALGIFT_TEXT10);
					return false;
				}
				return true;
			}
		}
	}
	return false;
}

DWORD CProject::AddMadrigalGiftExp(CUser *pUser, DWORD dwExp)
{
	int nRank = pUser->GetMadrigalGiftRank();
	int nNewRank = nRank;
	DWORD dwEntireExp = pUser->GetMadrigalGiftExp() + dwExp;
	while( dwEntireExp > m_rgMadrigalGiftExp[nNewRank].dwGradePointMax )
	{
		if( nNewRank == MAX_RANK_GIFT)
			dwEntireExp = m_rgMadrigalGiftExp[nNewRank].dwGradePointMax;
		else
			nNewRank++;
	}
	if( nNewRank != nRank )
		pUser->SetMadrigalGiftRank(nNewRank);
	return dwEntireExp;
}

void CProject::SerializeExp(CAr &ar)
{
	for(int i = 0; i < MAX_RANK_GIFT + 1; ++i)
	{
		ar << m_rgMadrigalGiftExp[i].dwGradePointMin << m_rgMadrigalGiftExp[i].dwGradePointMax;
	}
}

void CProject::ComputeMadrigalGift(CUser *pUser)
{
	((CMover*)pUser)->AddMadrigalGiftExp(m_dwMadrigalGiftLoginPerMin);
}

void CDPSrvr::OnMadrigalGiftByAPP( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
		if( prj.PayMadrigalGift(pUser) )
			pUser->ResetMadrigalGift();
}
#endif//__MADRIGAL_GIFT_POINT