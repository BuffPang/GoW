#include "StdAfx.h"
#include "Auction.h"

#ifdef __WORLDSERVER
#include "playerdata.h"
#include "dpdatabaseclient.h"
#include "user.h"
#include "dpsrvr.h"
#include "definetext.h"
#include "defineobj.h"

extern CDPSrvr g_DPSrvr;
extern	CDPDatabaseClient	g_dpDBClient;
extern	CUserMng			g_UserMng;
extern	BOOL CanAdd( DWORD dwGold, int nPlus );
#endif // __WORLDSERVER

#ifdef __CLIENT
#include "resdata.h"
#include "WndAuction.h"
#endif // __CLIENT

#ifdef __CONSIGNMENT_OLD

/*
* Prices as unsigned when can be used as negative
* Check overflows if(x < 0) return; (if NOT unsigned) and if(x > INT_MAX) return; 
* Don't use a lot mail query, it may slow database a lot since it uses lot of query
*/

void CAuctionManager::Init()
{
	Load();
}

// To Client
void CAuctionManager::Serialize( CAr & ar, CUser* pUser, map<DWORD,AUCTIONPROP> maptmp )
{
	if( ar.IsStoring() )
	{
		ar << maptmp.size();
		vector<AUCTIONPROP>::iterator it;
		for( map<DWORD,AUCTIONPROP>::iterator it = maptmp.begin(); it != maptmp.end(); ++it )
		{
			CTimeSpan tEnd = it->second.nEnd-CTime::GetCurrentTime();


			ar << it->first << it->second.idPlayer << it->second.nPriceCash << it->second.nPricePerin << it->second.nPrice << it->second.bDirectBuy;


			ar << tEnd.GetTotalSeconds();
			ar << it->second.bBuyable << it->second.bExtend << it->second.idOffer;

			pUser->IsFollowingAuction( it->first ) ? ar << TRUE : ar << FALSE; // bFollow


			if( CPlayerDataCenter::GetInstance()->GetPlayerString( it->second.idPlayer ) )
				ar.WriteString( CPlayerDataCenter::GetInstance()->GetPlayerString( it->second.idPlayer ) );
			else
				ar.WriteString( "" );

			if( it->second.szdescription )
				ar.WriteString( it->second.szdescription );

			it->second.pItem->Serialize( ar );

		}
	}
}

CAuctionManager *CAuctionManager::GetInstance()
{
	static CAuctionManager instance;
	return &instance;
}

BOOL CAuctionManager::Process()
{

	if( dwSaveTick < GetTickCount() )
	{
		dwSaveTick = GetTickCount()+MIN(3);
		Save();
	}

	vector<DWORD> vDelete;

	for( map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
	{
		if( it->second.nEnd < CTime::GetCurrentTime() )//Check Time End
		{
			PlayerData* data = CPlayerDataCenter::GetInstance()->GetPlayerData( it->second.idOffer );
			if( data )
			{

					CItemElem pSend;
					pSend = *it->second.pItem;
					pSend.m_bCharged = FALSE;
					CUser* pUsertmp = (CUser*)prj.GetUserByID( it->second.idOffer );

					if( pUsertmp && pUsertmp->CreateItem( &pSend ) )
						pUsertmp->AddText( "The time is over" );
					else
						g_dpDBClient.SendQueryPostMail( it->second.idOffer, 0, pSend, 0, "Auctionshouse", "Die Zeit ist zu Ende." ); // Send item

					SendPrice( it->first ); // send item costs to vendor if it has been sold
					vDelete.push_back( it->first );
			}
			else
			{
				PlayerData* data = CPlayerDataCenter::GetInstance()->GetPlayerData( it->second.idPlayer );
				if( data )
				{
					CUser* pUsertmp = (CUser*)prj.GetUserByID( it->second.idPlayer );
					if( pUsertmp && pUsertmp->CreateItem( (CItemBase*)it->second.pItem ) )
						pUsertmp->AddText( "Your item hasn't been sold." );
					else
						g_dpDBClient.SendQueryPostMail( it->second.idPlayer, 0, *it->second.pItem, 0, "Auctionshouse", "Ihr Item wurde nicht verkauft." );

					vDelete.push_back( it->first );	
				
				}
			}
		}
		else
		{
			PlayerData* data = CPlayerDataCenter::GetInstance()->GetPlayerData( it->second.idPlayer );
			if( !data ) //Check Player Erased
			{
				if( it->second.idOffer > 0 ) // check set offer
				{
					CItemElem pSend;
					pSend = *it->second.pItem;
					pSend.m_bCharged = FALSE;

					CUser* pUsertmp = (CUser*)prj.GetUserByID( it->second.idOffer );

					if( pUsertmp && pUsertmp->CreateItem( &pSend ) )
						pUsertmp->AddText( "The time is over" );
					else
						g_dpDBClient.SendQueryPostMail( it->second.idOffer, 0, pSend, 0, "Auctionshouse", "Die Zeit ist zu Ende." ); // Send item


					vDelete.push_back( it->first );
				}
			}
		}
	}

	for( DWORD i=0; i<vDelete.size(); i++)
		DenieBuy( vDelete[i] );

	return TRUE;
}


void CAuctionManager::SendPrice( DWORD dwId ) // send price to vendor
{
	map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.find( dwId );
	if( it != m_mapItems.end() )
	{
			char sztmp[128]={0};

			sprintf( sztmp , "Ihr Item %s wurde verkauft für %d Perin und %d Penya ", it->second.pItem->GetName(), it->second.nPricePerin, it->second.nPrice);


			CUser* pUsertmp = (CUser*)prj.GetUserByID( it->second.idPlayer );

			CItemElem pSend;
			pSend.m_dwItemId = II_SYS_SYS_SCR_PERIN;
			pSend.m_bCharged = FALSE;
			pSend.m_nItemNum = it->second.nPricePerin;
			g_dpDBClient.SendQueryPostMail( it->second.idPlayer, 0, pSend, it->second.nPrice, "Auctionshouse", sztmp );



			// TODO:: Send Ipoints
	}
}

void CAuctionManager::Save() // send save packet to trans
{
	BEFORESENDDUAL( ar, PACKETTYPE_SAVE_AUCTION, DPID_UNKNOWN, DPID_UNKNOWN );

	ar << m_mapItems.size();
	for( map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
	{
		
		ar << it->first << it->second.idPlayer << it->second.nPriceCash << it->second.nPricePerin << it->second.nPrice << it->second.bDirectBuy;

		ar << it->second.nEnd.GetTime();
		ar << it->second.bBuyable << it->second.bExtend << it->second.bMail << it->second.idOffer;

		ar.WriteString( it->second.szdescription );
		it->second.pItem->Serialize( ar );
	}

	SEND( ar, &g_dpDBClient, DPID_SERVERPLAYER );
}

void CAuctionManager::SaveSingle( DWORD dwId, AUCTIONPROP aAuction ) // send save packet to trans
{
	BEFORESENDDUAL( ar, PACKETTYPE_ADDI_AUCTION, DPID_UNKNOWN, DPID_UNKNOWN );

	ar << dwId << aAuction.idPlayer << aAuction.nPriceCash << aAuction.nPricePerin << aAuction.nPrice << aAuction.bDirectBuy;


	ar << aAuction.nEnd.GetTime();
	ar << aAuction.bBuyable << aAuction.bExtend << aAuction.bMail << aAuction.idOffer;

	ar.WriteString(aAuction.szdescription);
	aAuction.pItem->Serialize( ar );

	SEND( ar, &g_dpDBClient, DPID_SERVERPLAYER );
}

void CAuctionManager::Load() // send load packet to trans
{
	BEFORESENDDUAL( ar, PACKETTYPE_LOAD_AUCTION, DPID_UNKNOWN, DPID_UNKNOWN );
	SEND( ar, &g_dpDBClient, DPID_SERVERPLAYER );
}


void CAuctionManager::AddTestItem() // test method. should not be called in final version
{
	for( int i = 0; i < 10; i++ ){
	CItemElem itemelem;
	itemelem.m_nAbilityOption = 6;
	itemelem.m_dwItemId = II_WEA_AXE_RODNEY;
	itemelem.m_nItemNum = 1;
	itemelem.SetSerialNumber();
	AddItem( &itemelem,1 ,0, 0,100, 10911, TRUE, "\0" );
	}
}

CItemElem* CAuctionManager::GetItem( DWORD dwId ) // get item by object id
{
	map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.find( dwId );
	if( it->second.bBuyable ) // required condition
		return it->second.pItem;

	return NULL;
}

DWORD CAuctionManager::GetItemCount( u_long idPlayer )
{
	DWORD dwCount = 0;

	for( map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
		if( it->second.idPlayer == idPlayer )
			dwCount++;

	return dwCount;
}


BOOL CAuctionManager::AddOffer( DWORD dwId, int nPerin, int nPenya, int nCash, u_long idPlayer ) // add new bet

{
	CUser* pUser = (CUser*)prj.GetUserByID( idPlayer );

		if( pUser->m_Inventory.GetAtItemNum( II_SYS_SYS_SCR_PERIN ) < nPerin || pUser->GetGold() < nPenya )
		return FALSE;
	

	map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.find( dwId );
	if( it != m_mapItems.end() )
	{
		if( it->second.bDirectBuy )
			return FALSE;

////////////////////////////////////////////////////////////////////////////
// 0,o
			short n1, n2, n3;
			bool bOk = false;

			if( nCash > it->second.nPriceCash )
				n1 = 100;
			else if( nCash < it->second.nPriceCash )
				n1 = 200;
			else
				n1 = 300;
					
			if( nPerin > it->second.nPricePerin )
				n2 = 10;
			else if( nPerin < it->second.nPricePerin )
				n2 = 20;
			else
				n2 = 30;


			if( nPenya > it->second.nPrice )
				n3 = 1;
			else if( nPenya < it->second.nPrice )
				n3 = 2;
			else
				n3 = 3;

			switch( n1+n2+n3 )
			{
				case 111: 
				case 112:
				case 113:
				case 131:
				case 132:
				case 133:
				case 311:
				case 312:
				case 313:
				case 331:
					  {
						// Cash is higher and Perin is higher/equal
						bOk = true;
					  }
					  break;
			}





///////////////////////////////////////////////////////////////////////////////
			
			if( it->second.bBuyable ) // check buy condition
			{
				if(!bOk)
					return FALSE;

				if( it->second.idOffer != 0 )
				{
					// if exists, send back pre-offered money to last highest bidder
					CUser* pUsertmp = (CUser*)prj.GetUserByID( it->second.idOffer );
					CItemElem pSend;
					pSend.m_dwItemId = II_SYS_SYS_SCR_PERIN;
					pSend.m_bCharged = FALSE;
					pSend.m_nItemNum = it->second.nPricePerin;					
					g_dpDBClient.SendQueryPostMail( it->second.idOffer, 0, pSend, it->second.nPrice, "Auctionshouse", "Ihr Gebot wurde überboten,versuch es erneut." );
					// Add iPoints TODO
				}

				pUser->RemoveItemA( II_SYS_SYS_SCR_PERIN , nPerin );
				pUser->AddGold( -nPenya );

				// change price
				it->second.nPrice = nPenya;
				it->second.nPricePerin = nPerin;
				it->second.nPriceCash = nCash;
				it->second.idOffer = idPlayer;

				// Extend
				if( it->second.bExtend )
				{
					CTimeSpan ts = it->second.nEnd-CTime::GetCurrentTime();
					CTimeSpan ts2 = CTime::GetCurrentTime()+CTimeSpan(0,0,1,0)-CTime::GetCurrentTime();
					if( ts < ts2 )
						it->second.nEnd += CTimeSpan( 0,0,AUCTIONHOUSE_EXTEND,0 );
				}

				return TRUE;
			}
		}

return FALSE;
}
BOOL CAuctionManager::DirectBuy( DWORD dwId, u_long idPlayer )
{

	CUser* pUser = (CUser*)prj.GetUserByID( idPlayer );
	int nPerin = pUser->m_Inventory.GetAtItemNum( II_SYS_SYS_SCR_PERIN );
	int nPenya = pUser->GetGold();
	int nCash = 0;

	if( !pUser )
	 return FALSE;

	if( MAX_INVENTORY < pUser->m_Inventory.GetCount() )
	{
		pUser->AddDefinedText( TID_GAME_LACKSPACE );
	}

	map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.find( dwId );
	if( it != m_mapItems.end() )
	{
		if( !it->second.bDirectBuy )
			return FALSE;

////////////////////////////////////////////////////////////////////////////

			short n1, n2, n3;
			bool bOk = false;

			if( nCash > it->second.nPriceCash )
				n1 = 100;
			else if( nCash < it->second.nPriceCash )
				n1 = 200;
			else
				n1 = 300;
					
			if( nPerin > it->second.nPricePerin )
				n2 = 10;
			else if( nPerin < it->second.nPricePerin )
				n2 = 20;
			else
				n2 = 30;

			if( nPenya > it->second.nPrice )
				n3 = 1;
			else if( nPenya < it->second.nPrice )
				n3 = 2;
			else
				n3 = 3;

			switch( n1+n2+n3 )
			{
				case 111:
				case 113:
				case 131:
				case 133:
				case 211:
				case 231:
				case 213:
				case 311:
				case 313:
				case 331:
					  {
						bOk = true;
					  }
					  break;
			}

///////////////////////////////////////////////////////////////////////////////
			
			if( it->second.bBuyable ) // check buy condition
			{
				if(!bOk)
					return FALSE;

				pUser->RemoveItemA( II_SYS_SYS_SCR_PERIN, it->second.nPricePerin );
				pUser->AddGold( -it->second.nPrice );

				SendPrice( it->first ); // Send money to seller

				it->second.idOffer = idPlayer;
				it->second.pItem->m_bCharged = FALSE;

				if( pUser->CreateItem( (CItemBase*)it->second.pItem ) )
				{
					pUser->AddText( "Item wurde erfolgreich gekauft." );
				}
				else
					g_dpDBClient.SendQueryPostMail( idPlayer, 0, *it->second.pItem, 0, "Auctionshouse", "Herzlichen Glückwunsch" ); // Send Item to customer
				DenieBuy( it->first );


				if( pUser->GetWorld() )
#ifdef __LAYER_1015
						g_dpDBClient.SavePlayer( pUser, pUser->GetWorld()->GetID(), pUser->GetPos(), pUser->GetLayer() );
#else	// __LAYER_1015
						g_dpDBClient.SavePlayer( pUser, pUser->GetWorld()->GetID(), pUser->GetPos() );
#endif	// __LAYER_1015


				return TRUE;
			}
		}

return FALSE;
}
void CAuctionManager::FollowAuction( DWORD dwId, u_long idPlayer )
{

	CUser* pUser = (CUser*)prj.GetUserByID( idPlayer );

	map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.find( dwId );
	if( it != m_mapItems.end() )
	{
		if( pUser->m_vecAuction.size() > 99 )
			return;

		if( pUser->IsFollowingAuction( dwId ) )
			pUser->RemoveFromFollowList( dwId );
		else
			pUser->AddToFollowList( dwId );

	}

}

void CAuctionManager::RemoveAuction( DWORD dwId, u_long idPlayer )
{
	map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.find( dwId );
	if( it != m_mapItems.end() )
	{

		CUser* pUser = (CUser*)prj.GetUserByID( idPlayer );

		if( !pUser )
			return;

		CTimeSpan ts = it->second.nEnd-CTime::GetCurrentTime();
		CTimeSpan ts2 = CTime::GetCurrentTime()+CTimeSpan(0,0,1,0)-CTime::GetCurrentTime();
		if( ts < ts2 )
		{
			pUser->AddText("For real dude, fuck you.");
			return;
		}

		if( it->second.idPlayer == idPlayer )
		{
			
			if( pUser->CreateItem((CItemBase*)it->second.pItem) )
				pUser->AddText("Your item hasn't been sold.");
			else
			{
				CItemElem pSend;
				g_dpDBClient.SendQueryPostMail( it->second.idPlayer, 0, *it->second.pItem, 0, "Auctionshouse", "Ihr Item wurde nicht verkauft" );
			}

			pUser = (CUser*)prj.GetUserByID( it->second.idOffer );

			CItemElem pSend;
			pSend.m_dwItemId = II_SYS_SYS_SCR_PERIN;
			pSend.m_bCharged = FALSE;
			pSend.m_nItemNum = it->second.nPricePerin;
            g_dpDBClient.SendQueryPostMail( it->second.idOffer, 0, pSend, it->second.nPrice, "Auctionshouse", "Das Item ist nicht mehr verfügbar" );

		}

		DenieBuy( dwId );
	}
}

int CAuctionManager::GetAuctionQuantity( OBJID idPlayer )
{
	int nQuantity = 0;

	for( map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
	{
		if( it->second.idPlayer == idPlayer)
			nQuantity++;
	}
	return nQuantity;
}

void CAuctionManager::RemoveInvalidFav( CUser* pUser )
{
	vector<DWORD> vectmp;

	for( DWORD i=0; i<pUser->m_vecAuction.size(); i++)
	{
		map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.find( pUser->m_vecAuction[i] );
		if( it != m_mapItems.end() )
			vectmp.push_back( pUser->m_vecAuction[i] );
	}
	
	pUser->m_vecAuction = vectmp;
}

BOOL CAuctionManager::IsDirectBuy( DWORD dwId )
{
	map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.find( dwId );
		if( it != m_mapItems.end() )
			return it->second.bDirectBuy;

	return FALSE;
}

BOOL CAuctionManager::AddItemDirect( CItemElem *pItem, int nCount, int nPriceCash, int nPricePerin, int nPrice, u_long idPlayer, CTime nEnd, BOOL bDirect, u_long idOffer, char szdescription[128], BOOL bExtend, BOOL bBuyable )
{

	__int64 nPerin = nPricePerin;
	while( nPrice >= PERIN_VALUE )
	{
		nPerin++;
		nPrice -= PERIN_VALUE;
	}
	nPricePerin = (int)nPerin;

	AUCTIONPROP prop;
	prop.idPlayer = idPlayer;
	prop.nPrice = nPrice;
	prop.nPricePerin = nPricePerin;
	prop.nPriceCash = nPriceCash;
	prop.pItem = new CItemElem;
	memcpy( prop.pItem, pItem, sizeof( CItemElem ) );
	prop.pItem->m_nItemNum = nCount;
	prop.nEnd = nEnd;
	prop.bDirectBuy = bDirect;
	prop.idOffer = 0;
	prop.bExtend = bExtend;
	prop.bMail = FALSE;
	memcpy( prop.szdescription, szdescription, sizeof(char)*128 );
	prop.bBuyable = bBuyable;

	SaveSingle( 0 , prop );

	return TRUE;
}

BOOL CAuctionManager::AddItem( CItemElem *pItem, int nCount, int nPriceCash, int nPricePerin, int nPrice, u_long idPlayer, BOOL bDirect, char szdescription[128] )
{

	CTime tEnd = CTime::GetCurrentTime();
	tEnd += CTimeSpan( 2, 0, 0, 0 );

	return AddItemDirect( pItem, nCount, nPriceCash, nPricePerin, nPrice, idPlayer, tEnd, bDirect, 0, szdescription, FALSE, TRUE );
}


void CAuctionManager::DenieBuy( DWORD dwId )
{
		map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.find( dwId );
		if( it != m_mapItems.end() )
		{
			it->second.nEnd = CTime::GetCurrentTime();
			it->second.bMail = TRUE;
			SaveSingle( dwId, it->second );
			m_mapItems.erase( dwId );
			return;
		}
}

map<DWORD,AUCTIONPROP> CAuctionManager::GetAuctionList( WORD wLvMin, WORD wLvMax, DWORD dwSortType, DWORD dwSortJobType, LPTSTR szSort, u_long idPlayer, DWORD dwPage )
{
	map<DWORD,AUCTIONPROP> maptmp;
	map<DWORD,AUCTIONPROP>::iterator it = m_mapItems.begin();

	 // 12 -> number of diplayed stuff on 1 page

	if( dwSortType & FILTER_PLAYER )
		advance(it,(dwPage*5));
	else
		advance(it,(dwPage*8));

	for( ; it != m_mapItems.end(); ++it )
	{
		if( maptmp.size() == 8 || dwSortType & FILTER_PLAYER && maptmp.size() == 5 )
			break;

		if( wLvMin && it->second.pItem->GetLimitLevel() <= wLvMin )
			continue;

		if( wLvMax && it->second.pItem->GetLimitLevel() >= wLvMax )
			continue;
		
		if( dwSortType & FILTER_PLAYER && it->second.idPlayer != idPlayer )
			continue;

		if( dwSortType & FILTER_FAV )
		{
			CUser* pUser = (CUser*)prj.GetUserByID( idPlayer );
			if( pUser )
				if(!pUser->IsFollowingAuction( it->first ))
					continue;
		}

		if( !it->second.pItem )
			continue;

		CString str;
		str = CPlayerDataCenter::GetInstance()->GetPlayerString( it->second.idPlayer );
		str.MakeLower();

		if( szSort != NULL )
			if( str.Find( szSort ) == -1 )
			{
				str = it->second.pItem->GetName();
				str.MakeLower();
				if( str.Find( szSort ) == -1 )
					continue;
			}

		ItemProp* pProp = it->second.pItem->GetProp();

		if( !pProp )
			continue;

		if( pProp->dwItemKind1 == IK1_HOUSING && (dwSortType & FILTER_HOUSING) )
		{
			maptmp.insert( *it );
			continue;
		}

		if( (dwSortType & FILTER_BOXES) && pProp->dwSkillTime != 0  )
			continue;

		if( dwSortJobType )
		{
			switch( pProp->dwItemJob )
			{
				case JOB_KNIGHT:
				case JOB_KNIGHT_MASTER:
				case JOB_KNIGHT_HERO:
				case JOB_LORDTEMPLER_HERO:
					{
						if( !(dwSortJobType & FILTER_TEMPLAR) )
							continue;
					}
					break;
				case JOB_BLADE:
				case JOB_BLADE_MASTER:
				case JOB_BLADE_HERO:
				case JOB_STORMBLADE_HERO:
					{
						if( !(dwSortJobType & FILTER_SLAYER) )
							continue;
					}
					break;
				case JOB_PSYCHIKEEPER:
				case JOB_PSYCHIKEEPER_MASTER:
				case JOB_PSYCHIKEEPER_HERO:
				case JOB_MENTALIST_HERO:
					{
						if( !(dwSortJobType & FILTER_MENTALIST) )
							continue;
					}
					break;
				case JOB_ELEMENTOR:
				case JOB_ELEMENTOR_MASTER:
				case JOB_ELEMENTOR_HERO:
				case JOB_ELEMENTORLORD_HERO:
					{
						if( !(dwSortJobType & FILTER_ARCANIST) )
							continue;
					}
					break;
				case JOB_RANGER:
				case JOB_RANGER_MASTER:
				case JOB_RANGER_HERO:
				case JOB_CRACKSHOOTER_HERO:
					{
						if( !(dwSortJobType & FILTER_CRACKSHOOTER) )
							continue;
					}
					break;
				case JOB_JESTER:
				case JOB_JESTER_MASTER:
				case JOB_JESTER_HERO:
				case JOB_WINDLURKER_HERO:
					{
						if( !(dwSortJobType & FILTER_HARLEQUIN) )
							continue;
					}
					break;
				case JOB_RINGMASTER:
				case JOB_RINGMASTER_MASTER:
				case JOB_RINGMASTER_HERO:
				case JOB_FLORIST_HERO:
					{
						if( !(dwSortJobType & FILTER_SERAPH) )
							continue;
					}
					break;
				case JOB_BILLPOSTER:
				case JOB_BILLPOSTER_MASTER:
				case JOB_BILLPOSTER_HERO:
				case JOB_FORCEMASTER_HERO:
					{
						if( !(dwSortJobType & FILTER_FORCEMASTER) )
							continue;
					}
					break;

			}
		}
		if( dwSortType && !(dwSortType & FILTER_PLAYER) && !(dwSortType & FILTER_FAV) )
		{
			switch( pProp->dwItemKind2 )
			{
				case IK2_ARMOR:
				case IK2_ARMORETC:
					{
						if( !(dwSortType & FILTER_ARMOR) && !( dwSortType & FILTER_SHIELD ) )
							continue;
					}
					break;
				case IK2_WEAPON_MAGIC:
				case IK2_WEAPON_DIRECT:
					{
						if( !(dwSortType & FILTER_WEAPON) )
							continue;
					}
					break;

				case IK2_CLOTHETC:
				case IK2_CLOTH:
					{
						if( !(dwSortType & FILTER_FASHION) && !(dwSortType & FILTER_WING_MASK) && !(dwSortType & FILTER_CLOAKS) )
							continue;
					}
					break;
				case IK2_RIDING:
					{
						if( !(dwSortType & FILTER_FLY) )
							continue;
					}
					break;
				case IK2_GENERAL:
					{
						if( !(dwSortType & FILTER_BUFFPETS) && !(dwSortType & FILTER_RAISED_PETS) )
							continue;
					}
					break;
				case IK2_JEWELRY:
					{
						if( !(dwSortType & FILTER_JEWELS) )
							continue;
					}
					break;		
				case IK2_MATERIAL:
					{
						if( !(dwSortType & FILTER_CARDS) &&  !(dwSortType & FILTER_SOCKET) )
							continue;
					}
					break;		
				case IK2_SYSTEM:
					{
						if( !(dwSortType & FILTER_BOXES) && !(dwSortType & FILTER_BOSS_ORBS) && !(dwSortType & FILTER_BUFF_ORBS) )
							continue;
					}
					break;	
				case IK2_CLOTHWIG:
					{
						if( !(dwSortType & FILTER_HAIRS) )
							continue;
					}
					break;	


				default:
					{
						if( !(dwSortType & FILTER_OTHER) )
							continue;
					}
			}

			switch( pProp->dwItemKind3 )
			{
				case IK3_SHIELD:
					{
						if( !(dwSortType & FILTER_SHIELD) )
							continue;
					}
					break;
				case IK3_WING:
					{
						if( !(dwSortType & FILTER_WING_MASK) && !(dwSortType & FILTER_FLY) )
							continue;
					}
					break;
				case IK3_CLOAK:
					{
						if( !(dwSortType & FILTER_CLOAKS) )
							continue;
					}
					break;
				case IK3_PET:
					{
						if( !(dwSortType & FILTER_BUFFPETS) )
							continue;
					}
					break;
				case IK3_EGG:
					{
						if( !(dwSortType & FILTER_RAISED_PETS) )
							continue;
					}
					break;
				case IK3_SOCKETCARD2:
				case IK3_SOCKETCARD:
					{
						if( !(dwSortType & FILTER_CARDS) )
							continue;
					}
					break;
				case IK3_CREATE_MONSTER:
					{
						if( !(dwSortType & FILTER_BOSS_ORBS) )
							continue;
					}
					break;
				case IK3_ULTIMATE:
					{
						if( !(dwSortType & FILTER_SOCKET) )
							continue;
					}
					break;
				case IK3_HAT:
					{
						if( !(dwSortType & FILTER_HAIRS) )
							continue;
					}
					break;
				case IK3_SCROLL:
					{
						if( !(dwSortType & FILTER_BOXES) )
							continue;
					}
					break;
				case IK3_VIS:
					{
						if( !(dwSortType & FILTER_BUFF_ORBS) )
							continue;
					}
					break;

				default:
					{
						if( dwSortType & FILTER_SHIELD		||
							dwSortType & FILTER_WING_MASK	||
							dwSortType & FILTER_CLOAKS		||
							dwSortType & FILTER_BUFFPETS	||
							dwSortType & FILTER_RAISED_PETS	||
							dwSortType & FILTER_CARDS		||
							dwSortType & FILTER_BOSS_ORBS	||
							dwSortType & FILTER_SOCKET		||
							dwSortType & FILTER_HAIRS		||
							dwSortType & FILTER_BOXES )
							continue;
					}
			}
		}
		maptmp.insert( *it );
	}

	return maptmp;
}

#endif // __AUCTIONHOUSE
