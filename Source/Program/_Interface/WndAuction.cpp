#include "stdafx.h"
#include "resData.h"
#include "defineText.h"


#ifdef __CLIENT

#include "WndAuction.h"
#include "DPClient.h"
#include "MsgHdr.h"

extern	CDPClient	g_DPlay;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define	FILTER_ALL			0x00000000 // FILTER ALL
#define FILTER_ARMOR		0x00000001 // IK2_ARMOR + IK2_ARMORETC
#define FILTER_SHIELD		0x00000002 // IK2_ARMOR IK3_SHIELD
#define FILTER_WEAPON		0x00000004 // IK2_WEAPON_MAGIC IK2_WEAPON_DIRECT
#define FILTER_FASHION		0x00000008 // IK2_CLOTHETC + IK2_CLOTH
#define	FILTER_WING_MASK	0x00000010 // IK2_CLOTH IK3_WING
#define	FILTER_CLOAKS		0x00000020 // IK2_CLOTH IK3_CLOAK
#define	FILTER_FLY			0x00000040 // IK2_RIDING 
#define	FILTER_BUFFPETS		0x00000080 // IK2_GENERAL IK3_PET
#define	FILTER_RAISED_PETS	0x00000100 // IK2_GENERAL IK3_EGG
#define	FILTER_JEWELS		0x00000200 // IK2_JEWELRY
#define	FILTER_CARDS		0x00000400 // IK2_MATERIAL IK3_SOCKETCARD2 + IK3_SOCKETCARD
#define	FILTER_BOSS_ORBS	0x00000800 // IK2_SYSTEM IK3_CREATE_MONSTER

#define FILTER_SOCKET		0x00001000 // IK2_MATERIAL IK3_ULTIMATE
#define FILTER_BUFF_ORBS	0x00002000 // IK3_VIS
#define FILTER_BOXES		0x00004000 // IK2_SYSTEM + IK3_SCROLL + XI_SYS_EXPAN01
#define FILTER_HOUSING		0x00008000 // IK1_HOUSING

#define FILTER_HAIRS		0x00010000 // IK2_CLOTHWIG IK3_HAT
#define FILTER_OTHER		0x00020000 
#define FILTER_CUSTOM05		0x00040000 
#define FILTER_CUSTOM06 	0x00080000 

#define FILTER_CUSTOM07		0x00100000 
#define FILTER_CUSTOM08 	0x00200000 
#define FILTER_CUSTOM09 	0x00400000 
#define FILTER_CUSTOM10		0x00800000 

#define FILTER_CUSTOM11 	0x01000000 
#define FILTER_CUSTOM12 	0x02000000
#define FILTER_CUSTOM13 	0x04000000
#define FILTER_CUSTOM14 	0x08000000

#define FILTER_CUSTOM15 	0x10000000
#define FILTER_CUSTOM16 	0x20000000
#define FILTER_FAV			0x40000000
#define FILTER_PLAYER		0x80000000


#define FILTER_TEMPLAR		0x00000002 // JOB_KNIGHT + JOB_KNIGHT_MASTER + JOB_KNIGHT_HERO + JOB_LORDTEMPLER_HERO
#define FILTER_SLAYER		0x00000004 // JOB_BLADE + JOB_BLADE_MASTER + JOB_BLADE_HERO + JOB_STORMBLADE_HERO
#define FILTER_MENTALIST	0x00000008 // JOB_PSYCHIKEEPER + JOB_PSYCHIKEEPER_MASTER + JOB_PSYCHIKEEPER_HERO + JOB_MENTALIST_HERO

#define FILTER_ARCANIST		0x00000010 // JOB_ELEMENTOR + JOB_ELEMENTOR_MASTER + JOB_ELEMENTOR_HERO + JOB_ELEMENTORLORD_HERO
#define FILTER_CRACKSHOOTER	0x00000020 // JOB_RANGER + JOB_RANGER_MASTER + JOB_RANGER_HERO + JOB_CRACKSHOOTER_HERO
#define FILTER_HARLEQUIN	0x00000040 // JOB_JESTER + JOB_JESTER_MASTER + JOB_JESTER_HERO + JOB_WINDLURKER_HERO
#define FILTER_SERAPH 		0x00000080 // JOB_RINGMASTER + JOB_RINGMASTER_MASTER + JOB_RINGMASTER_HERO + JOB_FLORIST_HERO

#define FILTER_FORCEMASTER	0x00000100 // JOB_BILLPOSTER + JOB_BILLPOSTER_MASTER + JOB_BILLPOSTER_HERO + JOB_FORCEMASTER_HERO


bool CompNum_Greater( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.pItem->m_nItemNum > second.pItem->m_nItemNum;
}
bool CompNum_Smaller( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.pItem->m_nItemNum > second.pItem->m_nItemNum;
}
bool CompPrice_Greater( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPrice > second.nPrice;
}
bool CompPrice_Smaller( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPrice < second.nPrice;
}
bool CompPerin_Greater( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPricePerin > second.nPricePerin;
}
bool CompPerin_Smaller( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPricePerin < second.nPricePerin;
}
bool CompCash_Greater( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPriceCash > second.nPriceCash;
}
bool CompCash_Smaller( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPriceCash < second.nPriceCash;
}

bool CompName_Greater( AUCTIONPROP& first, AUCTIONPROP& second )
{
	if(strcmp( first.szPlayer, second.szPlayer) < 0)
		return true;
	else
		return false;
}
bool CompName_Smaller( AUCTIONPROP& first, AUCTIONPROP& second )
{
	if(strcmp( first.szPlayer, second.szPlayer) > 0)
		return true;
	else
		return false;
}
bool CompNameOffer_Greater( AUCTIONPROP& first, AUCTIONPROP& second )
{
	PlayerData* Seller = CPlayerDataCenter::GetInstance()->GetPlayerData( first.idOffer );
	PlayerData* Seller2 = CPlayerDataCenter::GetInstance()->GetPlayerData( second.idOffer );
	if( Seller && Seller2 )
	{
		if(strcmp( Seller->szPlayer, Seller2->szPlayer) < 0)
			return true;

	}
	return false;
}
bool CompNameOffer_Smaller( AUCTIONPROP& first, AUCTIONPROP& second )
{
	PlayerData* Seller = CPlayerDataCenter::GetInstance()->GetPlayerData( first.idOffer );
	PlayerData* Seller2 = CPlayerDataCenter::GetInstance()->GetPlayerData( second.idOffer );
	if( Seller && Seller2 )
	{
		if(strcmp( Seller->szPlayer, Seller2->szPlayer) > 0)
			return true;

	}
	return false;
}
bool CompItemName_Greater( AUCTIONPROP& first, AUCTIONPROP& second )
{
	if(strcmp( first.pItem->GetName(), second.pItem->GetName()) < 0)
		return true;
	else
		return false;
}
bool CompItemName_Smaller( AUCTIONPROP& first, AUCTIONPROP& second )
{
	if(strcmp( first.pItem->GetName(), second.pItem->GetName()) > 0)
		return true;
	else
		return false;
}
bool CompTime_Greater( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nEnd > second.nEnd;
}
bool CompTime_Smaller( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nEnd < second.nEnd;
}
bool CompDirectBuy_Greater( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.bDirectBuy > second.bDirectBuy;
}
bool CompDirectBuy_Smaller( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.bDirectBuy < second.bDirectBuy;
}
CWndSellAuctionConfirm::CWndSellAuctionConfirm() 
{
	fTax = 0.0f;
	nTaxPenya = nTaxPerin = 0;
}
CWndSellAuctionConfirm::~CWndSellAuctionConfirm() 
{ 
} 
void CWndSellAuctionConfirm::OnDestroy()
{
	CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );
	if(!pWndAuctionTotal)
		return;
	pWndAuctionTotal->m_pWndConfirmSell = NULL;
}
void CWndSellAuctionConfirm::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndSellAuctionConfirm::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	CString str;

	str.Format( "The item will be taxed with %.2f% \n ( %d Perin ) & ( %d Penya ) \n Do you want to proceed?", fTax, nTaxPerin, nTaxPenya );

	CWndStatic* pStatic = (CWndStatic*)GetDlgItem( WIDC_STATIC );
	if( pStatic )
		pStatic->SetTitle( str );
	
	MoveParentCenter();
} 
BOOL CWndSellAuctionConfirm::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_AUCTION_CONFIRM, 0, CPoint( 0, 0 ), pWndParent );
} 
BOOL CWndSellAuctionConfirm::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndSellAuctionConfirm::OnSize( UINT nType, int cx, int cy ) 
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndSellAuctionConfirm::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndSellAuctionConfirm::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndSellAuctionConfirm::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	CWndBase* pWndBase = (CWndBase*) pLResult;
	
	if( nID == WIDC_YES )
	{
		CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );
		pWndAuctionTotal->m_Auction_2.SendCreateAuction();
	}

	Destroy();

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

////////////////////////////////////////////////
CWndAuctionTotal::CWndAuctionTotal()
{
	dwTickUpdate = 0;
	dwTickAuction = 0;
	m_dwPage = dwKind = dwJob = 0;
	wLvMin = wLvMax = 0;
	*szSort  = '\0';
	m_pWndConfirmSell = NULL;
	bSearch = false;
	dwCount = 0;

}

CWndAuctionTotal::~CWndAuctionTotal() 
{ 
} 
void CWndAuctionTotal::OnDestroy( void )
{
	m_Auction_2.OnDestroy();

	if( m_pWndConfirmSell )
		m_pWndConfirmSell->Destroy();
}
void CWndAuctionTotal::OnDraw( C2DRender* p2DRender ) 
{ 
}

BOOL CWndAuctionTotal::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), dwWndId, 0, CPoint( 0, 0 ), pWndParent );
} 
void CWndAuctionTotal::OnInitialUpdate()
{

	CWndNeuz::OnInitialUpdate(); 

	g_DPlay.SendAuctionReqList( 0, 0, 0,0, "" );


	CWndTabCtrl* pWndTabCtrl = (CWndTabCtrl*)GetDlgItem( WIDC_TABCTRL1 );
	CRect rect = GetClientRect();
	rect.left = 5;
	rect.top = 0;

	
	
    m_Auction_2.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_AUCTION_2);
	m_Auction_3.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_AUCTION_3);
	m_Auction_1.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_AUCTION_1);

	WTCITEM tabTabItem;
	tabTabItem.mask = WTCIF_TEXT | WTCIF_PARAM;

	tabTabItem.pszText = "Kaufen";
	tabTabItem.pWndBase = &m_Auction_1;
	pWndTabCtrl->InsertItem( 0, &tabTabItem );

	tabTabItem.pszText = "Verkaufen";
	tabTabItem.pWndBase = &m_Auction_2;
	pWndTabCtrl->InsertItem( 1, &tabTabItem );

	tabTabItem.pszText = "Favourites";
	tabTabItem.pWndBase = &m_Auction_3;
	pWndTabCtrl->InsertItem( 2, &tabTabItem );

	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	if( !g_eLocal.GetState( EVE_AUCTIONHOUSE ) )
		Destroy();
}

BOOL CWndAuctionTotal::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndAuctionTotal::OnSize( UINT nType, int cx, int cy ) 
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
}

void CWndAuctionTotal::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
}
void CWndAuctionTotal::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
}
BOOL CWndAuctionTotal::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 

	if( nID == WIDC_TABCTRL1 )
	{
		m_dwPage = dwKind = dwJob = 0;
		wLvMin = wLvMax = 0;
		*szSort = '\0';
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 
BOOL CWndAuctionTotal::Process()
{
	if( dwTickUpdate < GetTickCount() )
	{
		if( dwTickAuction < GetTickCount() || bSearch == true )
		{
			CWndTabCtrl* pWndTabCtrl = (CWndTabCtrl*)GetDlgItem( WIDC_TABCTRL1 );
			if( wLvMin || wLvMax || dwKind || dwJob || szSort != NULL )
			{
				g_DPlay.SendAuctionReqList( wLvMin, wLvMax, dwKind, dwJob, szSort );
			}
			else if( pWndTabCtrl->GetCurSel() == 1 )
			{
				g_DPlay.SendAuctionReqList( 0 , 0, FILTER_PLAYER,0, "" );
			}
			else if( pWndTabCtrl->GetCurSel() == 2 )
			{
				g_DPlay.SendAuctionReqList( 0 , 0, FILTER_FAV,0, "" );
			}
			else
			{
				g_DPlay.SendAuctionReqList( 0 , 0, 0,0, "" );
			}
		}
		dwTickUpdate = GetTickCount()+300;
	}

return TRUE;
}
void CWndAuctionTotal::RefreshItemList()
{

	m_Auction_1.RefreshItemList( m_mapItem );
	m_Auction_3.RefreshItemList( m_mapItem );
	vector<AUCTIONPROP>	m_tmp;


	for(vector<AUCTIONPROP>::iterator iter = m_mapItem.begin(); iter != m_mapItem.end(); ++iter)
		if ( iter->idPlayer == g_pPlayer->m_idPlayer)
			m_tmp.push_back ( (*iter) );
			
	m_Auction_2.RefreshItemList( m_tmp );


	m_mapItem.clear();
}

CWndAuctionSub1::CWndAuctionSub1() 
{ 
	m_mapItem.clear();
	m_mapFilter.clear();
	m_nSortType = WIDC_STATIC2;
	m_bIsGreater = TRUE;
	m_nSelected = 0;
} 

CWndAuctionSub1::~CWndAuctionSub1() 
{ 
} 

void CWndAuctionSub1::OnDraw( C2DRender* p2DRender ) 
{ 

	/*
	int boxBreite = 1230; // Balken Länge
		int boxhoehe = 371;
		int Posx = (g_Neuz.GetCreationWidth() / 300) - (boxBreite/ 300);
		int Posy = (g_Neuz.GetCreationHeight()/ 300) - (boxhoehe/ 300);
		int top = 1;

		int selectBoxBreite = 200;
		int selectBoxHoehe	= 18;

		(p2DRender, CPoint(Posx, Posy), CPoint(boxBreite, boxhoehe));
		
		int abstandLinks = 10;
		int abstandOben = 75;
		if(m_ptMouse.y <= Posy + boxhoehe - selectBoxHoehe 
			&& m_ptMouse.y - selectBoxHoehe >= Posy + abstandOben
			&& m_ptMouse.x <= Posx + boxBreite
			&& m_ptMouse.x - abstandLinks >= Posx)
		{
			CRect selectionRect = new CRect(Posx + abstandLinks,m_ptMouse.y - selectBoxHoehe, Posx + boxBreite-1 , m_ptMouse.y + selectBoxHoehe);
			p2DRender->RenderFillRect(selectionRect, D3DCOLOR_ARGB( 196, 40, 0, 255 ));
			p2DRender->RenderRect(selectionRect    , D3DCOLOR_ARGB( 196, 40, 0, 255 ));
		}
		top += Posy + abstandOben - 18;

	   */ 

	if( m_mapFilter.size() )
	{
		vector<AUCTIONPROP>::iterator iter;
		CWndListBox*	pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
		pWndListBox->m_nLineSpace = 10;//pWndListBox->m_nLineSpace + 1;
		
		LPWNDCTRL		pCustom = NULL;
		DWORD			dwColor;
		int				nIndex = 0;
		
		int nListFontHeight = pWndListBox->GetFontHeight() + 10;


		pCustom = GetWndCtrl( WIDC_LISTBOX1 );
		dwColor = D3DCOLOR_ARGB( 255, 0, 0, 0 );

		int nDrawCount = 0;
		int nLine = 0;

		for( iter = m_mapFilter.begin(); iter != m_mapFilter.end(); ++iter )
		{
			if( m_nSelected == nLine  )
			{
				if( iter->bFollow )
					dwColor = D3DCOLOR_ARGB( 255, 255, 255, 255 );
				else
				CRect rect;
				CRect rect( 5, 75 + m_nSelected * 40, 1230, 40 + m_nSelected * 40 );
		        p2DRender->RenderFillRect( rect,D3DCOLOR_ARGB(80,0,160,0) );
				p2DRender->RenderRect(rect,D3DCOLOR_ARGB(255,0,160,0));
				
			}
			else if( CTimeSpan( iter->nEnd-CTime::GetCurrentTime() ) < CTimeSpan( CTime::GetCurrentTime()+CTimeSpan( 0,0,5,0 )-CTime::GetCurrentTime() ) )
				dwColor = D3DCOLOR_ARGB( 255, 255, 255, 255 );
			else if( iter->bFollow )
				dwColor = D3DCOLOR_ARGB( 255, 255, 255, 255 );
			else
				dwColor = D3DCOLOR_ARGB( 255, 255, 255, 255 );


			if( nLine < pWndListBox->GetScrollPos() ) 
			{
				nLine++;
				continue;	
			}
			else
				nLine++;

			if(nDrawCount >= 15)
				continue;

			PlayerData* Seller = CPlayerDataCenter::GetInstance()->GetPlayerData( iter->idOffer );
			PlayerData* Player = CPlayerDataCenter::GetInstance()->GetPlayerData( iter->idPlayer );

			CString str;

			CString strItem;


			strItem.Format( "%s", iter->pItem->GetName() );
			//p2DRender->TextOut( pCustom->rect.left + 5, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, nLine, dwColor);
			if( iter->pItem && iter->pItem->GetTexture() )
			{
				CPoint p = CPoint(pCustom->rect.left + 7, pCustom->rect.top + 5 + (nIndex)*nListFontHeight);
				p2DRender->RenderTexture(p, iter->pItem->GetTexture());
			}
		
			p2DRender->TextOut( pCustom->rect.left + 50, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->pItem->m_nItemNum, dwColor);


			p2DRender->TextOut( pCustom->rect.left + 110, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->pItem->GetName(), dwColor);

			str = iter->nEnd.Format( "%d.%m.%y %H:%M" );
			p2DRender->TextOut( pCustom->rect.left + 270, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, str, dwColor);

			//p2DRender->TextOut( pCustom->rect.left + 350, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->nPriceCash, dwColor);
		
			p2DRender->TextOut( pCustom->rect.left + 430, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->nPricePerin, dwColor);
			p2DRender->TextOut( pCustom->rect.left + 550, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->nPrice, dwColor);

			if( Player )
				p2DRender->TextOut( pCustom->rect.left + 670, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, Player->szPlayer, dwColor);

			if( iter->bDirectBuy )
				p2DRender->TextOut( pCustom->rect.left + 845, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, "Non Biddable", dwColor);
			else if( Seller )
				p2DRender->TextOut( pCustom->rect.left + 845, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, Seller->szPlayer, dwColor);
			
		//	//also ne linie
			CPoint p1(pCustom->rect.left, pCustom->rect.top + 1 + (nIndex)*nListFontHeight);
			CPoint p2(pCustom->rect.right -20, pCustom->rect.top + 1 + (nIndex)*nListFontHeight);
			if(nLine > 1)
			p2DRender->RenderLine(p1,p2,0xFFE7E7E7);


			CTime time = CTime::GetCurrentTime();
			CTimeSpan ts = iter->nEnd-time;

			if( ts.GetDays() < 10 )
				str = ts.Format("0%D:%H:%M:%S");
			else if( ts.GetTotalSeconds() )
				str = ts.Format("%D:%H:%M:%S");
			else
				str = "Ended";

			p2DRender->TextOut( pCustom->rect.left + 985, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, str, dwColor);
			
			
			p2DRender->TextOut( pCustom->rect.left + 1165, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, (iter->bDirectBuy ? "Nein" : "Ja"), dwColor);

			++nIndex;
			++nDrawCount;
		}
	}
 }
BOOL CWndAuctionSub1::OnEraseBkgnd( C2DRender* p2DRender )
{
	
	return CWndBase::OnEraseBkgnd( p2DRender );
}
void CWndAuctionSub1::RefreshItemList( vector<AUCTIONPROP> m_tmp )
{
	m_mapItem = m_tmp;

	CWndListBox* pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
	pWndListBox->ResetContent();

	for(vector<AUCTIONPROP>::iterator iter = m_mapItem.begin(); iter != m_mapItem.end(); ++iter)
			pWndListBox->AddString(" ");

	if( (int)m_mapItem.size() < m_nSelected )
		m_nSelected = 0;
	else
		pWndListBox->SetCurSel( m_nSelected );

	RefreshFilter();
}

void CWndAuctionSub1::RefreshFilter()
{
	m_mapFilter = m_mapItem;
	Sort();		
}

void CWndAuctionSub1::Sort()
{
	if(m_mapFilter.size() > 1)
	{
		switch(m_nSortType)
		{
			case WIDC_STATIC3:		// Å¸ÀÔ
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNum_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNum_Smaller);
				break;
			case WIDC_STATIC4:		// ¾ÆÀÌÅÛ¸í
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompItemName_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompItemName_Smaller);
				break;
			case WIDC_STATIC5:		// ³²Àº½Ã°£
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Smaller);
				break;
			case WIDC_STATIC6:		// ¼³Ä¡
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompCash_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompCash_Smaller);
				break;
			case WIDC_STATIC7:		// ³²Àº½Ã°£
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPerin_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPerin_Smaller);
				break;
			case WIDC_STATIC8:		// ³²Àº½Ã°£
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPrice_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPrice_Smaller);
				break;
			case WIDC_STATIC9:		// ¼³Ä¡
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompName_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompName_Smaller);
				break;
			case WIDC_STATIC10:		// ¼³Ä¡
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNameOffer_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNameOffer_Smaller);
				break;
			case WIDC_STATIC11:		// ¼³Ä¡
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Smaller);
				break;
			case WIDC_STATIC12:		// ¼³Ä¡
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompDirectBuy_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompDirectBuy_Smaller);
				break;
		};
	}
}

void CWndAuctionSub1::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate();

	CWndListBox* pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
	pWndListBox->AddString("Auctionshouse wird geladen...");

	CWndComboBox* pWndItemKind = (CWndComboBox*)GetDlgItem( WIDC_ITEM_KIND );
	pWndItemKind->AddString( "ALL" );
	pWndItemKind->AddString( "Armor" );
	pWndItemKind->AddString( "Shield" );
	pWndItemKind->AddString( "Weapon" );
	pWndItemKind->AddString( "Fashion" );
	pWndItemKind->AddString( "Wing Masks" );
	pWndItemKind->AddString( "Cloaks" );
	pWndItemKind->AddString( "Fly" );
	pWndItemKind->AddString( "Buffpets" );
	pWndItemKind->AddString( "Raised Pets" );	
	pWndItemKind->AddString( "Jewels" );
	pWndItemKind->AddString( "Cards" );		
	pWndItemKind->AddString( "Boss Orbs" );
	pWndItemKind->AddString( "Boxes" );	
	pWndItemKind->AddString( "Housing" );	
	pWndItemKind->AddString( "Fashion Hair" );		
	pWndItemKind->AddString( "Buff Orbs" );
	pWndItemKind->AddString( "Other" );	// 18
	
	CWndComboBox* pWndJobKind = (CWndComboBox*)GetDlgItem( WIDC_JOB_KIND );	//
	pWndJobKind->AddString( "ALL" );		
	pWndJobKind->AddString( "Templar" );	
	pWndJobKind->AddString( "Slayer" );	
	pWndJobKind->AddString( "Mentalist" );		
	pWndJobKind->AddString( "Arcanist" );	
	pWndJobKind->AddString( "Crackshooter" );	
	pWndJobKind->AddString( "Harlequin" );
	pWndJobKind->AddString( "Seraph" );	
	pWndJobKind->AddString( "Forcemaster" ); // 9

	CWndStatic* pStatic = (CWndStatic*)GetDlgItem( WIDC_STATIC19 );

	pStatic->SetTitle( "Page 0" );
	
	pWndItemKind->SetCurSel( 0 );
	pWndJobKind->SetCurSel( 0 );

	for( int i=0; i<18; i++ )
			pWndItemKind->SetItemData( i, i );

	for( int i=0; i<9; i++ )
			pWndJobKind->SetItemData( i, i );
//
	CWndStatic* pBieten = (CWndStatic*)GetDlgItem(WIDC_STATIC20);//ÅÝµã´ÎÊý
	pBieten->SetTitle("Bietbar");
	CWndStatic* pRestTime = (CWndStatic*)GetDlgItem(WIDC_STATIC12);//ÅÝµã´ÎÊý
	pRestTime->SetTitle("Rest Zeit");
	CWndStatic* pTopOffer = (CWndStatic*)GetDlgItem(WIDC_STATIC11);
	pTopOffer->SetTitle("Angebot");
	CWndStatic* pVerkauf = (CWndStatic*)GetDlgItem(WIDC_STATIC10);
	pVerkauf->SetTitle("Verkäufer");
	CWndStatic* pPenya = (CWndStatic*)GetDlgItem(WIDC_STATIC9);
	pPenya->SetTitle("Penya");
	CWndStatic* pPerin = (CWndStatic*)GetDlgItem(WIDC_STATIC6);
	pPerin->SetTitle("Perin");
	CWndStatic* pEndTime = (CWndStatic*)GetDlgItem(WIDC_STATIC7);
	pEndTime->SetTitle("Endet");
	CWndStatic* pItemN = (CWndStatic*)GetDlgItem(WIDC_STATIC5);
	pItemN->SetTitle("Item Name");
	CWndStatic* pStk = (CWndStatic*)GetDlgItem(WIDC_STATIC4);
	pStk->SetTitle("");
	CWndStatic* pfirst = (CWndStatic*)GetDlgItem(WIDC_STATIC3);
	pfirst->SetTitle("Liste");
	CWndStatic* pInfo = (CWndStatic*)GetDlgItem(WIDC_STATIC1);
	pInfo->SetTitle("Verkaufs Information");
	CWndStatic* pSuche = (CWndStatic*)GetDlgItem(WIDC_STATIC16);
	pSuche->SetTitle("Suchen");
	CWndStatic* pFilterLe = (CWndStatic*)GetDlgItem(WIDC_STATIC13);
	pFilterLe->SetTitle("Filter-Lev.");
	CWndStatic* pFilterJob = (CWndStatic*)GetDlgItem(WIDC_STATIC15);
	pFilterJob->SetTitle("Job-");
	CWndStatic* pPerin1 = (CWndStatic*)GetDlgItem(WIDC_STATIC17);
	pPerin1->SetTitle("Perin");
	CWndStatic* pPenya1 = (CWndStatic*)GetDlgItem(WIDC_STATIC18);
	pPenya1->SetTitle("Penya");
	MoveParentCenter();
} 

BOOL CWndAuctionSub1::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_AUCTION_1, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndAuctionSub1::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndAuctionSub1::OnSize( UINT nType, int cx, int cy ) 
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
}

BOOL CWndAuctionSub1::OnMouseWheel( UINT nFlags, short zDelta, CPoint pt )
{
	return TRUE;
}

void CWndAuctionSub1::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
		LPWNDCTRL pCustom = NULL;
	DWORD ACTIVE = NULL;
	for(int i = 0; i < 12; i++)
	{
		switch(i)
		{
			case 0:
				ACTIVE = WIDC_STATIC2;
				break;
			case 1:
				ACTIVE = WIDC_STATIC3;
				break;
			case 2:
				ACTIVE = WIDC_STATIC4;
				break;
			case 3:
				ACTIVE = WIDC_STATIC5;
				break;
			case 4:
				ACTIVE = WIDC_STATIC6;
				break;
			case 5:
				ACTIVE = WIDC_STATIC7;
				break;
			case 6:
				ACTIVE = WIDC_STATIC8;
				break;
			case 7:
				ACTIVE = WIDC_STATIC9;
				break;
			case 8:
				ACTIVE = WIDC_STATIC10;
				break;
			case 9:
				ACTIVE = WIDC_STATIC11;
				break;
			case 10:
				ACTIVE = WIDC_STATIC12;
				break;
			case 11:
				ACTIVE = WIDC_STATIC13;
				break;

		}
		if(GetWndCtrl( ACTIVE ))
			pCustom = GetWndCtrl( ACTIVE );
		else
			return;
		if( PtInRect(&pCustom->rect, point) )
		{
			if(m_nSortType == ACTIVE)
				m_bIsGreater = !m_bIsGreater;
			else
			{
				m_nSortType = ACTIVE;
				m_bIsGreater = TRUE;
			}
			RefreshFilter();
	
		}
	} 
} 
void CWndAuctionSub1::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndAuctionSub1::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	CWndListBox*	pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );

	CString strSort = ((CWndEdit*)GetDlgItem( WIDC_EDIT4 ))->GetString();
	CString strlevelmin = ((CWndEdit*)GetDlgItem( WIDC_EDIT5 ))->GetString();
	CString strlevelmax = ((CWndEdit*)GetDlgItem( WIDC_EDIT6 ))->GetString();

	strSort.MakeLower();
	WORD wLvMin = atoi( strlevelmin.GetBuffer(0) );
	WORD wLvMax = atoi( strlevelmax.GetBuffer(0) );

	DWORD dwKind = GetSortData();
	DWORD dwJob = GetSortJob();

	switch(nID)
	{
	case WIDC_ITEM_KIND:
		{
			if(  message == WNM_SELCHANGE )
				RefreshFilter();
		}
		break;
	case WIDC_LISTBOX1: // view ctrl
		{
				CWndButton*		pWndButton1 = (CWndButton*)GetDlgItem(WIDC_BUTTON1);
				CWndButton*		pWndButton2 = (CWndButton*)GetDlgItem(WIDC_BUTTON2);
				CWndText*		pWndText	= (CWndText*)GetDlgItem( WIDC_TEXT1 );
				
				m_nSelected					= pWndListBox->GetCurSel();

				for( DWORD i=0; i < m_mapFilter.size(); i++ )
				{
					if( m_nSelected == i && m_mapFilter[i].bBuyable )
					{
						pWndText->SetString( m_mapFilter[i].szdescription );
						if( message == WNM_SELCANCEL )
						{
							CPoint pt = GetMousePoint();
							CRect rect( pt.x-5, pt.y-5 , pt.x+5, pt.y+5 );
							ClientToScreen( &rect );
							ClientToScreen( &pt );
							g_WndMng.PutToolTip_Item( (CItemBase*)m_mapFilter[i].pItem, pt, &rect );
						}
					}
				}
		}
		break;

	case WIDC_BUTTON1:
		{
			//	CWndEdit*		pWndEdit	= (CWndEdit*)GetDlgItem( WIDC_CASH );
				CWndEdit*		pWndEdit1	= (CWndEdit*)GetDlgItem( WIDC_PERIN );
				CWndEdit*		pWndEdit2	= (CWndEdit*)GetDlgItem( WIDC_PENYA );

			//	CString str = pWndEdit->GetString();
				int nCash = 0;

				CString str = pWndEdit1->GetString();
				int nPerin = atoi( str.GetBuffer(0) );

				str = pWndEdit2->GetString();
				int nPrice = atoi( str.GetBuffer(0) );

				for( DWORD i=0; i < m_mapFilter.size(); i++ )
				{
					if(m_nSelected == i)
					{
						g_DPlay.SendAuctionBid( m_mapFilter[i].dwId, nCash, nPerin, nPrice );
						ReqSearch( wLvMin, wLvMax, dwKind, dwJob, (LPTSTR)strSort.GetString() );
					}
				}
				
		}
		break;	
	case WIDC_BUTTON2:
		{
			for( DWORD i=0; i < m_mapFilter.size(); i++ )
			{
				if(m_nSelected == i)
				{
					g_DPlay.SendAuctionBuy( m_mapFilter[i].dwId );
					ReqSearch( wLvMin, wLvMax, dwKind, dwJob, (LPTSTR)strSort.GetString() );
				}
			}
		}
		break;
		case WIDC_BUTTON3:
			{
				for( DWORD i=0; i < m_mapFilter.size(); i++ )
				{
					if(m_nSelected == i)
					{
						g_DPlay.SendAuctionFollow( m_mapFilter[i].dwId );
						m_mapFilter[i].bFollow = !m_mapFilter[i].bFollow;
					}
				}
			}
		case WIDC_BUTTON4: // SEARCH
			{
				ReqSearch( wLvMin, wLvMax, dwKind, dwJob, (LPTSTR)strSort.GetString() );
			}
			break;
		case WIDC_BUTTON8: // Set new Button
		{
			CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );
			if( pWndAuctionTotal->m_dwPage )
				pWndAuctionTotal->m_dwPage--;

			CWndStatic* pStatic = (CWndStatic*)GetDlgItem( WIDC_STATIC19 );

			CString str;
			str.Format( "Page %d", pWndAuctionTotal->m_dwPage );
			pStatic->SetTitle( str );

			ReqSearch( wLvMin, wLvMax, dwKind, dwJob, (LPTSTR)strSort.GetString() );
		}
		break;
		case WIDC_BUTTON18: // Set New Button
		{
			CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );
			pWndAuctionTotal->m_dwPage++;

			CWndStatic* pStatic = (CWndStatic*)GetDlgItem( WIDC_STATIC19 );

			CString str;
			str.Format( "Page %d", pWndAuctionTotal->m_dwPage );
			pStatic->SetTitle( str );

			ReqSearch( wLvMin, wLvMax, dwKind, dwJob, (LPTSTR)strSort.GetString() );
		}
		break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 
DWORD CWndAuctionSub1::GetSortData()
{
	CWndComboBox* pWndItemKind = (CWndComboBox*)GetDlgItem( WIDC_ITEM_KIND );
	DWORD dwItemKind = pWndItemKind->GetItemData( pWndItemKind->GetCurSel() );

	DWORD dwSortData = FILTER_ALL;

	switch(dwItemKind)
	{
		case 1:		dwSortData |= FILTER_ARMOR;			break;
		case 2:		dwSortData |= FILTER_SHIELD;		break;
		case 3:		dwSortData |= FILTER_WEAPON;		break;
		case 4:		dwSortData |= FILTER_FASHION;		break;
		case 5:		dwSortData |= FILTER_WING_MASK;		break;
		case 6:		dwSortData |= FILTER_CLOAKS;		break;
		case 7:		dwSortData |= FILTER_FLY;			break;
		case 8:		dwSortData |= FILTER_BUFFPETS;		break;
		case 9:		dwSortData |= FILTER_RAISED_PETS;	break;
		case 10:	dwSortData |= FILTER_JEWELS;		break;
		case 11:	dwSortData |= FILTER_CARDS;			break;
		case 12:	dwSortData |= FILTER_BOSS_ORBS;		break;
		case 13:	dwSortData |= FILTER_BOXES;			break;
		case 14:	dwSortData |= FILTER_HOUSING;		break;
		case 15:	dwSortData |= FILTER_HAIRS;			break;
		case 16:	dwSortData |= FILTER_BUFF_ORBS;		break;
		case 17:	dwSortData |= FILTER_OTHER;			break;
	}

	return dwSortData;
}

DWORD CWndAuctionSub1::GetSortJob()
{

	CWndComboBox* pWndJobKind = (CWndComboBox*)GetDlgItem( WIDC_JOB_KIND );
	DWORD dwJobKind = pWndJobKind->GetItemData( pWndJobKind->GetCurSel() );

	DWORD dwSortJob = FILTER_ALL;

	switch(dwJobKind)
	{
		case 1:		dwSortJob |= FILTER_TEMPLAR;		break;
		case 2:		dwSortJob |= FILTER_SLAYER;			break;
		case 3:		dwSortJob |= FILTER_MENTALIST;		break;
		case 4:		dwSortJob |= FILTER_ARCANIST;		break;
		case 5:		dwSortJob |= FILTER_CRACKSHOOTER;	break;
		case 6:		dwSortJob |= FILTER_HARLEQUIN;		break;
		case 7:		dwSortJob |= FILTER_SERAPH;			break;
		case 8:		dwSortJob |= FILTER_FORCEMASTER;	break;
	}

	return dwSortJob;
}
void CWndAuctionSub1::ReqSearch( WORD wLvMin, WORD wLvMax, DWORD dwKind, DWORD dwJob, LPTSTR szSort )
{

	CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );
	if( !pWndAuctionTotal )
		return;

	pWndAuctionTotal->wLvMin = wLvMin;
	pWndAuctionTotal->wLvMax = wLvMax;
	pWndAuctionTotal->dwKind = dwKind;
	pWndAuctionTotal->dwJob = dwJob;
	lstrcpy( pWndAuctionTotal->szSort, (LPCSTR)szSort );

	pWndAuctionTotal->bSearch = true;

}

CWndAuctionSub2::CWndAuctionSub2() 
{ 
	m_mapItem.clear();
	m_nSortType = WIDC_STATIC2;
	m_bIsGreater = TRUE;
	m_nSelected = 0;
	m_pItem = NULL;
	m_Rect = NULL;
	m_pModel = NULL;
	m_fRot = 0;
} 

CWndAuctionSub2::~CWndAuctionSub2() 
{ 
} 
void CWndAuctionSub2::OnDestroy()
{
	if( m_pItem )
		m_pItem->SetExtra(0);	
}
HRESULT CWndAuctionSub2::InvalidateDeviceObjects()
{
	CWndBase::InvalidateDeviceObjects();
	
	return S_OK;
}

HRESULT CWndAuctionSub2::DeleteDeviceObjects()
{
	CWndBase::DeleteDeviceObjects();
	return InvalidateDeviceObjects();
}

HRESULT CWndAuctionSub2::RestoreDeviceObjects()
{
	CWndBase::RestoreDeviceObjects();

	return S_OK;
}
void CWndAuctionSub2::UpdateModel( DWORD dwId )
{
		m_pModel = (CModelObject*)prj.m_modelMng.LoadModel( g_Neuz.m_pd3dDevice, OT_ITEM, dwId );
}
void CWndAuctionSub2::OnDraw( C2DRender* p2DRender ) 
{ 
	if( m_pItem && m_pItem->GetTexture() )
	{
		m_pItem->GetTexture()->Render( p2DRender, m_Rect.TopLeft(), 255 );

		if( m_pItem->m_nItemNum > 1 )
		{
			TCHAR szTemp[32];
			_stprintf( szTemp, "%d", m_pItem->GetExtra() );
			CSize size	= p2DRender->m_pFont->GetTextExtent( szTemp );
			p2DRender->TextOut( m_Rect.right-11,  m_Rect.bottom-11 , szTemp, 0xff1010ff );
		}

		CRect hitrect = m_Rect;
		CPoint point = GetMousePoint();
		if( m_Rect.PtInRect( point ) )
		{
			CPoint point2 = point;
			ClientToScreen( &point2 );
			ClientToScreen( &hitrect );
			
			g_WndMng.PutToolTip_Item( (CItemBase*)m_pItem, point2, &hitrect );
		}

	}

	if( m_mapItem.size() )
	{
		vector<AUCTIONPROP>::iterator iter;
		CWndListBox*	pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
		LPWNDCTRL		pCustom = NULL;
		DWORD			dwColor;
		int				nIndex = 0;

		int nListFontHeight = pWndListBox->GetFontHeight() + 1;

		pCustom = GetWndCtrl( WIDC_LISTBOX1 );
		dwColor = D3DCOLOR_ARGB( 255, 0, 0, 0 );

		int nDrawCount = 0;
		int nLine = 0;

		for( iter = m_mapItem.begin(); iter != m_mapItem.end(); ++iter )
		{
			if( m_nSelected == nLine)
				dwColor = D3DCOLOR_ARGB( 255, 0, 0, 255 );
			else
				dwColor = D3DCOLOR_ARGB( 255, 0, 0, 0 );

			if(nLine < pWndListBox->GetScrollPos()) 
			{
				nLine++;
				continue;	
			}
			else
				nLine++;

			if(nDrawCount >= 5) 
				continue;

			PlayerData* Seller = CPlayerDataCenter::GetInstance()->GetPlayerData( iter->idOffer );
			PlayerData* Player = CPlayerDataCenter::GetInstance()->GetPlayerData( iter->idPlayer );

			CString str;
			p2DRender->TextOut( pCustom->rect.left + 5, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, nLine, dwColor);

			p2DRender->TextOut( pCustom->rect.left + 50, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->pItem->m_nItemNum, dwColor);


			p2DRender->TextOut( pCustom->rect.left + 75, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->pItem->GetName(), dwColor);

			str = iter->nEnd.Format( "%d.%m.%y %H:%M" );
			p2DRender->TextOut( pCustom->rect.left + 250, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, str, dwColor);

			//p2DRender->TextOut( pCustom->rect.left + 350, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->nPriceCash, dwColor);
		
			p2DRender->TextOut( pCustom->rect.left + 400, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->nPricePerin, dwColor);
			p2DRender->TextOut( pCustom->rect.left + 475, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->nPrice, dwColor);

			if( Player )
				p2DRender->TextOut( pCustom->rect.left + 550, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, Player->szPlayer, dwColor);

			if( iter->bDirectBuy )
				p2DRender->TextOut( pCustom->rect.left + 650, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, "Non Biddable", dwColor);
			else if( Seller )
				p2DRender->TextOut( pCustom->rect.left + 650, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, Seller->szPlayer, dwColor);


			CTime time = CTime::GetCurrentTime();
			CTimeSpan ts = iter->nEnd-time;

			if( ts.GetDays() < 10 )
				str = ts.Format("0%D:%H:%M:%S");
			else if( ts.GetTotalSeconds() )
				str = ts.Format("%D:%H:%M:%S");
			else
				str = "Ended";

			p2DRender->TextOut( pCustom->rect.left + 750, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, str, dwColor);
			
			
			p2DRender->TextOut( pCustom->rect.left + 850, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, (iter->bDirectBuy ? "N" : "Y"), dwColor);

			++nIndex;
			++nDrawCount;
		}
	}

	if( m_pModel )
	{
		LPDIRECT3DDEVICE9 pd3dDevice = p2DRender->m_pd3dDevice;
		D3DVIEWPORT9 viewport;

		pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE );
		pd3dDevice->SetRenderState( D3DRS_ZENABLE, TRUE );
		pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_CCW );
		pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, FALSE );
		pd3dDevice->SetRenderState( D3DRS_FILLMODE, D3DFILL_SOLID );
		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );

		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );
		pd3dDevice->SetSamplerState ( 0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR );
		pd3dDevice->SetSamplerState ( 0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR );

		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );

		pd3dDevice->SetRenderState( D3DRS_AMBIENT,  D3DCOLOR_ARGB( 255, 255,255,255) );
		
		CRect rect = GetClientRect();

		D3DXMATRIXA16 matWorld;
		D3DXMATRIXA16 matScale;
		D3DXMATRIXA16 matRot;
		D3DXMATRIXA16 matTrans;
		D3DXMATRIX  matView;
		D3DXVECTOR3 vecLookAt( 0.0f, 0.0f, -3.0f );
		D3DXVECTOR3 vecPos(  0.0f, 0.7f, 3.5f );
		LPWNDCTRL lpFace = GetWndCtrl( WIDC_CUSTOM1 );

		D3DXMatrixLookAtLH( &matView, &vecPos, &vecLookAt, &D3DXVECTOR3(0.0f,1.0f,0.0f) );
		
		pd3dDevice->SetTransform( D3DTS_VIEW, &matView );
		
#ifdef __YENV
		D3DXVECTOR3 vDir( 0.0f, 0.0f, 1.0f );
		SetLightVec( vDir );
#endif //__YENV
		
		viewport.X      = p2DRender->m_ptOrigin.x + lpFace->rect.left;
		viewport.Y      = p2DRender->m_ptOrigin.y + lpFace->rect.top;
		viewport.Width  = lpFace->rect.Width();
		viewport.Height = lpFace->rect.Height();

		viewport.MinZ   = 0.0f;
		viewport.MaxZ   = 1.0f;
		pd3dDevice->SetViewport(&viewport);
		pd3dDevice->Clear(0, NULL, D3DCLEAR_ZBUFFER, 0xffa08080, 1.0f, 0 ) ;

		D3DXMATRIX matProj;
		D3DXMatrixIdentity( &matProj );
		FLOAT fAspect = ((FLOAT)viewport.Width) / (FLOAT)viewport.Height;
		
		FLOAT fov = D3DX_PI/4.0f;
		FLOAT h = cos(fov/2) / sin(fov/2);
		FLOAT w = h * fAspect;
		D3DXMatrixOrthoLH( &matProj, w, h, CWorld::m_fNearPlane - 0.01f, CWorld::m_fFarPlane );
		pd3dDevice->SetTransform( D3DTS_PROJECTION, &matProj );
		
		D3DXMatrixIdentity(&matScale);
		D3DXMatrixIdentity(&matRot);
		D3DXMatrixIdentity(&matTrans);
		D3DXMatrixIdentity(&matWorld);
		m_fRot += 0.4f;	

		if( m_pModel->GetMaxHeight()*1.5f < m_pModel->GetMaxWidth() )
		{
			D3DXMatrixRotationZ( &matRot, D3DXToRadian( 90.0f ) );
			D3DXMatrixMultiply( &matWorld, &matRot, &matWorld );
			D3DXMatrixRotationY( &matRot, D3DXToRadian( m_fRot ) );
		}
		else
			D3DXMatrixRotationY( &matRot, D3DXToRadian( m_fRot ) );

		if( m_fRot > 360.0f )
			m_fRot = 0.0f;

		D3DXMatrixScaling(&matScale,1.5f,1.5f,1.5f);
		D3DXMatrixTranslation(&matTrans,0.0f,-0.5f,0.0f);
		
		D3DXMatrixMultiply(&matWorld,&matWorld,&matScale);
		D3DXMatrixMultiply(&matWorld, &matWorld, &matRot );
		D3DXMatrixMultiply(&matWorld, &matWorld, &matTrans );
		pd3dDevice->SetTransform( D3DTS_WORLD, &matWorld );

		pd3dDevice->SetRenderState( D3DRS_FOGENABLE, FALSE );
		pd3dDevice->SetRenderState( D3DRS_LIGHTING, FALSE );
		
		::SetLight( FALSE );
		::SetFog( FALSE );
		SetDiffuse( 1.0f, 1.0f, 1.0f );
		SetAmbient( 1.0f, 1.0f, 1.0f );

		D3DXVECTOR4 vConst( 1.0f, 1.0f, 1.0f, 1.0f );
#ifdef __YENV
		g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvFog, &vConst );
#else //__YENV						
		pd3dDevice->SetVertexShaderConstantF( 95, (float*)&vConst, 1 );
#endif //__YENV
		::SetTransformView( matView );
		::SetTransformProj( matProj );
				
		m_pModel->Render( p2DRender->m_pd3dDevice, &matWorld );
		
	}

} 


void CWndAuctionSub2::RefreshItemList( vector<AUCTIONPROP> m_tmp )
{
	
	m_mapItem = m_tmp;
	
	CWndListBox* pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
	pWndListBox->ResetContent();

	for(vector<AUCTIONPROP>::iterator iter = m_mapItem.begin(); iter != m_mapItem.end(); ++iter)
			pWndListBox->AddString(" ");

	Sort();

	if( (int)m_mapItem.size() < m_nSelected )
		m_nSelected = 0;
	else
		pWndListBox->SetCurSel( m_nSelected );
}

void CWndAuctionSub2::Sort()
{
	if(m_mapItem.size() > 1)
	{
		switch(m_nSortType)
		{
			case WIDC_STATIC3:
				if(m_bIsGreater)
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompNum_Greater);
				else
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompNum_Smaller);
				break;
			case WIDC_STATIC4:
				if(m_bIsGreater)
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompItemName_Greater);
				else
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompItemName_Smaller);
				break;
			case WIDC_STATIC5:
				if(m_bIsGreater)
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompTime_Greater);
				else
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompTime_Smaller);
				break;
			case WIDC_STATIC6:
				if(m_bIsGreater)
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompCash_Greater);
				else
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompCash_Smaller);
				break;
			case WIDC_STATIC7:
				if(m_bIsGreater)
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompPerin_Greater);
				else
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompPerin_Smaller);
				break;
			case WIDC_STATIC8:
				if(m_bIsGreater)
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompPrice_Greater);
				else
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompPrice_Smaller);
				break;
			case WIDC_STATIC9:
				if(m_bIsGreater)
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompName_Greater);
				else
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompName_Smaller);
				break;
			case WIDC_STATIC10:
				if(m_bIsGreater)
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompNameOffer_Greater);
				else
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompNameOffer_Smaller);
				break;
			case WIDC_STATIC11:
				if(m_bIsGreater)
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompTime_Greater);
				else
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompTime_Smaller);
				break;
			case WIDC_STATIC12:
				if(m_bIsGreater)
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompDirectBuy_Greater);
				else
					std::sort( m_mapItem.begin(), m_mapItem.end(), CompDirectBuy_Smaller);
				break;
		};
	}
}

void CWndAuctionSub2::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	CWndListBox* pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
	pWndListBox->AddString("Auctionshouse wird geladen...");

	CWndInventory* pWndInventory = (CWndInventory*)g_WndMng.CreateApplet( APP_INVENTORY );


	CWndStatic* pStatic = (CWndStatic*)GetDlgItem( WIDC_STATIC17 );

	pStatic->SetTitle( "Page 0" );

	LPWNDCTRL pCustom = GetWndCtrl( WIDC_CUSTOM2 );
	m_Rect = pCustom->rect;

	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 

BOOL CWndAuctionSub2::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_AUCTION_2, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndAuctionSub2::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndAuctionSub2::OnSize( UINT nType, int cx, int cy ) 
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
}

BOOL CWndAuctionSub2::OnMouseWheel( UINT nFlags, short zDelta, CPoint pt )
{
	return TRUE;
}

void CWndAuctionSub2::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
	LPWNDCTRL pCustom = NULL;
	pCustom = GetWndCtrl( WIDC_STATIC2 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC2)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC2;
			m_bIsGreater = TRUE;
		}
		Sort();

	}
	pCustom = GetWndCtrl( WIDC_STATIC3 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC3)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC3;
			m_bIsGreater = TRUE;
		}
		Sort();

	}
	pCustom = GetWndCtrl( WIDC_STATIC4 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC4)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC4;
			m_bIsGreater = TRUE;
		}
		Sort();

	}		
	pCustom = GetWndCtrl( WIDC_STATIC5 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC5)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC5;
			m_bIsGreater = TRUE;
		}
		Sort();

	}	
	pCustom = GetWndCtrl( WIDC_STATIC6 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC6)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC6;
			m_bIsGreater = TRUE;
		}
		Sort();
	}	
	pCustom = GetWndCtrl( WIDC_STATIC7 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC7)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC7;
			m_bIsGreater = TRUE;
		}
		Sort();
	}
	pCustom = GetWndCtrl( WIDC_STATIC8 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC8)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC8;
			m_bIsGreater = TRUE;
		}
		Sort();
	}
	pCustom = GetWndCtrl( WIDC_STATIC9 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC9)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC9;
			m_bIsGreater = TRUE;
		}
		Sort();
	}
	pCustom = GetWndCtrl( WIDC_STATIC10 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC10)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC10;
			m_bIsGreater = TRUE;
		}
		Sort();
	}
	pCustom = GetWndCtrl( WIDC_STATIC11 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC11)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC11;
			m_bIsGreater = TRUE;
		}
		Sort();
	}
	pCustom = GetWndCtrl( WIDC_STATIC12 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC12)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC12;
			m_bIsGreater = TRUE;
		}
		Sort();
	}
} 
void CWndAuctionSub2::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
}
void CWndAuctionSub2::OnRButtonUp( UINT nFlags, CPoint point ) 
{ 
	if( PtInRect(&m_Rect, point) && m_pItem )
	{
		m_pItem->SetExtra(0);
		m_pItem = NULL;
		m_pModel = NULL;
	}
}
BOOL CWndAuctionSub2::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	CWndListBox*	pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );

	switch(nID)
	{
		case WIDC_LISTBOX1:
			{
				CWndText*		pWndText	= (CWndText*)GetDlgItem( WIDC_TEXT1 );
				m_nSelected					= pWndListBox->GetCurSel();

				for( DWORD i=0; i < m_mapItem.size(); i++ )
				{
					if(m_nSelected == i)
						pWndText->SetString( m_mapItem[i].szdescription );
				}
			}
			break;	
		case WIDC_EDIT9:
			{
				if( !m_pItem )
					break;

				if( m_pItem->m_nItemNum > 1 )
				{
					CWndEdit* pEdit = (CWndEdit*)GetDlgItem( WIDC_EDIT9 );
					CString str = pEdit->GetString();

					int nQuantity = atoi( str.GetBuffer(0) );

					if( nQuantity > m_pItem->m_nItemNum || str.GetLength() > 10 )
						nQuantity = m_pItem->m_nItemNum;

					m_pItem->SetExtra( nQuantity );
				}
			}
			break;
		case WIDC_BUTTON1:
			{
				if( !m_pItem )
					break;

				CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );

				CString strDays = ((CWndEdit*)GetDlgItem( WIDC_EDIT1 ))->GetString();
				//CString strCash = ((CWndEdit*)GetDlgItem( WIDC_CASH ))->GetString();
				CString strPerin = ((CWndEdit*)GetDlgItem( WIDC_PERIN ))->GetString();
				CString strPenya = ((CWndEdit*)GetDlgItem( WIDC_PENYA ))->GetString();
				CWndButton* pCheck = (CWndButton*)GetDlgItem( WIDC_CHECK1 );





				int nCash		= 0;
				int nPerin		= atoi( strPerin.GetBuffer(0) );
				int nPenya		= atoi( strPenya.GetBuffer(0) );
				int nDays		= atoi( strDays.GetBuffer(0) );

				float fTax		= pWndAuctionTotal->dwCount+2.0f+nDays;

				int nTaxPerin = nPerin * (pWndAuctionTotal->dwCount+2+nDays) / 100;
				int nTaxPenya = nPenya * (pWndAuctionTotal->dwCount+2+nDays) / 100;

				if( pCheck->GetCheck() )
				{
					fTax /= 2.0f;
					nTaxPerin /= 2;
					nTaxPenya /= 2;
				}

				SAFE_DELETE( pWndAuctionTotal->m_pWndConfirmSell );
				pWndAuctionTotal->m_pWndConfirmSell = new CWndSellAuctionConfirm;
				pWndAuctionTotal->m_pWndConfirmSell->fTax = fTax;
				pWndAuctionTotal->m_pWndConfirmSell->nTaxPerin = nTaxPerin;
				pWndAuctionTotal->m_pWndConfirmSell->nTaxPenya = nTaxPenya;
				pWndAuctionTotal->m_pWndConfirmSell->Initialize( m_pParentWnd, APP_AUCTION_CONFIRM );

			}
			break;
		case WIDC_BUTTON2:
			{
				for( DWORD i=0; i < m_mapItem.size(); i++ )
				{
					if(m_nSelected == i)
					{
						g_DPlay.SendAuctionRemove( m_mapItem[i].dwId );
						ReqSearch( 0,0, FILTER_PLAYER,0, "" );
					}
				}
			}
		break;
		case WIDC_BUTTON3:
		{
			CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );
			if( pWndAuctionTotal->m_dwPage )
				pWndAuctionTotal->m_dwPage--;

			CWndStatic* pStatic = (CWndStatic*)GetDlgItem( WIDC_STATIC17 );

			CString str;
			str.Format( "Page %d", pWndAuctionTotal->m_dwPage );
			pStatic->SetTitle( str );

			ReqSearch( 0,0, FILTER_PLAYER,0, "" );
		}
		break;
		case WIDC_BUTTON4:
		{
			CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );
			pWndAuctionTotal->m_dwPage++;

			CWndStatic* pStatic = (CWndStatic*)GetDlgItem( WIDC_STATIC17 );

			CString str;
			str.Format( "Page %d", pWndAuctionTotal->m_dwPage );
			pStatic->SetTitle( str );

			ReqSearch( 0,0, FILTER_PLAYER,0, "" );
		}
		break;
	}

	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 
BOOL CWndAuctionSub2::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame =  pShortcut->m_pFromWnd->GetFrameWnd();

	if( pShortcut->m_dwShortcut == SHORTCUT_ITEM && pWndFrame->GetWndId() == APP_INVENTORY )
	{
		if( g_pPlayer->m_Inventory.IsEquip( pShortcut->m_dwId ) )
		{
			g_WndMng.PutString( prj.GetText(TID_GAME_EQUIPPUT), NULL, prj.GetTextColor(TID_GAME_EQUIPPUT) );
			SetForbid( TRUE );
			return FALSE;
		}

		static int*  pAbilityOption = NULL;

		CItemElem* pItemElem;
		pItemElem  = (CItemElem*)g_pPlayer->GetItemId( pShortcut->m_dwId );
		CWndEdit* pEdit = (CWndEdit*)GetDlgItem( WIDC_EDIT3 );
		CString str = pEdit->GetString();

		if(pItemElem == NULL)
			return FALSE;
		
		int nQuantity = atoi( str.GetBuffer(0) );

		if( nQuantity > pItemElem->m_nItemNum || str.GetLength() > 10 )
			nQuantity = pItemElem->m_nItemNum;

		if( PtInRect(&m_Rect, point) )
		{
			if( m_pItem )
				m_pItem->SetExtra( 0 );

			m_pItem = pItemElem;

			if( m_pItem->m_nItemNum > 1 )
				pItemElem->SetExtra( nQuantity );
			else
				pItemElem->SetExtra( 1 );

			UpdateModel( m_pItem->m_dwItemId );
		}
		

	}			
	else
		SetForbid( FALSE );

	return FALSE;
}
void CWndAuctionSub2::ReqSearch( WORD wLvMin, WORD wLvMax, DWORD dwSortType, DWORD dwSortJobType, LPTSTR szSort )
{

	CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );
	if( !pWndAuctionTotal )
		return;

	pWndAuctionTotal->wLvMin = wLvMin;
	pWndAuctionTotal->wLvMax = wLvMax;
	pWndAuctionTotal->dwKind = dwSortType;
	pWndAuctionTotal->dwJob = dwSortJobType;
	lstrcpy( pWndAuctionTotal->szSort, (LPCSTR)szSort );

	pWndAuctionTotal->bSearch = true;

}



void CWndAuctionSub2::SendCreateAuction()
{

		CWndButton* pCheck = (CWndButton*)GetDlgItem( WIDC_CHECK1 );
		CWndButton* pCheck2 = (CWndButton*)GetDlgItem( WIDC_CHECK2 );

		CString strDays = ((CWndEdit*)GetDlgItem( WIDC_EDIT1 ))->GetString();
		CString strHours = ((CWndEdit*)GetDlgItem( WIDC_EDIT2 ))->GetString();
		CString strMinutes = ((CWndEdit*)GetDlgItem( WIDC_EDIT3 ))->GetString();

		CString strQuantity = ((CWndEdit*)GetDlgItem( WIDC_EDIT9 ))->GetString();

		//CString strCash = ((CWndEdit*)GetDlgItem( WIDC_CASH ))->GetString();
		CString strPerin = ((CWndEdit*)GetDlgItem( WIDC_PERIN ))->GetString();
		CString strPenya = ((CWndEdit*)GetDlgItem( WIDC_PENYA ))->GetString();
		CString strDesc = ((CWndEdit*)GetDlgItem( WIDC_EDIT8 ))->GetString();

		int nDays		= atoi( strDays.GetBuffer(0) );
		int nHours		= atoi( strHours.GetBuffer(0) );
		int nMinutes	= atoi( strMinutes.GetBuffer(0) );

		int nQuantity	= atoi( strQuantity.GetBuffer(0) );

		int nCash		= 0;
		int nPerin		= atoi( strPerin.GetBuffer(0) );
		int nPenya		= atoi( strPenya.GetBuffer(0) );

		g_DPlay.SendAuctionCreate( nDays, nHours, nMinutes, nQuantity, nCash, nPerin, nPenya, pCheck->GetCheck(),pCheck2->GetCheck(), m_pItem->m_dwObjId, strDesc );

		ReqSearch( 0,0, FILTER_PLAYER,0, "" );
		m_pItem->SetExtra(0);
		m_pItem = NULL;
		m_pModel = NULL;

}
CWndAuctionSub3::CWndAuctionSub3() 
{ 
	m_mapItem.clear();
	m_mapFollowList.clear();
	m_mapFilter.clear();
	m_nSortType = WIDC_STATIC2;
	m_bIsGreater = TRUE;
	m_nSelected = 0;
} 

CWndAuctionSub3::~CWndAuctionSub3() 
{ 

} 


void CWndAuctionSub3::OnDraw( C2DRender* p2DRender ) 
{ 
	if(m_mapFilter.size())
	{
		vector<AUCTIONPROP>::iterator iter;
		CWndListBox*	pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
		LPWNDCTRL		pCustom = NULL;
		DWORD			dwColor;
		int				nIndex = 0;
		int				nListFontHeight = pWndListBox->GetFontHeight() + 1;
		pCustom = GetWndCtrl( WIDC_LISTBOX1 );
		dwColor = D3DCOLOR_ARGB( 255, 0, 0, 0 );

		int nDrawCount = 0;
		int nLine = 0;

		for(iter = m_mapFilter.begin(); iter != m_mapFilter.end(); ++iter)
		{
			if(m_nSelected == nLine)
				dwColor = D3DCOLOR_ARGB( 255, 0, 0, 255 );
			else if( CTimeSpan( iter->nEnd-CTime::GetCurrentTime() ) < CTimeSpan( CTime::GetCurrentTime()+CTimeSpan( 0,0,5,0 )-CTime::GetCurrentTime() ) )
				dwColor = D3DCOLOR_ARGB( 255, 255, 0, 255 );
			else
				dwColor = D3DCOLOR_ARGB( 255, 0, 0, 0 );


			if(nLine < pWndListBox->GetScrollPos()) 
			{
				nLine++;
				continue;	
			}
			else
				nLine++;

			if(nDrawCount >= 15)
				continue;

			PlayerData* Seller = CPlayerDataCenter::GetInstance()->GetPlayerData( iter->idOffer );
			PlayerData* Player = CPlayerDataCenter::GetInstance()->GetPlayerData( iter->idPlayer );

			CString str;
			p2DRender->TextOut( pCustom->rect.left + 5, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, nLine, dwColor);// hier wird die 1 gesetzt oder? jop


			p2DRender->TextOut( pCustom->rect.left + 50, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->pItem->m_nItemNum, dwColor);


			p2DRender->TextOut( pCustom->rect.left + 75, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->pItem->GetName(), dwColor);

			str = iter->nEnd.Format( "%d.%m.%y %H:%M" );
			p2DRender->TextOut( pCustom->rect.left + 250, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, str, dwColor);

			//p2DRender->TextOut( pCustom->rect.left + 350, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->nPriceCash, dwColor);
		
			p2DRender->TextOut( pCustom->rect.left + 400, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->nPricePerin, dwColor);
			p2DRender->TextOut( pCustom->rect.left + 475, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, iter->nPrice, dwColor);

			if( Player )
				p2DRender->TextOut( pCustom->rect.left + 550, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, Player->szPlayer, dwColor);

			if( iter->bDirectBuy )
				p2DRender->TextOut( pCustom->rect.left + 650, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, "Non Biddable", dwColor);
			else if( Seller )
				p2DRender->TextOut( pCustom->rect.left + 650, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, Seller->szPlayer, dwColor);


			CTime time = CTime::GetCurrentTime();
			CTimeSpan ts = iter->nEnd-time;

			if( ts.GetDays() < 10 )
				str = ts.Format("0%D:%H:%M:%S");
			else if( ts.GetTotalSeconds() )
				str = ts.Format("%D:%H:%M:%S");
			else
				str = "Ended";

			p2DRender->TextOut( pCustom->rect.left + 750, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, str, dwColor);
			
			
			p2DRender->TextOut( pCustom->rect.left + 850, pCustom->rect.top + 8 + (nIndex)*nListFontHeight, (iter->bDirectBuy ? "N" : "Y"), dwColor);

			++nIndex;
			++nDrawCount;
		}
	}
} 

void CWndAuctionSub3::RefreshItemList( vector<AUCTIONPROP> m_tmp )
{
	m_mapItem = m_tmp;
	m_mapFilter.clear();

	CWndListBox* pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
	pWndListBox->ResetContent();

	for(vector<AUCTIONPROP>::iterator iter = m_mapItem.begin(); iter != m_mapItem.end(); ++iter)
			pWndListBox->AddString(" ");

	RefreshFilter();

}

void CWndAuctionSub3::RefreshFilter()
{
	CWndListBox* pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
	for(vector<AUCTIONPROP>::iterator iter = m_mapItem.begin(); iter != m_mapItem.end(); ++iter)
	{
		if( !iter->bFollow )
			continue;

		pWndListBox->AddString(" ");
		m_mapFilter.push_back( *iter ); 
	}

	if( (int)m_mapFilter.size() < m_nSelected )
		m_nSelected = 0;
	else
		pWndListBox->SetCurSel( m_nSelected );

	Sort();
}

void CWndAuctionSub3::Sort()
{
	if(m_mapFilter.size() > 1)
	{
		switch(m_nSortType)
		{
			case WIDC_STATIC3:
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNum_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNum_Smaller);
				break;
			case WIDC_STATIC4:
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompItemName_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompItemName_Smaller);
				break;
			case WIDC_STATIC5:	
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Smaller);
				break;
			case WIDC_STATIC6:
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompCash_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompCash_Smaller);
				break;
			case WIDC_STATIC7:
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPerin_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPerin_Smaller);
				break;
			case WIDC_STATIC8:
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPrice_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPrice_Smaller);
				break;
			case WIDC_STATIC9:
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompName_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompName_Smaller);
				break;
			case WIDC_STATIC10:
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNameOffer_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNameOffer_Smaller);
				break;
			case WIDC_STATIC11:
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Smaller);
				break;
			case WIDC_STATIC12:
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompDirectBuy_Greater);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompDirectBuy_Smaller);
				break;
		};
	}
}

void CWndAuctionSub3::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	CWndListBox* pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
	pWndListBox->AddString("Auctionshouse wird geladen...");

	CWndComboBox* pWndItemKind = (CWndComboBox*)GetDlgItem( WIDC_ITEM_KIND );
	pWndItemKind->AddString( "ALL" );
	pWndItemKind->AddString( "Armor" );
	pWndItemKind->AddString( "Shield" );
	pWndItemKind->AddString( "Weapon" );
	pWndItemKind->AddString( "Fashion" );
	pWndItemKind->AddString( "Wing Masks" );
	pWndItemKind->AddString( "Cloaks" );
	pWndItemKind->AddString( "Fly" );
	pWndItemKind->AddString( "Buffpets" );
	pWndItemKind->AddString( "Raised Pets" );	
	pWndItemKind->AddString( "Jewels" );
	pWndItemKind->AddString( "Cards" );		
	pWndItemKind->AddString( "Boss Orbs" );
	pWndItemKind->AddString( "Boxes" );	
	pWndItemKind->AddString( "Housing" );	
	pWndItemKind->AddString( "Fashion Hair" );		
	pWndItemKind->AddString( "Buff Orbs" );
	pWndItemKind->AddString( "Other" );	// 18
	
	CWndComboBox* pWndJobKind = (CWndComboBox*)GetDlgItem( WIDC_JOB_KIND );	
	pWndJobKind->AddString( "ALL" );		
	pWndJobKind->AddString( "Templar" );	
	pWndJobKind->AddString( "Slayer" );	
	pWndJobKind->AddString( "Mentalist" );		
	pWndJobKind->AddString( "Arcanist" );	
	pWndJobKind->AddString( "Crackshooter" );	
	pWndJobKind->AddString( "Harlequin" );
	pWndJobKind->AddString( "Seraph" );	
	pWndJobKind->AddString( "Forcemaster" ); // 9
	
	pWndItemKind->SetCurSel( 0 );
	pWndJobKind->SetCurSel( 0 );

	CWndStatic* pStatic = (CWndStatic*)GetDlgItem( WIDC_STATIC19 );

	pStatic->SetTitle( "Page 0" );

	for( int i=0; i<18; i++ )
			pWndItemKind->SetItemData( i, i );

	for( int i=0; i<9; i++ )
			pWndJobKind->SetItemData( i, i );

	MoveParentCenter();
} 

BOOL CWndAuctionSub3::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_AUCTION_1, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndAuctionSub3::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndAuctionSub3::OnSize( UINT nType, int cx, int cy ) 
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
}

BOOL CWndAuctionSub3::OnMouseWheel( UINT nFlags, short zDelta, CPoint pt )
{
	return TRUE;
}

void CWndAuctionSub3::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
	LPWNDCTRL pCustom = NULL;
	pCustom = GetWndCtrl( WIDC_STATIC2 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC2)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC2;
			m_bIsGreater = TRUE;
		}
		RefreshFilter();

	}
	pCustom = GetWndCtrl( WIDC_STATIC3 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC3)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC3;
			m_bIsGreater = TRUE;
		}
		RefreshFilter();

	}
	pCustom = GetWndCtrl( WIDC_STATIC4 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC4)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC4;
			m_bIsGreater = TRUE;
		}
		RefreshFilter();

	}		
	pCustom = GetWndCtrl( WIDC_STATIC5 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC5)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC5;
			m_bIsGreater = TRUE;
		}
		RefreshFilter();

	}	
	pCustom = GetWndCtrl( WIDC_STATIC6 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC6)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC6;
			m_bIsGreater = TRUE;
		}
		RefreshFilter();
	}	
	pCustom = GetWndCtrl( WIDC_STATIC7 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC7)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC7;
			m_bIsGreater = TRUE;
		}
		RefreshFilter();
	}
	pCustom = GetWndCtrl( WIDC_STATIC8 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC8)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC8;
			m_bIsGreater = TRUE;
		}
		RefreshFilter();
	}
	pCustom = GetWndCtrl( WIDC_STATIC9 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC9)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC9;
			m_bIsGreater = TRUE;
		}
		RefreshFilter();
	}
	pCustom = GetWndCtrl( WIDC_STATIC10 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC10)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC10;
			m_bIsGreater = TRUE;
		}
		RefreshFilter();
	}
	pCustom = GetWndCtrl( WIDC_STATIC11 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC11)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC11;
			m_bIsGreater = TRUE;
		}
		RefreshFilter();
	}
	pCustom = GetWndCtrl( WIDC_STATIC12 );
	if( PtInRect(&pCustom->rect, point) )
	{
		if(m_nSortType == WIDC_STATIC12)
			m_bIsGreater = !m_bIsGreater;
		else
		{
			m_nSortType = WIDC_STATIC12;
			m_bIsGreater = TRUE;
		}
		RefreshFilter();
	}
} 
void CWndAuctionSub3::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndAuctionSub3::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	CWndListBox*	pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );

	CString strSort = ((CWndEdit*)GetDlgItem( WIDC_EDIT4 ))->GetString();
	CString strlevelmin = ((CWndEdit*)GetDlgItem( WIDC_EDIT5 ))->GetString();
	CString strlevelmax = ((CWndEdit*)GetDlgItem( WIDC_EDIT6 ))->GetString();


	strSort.MakeLower();
	WORD wLvMin = atoi( strlevelmin.GetBuffer(0) );
	WORD wLvMax = atoi( strlevelmax.GetBuffer(0) );

	DWORD dwKind = GetSortData();
	DWORD dwJob	= GetSortJob();

	switch(nID)
	{
	case WIDC_ITEM_KIND:
		{
			if(  message == WNM_SELCHANGE )
				RefreshFilter();
		}
		break;
	case WIDC_LISTBOX1:
		{
			CWndButton*		pWndButton1 = (CWndButton*)GetDlgItem(WIDC_BUTTON1);
			CWndButton*		pWndButton2 = (CWndButton*)GetDlgItem(WIDC_BUTTON2);
			CWndText*		pWndText	= (CWndText*)GetDlgItem( WIDC_TEXT1 );
			m_nSelected					= pWndListBox->GetCurSel();

			for( DWORD i=0; i < m_mapFilter.size(); i++ )
				if(m_nSelected == i && m_mapFilter[i].bBuyable )
				{
					pWndText->SetString( m_mapFilter[i].szdescription );
					if( message == WNM_SELCANCEL )
					{
						CPoint pt = GetMousePoint();
						CRect rect( pt.x-5, pt.y-5 , pt.x+5, pt.y+5 );
						ClientToScreen( &rect );
						ClientToScreen( &pt );
						g_WndMng.PutToolTip_Item( (CItemBase*)m_mapFilter[i].pItem, pt, &rect );
					}
				}
		}
		break;
	case WIDC_BUTTON1:
		{
		///	CWndEdit*		pWndEdit	= (CWndEdit*)GetDlgItem( WIDC_CASH );
			CWndEdit*		pWndEdit1	= (CWndEdit*)GetDlgItem( WIDC_PERIN );
			CWndEdit*		pWndEdit2	= (CWndEdit*)GetDlgItem( WIDC_PENYA );

//			CString str = pWndEdit->GetString();
			int nCash = 0;

			CString str = pWndEdit1->GetString();
			int nPerin = atoi( str.GetBuffer(0) );

			str = pWndEdit2->GetString();
			int nPrice = atoi( str.GetBuffer(0) );

			for( DWORD i=0; i < m_mapFilter.size(); i++ )
			{
				if(m_nSelected == i)
				{
					g_DPlay.SendAuctionBid( m_mapFilter[i].dwId, nCash, nPerin, nPrice );
					ReqSearch( wLvMin, wLvMax, dwKind, dwJob, (LPTSTR)strSort.GetString() );
				}
			}
				
		}
		break;	
	case WIDC_BUTTON2:
		{
			for( DWORD i=0; i < m_mapFilter.size(); i++ )
			{
				if(m_nSelected == i)
				{
					g_DPlay.SendAuctionBuy( m_mapFilter[i].dwId );
					ReqSearch( wLvMin, wLvMax, dwKind, dwJob, (LPTSTR)strSort.GetString() );
				}
			}
		}
		break;
	case WIDC_BUTTON3:
		{
			for( DWORD i=0; i < m_mapFilter.size(); i++ )
			{
				if(m_nSelected == i)
				{
					g_DPlay.SendAuctionFollow( m_mapFilter[i].dwId );
					m_mapFilter[i].bFollow = !m_mapFilter[i].bFollow;
				}
			}
		}
		break;
	case WIDC_BUTTON4: // SEARCH
		{
				ReqSearch( wLvMin, wLvMax, dwKind, dwJob, (LPTSTR)strSort.GetString() );
		}
		break;
		case WIDC_BUTTON5:
		{
			CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );
			if( pWndAuctionTotal->m_dwPage )
				pWndAuctionTotal->m_dwPage--;

			CWndStatic* pStatic = (CWndStatic*)GetDlgItem( WIDC_STATIC19 );

			CString str;
			str.Format( "Page %d", pWndAuctionTotal->m_dwPage );
			pStatic->SetTitle( str );

			ReqSearch( wLvMin, wLvMax, dwKind, dwJob, (LPTSTR)strSort.GetString() );
		}
		break;
		case WIDC_BUTTON6:
		{
			CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );
			pWndAuctionTotal->m_dwPage++;

			CWndStatic* pStatic = (CWndStatic*)GetDlgItem( WIDC_STATIC19 );

			CString str;
			str.Format( "Page %d", pWndAuctionTotal->m_dwPage );
			pStatic->SetTitle( str );

			ReqSearch( wLvMin, wLvMax, dwKind, dwJob, (LPTSTR)strSort.GetString() );
		}
		break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 
DWORD CWndAuctionSub3::GetSortData()
{
	CWndComboBox* pWndItemKind = (CWndComboBox*)GetDlgItem( WIDC_ITEM_KIND );
	DWORD dwItemKind = pWndItemKind->GetItemData( pWndItemKind->GetCurSel() );

	DWORD dwSortData = FILTER_FAV;


	switch(dwItemKind)
	{
		case 1:		dwSortData |= FILTER_ARMOR;			break;
		case 2:		dwSortData |= FILTER_SHIELD;		break;
		case 3:		dwSortData |= FILTER_WEAPON;		break;
		case 4:		dwSortData |= FILTER_FASHION;		break;
		case 5:		dwSortData |= FILTER_WING_MASK;		break;
		case 6:		dwSortData |= FILTER_CLOAKS;		break;
		case 7:		dwSortData |= FILTER_FLY;			break;
		case 8:		dwSortData |= FILTER_BUFFPETS;		break;
		case 9:		dwSortData |= FILTER_RAISED_PETS;	break;
		case 10:	dwSortData |= FILTER_JEWELS;		break;
		case 11:	dwSortData |= FILTER_CARDS;			break;
		case 12:	dwSortData |= FILTER_BOSS_ORBS;		break;
		case 13:	dwSortData |= FILTER_BOXES;			break;
		case 14:	dwSortData |= FILTER_HOUSING;		break;
		case 15:	dwSortData |= FILTER_HAIRS;			break;
		case 16:	dwSortData |= FILTER_BUFF_ORBS;		break;
		case 17:	dwSortData |= FILTER_OTHER;			break;
	}


	return dwSortData;
}
DWORD CWndAuctionSub3::GetSortJob()
{

	CWndComboBox* pWndJobKind = (CWndComboBox*)GetDlgItem( WIDC_JOB_KIND );
	DWORD dwJobKind = pWndJobKind->GetItemData( pWndJobKind->GetCurSel() );

	DWORD dwSortJob = FILTER_ALL;

	switch(dwJobKind)
	{
		case 1:		dwSortJob |= FILTER_TEMPLAR;		break;
		case 2:		dwSortJob |= FILTER_SLAYER;			break;
		case 3:		dwSortJob |= FILTER_MENTALIST;		break;
		case 4:		dwSortJob |= FILTER_ARCANIST;		break;
		case 5:		dwSortJob |= FILTER_CRACKSHOOTER;	break;
		case 6:		dwSortJob |= FILTER_HARLEQUIN;		break;
		case 7:		dwSortJob |= FILTER_SERAPH;			break;
		case 8:		dwSortJob |= FILTER_FORCEMASTER;	break;
	}

	return dwSortJob;
}

void CWndAuctionSub3::ReqSearch( WORD wLvMin, WORD wLvMax, DWORD dwSortType, DWORD dwSortJobType, LPTSTR szSort )
{

	CWndAuctionTotal* pWndAuctionTotal = (CWndAuctionTotal*)g_WndMng.GetApplet( APP_AUCTION );
	if( !pWndAuctionTotal )
		return;

	pWndAuctionTotal->wLvMin = wLvMin;
	pWndAuctionTotal->wLvMax = wLvMax;
	pWndAuctionTotal->dwKind = dwSortType;
	pWndAuctionTotal->dwJob = dwSortJobType;
	lstrcpy( pWndAuctionTotal->szSort, (LPCSTR)szSort );

	pWndAuctionTotal->bSearch = true;
}

#endif
