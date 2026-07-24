#include "stdafx.h"
#include "ResData.h"
#include "WndGuildTabWar.h"
#include "WndGuildWarDecl.h"
#include "WndGuildWarGiveUp.h"
#include "WndGuildWarPeace.h"
#include "defineText.h"
#include "DPClient.h"
#include "defineObj.h"
#if __VER >= 11 // __SYS_PLAYER_DATA
#include "playerdata.h"
#endif	// __SYS_PLAYER_DATA
extern	CDPClient	g_DPlay;
#ifdef __FUSION_ELEM
#include "WndFusionElement.h"
CWndFusionElem::CWndFusionElem()
{
	SetPutRegInfo( FALSE );
	memset( &m_pItemElem, 0, sizeof(CItemBase*)*2 );
	memset( &m_Rect, 0, sizeof(CRect)*2 );
	m_pSfx = NULL;
}

CWndFusionElem::~CWndFusionElem()
{
	if( m_pSfx )
		m_pSfx->Delete();		
}

void CWndFusionElem::OnDraw( C2DRender* p2DRender )
{
	for( int i=0; i<2; i++ )
	{
		if( m_pItemElem[i] && m_pItemElem[i]->GetTexture() )
		{
			m_pItemElem[i]->GetTexture()->Render( p2DRender, m_Rect[i].TopLeft(), 255 );
			CRect hitrect = m_Rect[i];
			CPoint point = GetMousePoint();
			if( m_Rect[i].PtInRect( point ) )
			{
				CPoint point2 = point;
				ClientToScreen( &point2 );
				ClientToScreen( &hitrect );
				
				g_WndMng.PutToolTip_Item( (CItemBase*)m_pItemElem[i], point2, &hitrect );
			}
		}
	}	
}

void CWndFusionElem::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate(); 

	CWndInventory* pWndInventory = (CWndInventory*)g_WndMng.CreateApplet( APP_INVENTORY );
	
	CRect rcInventory	= pWndInventory->GetWindowRect( TRUE );
	CRect rcVendor = GetWindowRect( TRUE );
	CPoint ptInventory	= rcInventory.TopLeft();
	CPoint point;
	if( ptInventory.x > m_pWndRoot->GetWndRect().Width() / 2 )
		point	= ptInventory - CPoint( rcVendor.Width(), 0 );
	else
		point	= ptInventory + CPoint( rcInventory.Width(), 0 );

	Move( point );

	GetDlgItem( WIDC_STATIC1 )->SetTitle( "Arme Upgrade" );
	GetDlgItem( WIDC_STATIC2 )->SetTitle( "Secondaire" );
	LPWNDCTRL pCustom = NULL;
	pCustom = GetWndCtrl( WIDC_STATIC5 );
	m_Rect[0] = pCustom->rect;
	pCustom = GetWndCtrl( WIDC_STATIC6 );
	m_Rect[1] = pCustom->rect;
} 

BOOL CWndFusionElem::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_FUSION_ELEM, 0, 0, pWndParent );
}

BOOL CWndFusionElem::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase );
}

void CWndFusionElem::OnSize( UINT nType, int cx, int cy )
{
	CWndNeuz::OnSize( nType, cx, cy );
}
void CWndFusionElem::OnLButtonDown( UINT nFlags, CPoint point ) 
{

}
BOOL CWndFusionElem::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame =  pShortcut->m_pFromWnd->GetFrameWnd();
	if( !( pShortcut->m_dwShortcut == SHORTCUT_ITEM ) && !( pWndFrame->GetWndId() == APP_INVENTORY ) )
		return FALSE;
	
	if( g_pPlayer->m_Inventory.IsEquip( pShortcut->m_dwId ) )
	{
		g_WndMng.PutString( prj.GetText(TID_GAME_EQUIPPUT), NULL, prj.GetTextColor(TID_GAME_EQUIPPUT) );
		SetForbid( TRUE );
		return FALSE;
	}
		
	CItemElem* pItemElem  = (CItemElem*)g_pPlayer->GetItemId( pShortcut->m_dwId );
	if(pItemElem == NULL)
		return FALSE;
	if( PtInRect(&m_Rect[0], point) )
	{
		if( pItemElem->GetProp()->dwItemKind1 != IK1_WEAPON  )
		{
			g_WndMng.PutString( "Item is not a Weapon", NULL, prj.GetTextColor(TID_PIERCING_POSSIBLE_ITEM) );
			return FALSE;
		}
		
		if( m_pItemElem[0] )
			m_pItemElem[0]->SetExtra( 0 );

		pItemElem->SetExtra( 1 );
		m_pItemElem[0]	= pItemElem;	
		
		if( m_pItemElem[1] )
		{
			m_pItemElem[1]->SetExtra( 0 );
			m_pItemElem[1] = NULL;
		}
	}
	else
	if( PtInRect(&m_Rect[1], point) )
	{
		if( m_pItemElem[0] )
		{
			if( pItemElem->GetProp()->dwItemKind1 != IK1_WEAPON   )
			{
				g_WndMng.PutString( "Item is not a Weapon." , NULL, prj.GetTextColor(TID_SBEVE_NOTUSEITEM) );
				return FALSE;
			}
			if( m_pItemElem[1] )
				m_pItemElem[1]->SetExtra( 0 );

			pItemElem->SetExtra( 1 );
			m_pItemElem[1]	= pItemElem;
		}
	}

	return TRUE;
}

BOOL CWndFusionElem::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	switch( nID )
	{
	case WIDC_OK:
		{
			if( m_pItemElem[0] && m_pItemElem[1] )
				g_DPlay.SendFusionElem( m_pItemElem[0]->m_dwObjId, m_pItemElem[1]->m_dwObjId );
			else
			{
				g_WndMng.PutString("You have to add a Item bevore you press Okay", NULL, prj.GetTextColor(TID_GAME_EQUIPPUT) );
				return FALSE;
			}
			Destroy();
		}
		break;
	case WIDC_CLOSE: Destroy(); break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
}

void CWndFusionElem::OnDestroy( void )
{
	if( m_pItemElem[0] )
		m_pItemElem[0]->SetExtra( 0 );
	if( m_pItemElem[1] )
		m_pItemElem[1]->SetExtra( 0 );
}
void CWndFusionElem::OnRButtonUp( UINT nFlags, CPoint point )
{
	if( m_pItemElem[0] && PtInRect(&m_Rect[0], point) )
	{
		m_pItemElem[0]->SetExtra( 0 );
		m_pItemElem[0] = NULL;
	}
	else
	if( m_pItemElem[1] && PtInRect(&m_Rect[1], point) )
	{
		m_pItemElem[1]->SetExtra( 0 );
		m_pItemElem[1] = NULL;
	}
}
#endif