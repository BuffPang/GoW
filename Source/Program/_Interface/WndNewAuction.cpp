#include "stdafx.h"
#include "resData.h"

#include "WndManager.h"
#include "DPClient.h"
#include "defineText.h"
#include "defineItem.h"
#include "AppDefine.h"
#include "defineItemType.h"
#include "WndNewAuction.h"
extern CDPClient g_DPlay;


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
//bool SearchItem = false;

//int sTitle2[99];
bool CompNum_Greater1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.pItem->m_nItemNum > second.pItem->m_nItemNum;
}
bool CompNum_Smaller1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.pItem->m_nItemNum > second.pItem->m_nItemNum;
}
bool CompPrice_Greater1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPrice > second.nPrice;
}
bool CompPrice_Smaller1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPrice < second.nPrice;
}
bool CompPerin_Greater1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPricePerin > second.nPricePerin;
}
bool CompPerin_Smaller1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPricePerin < second.nPricePerin;
}
bool CompCash_Greater1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPriceCash > second.nPriceCash;
}
bool CompCash_Smaller1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nPriceCash < second.nPriceCash;
}

bool CompName_Greater1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	if(strcmp( first.szPlayer, second.szPlayer) < 0)
		return true;
	else
		return false;
}
bool CompName_Smaller1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	if(strcmp( first.szPlayer, second.szPlayer) > 0)
		return true;
	else
		return false;
}
bool CompNameOffer_Greater1( AUCTIONPROP& first, AUCTIONPROP& second )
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
bool CompNameOffer_Smaller1( AUCTIONPROP& first, AUCTIONPROP& second )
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
bool CompItemName_Greater1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	if(strcmp( first.pItem->GetName(), second.pItem->GetName()) < 0)
		return true;
	else
		return false;
}
bool CompItemName_Smaller1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	if(strcmp( first.pItem->GetName(), second.pItem->GetName()) > 0)
		return true;
	else
		return false;
}
bool CompTime_Greater1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nEnd > second.nEnd;
}
bool CompTime_Smaller1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.nEnd < second.nEnd;
}
bool CompDirectBuy_Greater1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.bDirectBuy > second.bDirectBuy;
}
bool CompDirectBuy_Smaller1( AUCTIONPROP& first, AUCTIONPROP& second )
{
	return first.bDirectBuy < second.bDirectBuy;
}
BOOL CWndConsigment::LoadPropFlyffPiece_Inc( void )
{
	/*
	CScript script;
	if( script.Load( _T( "propFlyffpiece.inc" ) ) == FALSE )
	{
		Error("Error : %s file not Found","propFlyffpiece.inc");
		ExitProcess(0);
		return FALSE;
	}
	CString nTitle;
	DWORD dwParentID = script.GetNumber(); // ID;//parent or not
	while( script.tok != FINISHED )
	{
		script.GetToken(); // {
		int nBlock = 1;
		while( nBlock > 0 && script.tok != FINISHED )
		{
			script.GetToken();
			if( script.Token == _T( "{" ) )
			{
				++nBlock;
			}
			else if( script.Token == _T( "}" ) )
			{
				--nBlock;
			}
			else if( script.Token == _T( "parent" ) )
			{
				script.GetToken(); // (
				TreeID[dwParentID] = script.GetNumber();//Parent ID
				script.GetToken(); // )
				script.GetToken(); // ;
			}
			else if( script.Token == _T( "title" ) )
			{
				script.GetToken(); // ( 
				script.GetToken(); // Text
				script.Token.TrimRight();
				sTitle[dwParentID] = (LPCSTR)script.Token;
				script.GetToken(); // )
				script.GetToken(); // ;
			}
			else if( script.Token == _T( "type1" ) )
			{
				script.GetToken(); // (
				FilterType1[dwParentID] = script.GetNumber();
				script.GetToken(); // ) 
				script.GetToken(); // ;
			}
			else if( script.Token == _T( "type2" ) )
			{
				script.GetToken(); // (
				FilterType2[dwParentID] = script.GetNumber();//Filter by Type2
				script.GetToken(); // )
				script.GetToken(); // ;
			}
		}
		dwParentID = script.GetNumber(); // ID

		if(dwParentID > 0)
		   TreeMaxID = dwParentID;
	}
	*/
	return TRUE;
	
}


#ifdef __CONSIGNMENT




CWndConsigment::CWndConsigment() 
{
	/*
	dwTextureAlpha = 255;
    m_strKeyword = NULL;
	pTexFlyForFun = NULL;
	TextColor = 0xffffffff;
	m_nChoiceNum = -1;

    for(int i=0; i<MAX_STRING_TREE;i++)
    {
	   TreeID[i] = 0;
    }
	*/
}

CWndConsigment::~CWndConsigment() 
{
}
void CWndConsigment::OnDestroy()
{
}
void CWndConsigment::OnDraw( C2DRender* p2DRender ) 
{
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
					dwColor = D3DCOLOR_ARGB( 255, 255, 255, 255 );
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
//////////////////////////////////////////////////////////////////////////
void CWndConsigment::OnInitialUpdate()
{ 
	
	CWndNeuz::OnInitialUpdate(); 
	if( !g_eLocal.GetState( EVE_AUCTIONHOUSE ) )
		Destroy();

    /*

	dwTextureAlpha = 255;
	TextColor = 0xffffffff;
	

	pWndTreeCtrl = (CWndTreeCtrl*)GetDlgItem( WIDC_TREECTRL1 );
	pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );

	pWndListBox->m_nLineSpace = 10;
	pWndListBox->m_IsNewFlyffPiece = true;
	pWndListBox->m_IsNewVersion = true;

    for(int i=0;i<MAX_FLYFFPIECE;i++)
	{
       vector<AUCTIONPROP>::iterator iter;

//	  pPieceItem = (iter->nPrice);
       //pPieceItem =  prj.GetItemProp( pPiece->dwID );//Pay ID
      // pPieceCond =  prj.GetItemProp( pPiece->dwFlyffCoupon );//Condition ID
	}
	for(int i=0;i<TreeMaxID+1;i++)
	{
       if(i != 0)
	   {
		  if(TreeID[i] == NULL)
	         lpTreeFILTER[i] = pWndTreeCtrl->InsertItem( NULL,sTitle[i],i, TRUE, FALSE);
		  else if(TreeID[i] != NULL) 
	         pWndTreeCtrl->InsertItem( lpTreeFILTER[TreeID[i]],sTitle[i],i, TRUE, FALSE);
	   }
	}

	pWndTreeCtrl->SetCurSel(sTitle[0]);
*/
	
} 
// Ã³À½ ÀÌ ÇÔ¼ö¸¦ ºÎ¸£¸é À©µµ°¡ ¿­¸°´Ù.
BOOL CWndConsigment::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	//LoadPropFlyffPiece_Inc();
	// Daisy¿¡¼­ ¼³Á¤ÇÑ ¸®¼Ò½º·Î À©µµ¸¦ ¿¬´Ù.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_AUCTION, WBS_MOVE, CPoint( 0, 0 ), pWndParent );

} 
BOOL CWndConsigment::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	/*
	switch(nID) 
	{
		case WIDC_TREECTRL1:
		{
			//SearchItem = true;

			CWndButton* pButton = (CWndButton*)GetDlgItem(WIDC_BUTTON6);
			pButton->EnableWindow(FALSE);
			m_nChoiceNum = -1;
			pWndListBox->ResetContent();

			LPTREEELEM lpTreeElem = (LPTREEELEM)pLResult;
			if(lpTreeElem)
			{
				m_strKeyword = lpTreeElem->m_strKeyword;
				for(int i=0;i<MAX_FLYFFPIECE;i++)
				{
                    if(i>0)
				    {
				        pPiece= prj.GetFlyffPieceByGrade(i);
				        pPieceItem =  prj.GetItemProp( pPiece->dwID );//Pay ID
				        pPieceCond =  prj.GetItemProp( pPiece->dwFlyffCoupon );//Condition ID

				        if( pPiece->Index >0 )
				        {
						   for(int z=0;z<TreeMaxID+1;z++)
						   {
						      if(m_strKeyword == sTitle[z])
						      {
								 if(TreeID[z] == NULL)
								 {
					                 dwTextureAlpha = 255;
					                 TextColor = 0xffffffff;
								 } else {
					                 dwTextureAlpha = 0;
					                 TextColor = 0x00000000;
								 }

						         if((pPieceItem->dwSubCategory == FilterType2[z]) && (TreeID[z] != NULL))
						         {
							        pWndListBox->AddItemPropPiece(pPieceItem,pPieceCond,pPiece->dwProvidecount,pPiece->dwFlyffCouponcount);
							     }
							  }
						   }
						}
					}
				}
			}
			break;
		}
		///
		case WIDC_BUTTON6:
			{
			    CWndButton* pButton = (CWndButton*)GetDlgItem(WIDC_BUTTON6);
			    if(m_nChoiceNum > -1)
			    {
				       g_DPlay.SendFlyffPiece(
					   pWndListBox->pPiecePayProp->dwID,
					   pWndListBox->pPiecePayNum,
					   pWndListBox->pPieceCondProp->dwID,
					   pWndListBox->pPieceCondNum);
				}
				pButton->EnableWindow(FALSE);

			  break;
			}
		case WIDC_BUTTON7:
			Destroy();
			break;

		case WIDC_LISTBOX1:
			CWndButton* pButton = (CWndButton*)GetDlgItem(WIDC_BUTTON6);
		    pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX1 );
			int nCurSel = pWndListBox->GetCurSel();
			if( nCurSel != -1 )
			{
				pButton->EnableWindow(TRUE);
				m_nChoiceNum = nCurSel;
			}
			break;
	}
	*/
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
}
/////////////////////////
BOOL CWndConsigment::Process()
{
	if( dwTickUpdate < GetTickCount() )
	{
		if( dwTickAuction < GetTickCount() || bSearch == true )
		{
			//CWndTabCtrl* pWndTabCtrl = (CWndTabCtrl*)GetDlgItem( WIDC_TABCTRL1 );
			if( wLvMin || wLvMax || dwKind || dwJob || szSort != NULL )
			{
				g_DPlay.SendAuctionReqList( wLvMin, wLvMax, dwKind, dwJob, szSort );
			}
		//	else if( pWndTabCtrl->GetCurSel() == 1 )
			{
				g_DPlay.SendAuctionReqList( 0 , 0, FILTER_PLAYER,0, "" );
			}
			//else if( pWndTabCtrl->GetCurSel() == 2 )
			{
				g_DPlay.SendAuctionReqList( 0 , 0, FILTER_FAV,0, "" );
			}
//			else
			{
				g_DPlay.SendAuctionReqList( 0 , 0, 0,0, "" );
			}
		}
		dwTickUpdate = GetTickCount()+300;
	}

return TRUE;
}
void CWndConsigment::ReqSearch( WORD wLvMin, WORD wLvMax, DWORD dwSortType, DWORD dwSortJobType, LPTSTR szSort )
{

	CWndConsigment* pWndAuctionTotal = (CWndConsigment*)g_WndMng.GetApplet( APP_AUCTION );
	if( !pWndAuctionTotal )
		return;

	pWndAuctionTotal->wLvMin = wLvMin;
	pWndAuctionTotal->wLvMax = wLvMax;
	pWndAuctionTotal->dwKind = dwSortType;
	pWndAuctionTotal->dwJob = dwSortJobType;
	lstrcpy( pWndAuctionTotal->szSort, (LPCSTR)szSort );

	pWndAuctionTotal->bSearch = true;

}
void CWndConsigment::RefreshItemList( vector<AUCTIONPROP> m_tmp )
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

void CWndConsigment::RefreshFilter()
{
	m_mapFilter = m_mapItem;
	Sort();		
}
void CWndConsigment::Sort()
{
	if(m_mapFilter.size() > 1)
	{
		switch(m_nSortType)
		{
			case WIDC_STATIC3:		// Å¸ÀÔ
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNum_Greater1);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNum_Smaller1);
				break;
			case WIDC_STATIC4:		// ¾ÆÀÌÅÛ¸í
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompItemName_Greater1);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompItemName_Smaller1);
				break;
			case WIDC_STATIC5:		// ³²Àº½Ã°£
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Greater1);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Smaller1);
				break;
			case WIDC_STATIC6:		// ¼³Ä¡
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompCash_Greater1);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompCash_Smaller1);
				break;
			case WIDC_STATIC7:		// ³²Àº½Ã°£
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPerin_Greater1);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPerin_Smaller1);
				break;
			case WIDC_STATIC8:		// ³²Àº½Ã°£
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPrice_Greater1);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompPrice_Smaller1);
				break;
			case WIDC_STATIC9:		// ¼³Ä¡
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompName_Greater1);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompName_Smaller1);
				break;
			case WIDC_STATIC10:		// ¼³Ä¡
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNameOffer_Greater1);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompNameOffer_Smaller1);
				break;
			case WIDC_STATIC11:		// ¼³Ä¡
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Greater1);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompTime_Smaller1);
				break;
			case WIDC_STATIC12:		// ¼³Ä¡
				if(m_bIsGreater)
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompDirectBuy_Greater1);
				else
					std::sort( m_mapFilter.begin(), m_mapFilter.end(), CompDirectBuy_Smaller1);
				break;
		};
	}
}
BOOL CWndConsigment::ErroRecebido(DWORD LogID)
{
		 return TRUE;
}

/***********/
void CWndListBox::PaintListBoxM(C2DRender* p2DRender,CPoint& pt,CPtrArray& ptrArray) 
{
/*
	LPLISTITEM pListItem;
	for(int i = 0; i < ptrArray.GetSize(); i++)
	{
		pListItem = (LPLISTITEM)ptrArray.GetAt(i);
		if( pListItem->m_bIsVisible == FALSE )
			continue;

		CTexture* pTest2[10];
		pTest2[0] = CWndBase::m_textureMng.AddTexture(D3DDEVICE,MakePath( DIR_ITEM,pListItem->pItemProp->szIcon),0xffff00ff);
		pTest2[1] = CWndBase::m_textureMng.AddTexture(D3DDEVICE,MakePath( DIR_ITEM,pListItem->pItemCondition1->szIcon),0xffff00ff);

		int nScrollBarWidth = IsWndStyle( WBS_VSCROLL ) ? m_wndScrollBar.GetClientRect().Width() : 0;
		CSize size = p2DRender->m_pFont->GetTextExtent_EditString( pListItem->m_strWord );
		pListItem->m_rect.left = pt.x;
		pListItem->m_rect.top = pt.y;
		pListItem->m_rect.right = 2+ pt.x + m_rectWindow.Width() - nScrollBarWidth;
		pListItem->m_rect.bottom = 2+ pt.y + m_nFontHeight;

		/****//*
		if( pListItem->m_bIsValid == TRUE )
		{
			if( i == m_nCurSelect )
			{
				   pPiecePayProp = pListItem->pItemProp;
				   pPieceCondProp = pListItem->pItemCondition1;
				   pPiecePayNum = pListItem->m_strCondNum1;
				   pPieceCondNum = pListItem->m_strCondNum2;

				   CRect dwRect = pListItem->m_rect;
				   CRect m_dwRect = CRect(dwRect.left,dwRect.top + 3,dwRect.right,dwRect.bottom);

			   	   p2DRender->RenderFillRect(m_dwRect,D3DCOLOR_ARGB(80,0,160,0));
			   	   p2DRender->RenderRect(m_dwRect,D3DCOLOR_ARGB(255,0,160,0));
			   	   pListItem->m_strWord.SetColor( D3DCOLOR_ARGB(255,255,255,255) );
			}
			else
			{
				CPoint point = GetMousePoint();
				if( pListItem->m_rect.PtInRect( point ) == TRUE )
				{
					pListItem->m_strWord.SetColor( D3DCOLOR_ARGB(255,255,255,255) );
				}
				else
					pListItem->m_strWord.SetColor( m_nFontColor );
			}
		    p2DRender->TextOut_EditString( 45 + m_nLeftMargin + pt.x, pt.y, pListItem->m_strWord );
		}
		else
		{
	      pListItem->m_strWord.SetColor( m_dwInvalidColor );
		  p2DRender->TextOut_EditString( m_nLeftMargin + pt.x, pt.y, pListItem->m_strWord );
		}
		if(m_IsNewVersion == true)
		{
			if(i == 0)
			{
				CPoint point1 = CPoint(pListItem->m_rect.left,pListItem->m_rect.top + 3);
				CPoint point2 = CPoint(pListItem->m_rect.right,pListItem->m_rect.top + 3);//
				p2DRender->RenderLine(point1,point2,D3DCOLOR_ARGB(180,180,180,180));
			}

			CPoint point1 = CPoint(pListItem->m_rect.left,pListItem->m_rect.bottom);
			CPoint point2 = CPoint(pListItem->m_rect.right + 2,pListItem->m_rect.bottom);
			p2DRender->RenderLine(point1,point2,D3DCOLOR_ARGB(180,180,180,180));

			/**//*
			point1 = CPoint(pListItem->m_rect.left + 210,pListItem->m_rect.top);
			point2 = CPoint(pListItem->m_rect.left + 210,pListItem->m_rect.bottom);

			p2DRender->RenderLine(point1,point2,D3DCOLOR_ARGB(180,180,180,180));

			point1 = CPoint(pListItem->m_rect.left + 281,pListItem->m_rect.top);
			point2 = CPoint(pListItem->m_rect.left + 281,pListItem->m_rect.bottom);

			p2DRender->RenderLine(point1,point2,D3DCOLOR_ARGB(180,180,180,180));

			point1 = CPoint(pListItem->m_rect.left + 360,pListItem->m_rect.top);
			point2 = CPoint(pListItem->m_rect.left + 360,pListItem->m_rect.bottom);

			p2DRender->RenderLine(point1,point2,D3DCOLOR_ARGB(180,180,180,180));
		}
///////////////////////////////

		CPoint point1;
//Pay Icon
		 point1 = CPoint(m_nLeftMargin + pListItem->m_rect.left + 2,pListItem->m_rect.top + 4);
		 p2DRender->RenderTexture(point1,pTest2[0],255);
/////////////////TooltipItem///////////////
		CItemElem* pItemElemPay = new CItemElem;
		pItemElemPay->m_dwItemId = pListItem->pItemProp->dwID;
		pItemElemPay->m_nItemNum = (short)pListItem->pItemProp->dwNum;

		CPoint ptMouse = GetMousePoint();
 		CRect rect = CRect(point1.x,point1.y,point1.x + 32,point1.y+32);
 		if(rect.PtInRect(ptMouse))
 		{
		       ClientToScreen( &ptMouse );
		       ClientToScreen( &rect );
		       g_WndMng.PutToolTip_Item( (CItemBase*)pItemElemPay, ptMouse, &rect );
 		}
//Pay Name
//////////////////////////////////////////////////////////
		CString strItemName;
		strItemName.Format("%s", pListItem->pItemProp->szName);
 		strItemName.TrimRight();
		
		if( strItemName.GetLength() > 23 )
		{
			int	nReduceCount = 0;
			for( nReduceCount=0; nReduceCount <23; )
			{
				if( IsDBCSLeadByte( strItemName[ nReduceCount ] ) )
					nReduceCount+=2; 
				else
					nReduceCount++;
			}
			strItemName = strItemName.Left( nReduceCount );
			strItemName+="...";
		}
		p2DRender->TextOut(point1.x + 40,point1.y + 8,1.0f,1.0f,strItemName,0xFFFFFFFF); 
//Pay Lv
		 CString pLv;
		 pLv.Format("%d",pListItem->pItemProp->dwLimitLevel1);
		 p2DRender->TextOut(point1.x + 239,point1.y + 8,1.0f,1.0f,pLv,0xFFFFFFFF);
 ///////////////////////////////////////////////
//Condition Icon
 		 point1 = CPoint(m_nLeftMargin + pListItem->m_rect.left + 307,pListItem->m_rect.top+4);
		 p2DRender->RenderTexture(point1,pTest2[1],255);

/*************TooltipItem Condition (não Oficial)**********************//*
		CItemElem* pItemElemCond = new CItemElem;
		pItemElemCond->m_dwItemId = pListItem->pItemCondition1->dwID;
		pItemElemCond->m_nItemNum = (short)pListItem->pItemCondition1->dwNum;
 		rect = CRect(point1.x,point1.y,point1.x + 32,point1.y+32);
 		if(rect.PtInRect(ptMouse)) 
		{
		       ClientToScreen( &ptMouse );
		       ClientToScreen( &rect );
		       g_WndMng.PutToolTip_Item( (CItemBase*)pItemElemCond, ptMouse, &rect );
 		}
/*************************************************************************//*
//Condition Quantidade
		 CString pQuant;
		 pQuant.Format("%d",pListItem->m_strCondNum2);
		 p2DRender->TextOut(point1.x + 80,point1.y + 8,1.0f,1.0f,pQuant,0xFFFFFFFF);

		pt.y += m_nFontHeight;
	}
	*/
}
#endif