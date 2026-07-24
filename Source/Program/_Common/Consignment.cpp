#include "stdafx.h"

#ifdef __CONSIGNMENT
#ifdef __WORLDSERVER
#ifdef __CONSIGNMENT_CURRENCY
#include "defineItem.h"
#endif
#include "..\_aiinterface\AIPet.h"
#include "user.h"
#include "usermacro.h"
#include "DPDatabaseClient.h"
#include "Consignment.h"
extern CDPDatabaseClient g_dpDBClient;
#include "DPCoreClient.h"
extern CDPCoreClient g_DPCoreClient;
#endif



CConsignmentItem::CConsignmentItem()
{
	m_idPlayer = 0;
#ifdef __WORLDSERVER
	m_chState = 'O';
#endif
	m_dwSEQ = NULL_ID;
	m_dwItemId = NULL_ID;
	m_byFlag = 0x0;
	m_nOption = 0;
	m_nResistOpt = 0;
	m_byResist = 0x0;
	m_iRandomOpt = 0;
	m_tmEnd = 0;
	m_nPrice = 0;
	m_piercing.Clear();
	m_nCount = 0;
	m_pPet = NULL;
	m_bTransformVisPet = FALSE;
	m_bCharged = FALSE;
#ifdef __MODEL_CHANGE
	m_dwLook = NULL_ID;
#endif
#ifdef __WEAPON_LEVELING
	m_dwWeaponExp = 0;
	m_nWeaponLevel = 0;
#endif
#ifdef __OLD_NEW_GLOW_V2
	m_bGlowNew = FALSE;
#endif//__SWITCH_GLOW_OLDNEW
#ifdef __CONSIGNMENT_CURRENCY
	m_chCurrency = 'N';
#endif
}
CConsignmentItem::~CConsignmentItem()
{
	m_piercing.Clear();
	SAFE_DELETE(m_pPet);
}

#ifdef __WORLDSERVER
CConsignmentItem::CConsignmentItem(CItemElem *ie)
{
	m_dwItemId = ie->m_dwItemId;
	m_byFlag = ie->m_byFlag;
	m_nOption = ie->GetAbilityOption();
	m_nResistOpt = ie->GetResistAbilityOption();
	m_byResist = ie->m_bItemResist;
	m_iRandomOpt = ie->GetRandomOptItemId();
	m_piercing = ie->GetPiercing();
	if( ie->m_pPet )
	{
		m_pPet = new CPet();
		memcpy(m_pPet,ie->m_pPet,sizeof(CPet));
	}else
		m_pPet = NULL;
	m_bTransformVisPet = ie->m_bTranformVisPet;
	m_bCharged = ie->m_bCharged;
#ifdef __MODEL_CHANGE
	m_dwLook = ie->m_dwnewID;
#endif
#ifdef __WEAPON_LEVELING
	m_dwWeaponExp = ie->m_nWeaponExp;
	m_nWeaponLevel = ie->m_nWeaponLevel;
#endif
#ifdef __OLD_NEW_GLOW_V2
	m_bGlowNew = ie->m_nNewGlow;
#endif // __SWITCH_GLOW_OLDNEW
}

void CConsignmentItem::SetState(char ch)
{
	m_chState = ch;
}
#endif // __WORLDSERVER

void CConsignmentItem::Serialize( CAr &ar )
{
	m_piercing.Serialize(ar);
	if( ar.IsStoring() )
	{
		ar << m_dwSEQ;
		ar << m_idPlayer;
		ar << m_dwItemId;
		ar << m_byFlag;
		ar << m_nOption;
		ar << m_nResistOpt;
		ar << m_byResist;
		ar << m_iRandomOpt;
		
		CTimeSpan tsEnd = m_tmEnd - CTime::GetCurrentTime();
		ar << tsEnd.GetTotalSeconds();

		ar << m_nPrice;
		ar << m_nCount;
		ar << m_bTransformVisPet;
		ar << m_bCharged;
#ifdef __MODEL_CHANGE
		ar << m_dwLook;
#endif
#ifdef __WEAPON_LEVELING
		ar << m_dwWeaponExp;
		ar << m_nWeaponLevel;
#endif
		if( m_pPet )
		{
			ar << (BOOL)TRUE;
			m_pPet->Serialize(ar);
		}else
			ar << (BOOL)FALSE;
#ifdef __OLD_NEW_GLOW_V2
		ar << m_bGlowNew;
#endif
#ifdef __CONSIGNMENT_CURRENCY
		ar << m_chCurrency;
#endif
	}else{ //loading
		ar >> m_dwSEQ;
		ar >> m_idPlayer;
		ar >> m_dwItemId;
		ar >> m_byFlag;
		ar >> m_nOption;
		ar >> m_nResistOpt;
		ar >> m_byResist;
		ar >> m_iRandomOpt;

		__time64_t tEnd;
		ar >> tEnd;

		CTimeSpan tsEnd(tEnd);
		m_tmEnd = CTime::GetCurrentTime();
		m_tmEnd += tsEnd;

		ar >> m_nPrice;
		ar >> m_nCount;
		ar >> m_bTransformVisPet;
		ar >> m_bCharged;
#ifdef __MODEL_CHANGE
		ar >> m_dwLook;
#endif
#ifdef __WEAPON_LEVELING
		ar >> m_dwWeaponExp;
		ar >> m_nWeaponLevel;
#endif
		BOOL bPet;
		ar >> bPet;
		SAFE_DELETE(m_pPet);
		if( bPet )
		{
			m_pPet = new CPet();
			m_pPet->Serialize(ar);
		}
#ifdef __OLD_NEW_GLOW_V2
		ar >> m_bGlowNew;
#endif
#ifdef __CONSIGNMENT_CURRENCY
		ar >> m_chCurrency;
#endif
	}
}

#ifdef __WORLDSERVER
CConsignmentMng::CConsignmentMng()
{
	m_mapItems.clear();
	m_vecVendibleWorlds.clear();
	tmQuery = clock();
	Open(false);
}
CConsignmentMng::~CConsignmentMng()
{
	//Save();
	CleanUp();
	m_vecVendibleWorlds.clear();
}
void CConsignmentMng::CleanUp()
{
	if( m_mapItems.empty() )
		return;
	for( map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it)
	{
		SAFE_DELETE(it->second);
	}
	m_mapItems.clear();
}
bool CConsignmentMng::Load()
{
	CScanner s;
	if( !s.Load("ConsignmentMarket\\ConsignmentMarket.ini") )
		return false;
	s.GetToken();
	while( s.tok != FINISHED )
	{
		if( s.Token == "SALE_HOUR" )
		{
			s.GetToken(); // =
			m_nSaleHour = s.GetNumber();
		}else if( s.Token == "TAX_RATE" )
		{
			s.GetToken();
			m_nTaxRate = s.GetNumber();
		}else if( s.Token == "QUERY_INTERVAL_TICK" )
		{
			s.GetToken();
			m_nQueryIntervalTick = s.GetNumber();
		}
		s.GetToken();
	}
	s.Free();
	if( !s.Load("ConsignmentMarket\\VendibleWorldList.txt") )
		return false;
	s.GetToken();
	while(s.tok != FINISHED)
	{
		DWORD dwWorld = s.GetNumber();
		m_vecVendibleWorlds.push_back(dwWorld);
	}
	s.Free();
	g_dpDBClient.SendConsignmentLoad();
	return true;
}

void CConsignmentMng::Process()
{
	if(!m_bOpened)
		return;
	if( tmQuery <= clock() )
	{
		if( m_mapItems.empty() )
			return;
		CTime now = CTime::GetCurrentTime();
		//Error("Processing items");
		for( map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
		{
			CConsignmentItem *pItem = it->second;
			if( pItem->GetState() == 'O'
#ifdef __MERCHANT_AGREEMENT
				|| pItem->GetState() == 'L'
#endif
				)
			{
				if( pItem->GetEndTime() <= now )
				{
					RemoveItem(pItem);
				}
			}
		}
		tmQuery = clock() + m_nQueryIntervalTick;
	}
}

bool CConsignmentMng::Search(CUser *pRequest, ConsignmentSearch &srch)
{
	CAr ar;
	ar << NULL_ID << SNAPSHOTTYPE_CONSIGNMENT << CONS_SEARCH;
	if( m_mapItems.empty() )
	{
		ar << (int)0;
		ar << (char)0;
		GETBLOCK(ar, lpBuf, nBufSize);
		pRequest->AddBlock(lpBuf,nBufSize);
		return true;
	}
	char cCount = 0;
	int nCount = 0;
	u_long uOffsetEntCount = ar.GetOffset();
	ar << (int)0;
	u_long uOffsetPgCount = ar.GetOffset();
	ar << (char)0;
	for( map<DWORD, CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
	{
		CConsignmentItem *pItem = it->second;
		if( pItem->GetState() != 'O' )
			continue;
		if( pItem->GetVendor() == pRequest->m_idPlayer )
			continue;
		ItemProp *pProp = prj.GetItemProp(pItem->GetItemId());
		if( !pProp )
			continue;
		if( !srch.bBaruna && pProp->IsBaruna() )
			continue;
		if( !srch.bNormal && pProp->dwReferStat1 == WEAPON_GENERAL )
			continue;
		if( !srch.bUltimate && pProp->IsUltimate() )
			continue;
		if( !srch.bUnique && pProp->dwReferStat1 == WEAPON_UNIQUE )
			continue;
		DWORD dwLevel = (pProp->dwLimitLevel1 == NULL_ID ? 1 : pProp->dwLimitLevel1);
		if( (DWORD)srch.nLvMin > dwLevel || (DWORD)srch.nLvMax < dwLevel )
			continue;
		if( pProp->dwItemKind1 == IK1_WEAPON || pProp->dwItemKind1 == IK1_ARMOR )
			if( srch.nAbilityMax < pItem->GetOption() || srch.nAbilityMin > pItem->GetOption() )
				continue;
		if( strlen(srch.szName) > 0 )
		{
			if( srch.bSearchSensitive )
			{
				if( strcmp(pProp->szName, srch.szName) != 0 )
					continue;
			}else
			{
				if( !strstr(pProp->szName, srch.szName) )
					continue;
			}
		}
		if( srch.dwFilter != NULL_ID )
		{
			/*if( srch.bType1 )
			{
				if( srch.dwFilter != pProp->dwItemKind1 )
					continue;
			}else
			{
				if( pProp->dwItemKind3 != srch.dwFilter )
					continue;
			}*/
			if( srch.bType1 )
			{
				if( pProp->dwMainCategory != srch.dwFilter )
					continue;
			}else
			{
				if( pProp->dwSubCategory != srch.dwFilter )
					continue;
			}
		}
		nCount++;
		if( (UINT)nCount > srch.nPage * 10 && (UINT)nCount <= (srch.nPage * 10 + 10) )
		{
			pItem->Serialize(ar);
			cCount++;
		}
	}
	GETBLOCK(ar, lpBuf, nBufSize);
	*(int*)(lpBuf + uOffsetEntCount) = nCount;
	*(char*)(lpBuf + uOffsetPgCount) = cCount;
	pRequest->AddBlock(lpBuf,nBufSize);
	return true;
}

CConsignmentItem *CConsignmentMng::GetItem( DWORD dwSEQ )
{
	map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.find(dwSEQ);
	if( it == m_mapItems.end() )
		return NULL;
	return it->second;
}

bool CConsignmentMng::RemoveItem(CUser *pVendor, DWORD dwSEQ)
{
	CConsignmentItem *pItem = GetItem(dwSEQ);
	if(!pItem)
		return false;
	if(pItem->GetVendor() != pVendor->m_idPlayer)
		return false;
	return RemoveItem(pItem);
}

bool CConsignmentMng::RemoveItem(CConsignmentItem *pItem, bool bSend)
{
	if( bSend )
	{
		if( pItem->GetState() != 'O' )
			return false;
		CItemElem Item(pItem);
		g_dpDBClient.SendQueryPostMail( pItem->GetVendor(), 0, Item, 0, "", "" );
	}
	pItem->SetState('R');
	g_DPCoreClient.SendConsignmentRemoveItem(pItem->GetSEQ());
	SaveItem(pItem->GetSEQ());
	return true;
}

void CConsignmentMng::RemoveItemCore(DWORD dwSEQ)
{
	CConsignmentItem * pItem = GetItem(dwSEQ);
	if( pItem )
		pItem->SetState('R');
}

void CConsignmentMng::RemoveAllItem(u_long idPlayer)
{
	for( map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
	{
		if( it->second->GetVendor() == idPlayer )
		{
			if( it->second->GetState() != 'R' )
			{
				RemoveItem(it->second, false);
			}
		}
	}
}

bool CConsignmentMng::BuyItem(CUser *pBuyer, DWORD dwSEQ, DWORD *pItemId)
{
	CConsignmentItem *pItem = GetItem(dwSEQ);
	if(!pItem)
		return false;
	if(pItem->GetState() != 'O')
		return false;
	if(pItem->GetVendor() == pBuyer->m_idPlayer)
		return false;
#ifdef __CONSIGNMENT_CURRENCY
	DWORD dwCost = pItem->GetPrice() * pItem->GetCount();
	switch( pItem->GetCurrency() )
	{
	case 'N':
		{
			if( (UINT)pBuyer->GetGold() < dwCost )
				return false;
			pBuyer->AddGold(-((int)(dwCost)));
		}
		break;
	case 'P':
		{
			if( (DWORD)pBuyer->m_Inventory.GetAtItemNum( II_SYS_SYS_SCR_PERIN ) < dwCost )
				return false;
			if( dwCost > 0x7fff )
			{
				for( ; dwCost > 0x7fff; )
				{
					pBuyer->RemoveItemA( II_SYS_SYS_SCR_PERIN, 0x7fff );
					dwCost -= 0x7fff;
				}
			}
			pBuyer->RemoveItemA( II_SYS_SYS_SCR_PERIN, (short)dwCost );
		}
		break;
	case 'C':
		{
			if( (DWORD)pBuyer->m_Inventory.GetAtItemNum( II_CHIP_FARM ) < dwCost )
				return false;
			if( dwCost > 0x7fff )
			{
				for( ; dwCost > 0x7fff; )
				{
					pBuyer->RemoveItemA( II_CHIP_FARM, 0x7fff );
					dwCost -= 0x7fff;
				}
			}
			pBuyer->RemoveItemA( II_CHIP_FARM, (short)dwCost );
		}
		break;
	default:
		{
			Error("Illegal buy type. SEQ %d BuyType %c", pItem->GetSEQ(), pItem->GetCurrency());
			return false;
		}
	}
#else
	if((UINT)pBuyer->GetGold() < (UINT)(pItem->GetPrice() * pItem->GetCount()) )
		return false;
	pBuyer->AddGold(-((int)(pItem->GetPrice()*pItem->GetCount())));
#endif
	CItemElem Item(pItem);
	*pItemId = Item.m_dwItemId;
	g_dpDBClient.SendQueryPostMail(pBuyer->m_idPlayer, 0, Item, 0, "", "");
	pItem->SetState('B');
	SaveItem(dwSEQ);
	return true;
}

bool CConsignmentMng::Remove(CConsignmentItem *pItem)
{
	if( !pItem )
		return false;
	pItem->SetState('R');
	return true;
}
bool CConsignmentMng::Remove(DWORD dwSEQ)
{
	map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.find(dwSEQ);
	if( it == m_mapItems.end() )
		return false;
	if( it->second )
		SAFE_DELETE(it->second);
	m_mapItems.erase(it);
	return true;
}
#ifdef __CONSIGNMENT_CURRENCY
bool CConsignmentMng::AddItem(DWORD dwItemId, UINT nPrice, int nCount, CUser *pVendor, char chCurrency)
#else
bool CConsignmentMng::AddItem(DWORD dwItemId, UINT nPrice, int nCount, CUser *pVendor)
#endif
{
	CItemElem *pItemElem = pVendor->m_Inventory.GetAtId(dwItemId);
	if( !IsUsableItem(pItemElem) )
		return false;
	if( nCount < 0 || nCount > pItemElem->m_nItemNum )
		return false;
	if( nPrice < 0 )
		return false;
#ifdef __CONSIGNMENT_CURRENCY
	if( chCurrency != 'N' && chCurrency != 'P' && chCurrency != 'C' )
		return false;
#endif
	__int64 nEntirePrice = nPrice * nCount;
#ifdef __CONSIGNMENT_CURRENCY
	if( chCurrency == 'N' )
	{
		if( nEntirePrice > INT_MAX )
			return false;
	}
	else
	{
		if( nEntirePrice > 9999 )
			return false;
	}
#else
	if( nEntirePrice > INT_MAX )
		return false;
#endif
	if( pItemElem->IsBinds() )
		return false;
	if( pVendor->HasActivatedEatPet() )
	{
		CMover *pEatPet = prj.GetMover(pVendor->GetEatPetId());
		if( pEatPet )
		{
			if( static_cast<CAIPet*>( pEatPet->m_pAIInterface )->GetPetItemId() == pItemElem->m_dwObjId )
				return false;
		}
	}
	if( pVendor->HasActivatedSystemPet() )
	{
		if( pVendor->GetPetId() == pItemElem->m_dwObjId )
			return false;
	}
	char cCount = 0;
	for( map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
	{
		if( it->second->GetState() == 'O' )
		{
			if( it->second->GetVendor() == pVendor->m_idPlayer )
			{
				cCount++;
			}
		}
	}
#ifdef __MERCHANT_AGREEMENT
	if( pVendor->HasBuffByIk3(IK3_TRADEREGISTERITEM) )
	{
		if( cCount >= MAX_SALES_MA )
			return false;
	}
	else
#elif defined __VIP
	if( pVendor->IsVIP() )
	{
		if( cCount >= MAX_SALES_VIP )
			return false;
	}
	else
#endif
	{
		if( cCount >= MAX_SALES )
			return false;
	}
	CConsignmentItem Item(pItemElem);
	Item.SetPrice(nPrice);
	Item.SetCount(nCount);
	Item.SetVendor(pVendor->m_idPlayer);
#ifdef __CONSIGNMENT_CURRENCY
	Item.SetCurrency(chCurrency);
#endif
	CTime tmEnd = CTime::GetCurrentTime();
	tmEnd += CTimeSpan(0, m_nSaleHour, 0, 0);
	Item.SetEndTime(tmEnd);
	pVendor->RemoveItem((BYTE)dwItemId,nCount);
	g_dpDBClient.SendConsignmentAddItem(Item);
//save
	if( pVendor->GetWorld() )
	    g_dpDBClient.SavePlayer(pVendor,pVendor->GetWorld()->GetID(),pVendor->GetPos(),pVendor->GetLayer());
//
	return true;
}
bool CConsignmentMng::AddItem(CConsignmentItem *pItem)
{
	map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.find(pItem->GetSEQ()); 
	if( it != m_mapItems.end() )
	{
		if( it->second->GetState() != 'R' )
		{
			SAFE_DELETE(pItem);
			return false;
		}
		m_mapItems.erase(it);
	}
	pItem->SetState('O');
	m_mapItems.insert(make_pair( (DWORD)pItem->GetSEQ(),(CConsignmentItem*)pItem));
	g_DPCoreClient.SendConsignmentAddItem(pItem->GetSEQ());
	return true;
}

bool CConsignmentMng::AddItemCore(CConsignmentItem *pItem)
{
	map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.find(pItem->GetSEQ()); 
	if( it != m_mapItems.end() )
	{
		if( it->second->GetState() != 'R' )
		{
			SAFE_DELETE(pItem);
			return false;
		}
		m_mapItems.erase(it);
	}
	pItem->SetState('O');
	m_mapItems.insert(make_pair(pItem->GetSEQ(),pItem));
	return true;
}

bool CConsignmentMng::PayMoney(CUser *pVendor, DWORD dwSEQ)
{
	if( dwSEQ != NULL_ID ) //just 1 item
		return PayMoneyItem(pVendor,dwSEQ);
	else
		for(map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it)
			if( it->second->GetState() == 'B' )
				if( it->second->GetVendor() == pVendor->m_idPlayer )
					PayMoneyItem(pVendor,it->first);
	return true;
}
bool CConsignmentMng::PayMoneyItem(CUser *pVendor, DWORD dwSEQ)
{
	CConsignmentItem *pItem = GetItem(dwSEQ);
	if(!pItem)
		return false;
	if( pItem->GetVendor() != pVendor->m_idPlayer )
		return false;
	if(pItem->GetState() != 'B')
		return false;
	g_DPCoreClient.SendConsignmentRemoveItem(dwSEQ);
#ifdef __CONSIGNMENT_CURRENCY
	if( pItem->GetCurrency() == 'N' )
	{
		DWORD dwPenya = pItem->GetPrice() * pItem->GetCount();
#ifdef __CONSIGNMENT_TAXES
#ifdef __VIP
		if( !pVendor->IsVIP() )
#endif
		{
			float fTaxes = 1.0f - ((float)m_nTaxRate / 10000.0f);
			dwPenya *= fTaxes;
		}
#endif
		g_dpDBClient.SendQueryPostMail(pVendor->m_idPlayer, 0, CItemElem(), dwPenya, "", "");
	}
	else
	{
		DWORD dwItemId = (pItem->GetCurrency() == 'P' ? II_SYS_SYS_SCR_PERIN : II_CHIP_FARM);
		ItemProp *pProp = prj.GetItemProp(dwItemId);
		if( !pProp )
			return false;
		DWORD dwEntireCount = pItem->GetPrice() * pItem->GetCount();
#ifdef __CONSIGNMENT_TAXES
#ifdef __VIP
		if( !pVendor->IsVIP() )
#endif
		{
			float fTaxes = 1.0f - ((float)m_nTaxRate / 10000.0f);
			dwEntireCount *= fTaxes;
		}
#endif
		while( dwEntireCount > pProp->dwPackMax )
		{
			CItemElem Item;
			Item.m_dwItemId = dwItemId;
			Item.m_nItemNum = (short)pProp->dwPackMax;
			g_dpDBClient.SendQueryPostMail(pVendor->m_idPlayer, 0, Item, 0, "", "");
			dwEntireCount -= pProp->dwPackMax;
		}
		CItemElem Item;
		Item.m_dwItemId = dwItemId;
		Item.m_nItemNum = (short)dwEntireCount;
		g_dpDBClient.SendQueryPostMail(pVendor->m_idPlayer, 0, Item, 0, "", "");
	}
#else
	DWORD dwPenya = pItem->GetPrice() * pItem->GetCount();
#ifdef __CONSIGNMENT_TAXES
#ifdef __VIP
	if( !pVendor->IsVIP() )
#endif
	{
		float fTaxes = 1.0f - ((float)m_nTaxRate / 10000.0f);
		dwPenya *= fTaxes;
	}
#endif
	g_dpDBClient.SendQueryPostMail(pVendor->m_idPlayer, 0, CItemElem(),dwPenya , "", "");
#endif
	pItem->SetState('R');
	SaveItem(dwSEQ);
	return true;
}
bool CConsignmentMng::GetRegisteredItems(CUser *pVendor)
{
	CAr ar;
	ar << NULL_ID << SNAPSHOTTYPE_CONSIGNMENT;
	ar << CONS_REGISTERED;
#ifdef __CONSIGNMENT_TAXES
	ar << (1.0f - (float)m_nTaxRate / 10000.0f);
#endif
	char cCount = 0;
	u_long uOffset = ar.GetOffset();
	ar << (char)0;
	for( map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
	{
		if( it->second->GetVendor() == pVendor->m_idPlayer )
		{
			if( it->second->GetState() == 'O' )
			{
				it->second->Serialize(ar);
				cCount++;
			}
		}
	}
	int nBufSize;
	LPBYTE lpBuf = ar.GetBuffer(&nBufSize);
	*(char*)(lpBuf + uOffset) = cCount;
	pVendor->AddBlock(lpBuf,nBufSize);
	return true;
}
bool CConsignmentMng::GetSoldItems(CUser *pVendor)
{
	char cCount = 0;
	CAr ar;
	ar << NULL_ID << SNAPSHOTTYPE_CONSIGNMENT << CONS_SOLD;
#ifdef __CONSIGNMENT_TAXES
	ar << (1.0f - (float)m_nTaxRate / 10000.0f);
#endif
	u_long uOffset = ar.GetOffset();
	ar << (char)0;
	for( map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
	{
		if( it->second->GetVendor() == pVendor->m_idPlayer )
		{
			if( it->second->GetState() == 'B' )
			{
				it->second->Serialize(ar);
				cCount++;
			}
		}
	}
	int nBufSize;
	LPBYTE lpBuf = ar.GetBuffer(&nBufSize);
	*(char*)(lpBuf + uOffset) = cCount;
	pVendor->AddBlock(lpBuf,nBufSize);
	return true;
}

#ifdef __MERCHANT_AGREEMENT
void CConsignmentMng::Lock(u_long idPlayer)
{
	char cCount = 0;
	for( map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
	{
		if( it->second->GetVendor() == idPlayer )
		{
			if( it->second->GetState() == 'O' )
			{
				if( cCount++ > MAX_SALES )
				{
					g_DPCoreClient.SendConsignmentLockItem(it->first,TRUE);
					it->second->SetState('L');
					SaveItem(it->first);
				}
			}
		}
	}
}

void CConsignmentMng::UnLock(u_long idPlayer)
{
	for( map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
	{
		if( it->second->GetVendor() == idPlayer )
		{
			if( it->second->GetState() == 'L' )
			{
				g_DPCoreClient.SendConsignmentLockItem(it->first,FALSE);
				it->second->SetState('O');
				SaveItem(it->first);
			}
		}
	}
}

void CConsignmentMng::LockItem(DWORD dwSEQ, BOOL bLock)
{
	CConsignmentItem *pItem = GetItem(dwSEQ);
	if( pItem )
	{
		if( bLock )
			pItem->SetState('L');
		else
			pItem->SetState('O');
	}
}
#endif

void CConsignmentMng::Serialize(CAr &ar)
{
	if( ar.IsStoring() )
	{
		if( m_mapItems.empty() )
		{
			ar << (int)0;
			return;
		}
		ar << m_mapItems.size();
		for( map<DWORD,CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
		{
			ar << it->first;
			it->second->Serialize(ar);
		}
	}else{
		CleanUp();
		int nSize;
		char chState;
		ar >> nSize;
		CConsignmentItem *pItem = NULL;
		for( int i = 0; i < nSize; ++i )
		{
			pItem = new CConsignmentItem();
			ar >> chState;
			pItem->Serialize(ar);
			pItem->SetState(chState);
			m_mapItems.insert(make_pair( (DWORD)pItem->GetSEQ(),(CConsignmentItem*)pItem));
		}
	}
}
void CConsignmentMng::Save()
{
	if( m_mapItems.empty() )
		return;
	BEFORESENDDUAL(ar, PACKETTYPE_CONSIGNMENT_SAVE, DPID_UNKNOWN, DPID_UNKNOWN);
	ar << m_mapItems.size();
	for( map<DWORD, CConsignmentItem*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it)
	{
		ar << it->first;
		ar << it->second->GetState();
	}
	SEND(ar, &g_dpDBClient,DPID_SERVERPLAYER);
}
void CConsignmentMng::SaveItem(DWORD dwSEQ)
{
	CConsignmentItem *pItem = GetItem(dwSEQ);
	if( !pItem )
		return;
	BEFORESENDDUAL(ar, PACKETTYPE_CONSIGNMENT_SAVE, DPID_UNKNOWN, DPID_UNKNOWN);
	ar << (UINT)1;
	ar << dwSEQ;
	ar << pItem->GetState();
	SEND(ar, &g_dpDBClient,DPID_SERVERPLAYER);
}
bool CConsignmentMng::IsVendibleWorld(DWORD dwWorld)
{
	for( UINT i = 0; i < m_vecVendibleWorlds.size(); ++i )
		if( m_vecVendibleWorlds[i] == dwWorld )
			return true;
	return false;
}
#endif // __WORLDSERVER
#endif //__CONSIGNMENT