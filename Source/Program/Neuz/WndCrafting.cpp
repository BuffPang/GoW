#include "stdafx.h"
#include "AppDefine.h"
#include "WndCrafting.h"
#include "DPClient.h"
extern	CDPClient	g_DPlay;

#ifdef __CRAFTING_NEW
CWndCrafting::CWndCrafting()
{
	m_pCraftingMaterial[0] = NULL;
	m_pCraftingMaterial[1] = NULL;
	m_pCraftingMaterial[2] = NULL;
	
    m_nDelay = 2; 
	m_fGaugeRate = 0;

	m_nSmeltWidth = -1;
	m_pVBSmeltGauge = NULL;
	m_bVBSmeltGauge = FALSE;
	m_bStart = FALSE;
	m_dwStartTime = m_dwEndTime = 0xff000000;


}

HRESULT CWndCrafting::RestoreDeviceObjects()
{
	CWndBase::RestoreDeviceObjects();

	m_pApp->m_pd3dDevice->CreateVertexBuffer( sizeof( TEXTUREVERTEX2 ) * 3 * 6, D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, D3DFVF_TEXTUREVERTEX2, D3DPOOL_DEFAULT, &m_pVBSmeltGauge, NULL );
	m_nSmeltWidth = -1;
	m_texGauEmptyNormal.SetInvalidate(m_pApp->m_pd3dDevice); 

	return S_OK;
}
HRESULT CWndCrafting::InvalidateDeviceObjects()
{
	CWndBase::InvalidateDeviceObjects();
	SAFE_RELEASE( m_pVBSmeltGauge );
	m_texGauEmptyNormal.Invalidate(); 
	return S_OK;
}
HRESULT CWndCrafting::DeleteDeviceObjects()
{
	CWndBase::DeleteDeviceObjects();
	return InvalidateDeviceObjects();
}
void CWndCrafting::OnDestroy()
{
	if(m_pCraftingMaterial[0])
		m_pCraftingMaterial[0]->SetExtra(0);

	if(m_pCraftingMaterial[1])
		m_pCraftingMaterial[1]->SetExtra(0);

	if(m_pCraftingMaterial[2])
		m_pCraftingMaterial[2]->SetExtra(0);
}

CWndCrafting::~CWndCrafting()
{
	if(m_pCraftingMaterial[0])
		m_pCraftingMaterial[0]->SetExtra(0);

	if(m_pCraftingMaterial[1])
		m_pCraftingMaterial[1]->SetExtra(0);

	if(m_pCraftingMaterial[2])
		m_pCraftingMaterial[2]->SetExtra(0);
}

BOOL CWndCrafting::Process()
{
	if(m_bStart && m_pCraftingMaterial[0] && m_pCraftingMaterial[1] && m_pCraftingMaterial[2])
	{
		m_fGaugeRate = static_cast<float>(g_tmCurrent - m_dwStartTime) / static_cast<float>(m_dwEndTime - m_dwStartTime);
		
		if(m_dwEndTime < g_tmCurrent)
		{
			m_bStart = FALSE;
			m_dwStartTime = 0xff000000;
			m_dwEndTime = 0xff000000;

			g_DPlay.SendCrafting(m_pCraftingMaterial[0]->m_dwObjId, m_pCraftingMaterial[1]->m_dwObjId, m_pCraftingMaterial[2]->m_dwObjId, m_pCraftingMaterial[0]->GetExtra(), m_pCraftingMaterial[1]->GetExtra(), m_pCraftingMaterial[2]->GetExtra());
			m_pCraftingMaterial[0] ? m_pCraftingMaterial[0]->SetExtra(0) : NULL ;
			m_pCraftingMaterial[0] = NULL;
			m_pCraftingMaterial[1] ? m_pCraftingMaterial[1]->SetExtra(0) : NULL;
			m_pCraftingMaterial[1] = NULL;
			m_pCraftingMaterial[2] ? m_pCraftingMaterial[2]->SetExtra(0) : NULL;
			m_pCraftingMaterial[2] = NULL;
			Destroy();
		}
	}
	else
	{
		m_dwStartTime = 0xff000000;
		m_dwEndTime = 0xff000000;
	}

	return TRUE;
}

void CWndCrafting::OnDraw(C2DRender* p2DRender)
{
    if( m_bStart )
	{
		static CRect rectStaticTemp;
		LPWNDCTRL lpStatic = GetWndCtrl( WIDC_PC_DELAY );
		rectStaticTemp.TopLeft().y = lpStatic->rect.top+2;
		rectStaticTemp.TopLeft().x = lpStatic->rect.left+2;
		rectStaticTemp.BottomRight().y = lpStatic->rect.bottom;
		int nGaugeWidth(lpStatic->rect.left + static_cast<int>(static_cast<float>(lpStatic->rect.right - lpStatic->rect.left) * m_fGaugeRate));
		nGaugeWidth = nGaugeWidth < lpStatic->rect.right ? nGaugeWidth : lpStatic->rect.right;
		rectStaticTemp.BottomRight().x = nGaugeWidth;
		assert(m_pVBSmeltGauge != NULL);
		m_pTheme->RenderGauge(p2DRender, &rectStaticTemp, 0xff000000, m_pVBSmeltGauge, &m_texGauEmptyNormal);
	}



	TCHAR szTemp[32];
	CTexture* m_pTexture1 = NULL;
	CTexture* m_pTexture2 = NULL;
	CTexture* m_pTexture3 = NULL;
	if(m_pCraftingMaterial[0])
		m_pTexture1 = m_textureMng.AddTexture(g_Neuz.m_pd3dDevice, MakePath( DIR_ITEM, m_pCraftingMaterial[0]->GetProp()->szIcon), 0xFFFF00FF);
	if(m_pCraftingMaterial[1])
		m_pTexture2 = m_textureMng.AddTexture(g_Neuz.m_pd3dDevice, MakePath( DIR_ITEM, m_pCraftingMaterial[1]->GetProp()->szIcon), 0xFFFF00FF);
	if(m_pCraftingMaterial[2])
		m_pTexture3 = m_textureMng.AddTexture(g_Neuz.m_pd3dDevice, MakePath( DIR_ITEM, m_pCraftingMaterial[2]->GetProp()->szIcon), 0xFFFF00FF);

	LPWNDCTRL lpWndCtrl[3];
	lpWndCtrl[0] = GetWndCtrl( WIDC_STATIC1 );
	lpWndCtrl[1] = GetWndCtrl( WIDC_STATIC2 );
	lpWndCtrl[2] = GetWndCtrl( WIDC_STATIC3 );

	if(m_pTexture1)
	{
		m_pTexture1->Render(p2DRender, lpWndCtrl[0]->rect.TopLeft(), CPoint(32, 32));

		_stprintf( szTemp, "%d", m_pCraftingMaterial[0]->GetExtra()  );
		p2DRender->TextOut( lpWndCtrl[0]->rect.right-13,  lpWndCtrl[0]->rect.bottom-13 , szTemp, 0xff0000ff );
		p2DRender->TextOut( lpWndCtrl[0]->rect.right-14,  lpWndCtrl[0]->rect.bottom-14 , szTemp, 0xffb0b0f0 );
	}

	if(m_pTexture2)
	{
		m_pTexture2->Render(p2DRender, lpWndCtrl[1]->rect.TopLeft(), CPoint(32, 32));

		_stprintf( szTemp, "%d", m_pCraftingMaterial[1]->GetExtra()  );
		p2DRender->TextOut( lpWndCtrl[1]->rect.right-13,  lpWndCtrl[1]->rect.bottom-13 , szTemp, 0xff0000ff );
		p2DRender->TextOut( lpWndCtrl[1]->rect.right-14,  lpWndCtrl[1]->rect.bottom-14 , szTemp, 0xffb0b0f0 );
	}
	
	if(m_pTexture3)
	{
		m_pTexture3->Render(p2DRender, lpWndCtrl[2]->rect.TopLeft(), CPoint(32, 32));
		
		_stprintf( szTemp, "%d", m_pCraftingMaterial[2]->GetExtra()  );
		p2DRender->TextOut( lpWndCtrl[2]->rect.right-13,  lpWndCtrl[2]->rect.bottom-13 , szTemp, 0xff0000ff );
		p2DRender->TextOut( lpWndCtrl[2]->rect.right-14,  lpWndCtrl[2]->rect.bottom-14 , szTemp, 0xffb0b0f0 );
	}
	

}

void CWndCrafting::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate();
    RestoreDeviceObjects();

	m_texGauEmptyNormal.LoadTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "ColoGauge01.bmp" ), 0xffff00ff, TRUE );

	CWndButton* pButton1 = (CWndButton*)GetDlgItem(WIDC_BUTTON1);
	CWndCustom* pWndCustom = (CWndCustom*)GetDlgItem(WIDC_PC_DELAY);
	pWndCustom->SetTitle( "" );

    CWndStatic* pFortschritt = (CWndStatic*)GetDlgItem(WIDC_STATIC4);
	pFortschritt->SetTitle("Fortschritt");

	CWndStatic* pItem1 = (CWndStatic*)GetDlgItem(WIDC_STATIC9);
	pItem1->SetTitle("Item 1");

	CWndStatic* pItem2 = (CWndStatic*)GetDlgItem(WIDC_STATIC6);
	pItem2->SetTitle("Item 2");

    CWndStatic* pItem3 = (CWndStatic*)GetDlgItem(WIDC_STATIC7);
	pItem3->SetTitle("Item 3");

    CWndStatic* pCostumText = (CWndStatic*)GetDlgItem(WIDC_STATIC8);
	pCostumText->SetTitle("Viel Glück");

	CWndListBox *pListBox1 = (CWndListBox*)GetDlgItem(WIDC_LISTBOX1);
	pButton1->EnableWindow(FALSE);

	CScript	s;
	CString str = "";
	s.Load( MakePath( DIR_CLIENT, "ItemCrafting.txt.txt" ) );
	s.GetToken();
	while( s.tok != FINISHED )
	{
		if(!strcmp(s.Token, "|"))
		{
			pListBox1->AddString(str);
			str = "";
		}
		else
			str.Append(s.Token);
		s.GetToken();
	}
	
} 

BOOL CWndCrafting::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame =  pShortcut->m_pFromWnd->GetFrameWnd();
	
	CItemElem* pItemElem;
	pItemElem  = (CItemElem*)g_pPlayer->m_Inventory.GetAt( pShortcut->m_dwIndex );
	LPWNDCTRL lpWndCtrl[3];
	lpWndCtrl[0] = GetWndCtrl( WIDC_STATIC1 );
	lpWndCtrl[1] = GetWndCtrl( WIDC_STATIC2 );
	lpWndCtrl[2] = GetWndCtrl( WIDC_STATIC3 );


	if(lpWndCtrl[1]->rect.PtInRect(point))
	{
		if(pItemElem->m_nItemNum > 1)
		{
			g_WndMng.m_pWndTradeGold = new CWndTradeGold;
			memcpy( &g_WndMng.m_pWndTradeGold->m_Shortcut, pShortcut, sizeof(SHORTCUT) );
			g_WndMng.m_pWndTradeGold->m_dwGold = pItemElem->m_nItemNum;
			g_WndMng.m_pWndTradeGold->m_nIdWndTo = APP_CRAFTING;
			g_WndMng.m_pWndTradeGold->m_pWndBase = this;
			g_WndMng.m_pWndTradeGold->m_nSlot = 1;
			
			g_WndMng.m_pWndTradeGold->Initialize( NULL, APP_CRAFTING );
			g_WndMng.m_pWndTradeGold->MoveParentCenter();
			g_WndMng.m_pWndTradeGold->GetDlgItem( WIDC_STATIC )->m_strTitle = "Crafting Material";
			g_WndMng.m_pWndTradeGold->GetDlgItem( WIDC_CONTROL1 )->m_strTitle = "Count";

		}
		else
		{
			if(m_pCraftingMaterial[1])
				m_pCraftingMaterial[1]->SetExtra(0);

			m_pCraftingMaterial[1] = pItemElem;
			m_pCraftingMaterial[1]->SetExtra(m_pCraftingMaterial[1]->m_nItemNum); //
		}

		if(m_pCraftingMaterial[0] && m_pCraftingMaterial[1] && m_pCraftingMaterial[2])
			((CWndButton*)GetDlgItem(WIDC_BUTTON1))->EnableWindow();
		else
			((CWndButton*)GetDlgItem(WIDC_BUTTON1))->EnableWindow(FALSE);

		return TRUE;
	}
	else
	if(lpWndCtrl[2]->rect.PtInRect(point))
	{
		if(pItemElem->m_nItemNum > 1)
		{
			g_WndMng.m_pWndTradeGold = new CWndTradeGold;
			memcpy( &g_WndMng.m_pWndTradeGold->m_Shortcut, pShortcut, sizeof(SHORTCUT) );
			g_WndMng.m_pWndTradeGold->m_dwGold = pItemElem->m_nItemNum;
			g_WndMng.m_pWndTradeGold->m_nIdWndTo = APP_CRAFTING;
			g_WndMng.m_pWndTradeGold->m_pWndBase = this;
			g_WndMng.m_pWndTradeGold->m_nSlot = 2;
			
			g_WndMng.m_pWndTradeGold->Initialize( NULL, APP_CRAFTING );
			g_WndMng.m_pWndTradeGold->MoveParentCenter();
			g_WndMng.m_pWndTradeGold->GetDlgItem( WIDC_STATIC )->m_strTitle = "Crafting Material";
			g_WndMng.m_pWndTradeGold->GetDlgItem( WIDC_CONTROL1 )->m_strTitle = "Count";
		}
		else
		{
			if(m_pCraftingMaterial[2])
				m_pCraftingMaterial[2]->SetExtra(0);

			m_pCraftingMaterial[2] = pItemElem;
			m_pCraftingMaterial[2]->SetExtra(m_pCraftingMaterial[2]->m_nItemNum);
		}
		if(m_pCraftingMaterial[0] && m_pCraftingMaterial[1] && m_pCraftingMaterial[2])
			((CWndButton*)GetDlgItem(WIDC_BUTTON1))->EnableWindow();
		else
			((CWndButton*)GetDlgItem(WIDC_BUTTON1))->EnableWindow(FALSE);

		return TRUE;
	}
	else
	if(lpWndCtrl[0]->rect.PtInRect(point))
	{
		if(pItemElem->m_nItemNum > 1)
		{
			g_WndMng.m_pWndTradeGold = new CWndTradeGold;
			memcpy( &g_WndMng.m_pWndTradeGold->m_Shortcut, pShortcut, sizeof(SHORTCUT) );
			g_WndMng.m_pWndTradeGold->m_dwGold = pItemElem->m_nItemNum;
			g_WndMng.m_pWndTradeGold->m_nIdWndTo = APP_CRAFTING;
			g_WndMng.m_pWndTradeGold->m_pWndBase = this;
			g_WndMng.m_pWndTradeGold->m_nSlot = 0;
			
			g_WndMng.m_pWndTradeGold->Initialize( NULL, APP_CRAFTING );
			g_WndMng.m_pWndTradeGold->MoveParentCenter();
			g_WndMng.m_pWndTradeGold->GetDlgItem( WIDC_STATIC )->m_strTitle = "Crafting Material";
			g_WndMng.m_pWndTradeGold->GetDlgItem( WIDC_CONTROL1 )->m_strTitle = "Count";
		}
		else
		{
			if(m_pCraftingMaterial[0])
				m_pCraftingMaterial[0]->SetExtra(0);

			m_pCraftingMaterial[0] = pItemElem;
			m_pCraftingMaterial[0]->SetExtra(m_pCraftingMaterial[0]->m_nItemNum);
		}
		if(m_pCraftingMaterial[0] && m_pCraftingMaterial[1] && m_pCraftingMaterial[2])
			((CWndButton*)GetDlgItem(WIDC_BUTTON1))->EnableWindow();
		else
			((CWndButton*)GetDlgItem(WIDC_BUTTON1))->EnableWindow(FALSE);

		return TRUE;
	}
	

	return CWndBase::OnDropIcon( pShortcut, point );
}
BOOL CWndCrafting::Initialize(CWndBase* pWndParent,DWORD dwWndId)
{
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_CRAFTING, 0, CPoint((g_Neuz.GetCreationWidth() / 2) - (m_resMng.GetAt ( APP_CRAFTING )->size.cx / 2), (g_Neuz.GetCreationHeight() / 2) - (m_resMng.GetAt ( APP_CRAFTING )->size.cy / 2)), pWndParent );
}

BOOL CWndCrafting::OnChildNotify(UINT message,UINT nID,LRESULT* pLResult)
{
	switch(nID)
	{
	case WIDC_LISTBOX1:
		{
			CWndListBox *pListBox1 = (CWndListBox*)GetDlgItem(WIDC_LISTBOX1);
			g_WndMng.PutString(pListBox1->GetString(pListBox1->GetCurSel()));
		}
		break;

	case WIDC_BUTTON1:
		{
			if( m_bStart )
			return TRUE;

		    m_bStart = TRUE;
		    m_dwStartTime = g_tmCurrent;
		    m_dwEndTime = g_tmCurrent + SEC(m_nDelay);
            break;
		}
	case WIDC_BUTTON2:
		{

		if( m_bStart )
		{
			m_bStart = FALSE;
		}
		else
			Destroy();
		}
		break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult );
}

BOOL CWndCrafting::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase )
{
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase );
}

void CWndCrafting::OnSize(UINT nType, int cx, int cy)
{
	CWndNeuz::OnSize(nType,cx,cy);
}
void CWndCrafting::OnMouseWndSurface(CPoint point)
{
	m_Pointer = point;

	LPWNDCTRL lpWndCtrl[3];
	lpWndCtrl[0] = GetWndCtrl( WIDC_STATIC1 );
	lpWndCtrl[1] = GetWndCtrl( WIDC_STATIC2 );
	lpWndCtrl[2] = GetWndCtrl( WIDC_STATIC3 );
	CRect DrawRect;
	if(lpWndCtrl[0]->rect.PtInRect(point))
	{
		DrawRect = lpWndCtrl[0]->rect;
		CPoint point2 = point;
		ClientToScreen( &point2 );
		ClientToScreen( &DrawRect );
		if(m_pCraftingMaterial[0])
			g_WndMng.PutToolTip_Item( m_pCraftingMaterial[0], point2, &DrawRect, APP_CRAFTING);
	}
	else
	if(lpWndCtrl[1]->rect.PtInRect(point))
	{
		DrawRect = lpWndCtrl[1]->rect;
		CPoint point2 = point;
		ClientToScreen( &point2 );
		ClientToScreen( &DrawRect );
		if(m_pCraftingMaterial[1])
			g_WndMng.PutToolTip_Item( m_pCraftingMaterial[1], point2, &DrawRect, APP_CRAFTING);
	}
	else
	if(lpWndCtrl[2]->rect.PtInRect(point))
	{
		DrawRect = lpWndCtrl[2]->rect;
		CPoint point2 = point;
		ClientToScreen( &point2 );
		ClientToScreen( &DrawRect );
		if(m_pCraftingMaterial[2])
			g_WndMng.PutToolTip_Item( m_pCraftingMaterial[2], point2, &DrawRect, APP_CRAFTING);
	}
	
	CWndNeuz::OnMouseWndSurface(point);
}
void CWndCrafting::OnLButtonUp(UINT nFlags, CPoint point)
{
	CWndNeuz::OnLButtonUp(nFlags,point);
}

void CWndCrafting::OnLButtonDown(UINT nFlags, CPoint point)
{
	CWndNeuz::OnLButtonDown(nFlags,point);
}
void CWndCrafting::OnRButtonUp(UINT nFlags, CPoint point)
{
	LPWNDCTRL lpWndCtrl[3];
	lpWndCtrl[0] = GetWndCtrl( WIDC_STATIC1 );
	lpWndCtrl[1] = GetWndCtrl( WIDC_STATIC2 );
	lpWndCtrl[2] = GetWndCtrl( WIDC_STATIC3 );

	if(lpWndCtrl[0]->rect.PtInRect(point))
	{
		if(m_pCraftingMaterial[0])
		{
			m_pCraftingMaterial[0]->SetExtra(0);
			m_pCraftingMaterial[0] = NULL;
		}
	}
	else
	if(lpWndCtrl[1]->rect.PtInRect(point))
	{
		if(m_pCraftingMaterial[1])
		{
			m_pCraftingMaterial[1]->SetExtra(0);
			m_pCraftingMaterial[1] = NULL;
		}
	}
	else
	if(lpWndCtrl[2]->rect.PtInRect(point))
	{
		if(m_pCraftingMaterial[2])
		{
			m_pCraftingMaterial[2]->SetExtra(0);
			m_pCraftingMaterial[2] = NULL;
		}
	}


	CWndNeuz::OnLButtonUp(nFlags,point);
}

void CWndCrafting::OnRButtonDown(UINT nFlags, CPoint point)
{
	CWndNeuz::OnLButtonDown(nFlags,point);
}
#endif // __CRAFTING_NEW
