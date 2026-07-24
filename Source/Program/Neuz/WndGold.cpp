#include "stdafx.h"
#include "WndGold.h"
#include "resdata.h"
#include "defineText.h"
#include "dpclient.h"
#ifdef __WEAPON_MERGE
#include "randomoption.h"
#endif
#ifdef __ELLDINPOTION
#include "msghdr.h"
#endif

extern CDPClient g_DPlay;

#if __VER >= 19
/*	Confirmation Window
 *	Class: CWndConfirm
 *	Implemented by WurstbrotQT
 */
void CWndConfirm::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate();
	CRect rect = GetClientRect();
	int x = m_rectClient.Width() / 2;
	int y = m_rectClient.Height() - 30;
	CSize size = CSize(60,25);
	
	CRect rect2_1( x - size.cx - 10, y, ( x - size.cx - 10 ) + size.cx, y + size.cy );
	CRect rect2_2( x + 10, y, ( x + 10 ) + size.cx, y + size.cy );
	
	rect.DeflateRect( 10, 10, 10, 35 );
	m_wndText.AddWndStyle( WBS_VSCROLL );
	m_wndText.Create( WBS_NODRAWFRAME, rect, this, 0 );
	m_wndText.SetString( m_strText, 0xffffffff );
	m_wndText.ResetString();
	
	m_wndButton1.Create("YES", 0, rect2_1, this, IDYES);
	m_wndButton2.Create("NO", 0, rect2_2, this, IDNO);
	m_wndButton1.SetTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "ButtNormal00.tga" ) );
	m_wndButton2.SetTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "ButtNormal00.tga" ) );
	m_wndButton1.FitTextureSize();
	m_wndButton2.FitTextureSize();

	MoveParentCenter();
}
void CWndConfirm::SetText(CString strText)
{
	m_strText = strText;
}
void CWndConfirm::SetText(int nID)
{
	m_strText = prj.GetText(nID);
}
BOOL CWndConfirm::Initialize( CWndBase* pWndParent, DWORD dwWndId )
{ 
	if( g_WndMng.m_pWndWorld && g_WndMng.m_pWndWorld->GetMouseMode() == 1 )
	{
		g_WndMng.m_pWndWorld->SetMouseMode( 0 );
	}
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_MESSAGEBOX, WBS_MODAL, CPoint( 0, 0 ), pWndParent );
} 
BOOL CWndConfirm::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	if( nID == IDYES || nID == IDNO )
	{
		GetParentWnd()->OnCommand(nID, message, this );
		Destroy();
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
}

#ifdef __ELLDINPOTION

/* Eldine's Jar Main Window
 * Window Id:	APP_ELLDINPOTION
 * Controls:	WIDC_CUSTOM1	=	Jar Picture
 *				WIDC_STATIC7	=	Saved Energy
 *				WIDC_STATIC8	=	Entire Energy
 *				WIDC_STATIC3	=	Small Jar Picture
 *				WIDC_STATIC4	=	First Food Input
 *				WIDC_STATIC5	=	Second Food Input
 *				//Buttons Start
 *				WIDC_BUTTON1	=	Start
 * Class:		CWndElldinPotion
 * Implementation by WurstbrotQT
 */

CWndElldinPotion::CWndElldinPotion()
{
	m_prectJarPicture			= NULL;
	m_prectJarPictureSmall		= NULL;
	m_pstcCurrentHP				= NULL;
	m_pstcEntireHP				= NULL;
	for(int i = 0; i < 2; ++i)
	{
		m_prectInput[i]			= NULL;
		m_pMat[i]				= NULL;
	}
	m_pPotion					= NULL;
	m_pbtnStart					= NULL;
	m_nCurHP					= 0;
}
void CWndElldinPotion::OnDestroy()
{
	if( m_pPotion )
		m_pPotion->SetExtra(0);
	for(int i = 0; i < 2; ++i)
		if( m_pMat[i] )
			m_pMat[i]->SetExtra(0);
}
BOOL CWndElldinPotion::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(), APP_ELLDINPOTION, 0, 0, pWndParent);
}
void CWndElldinPotion::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_prectJarPicture		= &(GetWndCtrl(WIDC_CUSTOM1)->rect);
	m_prectJarPictureSmall	= &(GetWndCtrl(WIDC_STATIC3)->rect);
	m_pstcCurrentHP			= (CWndStatic*)GetDlgItem(WIDC_STATIC7);
	m_pstcEntireHP			= (CWndStatic*)GetDlgItem(WIDC_STATIC8);
	m_prectInput[0]			= &(GetWndCtrl(WIDC_STATIC4)->rect);
	m_prectInput[1]			= &(GetWndCtrl(WIDC_STATIC5)->rect);
	m_pbtnStart				= (CWndButton*)GetDlgItem(WIDC_BUTTON1);
	m_pbtnStart				->EnableWindow(FALSE);

	CString str;
	str.Format("%d", ELLDINPOTION_MAX_HP);
	m_pstcEntireHP->SetTitle(str);
	m_pstcCurrentHP->SetTitle("0");

	MoveParentCenter();
}
BOOL CWndElldinPotion::OnDropIcon(LPSHORTCUT pShortcut, CPoint point)
{
	bool bHit = false;
	CItemElem *pItem = (CItemElem*)g_pPlayer->GetItemId(pShortcut->m_dwId);
	for( int i = 0; i < 2; ++i )
	{
		if( m_prectInput[i]->PtInRect(point) )
		{
			bHit = true;
			if( SetItem(pItem, i) )
				return TRUE;
		}
	}
	if( !bHit && m_prectJarPictureSmall->PtInRect(point) )
	{
		if( SetItem(pItem, 3) )
			return TRUE;
	}
	return CWndNeuz::OnDropIcon(pShortcut, point);
}
void CWndElldinPotion::OnMouseWndSurface(CPoint point)
{
	for( int i = 0; i < 2; ++i )
	{
		if( m_prectInput[i]->PtInRect(point) )
		{
			if(m_pMat[i])
			{
				PUT_TOOL_TIP(*m_prectInput[i],point,m_pMat[i]);
			}
		}
	}
	if( m_prectJarPictureSmall->PtInRect(point) )
	{
		if( m_pPotion )
		{
			PUT_TOOL_TIP(*m_prectJarPictureSmall,point,m_pPotion);
		}
	}
	CWndNeuz::OnMouseWndSurface(point);
}
BOOL CWndElldinPotion::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( nID == WIDC_BUTTON1 )
	{
		DWORD dwMat[2];
		bool bSend = false;
		if( !m_pPotion )
			return FALSE;
		if(!CalculateCurrentHP())
		{
			g_WndMng.PutDefinedString(TID_ELLDINSJAR_ERROR);
			return FALSE;
		}
		for(int i = 0; i < 2; ++i)
		{
			if( m_pMat[i] )
			{
				dwMat[i]= m_pMat[i]->m_dwObjId;
				bSend = true;
			}else
				dwMat[i] = NULL_ID;
		}
		if( bSend )
		{
			g_DPlay.SendFillElldinPotion(m_pPotion->m_dwObjId, dwMat[0], dwMat[1]);
			m_pMat[0] = m_pMat[1] = NULL;
		}
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}
void CWndElldinPotion::OnDraw(C2DRender *p2DRender)
{
	CTexture *pTex = NULL;
	if( m_pPotion )
	{
		pTex = m_pPotion->GetTexture();
		if( pTex )
			pTex->Render(p2DRender, m_prectJarPictureSmall->TopLeft());
	}
	for(int i = 0; i < 2; ++i)
	{
		if( m_pMat[i] )
		{
			pTex = m_pMat[i]->GetTexture();
			if( pTex )
			{
				pTex->Render(p2DRender, m_prectInput[i]->TopLeft());
				RenderNum(p2DRender, m_pMat[i], m_prectInput[i]->TopLeft());
			}
		}
	}
	//pTex = CWndBase::m_textureMng.AddTexture(p2DRender->m_pd3dDevice, MakePath(DIR_THEME,"ElldinImage.tga"), 0xFFFFFFFF);
	//if( pTex )
	//	pTex->Render(p2DRender, m_prectJarPicture->TopLeft());
	pTex = CWndBase::m_textureMng.AddTexture(p2DRender->m_pd3dDevice, MakePath(DIR_THEME,"ElldinImage01.tga"), 0xFFFFFFFF);
	if( pTex )
		p2DRender->RenderJar(pTex, CPoint(m_prectJarPicture->left, m_prectJarPicture->bottom), m_nCurHP);
}
void CWndElldinPotion::OnRButtonUp(UINT nFlags, CPoint point)
{
	bool bHit = false;
	for( int i = 0; i < 2; ++i )
	{
		if( m_prectInput[i]->PtInRect(point) && !bHit )
		{
			bHit = true;
			if( m_pMat[i] )
			{
				m_pMat[i]->SetExtra(0);
				m_pMat[i] = NULL;
			}
		}
	}
	if( !bHit && m_prectJarPictureSmall->PtInRect(point) )
	{
		if( m_pPotion )
		{
			m_pPotion->SetExtra(0);
			m_pPotion = NULL;
		}
	}
	CalculateCurrentHP();
	if( !m_pPotion || (!m_pMat[0] && !m_pMat[1]) )
		m_pbtnStart->EnableWindow(FALSE);
}
bool CWndElldinPotion::SetItem(CItemElem *pItem, short nSlot /* = -1 */)
{
	if( !IsUsableItem(pItem) || !CalculateCurrentHP() )
		return false;
	ItemProp *pProp = pItem->GetProp();
	if( !pProp )
		return false;
	if( g_pPlayer->m_vtInfo.IsTrading(pItem) )
		return false;
	if( nSlot == -1 )
	{
		if( pProp->dwItemKind3 == IK3_SAVEPOTION )
			nSlot = 3;
		else if( pProp->dwItemKind3 == IK3_FOODELLDIN || pProp->dwItemKind2 == IK2_FOOD )
		{
			if( !m_pMat[0] )
				nSlot = 0;
			else
				nSlot = 1;
		}
	}
	if( nSlot >= 0 && nSlot <= 1 )
	{
		//if( !pProp->bCanSavePotion )
			if( pProp->dwItemKind2 != IK2_FOOD )
			return false;
		if( m_pMat[nSlot] )
			m_pMat[nSlot]->SetExtra(0);
		pItem->SetExtra(pItem->m_nItemNum);
		m_pMat[nSlot] = pItem;
	}else if( nSlot == 3 )
	{
		if( pProp->dwItemKind3 != IK3_SAVEPOTION )
			return false;
		if( pItem->IsExpiring() || pItem->m_dwKeepTime == 0 )
		{
			g_WndMng.PutDefinedString(TID_MMI_ELLDINPOTION_TEXT12);
			return false;
		}
		if( m_pPotion )
			m_pPotion->SetExtra(0);
		m_pPotion = pItem;
		pItem->SetExtra(1);
	}else
		return false;
	CalculateCurrentHP();
	if( m_pPotion && (m_pMat[0] || m_pMat[1]) )
		m_pbtnStart->EnableWindow();
	return true;
}
bool CWndElldinPotion::CalculateCurrentHP()
{
	bool isFullbyItem;
	__int64 nHP = 0;
	m_nCurHP = 0;

	if(nHP >= ELLDINPOTION_MAX_HP) 
		isFullbyItem = false;

	if( m_pPotion )
	{
		nHP = m_pPotion->m_nHitPoint;
		for(int i = 0; i < 2; ++i)
		{
			if( m_pMat[i] )
			{
				ItemProp *pPropMat = m_pMat[i]->GetProp();
				if( pPropMat )
				{
	#ifdef __PROP_0827
					for( int j = 0; j < 3; j ++ )
	#else	// __PROP_0827
					for( int j = 0; j < 2; j ++ )
	#endif	// __PROP_0827
					{
						if( pPropMat->dwDestParam[j] == DST_HP )
						{
							nHP += (__int64)pPropMat->nAdjParamVal[j] * (__int64)m_pMat[i]->m_nItemNum;
						}
					}
				}
			} //m_pMat[i]
		} //for
		if( nHP > ELLDINPOTION_MAX_HP )
			nHP = ELLDINPOTION_MAX_HP;
		m_nCurHP = (int)nHP;
	}//m_pPotion
	CString str;
	str.Format("%d", m_nCurHP);
	m_pstcCurrentHP->SetTitle(str);

	if(nHP >= ELLDINPOTION_MAX_HP && isFullbyItem)
		return false;

	return true;
}

void CWndElldinPotion::RenderNum(C2DRender *p2DRender, CItemElem *pItemElem, CPoint tl)
{
	if( pItemElem->GetProp()->dwPackMax > 1 )
	{
		TCHAR szTemp[ 32 ];
		_stprintf( szTemp, "%d", pItemElem->m_nItemNum );

	    CD3DFont* pOldFont = p2DRender->GetFont();
        p2DRender->SetFont( CWndBase::m_Theme.m_pFontWndNewTitle1 );
		CSize size = m_p2DRender->m_pFont->GetTextExtent( szTemp );
		m_p2DRender->TextOut( tl.x + 30 - size.cx, tl.y + 30 - size.cy + 4, szTemp, 0xFF000000 );
		m_p2DRender->TextOut( tl.x + 29 - size.cx, tl.y + 29 - size.cy + 4, szTemp, 0xFFEAC117 );
		p2DRender->SetFont( pOldFont );
	}
}

BOOL CWndElldinPotionConfirm::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( nID == IDYES )
	{
		g_DPlay.SendDoUseItem(MAKELONG( ITYPE_ITEM, m_pScissor->m_dwObjId ), NULL_ID, -1, FALSE);
		Destroy();
	}else if( nID == IDNO )
	{
		Destroy();
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}
void CWndElldinPotionConfirm::SetItem(CItemElem *pScissor)
{
	m_pScissor = pScissor;
}
#endif //__ELLDINPOTION

#ifdef __WEAPON_MERGE

/*	Weapon Merge Main Window
 *	Window Id:	APP_WEAPONMERGE
 *	Controls:	WIDC_STATIC4	=	Weapon Output Render Target
 *				WIDC_STATIC5	=	Weapon Output Stats Target
 *				WIDC_PICTURE1	=	Weapon Input Picture Destination
 *				WIDC_PICTURE2	=	Weapon Input Picture Source
 *				WIDC_PICTURE3	=	Protection Scroll Input Picture OPTIONAL
 *				//Buttons Start
 *				WIDC_BUTTON1	=	Start Merge Process
 *				WIDC_BUTTON2	=	Destroy
 *	Class:		CWndWeaponMerge
 *	Implementation by WurstbrotQT
 */
CWndWeaponMerge::CWndWeaponMerge()
{
	m_pItemDest = NULL;
	m_pItemSource = NULL;
	m_pItemProt = NULL;
	m_pDestModel = NULL;
	pButtonStart = NULL;
	m_nStatus = 0;
	m_nDelay = 25;
	m_fRotate = 0.0f;
	m_fAddRot = 2.0f;
	m_nEyeYPos = 0.0f;
	m_nCount = 0;
}

void CWndWeaponMerge::OnDestroy()
{
	Clear(true);
}

BOOL CWndWeaponMerge::Initialize(CWndBase *pWndParent, DWORD dwWndId)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(), APP_WEAPONMERGE, 0, CPoint(0,0), pWndParent);
}

void CWndWeaponMerge::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_CtrlWeaponDest = GetWndCtrl(WIDC_PICTURE1);
	m_CtrlWeaponSource = GetWndCtrl(WIDC_PICTURE2);
	m_CtrlProtScroll = GetWndCtrl(WIDC_PICTURE3);
	m_CtrlRenderWeapon = GetWndCtrl(WIDC_STATIC4);
	m_CtrlOutputStats = GetWndCtrl(WIDC_STATIC5);
	pButtonStart = (CWndButton*)GetDlgItem(WIDC_BUTTON1);
	pButtonStart->EnableWindow(FALSE);

	m_editSwordOption.Init(m_pFont,&m_CtrlOutputStats->rect);

	CWndInventory* pWndInventory = (CWndInventory*)g_WndMng.CreateApplet(APP_INVENTORY);
	assert(pWndInventory != NULL);
#ifdef __TABBED_INV
	for( int i = 0; i < 4; ++i )
		pWndInventory->m_wndInvCtrl[i].SetDieFlag(TRUE);
#else
	pWndInventory->m_wndItemCtrl.SetDieFlag(TRUE);
#endif
	pWndInventory->m_wndItemCtrl.SetDieFlag(TRUE);
	MoveParentCenter();
}

int CWndWeaponMerge::RegisterWeapon(CItemElem *pItem, CItemElem *pOther)
{
	ItemProp *pItemProp = pItem->GetProp();
	if( g_pPlayer->m_vtInfo.IsTrading(pItem) )
		return -2;
	if( pItem->IsMerged() )
		return TID_MMI_TWOHANDEDWEAPONMERGE_ERRORTEXT01;
	if( pItem->IsExpiring() )
		return TID_MMI_TWOHANDEDWEAPONMERGE_ERRORTEXT02;
	if( !pItemProp || pItemProp->dwHanded != HD_TWO )
		return TID_MMI_TWOHANDEDWEAPONMERGE_ERRORTEXT03;
	if( pItemProp->IsBaruna() )
		return TID_MMI_TWOHANDEDWEAPONMERGE_ERRORTEXT04;
	if( pOther )
	{
		ItemProp *pPropOther = pOther->GetProp();
		if( pPropOther )
			if( pPropOther->dwItemKind3 != pItemProp->dwItemKind3 )
				return TID_MMI_TWOHANDEDWEAPONMERGE_ERRORTEXT05;
	}
	if( pItem->IsBinds() )
		return TID_MMI_TWOHANDEDWEAPONMERGE_ERRORTEXT06;
	if( g_xRandomOptionProperty->IsCheckedSafeFlag( pItem->GetRandomOptItemId() ) )
		return TID_MMI_TWOHANDEDWEAPONMERGE_ERRORTEXT13;
	return -1;
}

void CWndWeaponMerge::OnRButtonUp(UINT nFlags, CPoint point)
{
	if( m_CtrlWeaponDest->rect.PtInRect(point) && m_pItemDest )
	{
		m_pItemDest->SetExtra(0);
		m_pItemDest = NULL;
		pButtonStart->EnableWindow(FALSE);
	}else if( m_CtrlWeaponSource->rect.PtInRect(point) )
	{
		m_pItemSource->SetExtra(0);
		m_pItemSource = NULL;
		pButtonStart->EnableWindow(FALSE);
	}else if( m_CtrlProtScroll->rect.PtInRect(point) )
	{
		m_pItemProt->SetExtra(0);
		m_pItemProt = NULL;
	}
	CWndNeuz::OnRButtonUp(nFlags, point);
}

bool CWndWeaponMerge::CompareItemLevel(ItemProp *pPropSource, ItemProp *pPropDest)
{
	if( pPropSource->dwLimitLevel1 < pPropDest->dwLimitLevel1 )
		return false;
	if( pPropSource->dwItemJob < pPropDest->dwItemJob )
		return false;
	return true;
}

BOOL CWndWeaponMerge::OnDropIcon(LPSHORTCUT pShortcut, CPoint point)
{
	short nSlot = -1;
	CItemElem *pItem = NULL;
	if( m_CtrlWeaponDest->rect.PtInRect(point) )
	{
		pItem = (CItemElem*)g_pPlayer->GetItemId(pShortcut->m_dwId);
		nSlot = 0;
	}else if( m_CtrlWeaponSource->rect.PtInRect(point) )
	{
		pItem = (CItemElem*)g_pPlayer->GetItemId(pShortcut->m_dwId);
		nSlot = 1;
	}else if( m_CtrlProtScroll->rect.PtInRect(point) )
	{
		pItem = (CItemElem*)g_pPlayer->GetItemId(pShortcut->m_dwId);
		nSlot = 2;
	}
	if( nSlot != -1 )
		if(SetItem(pItem, nSlot))
			return TRUE;
	return CWndNeuz::OnDropIcon(pShortcut,point);
}

void CWndWeaponMerge::OnMouseWndSurface(CPoint point)
{
	if( m_CtrlWeaponDest->rect.PtInRect(point) && m_pItemDest )
	{
		PUT_TOOL_TIP(m_CtrlWeaponDest->rect,point,m_pItemDest);
	}else if( m_CtrlWeaponSource->rect.PtInRect(point) && m_pItemSource )
	{
		PUT_TOOL_TIP(m_CtrlWeaponSource->rect,point,m_pItemSource);
	}else if( m_CtrlProtScroll->rect.PtInRect(point) && m_pItemProt )
	{
		PUT_TOOL_TIP(m_CtrlProtScroll->rect,point,m_pItemProt);

	}
	CWndNeuz::OnMouseWndSurface(point);
}

BOOL CWndWeaponMerge::Process()
{
	if(m_nStatus == 1) //Start
	{
		if(m_nCount > m_nDelay)
		{
			m_fAddRot += 4.0f;
			
			if(m_nDelay < 10)
			{
				m_nEyeYPos -= 0.05f;
			}

			m_nDelay -= 1;				
			if(m_nDelay < 0)
			{
				m_nStatus = 0;
				m_nDelay = 25;
				m_fRotate = 0.0f;
				m_fAddRot = 2.0f;
				m_nEyeYPos = 0.0f;
				
				if(m_pItemSource && m_pItemDest && m_pItemProt )
				{
					g_DPlay.SendWeaponMerge( m_pItemSource->m_dwObjId, m_pItemDest->m_dwObjId, m_pItemProt->m_dwObjId );
					m_pItemDest->SetExtra(0);
				}
				else if( m_pItemSource && m_pItemDest )
				{
					g_DPlay.SendWeaponMerge( m_pItemSource->m_dwObjId, m_pItemDest->m_dwObjId, NULL_ID );
					m_pItemDest->SetExtra(0);
				}
				pButtonStart->EnableWindow(FALSE);
				m_pItemSource = NULL;
				m_pItemDest = NULL;
				m_pItemProt = NULL;
			}
			
			m_nCount = 0;
		}
		m_nCount++;
	}
	return TRUE;
}

void CWndWeaponMerge::OnDraw( C2DRender *p2DRender )
{
	if( m_pItemDest && m_pItemSource && m_pDestModel )
	{
		LPDIRECT3DDEVICE9 pd3dDevice = p2DRender->m_pd3dDevice;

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

		pd3dDevice->SetRenderState( D3DRS_AMBIENT,  D3DCOLOR_ARGB( 255,255,255,255 ) );
		
		D3DVIEWPORT9 viewport;

		D3DXMATRIXA16 matWorld;
		D3DXMATRIXA16 matScale;
		D3DXMATRIXA16 matRot;
		D3DXMATRIXA16 matTrans;

		D3DXCOLOR color;
		
		D3DXMatrixIdentity(&matScale);
		D3DXMatrixIdentity(&matTrans);
		D3DXMatrixIdentity(&matWorld);
		
		D3DXVECTOR3 vEyePt(0.0f, 0.0f, 0.0f);
		D3DXVECTOR3 vLookatPt(0.0f, 0.0f, 0.0f);
		D3DXVECTOR3 vUpVec(0.0f, 1.0f, 0.0f);

		if(m_pItemDest->GetProp()->dwItemKind3 == IK3_AXE ||
			m_pItemDest->GetProp()->dwItemKind3 == IK3_SWD)
		{
			if(m_pItemDest->GetProp()->dwHanded == HD_ONE)
			{
				vEyePt.x = 0.0f;
				vEyePt.y = 3.0f;
				vEyePt.z = 0.0f;
				
				vLookatPt.x = 0.6f;
				vLookatPt.y = -0.2f;
				vLookatPt.z = 0.0f;
			}
			else if(m_pItemDest->GetProp()->dwHanded == HD_TWO)
			{
				vEyePt.x = 1.0f;
				vEyePt.y = 5.0f;
				vEyePt.z = 0.0f;
				
				vLookatPt.x = 1.2f;
				vLookatPt.y = -0.2f;
				vLookatPt.z = 0.0f;
			}
		}
		else if(m_pItemDest->GetProp()->dwItemKind3 == IK3_YOYO ||
				m_pItemDest->GetProp()->dwItemKind3 == IK3_KNUCKLEHAMMER ||
#ifdef __CROSSBOW
				m_pItemDest->GetProp()->dwItemKind3 == IK3_CROSSBOW ||
#endif // __CROSSBOW
				m_pItemDest->GetProp()->dwItemKind3 == IK3_BOW)
		{
			vEyePt.x = 0.0f;
			vEyePt.y = 3.0f;
			vEyePt.z = 0.0f;
			
			vLookatPt.x = 0.01f;
			vLookatPt.y = -0.2f;
			vLookatPt.z = 0.0f;
		}
		else if(m_pItemDest->GetProp()->dwItemKind3 == IK3_WAND)
		{
			vEyePt.x = 0.0f;
			vEyePt.y = 3.0f;
			vEyePt.z = 0.0f;
			
			vLookatPt.x = 0.4f;
			vLookatPt.y = -0.2f;
			vLookatPt.z = 0.0f;
		}
		else if(m_pItemDest->GetProp()->dwItemKind3 == IK3_CHEERSTICK ||
				m_pItemDest->GetProp()->dwItemKind3 == IK3_STAFF)
		{
			vEyePt.x = 0.0f;
			vEyePt.y = 4.0f;
			vEyePt.z = 0.0f;
			
			vLookatPt.x = 0.01f;
			vLookatPt.y = -0.2f;
			vLookatPt.z = 0.0f;
		}

		if(m_nStatus == 1)
		{
			vEyePt.y += m_nEyeYPos;
		}

		D3DXMATRIXA16 matView;
		D3DXMatrixLookAtLH(&matView, &vEyePt, &vLookatPt, &vUpVec);
		pd3dDevice->SetTransform(D3DTS_VIEW, &matView);
		
		D3DXMATRIXA16 matProj;
		D3DXMatrixPerspectiveFovLH( &matProj, D3DX_PI/4, 1.0f, 1.0f, 100.0f );
		pd3dDevice->SetTransform( D3DTS_PROJECTION, &matProj );
		
		m_fRotate += m_fAddRot;
		D3DXMatrixRotationX(&matRot, D3DXToRadian( m_fRotate ) );

		D3DXMatrixScaling(&matScale, 1.1f, 1.1f, 1.1f);	

		viewport.X      = p2DRender->m_ptOrigin.x + m_CtrlRenderWeapon->rect.left;
		viewport.Y      = p2DRender->m_ptOrigin.y + m_CtrlRenderWeapon->rect.top;
		viewport.Width  = m_CtrlRenderWeapon->rect.Width();
		viewport.Height = m_CtrlRenderWeapon->rect.Height();

		viewport.MinZ   = 0.0f;
		viewport.MaxZ   = 1.0f;
		pd3dDevice->SetViewport(&viewport);
		pd3dDevice->Clear(0, NULL, D3DCLEAR_ZBUFFER, 0xffa08080, 1.0f, 0 );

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
		pd3dDevice->SetVertexShaderConstantF( 95, (float*)&vConst, 1 );
		::SetTransformView( matView );
		::SetTransformProj( matProj );
		
		m_pDestModel->Render( p2DRender->m_pd3dDevice, &matWorld );

		viewport.X      = p2DRender->m_ptOrigin.x;
		viewport.Y      = p2DRender->m_ptOrigin.y;
		viewport.Width  = p2DRender->m_clipRect.Width();
		viewport.Height = p2DRender->m_clipRect.Height();
		viewport.MinZ   = 0.0f;
		viewport.MaxZ   = 1.0f;
		pd3dDevice->SetViewport(&viewport);

		pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_NONE );
		pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );	
	}
	if( m_pItemDest )
	{
		CTexture *pTex = m_pItemDest->GetTexture();
		if(pTex)
			pTex->Render( p2DRender, m_CtrlWeaponDest->rect.TopLeft() );
	}
	if( m_pItemSource )
	{
		CTexture *pTex = m_pItemSource->GetTexture();
		if( pTex )
			pTex->Render( p2DRender, m_CtrlWeaponSource->rect.TopLeft() );
	}
	if( m_pItemProt )
	{
		CTexture *pTex = m_pItemProt->GetTexture();
		if( pTex )
			pTex->Render( p2DRender, m_CtrlProtScroll->rect.TopLeft() );
	}
	if( m_pItemSource && m_pItemDest )
		p2DRender->TextOut_EditString( m_CtrlOutputStats->rect.left + 3, m_CtrlOutputStats->rect.top + 3, m_editSwordOption, 0, 0, 2 );

	CWndNeuz::OnDraw(p2DRender);
}

BOOL CWndWeaponMerge::OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase )
{
	if( pWndBase && pWndBase->GetWndId() == APP_MESSAGEBOX )
	{
		if( nID == IDYES )
		{
			pButtonStart->EnableWindow(FALSE);
			m_nStatus = 1;
		}
	}

	return TRUE;
}

BOOL CWndWeaponMerge::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	switch( nID )
	{
	case WIDC_BUTTON1:
		{
			if( m_pItemProt && m_pItemDest && m_pItemSource )
			{
				m_nStatus = 1;
				pButtonStart->EnableWindow(FALSE);
			}
			else if( m_pItemDest && m_pItemSource )
			{
				CWndConfirm *pConfirm = (CWndConfirm*)g_WndMng.GetWndBase(APP_MESSAGEBOX);
				if( pConfirm )
					SAFE_DELETE(pConfirm);
				pConfirm = new CWndConfirm();
				pConfirm->SetText(TID_MMI_TWOHANDEDWEAPONMERGE_CONFIRM02);
				pConfirm->Initialize(this);
			}
			break;
		}
	case WIDC_BUTTON2:
		{
			Destroy();
			break;
		}
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult );
}

BOOL CWndWeaponMerge::SetItem(CItemElem *pItem, short nSlot /* = -1 */)
{
	if( !pItem )
		return FALSE;
	if( nSlot == -1 )
	{
		if( !m_pItemDest )
			nSlot = 0;
		else if( !m_pItemSource )
			nSlot = 1;
		else if( !m_pItemProt && pItem->m_dwItemId == II_SYS_SYS_BX_MAGICGRINDSTONE )
			nSlot = 2;
		else
		{
			Clear();
			nSlot = 0;
		}
	}
	if( nSlot >= 0 && nSlot <= 1 )
	{
		CItemElem *pSource = NULL, *pDest = NULL, **pTargetItem = NULL;
		pSource = ((nSlot == 0) ? m_pItemSource : pItem);
		pDest = ((nSlot == 0) ? pItem : m_pItemDest );
		pTargetItem = ((nSlot == 0) ? &m_pItemDest : &m_pItemSource);
		int nMsg = RegisterWeapon(pItem, (nSlot == 0 ? pSource : pDest));
		if( nMsg == -1 && pSource && pDest )
		{
			if( !CompareItemLevel(pSource->GetProp(), pDest->GetProp()) )
			{
				nMsg = TID_MMI_TWOHANDEDWEAPONMERGE_ERRORTEXT08;
			}
		}
		if(nMsg == -1)
		{
			if( (*pTargetItem) != NULL )
				(*pTargetItem)->SetExtra(0);
			*pTargetItem = pItem;
			if( *pTargetItem == m_pItemDest )
			{
				m_pDestModel = (CModelObject*)prj.m_modelMng.LoadModel( g_Neuz.m_pd3dDevice, OT_ITEM, m_pItemDest->m_dwItemId );
				m_pDestModel->InitDeviceObjects( g_Neuz.GetDevice() );
			}else
			{
				g_WndMng.MakeMergeWeaponText( m_pItemSource, m_editSwordOption );
			}
			pItem->SetExtra(1);
			if( m_pItemSource && m_pItemDest )
				pButtonStart->EnableWindow(TRUE);
			return TRUE;
		}else if( nMsg != -2 )
			g_WndMng.PutDefinedString(nMsg);
		return FALSE;
	}else if( nSlot == 2 )
	{
		ItemProp *pItemProp = pItem->GetProp();
		if( pItemProp && pItemProp->dwID == II_SYS_SYS_BX_MAGICGRINDSTONE && !g_pPlayer->m_vtInfo.IsTrading(pItem) )
		{
			if( m_pItemProt )
				m_pItemProt->SetExtra(0);
			pItem->SetExtra(1);
			m_pItemProt = pItem;
			return TRUE;
		}
	}
	return FALSE;
}

void CWndWeaponMerge::Clear(bool bProt /* = false */)
{
	if( m_pItemDest )
		m_pItemDest->SetExtra(0);
	if( m_pItemSource )
		m_pItemSource->SetExtra(0);
	m_pItemDest = m_pItemSource = NULL;
	if( bProt )
	{
		if( m_pItemProt )
			m_pItemProt->SetExtra(0);
		m_pItemProt = NULL;
	}
}

/*	Weapon Merge Cancel Window
 *	Window Id:	APP_WEAPONMERGE_CANCEL
 *	Controls:	WIDC_PICTURE1	=	Weapon Output Picture
 *				WIDC_ST_PENYA02	=	Cost Static Control
 *				WIDC_PC_DELAY	=	Gauge Time Left
 *				//Buttons Start
 *				WIDC_START		=	Finally Start the Process
 *				WIDC_CANCEL		=	Destroy
 *	Class:		CWndWeaponMergeCancel
 *	Implementation by WurstbrotQT
 */

#define MS_DELAY_MERGE 3000

CWndWeaponMergeCancel::CWndWeaponMergeCancel() 
{
	m_pItemElem = NULL;
	m_pStCost = NULL;
	m_pVBProcess = NULL;

	m_bRenderGauge = FALSE;
	m_clkEnd = 0;
	m_nStatus = 0;
	m_nCost = 0;
}


CWndWeaponMergeCancel::~CWndWeaponMergeCancel()
{
	Clear(true);
	if( m_pItemElem )
		m_pItemElem->SetExtra(0);
	m_pItemElem = NULL;

	DeleteDeviceObjects();


	
	
}
void CWndWeaponMergeCancel::OnDestroy()
{
	//Clear(true);
		if( m_pItemElem )
		m_pItemElem->SetExtra(0);
	m_pItemElem = NULL;
	if( m_pItemElem  )
		SAFE_DELETE( m_pItemElem );
	//DeleteDeviceObjects();
}
HRESULT CWndWeaponMergeCancel::RestoreDeviceObjects()
{
	CWndBase::RestoreDeviceObjects();
	if( !m_pVBProcess )
		m_pApp->m_pd3dDevice->CreateVertexBuffer( sizeof( TEXTUREVERTEX2 ) * 3 * 6, D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, D3DFVF_TEXTUREVERTEX2, D3DPOOL_DEFAULT, &m_pVBProcess, NULL );

	m_TexGaugeProcess.SetInvalidate(m_pApp->m_pd3dDevice);
	return S_OK;
}
HRESULT CWndWeaponMergeCancel::InvalidateDeviceObjects()
{
	CWndBase::InvalidateDeviceObjects();
    SAFE_RELEASE( m_pVBProcess );
	m_TexGaugeProcess.Invalidate();
	return S_OK;
}
HRESULT CWndWeaponMergeCancel::DeleteDeviceObjects()
{
	CWndBase::DeleteDeviceObjects();
	return InvalidateDeviceObjects();
}
BOOL CWndWeaponMergeCancel::Initialize( CWndBase *pWndParent, DWORD dwWndId )
{
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_WEAPONMERGE_CANCEL, 0, CPoint(0,0), pWndParent );
}

void CWndWeaponMergeCancel::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	RestoreDeviceObjects();

	m_pStCost = (CWndStatic*)GetDlgItem(WIDC_ST_PENYA02);
	m_pStart = (CWndButton*)GetDlgItem(WIDC_START);
	m_CtrlWeapon = GetWndCtrl(WIDC_PICTURE1);
	m_CtrlGauge = GetWndCtrl(WIDC_PC_DELAY);
	m_TexGaugeProcess.LoadTexture( g_Neuz.GetDevice(), MakePath(DIR_THEME,"BarSky.tga"), 0xffff00ff, TRUE );
	m_pStCost->SetTitle("0");
	m_pStart->EnableWindow(FALSE);

	CWndInventory* pWndInventory = (CWndInventory*)g_WndMng.CreateApplet(APP_INVENTORY);
	assert(pWndInventory != NULL);

#ifdef __TABBED_INV
	for( int i = 0; i < 4; ++i )
		pWndInventory->m_wndInvCtrl[i].SetDieFlag(TRUE);
#else
	pWndInventory->m_wndItemCtrl.SetDieFlag(TRUE);
#endif

	MoveParentCenter();
}

BOOL CWndWeaponMergeCancel::Process()
{
	if( m_nStatus == 1 )
	{
		if( clock() >= m_clkEnd )
		{
			m_nStatus = 0;
			if( m_pItemElem )
			{
				g_DPlay.SendWeaponMergeCancel(m_pItemElem->m_dwObjId);
				m_pItemElem->SetExtra(0);
				m_pItemElem = NULL;
			}
		}
	}
	return TRUE;
}

void CWndWeaponMergeCancel::OnDraw( C2DRender *p2DRender )
{
	if( m_pItemElem )
	{
		CTexture *pTex = m_pItemElem->GetTexture();
		if( pTex )
			pTex->Render(p2DRender, m_CtrlWeapon->rect.TopLeft());
	}
	if( m_nStatus != 0 )
	{
		float fPercent = 1.0f;
		if( m_nStatus == 1 )
		{
			float fTimeDiff = (float)(m_clkEnd - clock());
			fPercent = 1.0f - fTimeDiff / MS_DELAY_MERGE;
		}
		
		CRect rect, rectTemp;
		int nWidth = (int)(m_CtrlGauge->rect.Width() * fPercent);
		rect = m_CtrlGauge->rect;
		rectTemp = rect; 
		rectTemp.right = rectTemp.left + nWidth;
		ClientToScreen( rectTemp );
		m_bRenderGauge = m_pTheme->MakeGaugeVertex( m_pApp->m_pd3dDevice, &rectTemp, 0xffffffff, m_pVBProcess, &m_TexGaugeProcess );
		
		if( m_bRenderGauge )
			m_pTheme->RenderGauge( p2DRender->m_pd3dDevice, m_pVBProcess, &m_TexGaugeProcess );
	}
}

void CWndWeaponMergeCancel::OnMouseWndSurface(CPoint point)
{
	if( m_pItemElem && m_CtrlWeapon->rect.PtInRect(point) )
	{
		PUT_TOOL_TIP(m_CtrlWeapon->rect,point,m_pItemElem);
	}
	CWndNeuz::OnMouseWndSurface(point);
}

void CWndWeaponMergeCancel::CalcCancelCosts()
{
	m_nCost = 0;
	if( m_pItemElem->GetMergedPiercingSize() > 0 )
		m_nCost += 100000 + 100000 * m_pItemElem->GetMergedPiercingSize();
	if( m_pItemElem->GetMergedRandomOptItemId() > 0 )
		m_nCost += 100000;
	if( m_pItemElem->GetMergedWeaponATK() > 0 )
		m_nCost += 100000;
	CString str;
	str.Format("%d",m_nCost);
	m_pStCost->SetTitle(str);
}

BOOL CWndWeaponMergeCancel::OnDropIcon(LPSHORTCUT pShortcut, CPoint point)
{
	if( m_CtrlWeapon->rect.PtInRect(point) )
	{
		CItemElem *pItem = (CItemElem*)g_pPlayer->GetItemId(pShortcut->m_dwId);
		if( SetItem(pItem) )
			return TRUE;
	}
	return CWndNeuz::OnDropIcon(pShortcut, point);
}

BOOL CWndWeaponMergeCancel::OnChildNotify( UINT message, UINT nID, LRESULT *pLResult )
{
	switch( nID )
	{
	case WIDC_START:
		{
			if( m_pItemElem )
			{
				if( m_nStatus == 0 )
				{
					if( m_nCost > g_pPlayer->GetGold() )
					{
						CString strAdd;
						strAdd.Format(prj.GetText(TID_MMI_TWOHANDEDWEAPONMERGE_ERRORTEXT12), m_nCost);
						return FALSE;
					}
					CWndConfirm *pConfirm = (CWndConfirm*)g_WndMng.GetWndBase(APP_MESSAGEBOX);
					if( pConfirm )
						SAFE_DELETE(pConfirm);
					pConfirm = new CWndConfirm();
					pConfirm->SetText(TID_MMI_TWOHANDEDWEAPONMERGE_CANCEL_CONFIRM);
					pConfirm->Initialize(this);
				}
			}
			break;
		}
	case WIDC_CANCEL:
		{
			Destroy();
			break;
		}
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}

BOOL CWndWeaponMergeCancel::OnCommand( UINT nID, DWORD dwMessage, CWndBase *pWndBase )
{
	if( pWndBase && pWndBase->GetWndId() == APP_MESSAGEBOX )
	{
		if( nID == IDYES )
		{
			m_pStart->EnableWindow(FALSE);
			m_clkEnd = clock() + MS_DELAY_MERGE;
			m_nStatus = 1;
		}
	}
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase );
}

BOOL CWndWeaponMergeCancel::SetItem(CItemElem *pItem)
{
	if( pItem && pItem->IsMerged() && !g_pPlayer->m_vtInfo.IsTrading(pItem) )
	{
		if( m_pItemElem )
			m_pItemElem->SetExtra(0);
		m_pItemElem = pItem;
		m_pItemElem->SetExtra(1);
		m_pStart->EnableWindow();
		CalcCancelCosts();
		return TRUE;
	}
	return FALSE;
}
void CWndWeaponMergeCancel::Clear(bool bProt /* = false */)
{
	if( m_pItemDest )
		m_pItemDest->SetExtra(0);
	if( m_pItemSource )
		m_pItemSource->SetExtra(0);
	m_pItemDest = m_pItemSource = NULL;
	if( bProt )
	{
		if( m_pItemProt )
			m_pItemProt->SetExtra(0);
		m_pItemProt = NULL;
	}
}

#endif //__WEAPON_MERGE
#ifdef __LOOKCHANGE
/*	Look Change Window
 *	Window Id:	APP_LOOKCHANGE
 *	Controls:	WIDC_STATIC1	=	Destination Item
 *				WIDC_STATIC2	=	Source Item
 *				WIDC_STATIC3	=	Output Render
 *				//Buttons Start
 *				WIDC_BUTTON1	=	Change Look
 *				WIDC_BUTTON2	=	Destroy
 *	Class:		CWndLookChange
 *	Implementation by WurstbrotQT
 */
CWndLookChange::CWndLookChange()
{
	m_pItemDest = NULL;
	m_pItemSource = NULL;
	m_pRectDest = NULL;
	m_pRectSource = NULL;
	m_pRectResult = NULL;
	m_pStart = NULL;
}
void CWndLookChange::OnDestroy()
{
	if( m_pItemDest )
		m_pItemDest->SetExtra(0);
	if( m_pItemSource )
		m_pItemSource->SetExtra(0);
}
void CWndLookChange::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pRectDest	  = &(GetWndCtrl(WIDC_STATIC1)->rect);
	m_pRectSource = &(GetWndCtrl(WIDC_STATIC2)->rect);
	m_pRectResult = &(GetWndCtrl(WIDC_STATIC3)->rect);
	m_pStart = (CWndButton*)GetDlgItem(WIDC_BUTTON1);
	m_pStart->EnableWindow(FALSE);

	CWndInventory* pWndInventory = (CWndInventory*)g_WndMng.CreateApplet(APP_INVENTORY);
	assert(pWndInventory != NULL);
#ifdef __TABBED_INV
	for( int i = 0; i < 4; ++i )
		pWndInventory->m_wndInvCtrl[i].SetDieFlag(TRUE);
#else
	pWndInventory->m_wndItemCtrl.SetDieFlag(TRUE);
#endif

	MoveParentCenter();
}
BOOL CWndLookChange::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(), APP_LOOKCHANGE, 0, 0, pWndParent);
}
BOOL CWndLookChange::OnDropIcon(LPSHORTCUT pShortcut, CPoint point)
{
	if( m_pRectDest->PtInRect(point) )
	{
		CItemElem *pItem = (CItemElem*)g_pPlayer->GetItemId(pShortcut->m_dwId);
		if( SetItem(pItem) )
			return TRUE;
	}else if( m_pRectSource->PtInRect(point) )
	{
		if( !m_pItemDest )
		{
			g_WndMng.PutDefinedString(TID_MMI_LOOKCHANGE03);
			return FALSE;
		}
		CItemElem *pItem = (CItemElem*)g_pPlayer->GetItemId(pShortcut->m_dwId);
		if( SetItem(pItem) )
			return TRUE;
	}
	return CWndNeuz::OnDropIcon(pShortcut, point);
}
void CWndLookChange::OnMouseWndSurface(CPoint point)
{
	if( m_pRectDest->PtInRect(point) && m_pItemDest )
	{
		PUT_TOOL_TIP(*m_pRectDest,point,m_pItemDest);
	}else if( m_pRectSource->PtInRect(point) && m_pItemSource )
	{
		PUT_TOOL_TIP(*m_pRectSource,point,m_pItemSource);
	}else if( m_pRectResult->PtInRect(point) )
	{
		CItemElem itemElem = *m_pItemDest;
		itemElem.SetLook(m_pItemSource->m_dwItemId);
		PUT_TOOL_TIP(*m_pRectResult,point,&itemElem);
	}
	CWndNeuz::OnMouseWndSurface(point);
}
void CWndLookChange::OnDraw(C2DRender *p2DRender)
{
	if( m_pItemDest )
	{
		CTexture *pTex = m_pItemDest->GetTexture();
		if( pTex )
			pTex->Render( p2DRender, m_pRectDest->TopLeft() + CPoint( 6, 6 ) );
	}
	if( m_pItemSource )
	{
		CTexture *pTex = m_pItemSource->GetTexture();
		if( pTex )
			pTex->Render( p2DRender, m_pRectSource->TopLeft() + CPoint( 6, 6 ) );
	}
	if( m_pItemDest && m_pItemSource )
	{
		CTexture *pTex = m_pItemSource->GetTexture();
		if( pTex )
			pTex->Render( p2DRender, m_pRectResult->TopLeft() + CPoint( 6, 6 ) );
	}
	CWndNeuz::OnDraw(p2DRender);
}
BOOL CWndLookChange::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	switch( nID )
	{
	case WIDC_BUTTON1:
		{
			if( m_pItemSource && m_pItemDest )
			{
				g_DPlay.SendLookChange( m_pItemSource->m_dwObjId, m_pItemDest->m_dwObjId );
				m_pItemSource->SetExtra(0);
				m_pItemDest->SetExtra(0);
				m_pStart->EnableWindow(FALSE);
				m_pItemDest = NULL;
				m_pItemSource = NULL;
			}
			break;
		}
	case WIDC_BUTTON2:
		{
			Destroy();
			break;
		}
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}
void CWndLookChange::OnRButtonUp(UINT nFlags, CPoint point)
{
	if( m_pRectDest->PtInRect(point) )
	{
		if( m_pItemDest )
			m_pItemDest->SetExtra(0);
		if( m_pItemSource )
			m_pItemSource->SetExtra(0);
		m_pItemSource = NULL;
		m_pItemDest = NULL;
		m_pStart->EnableWindow(FALSE);
	}
	if( m_pRectSource->PtInRect(point) )
	{
		if( m_pItemSource )
			m_pItemSource->SetExtra(0);
		m_pItemSource = NULL;
		m_pStart->EnableWindow(FALSE);
	}
	CWndNeuz::OnRButtonUp(nFlags,point);
}
int CWndLookChange::IsValidItem(CItemElem *pItem)
{
	ItemProp *prop = pItem->GetProp();
	if( !prop )
		return TID_MMI_LOOKCHANGE01;
	if( pItem->IsChangedLook() )
		return TID_MMI_LOOKCHANGE01;
	return -1;
}
BOOL CWndLookChange::SetItem(CItemElem *pItem)
{
	if( !pItem )
		return FALSE;
	CItemElem **ppItemTarget = NULL;
	int nMsg = IsValidItem(pItem);
	if( m_pItemDest )
	{
		if( pItem->m_dwItemId == m_pItemDest->m_dwItemId )
			return FALSE;
		if( nMsg == -1 )
		{
			if( pItem->GetProp()->bIsLooksChangeMaterial )
			{
				if( pItem->GetProp()->dwItemKind3 == m_pItemDest->GetProp()->dwItemKind3 
					&& (m_pItemDest->GetProp()->dwItemSex == pItem->GetProp()->dwItemSex 
						|| pItem->GetProp()->dwItemSex == SEX_SEXLESS)
					)
				{
					ppItemTarget = &m_pItemSource;
					m_pStart->EnableWindow();
				}else
					nMsg = TID_MMI_LOOKCHANGE07;
			}else
				nMsg = TID_MMI_LOOKCHANGE08;
		}
	}else{
		if( nMsg == -1 )
		{
			if( pItem->GetProp()->bCanLooksChange )
			{
				ppItemTarget = &m_pItemDest;
				if( m_pItemSource )
				{
					m_pItemSource->SetExtra(0);
					m_pItemSource = NULL;
				}
			}else
				nMsg = TID_MMI_LOOKCHANGE;
		}
	}
	if( ppItemTarget )
	{
		if( *ppItemTarget )
			(*ppItemTarget)->SetExtra(0);
		*ppItemTarget = pItem;
		(*ppItemTarget)->SetExtra(1);
	}
	if( nMsg != -1 )
	{
		g_WndMng.PutDefinedString(nMsg);
		return FALSE;
	}
	return TRUE;

}
#endif // __LOOKCHANGE
#ifdef __CONSIGNMENT_OLD
/*	Background Window
 *	Window Id:	APP_TRADEBG
 *	Controls:	WIDC_EDIT1		=	Avail count
 *				//Buttons Start
 *				WIDC_BUTTON1	=	Open Item List
 *				WIDC_BUTTON2	=	Offers
 *				WIDC_BUTTON3	=	Removal
 *				WIDC_BUTTON4	=	Avail //turn on/off
 *	Class:		CWndConsignmentBG
 *	Implementation by WurstbrotQT
 */
CWndConsignmentBG::CWndConsignmentBG()
{	
	m_pBtnMain		= NULL;
	m_pBtnRegister	= NULL;
	m_pBtnMassage	= NULL;
}
CWndConsignmentBG::~CWndConsignmentBG()
{
}
void CWndConsignmentBG::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pBtnMain		= (CWndButton*)GetDlgItem(WIDC_BUTTON1);
	m_pBtnRegister	= (CWndButton*)GetDlgItem(WIDC_BUTTON2);
	m_pBtnMassage	= (CWndButton*)GetDlgItem(WIDC_BUTTON3);
	m_rectRender = GetClientRect();
	m_rectRender.left = 5;
	m_rectRender.right += 18;
	m_rectRender.top = 40;
	m_rectRender.bottom += 20;
	m_wndTabCtrl.Create(0,m_rectRender,this,24);
	m_wndTabCtrl.m_bButtonTab = TRUE;

	m_pBtnMain->SetCheck(TRUE);
	
	m_wndRegister.Create( WBS_CHILD | WBS_NODRAWFRAME, m_rectRender, &m_wndTabCtrl, APP_TRADE_REGISTER );
	m_wndMassage.Create( WBS_CHILD | WBS_NODRAWFRAME, m_rectRender, &m_wndTabCtrl, APP_TRADE_MASSAGE );
	m_wndMain.Create( WBS_CHILD | WBS_NODRAWFRAME, m_rectRender, &m_wndTabCtrl, APP_TRADE_MAIN );

	WTCITEM tabTabItem;
	tabTabItem.mask = WTCIF_TEXT | WTCIF_PARAM;
	//tabTabItem.pszText = "Main";
	tabTabItem.pWndBase = &m_wndMain;
	m_wndTabCtrl.InsertItem( 0, &tabTabItem );
	//tabTabItem.pszText = "Register";
	tabTabItem.pWndBase = &m_wndRegister;
	m_wndTabCtrl.InsertItem( 1, &tabTabItem );
	//tabTabItem.pszText = "Massage";
	tabTabItem.pWndBase = &m_wndMassage;
	m_wndTabCtrl.InsertItem( 2, &tabTabItem );

	MoveParentCenter();
}
BOOL CWndConsignmentBG::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(), APP_TRADEBG, 0, 0, pWndParent);
}
BOOL CWndConsignmentBG::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( nID == WIDC_BUTTON2 || nID == WIDC_BUTTON3 || nID == WIDC_BUTTON1 )
		InitWindow(nID);
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}
void CWndConsignmentBG::InitWindow(UINT nID)
{
	m_pBtnRegister->SetCheck(FALSE);
	m_pBtnMassage->SetCheck(FALSE);
	m_pBtnMain->SetCheck(FALSE);
	switch( nID )
	{
	case WIDC_BUTTON2:
		{
			// 2nd tab
			if( m_wndTabCtrl.GetCurSel() != 1 )
			{
				m_wndTabCtrl.SetCurSel(1);
				m_wndRegister.Update();
			}
			m_pBtnRegister->SetCheck(TRUE);
			break;
		}
	case WIDC_BUTTON3:
		{
			// 3rd tab
			if( m_wndTabCtrl.GetCurSel() != 2 )
			{
				m_wndTabCtrl.SetCurSel(2);
				m_pBtnMassage->SetCheck(TRUE);
			}
			m_wndMassage.Update();
			break;
		}
	default:
		{
			// every other case: 1st tab
			if( m_wndTabCtrl.GetCurSel() != 0 )
			{
				m_wndTabCtrl.SetCurSel(0);
				m_pBtnMain->SetCheck(TRUE);
			}
			m_wndMassage.Update();
			break;
		}
	}
}
/*	Trade Window
 *	Window Id:	APP_TRADE_TRADE
 *	Controls:	WIDC_EDIT1		=	Item Count
 *				WIDC_EDIT2		=	Item Price
 *				WIDC_STATIC5	=	Entire Sell Price
 *				WIDC_BUTTON1	=	Price 1
 *				...				=	Price n
 *				WIDC_BUTTON9	=	Price 9
 *				WIDC_BUTTON10	=	Price 0
 *				WIDC_BUTTON17	=	Price 00
 *				WIDC_BUTTON18	=	Price 000
 *				WIDC_BUTTON19	=	Price 0000
 *				WIDC_BUTTON20	=	Max Price
 *				WIDC_BUTTON15	=	Clear
 *				WIDC_BUTTON16	=	Backspace
 *				WIDC_BUTTON13	=	Ok
 *				WIDC_BUTTON14	=	Cancel
 *				WIDC_BUTTON11	=	Count - 1
 *				WIDC_BUTTON12	=	Count + 1
 */
CWndConsignmentTrade::CWndConsignmentTrade()
{
	m_pItemSell = NULL;
}
void CWndConsignmentTrade::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	m_pEdSellCount = (CWndEdit*)GetDlgItem(WIDC_EDIT1);
	m_pEdSellPrice = (CWndEdit*)GetDlgItem(WIDC_EDIT2);
	m_pStcSellPrice = (CWndStatic*)GetDlgItem(WIDC_STATIC5);
	m_pBtnCountDown = (CWndButton*)GetDlgItem(WIDC_BUTTON11);
	m_pBtnCountUp = (CWndButton*)GetDlgItem(WIDC_BUTTON12);
	m_pEdSellCount->AddWndStyle(WSS_MONEY);
	m_pEdSellPrice->AddWndStyle(WSS_MONEY);
	m_pStcSellPrice->AddWndStyle(WSS_MONEY);
	m_pEdSellCount->EnableWindow(FALSE);
	m_pEdSellPrice->EnableWindow(FALSE);
	Reset();
	MoveParentCenter();
}
BOOL CWndConsignmentTrade::Initialize(CWndBase *pWndParent, DWORD dwWndId)
{
	if( g_WndMng.m_pWndWorld && g_WndMng.m_pWndWorld->GetMouseMode() == 1 )
	{
		g_WndMng.m_pWndWorld->SetMouseMode( 0 );
	}
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(), APP_TRADE_TRADE,WBS_MODAL,0,pWndParent);
}
BOOL CWndConsignmentTrade::OnChildNotify(UINT message,UINT nID,LRESULT *pLResult)
{
	switch( nID )
	{
	case WIDC_BUTTON1: // 1
		{
			OnChar('1');
		}
		break;
	case WIDC_BUTTON2: // 2
		{
			OnChar('2');
		}
		break;
	case WIDC_BUTTON3: // 3
		{
			OnChar('3');	
		}
		break;
	case WIDC_BUTTON4: // 4
		{
			OnChar('4');
		}
		break;
	case WIDC_BUTTON5: // 5
		{
			OnChar('5');
		}
		break;
	case WIDC_BUTTON6: // 6
		{
			OnChar('6');
		}
		break;
	case WIDC_BUTTON7: // 7
		{
			OnChar('7');
		}
		break;
	case WIDC_BUTTON8: // 8
		{
			OnChar('8');
		}
		break;
	case WIDC_BUTTON9: // 9
		{
			OnChar('9');
		}
		break;
	case WIDC_BUTTON10: // 0
		{
			OnChar('0');
		}
		break;
	case WIDC_BUTTON17: // 00
		{
			OnChar('0');
			OnChar('0');
		}
		break;
	case WIDC_BUTTON18: // 000
		{
			OnChar('0');
			OnChar('0');
			OnChar('0');
		}
		break;
	case WIDC_BUTTON19: // 0000
		{
			OnChar('0');
			OnChar('0');
			OnChar('0');
			OnChar('0');
		}
		break;
	case WIDC_BUTTON20: // max
		{
			int nPrice = 2000000000 / m_nItemCount;
			m_strPrice.Format("%d",nPrice);
			Set();
		}
		break;
	case WIDC_BUTTON15: // clear
		{
			Reset();
		}
		break;
	case WIDC_BUTTON16: // backspace
		{
			OnChar('b');
		}
		break;
	case WIDC_BUTTON13: // OK
		{
			if( m_pItemSell )
			{
				if( m_nItemCount >= 1 && m_nItemCount <= m_pItemSell->m_nItemNum )
				{
					unsigned int nPrice;
					sscanf(m_strPrice,"%ui",&nPrice);
					if( nPrice * m_nItemCount <= INT_MAX && nPrice > 0 )
					{
						g_DPlay.SendConsignmentAddItem(m_pItemSell->m_dwObjId,nPrice,m_nItemCount);
					}
				}
			}
			Destroy();
		}
		break;
	case WIDC_BUTTON14: // Cancel
		{
			Destroy();
		}
		break;
	case WIDC_BUTTON11: // count - 1
		{
			OnCount(-1);
		}
		break;
	case WIDC_BUTTON12: // count + 1
		{
			OnCount(1);
		}
		break;
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}
void CWndConsignmentTrade::OnChar(char cChar)
{
	if( cChar == 'b' )
	{
		if( m_strPrice.GetLength() == 1 )
		{
			m_strPrice = "0";
		}else
		{
			m_strPrice.Delete(m_strPrice.GetLength()-1);
		}
	}else
	{
		if( m_strPrice == "0" )
		{
			m_strPrice = cChar;
		}else{
			CString strTemp = m_strPrice;
			strTemp += cChar;
			unsigned int nPrice;
			sscanf(strTemp,"%ui",&nPrice);
			if( nPrice * m_nItemCount <= INT_MAX )
			{
				m_strPrice = strTemp;
			}
		}
	}
	Set();
}
void CWndConsignmentTrade::OnCount(int nCount)
{
	unsigned int nPrice;
	sscanf(m_strPrice,"%ui",&nPrice);
	if( nPrice * (m_nItemCount + nCount) <= INT_MAX && m_nItemCount + nCount <= m_pItemSell->m_nItemNum )
	{
		m_nItemCount += nCount;
	}
	m_pBtnCountDown->EnableWindow(TRUE);
	m_pBtnCountUp->EnableWindow(TRUE);
	Set();
}
void CWndConsignmentTrade::Reset()
{
	m_nItemCount = 1;
	m_strPrice = "0";
	m_pBtnCountDown->EnableWindow(TRUE);
	m_pBtnCountUp->EnableWindow(TRUE);
	Set();
}
void CWndConsignmentTrade::Set()
{
	CString strTmp;
	unsigned int nPrice;
	sscanf(m_strPrice,"%ui",&nPrice);
	if( m_nItemCount <= 1 )
	{
		m_nItemCount = 1;
		m_pBtnCountDown->EnableWindow(FALSE);
	}
	if( m_nItemCount == m_pItemSell->m_nItemNum || (m_nItemCount + 1) * nPrice > INT_MAX )
		m_pBtnCountUp->EnableWindow(FALSE);
	strTmp.Format("%d",m_nItemCount);
	m_pEdSellPrice->SetString(m_strPrice);
	m_pEdSellCount->SetString(strTmp);
	nPrice *= m_nItemCount;
	strTmp.Format("%d",nPrice);
	m_pStcSellPrice->SetTitle(strTmp);
}
/*	Register Window
 *	Window Id:	APP_TRADE_REGISTER
 *	Controls:	WIDC_LISTBOX1	=	Already Registered Items
 *				WIDC_STATIC4	=	Appreciated sell price
 *				WIDC_STATIC1	=	Registered Item Count
 *				WIDC_BUTTON1	=	Sort By Name
 *				WIDC_BUTTON2	=	Sort By Level
 *				WIDC_BUTTON3	=	Sort By Price
 *				WIDC_BUTTON4	=	Sort By Price Per Item
 *				WIDC_BUTTON5	=	Sort By End Time
 *	Class:		CWndConsignmentRegister
 *	Implementation by WurstbrotQT
 */
CWndConsignmentRegister::CWndConsignmentRegister()
{
	m_bUpperCase = false;
	m_ppRegisteredItems = NULL;
	m_cResultCount = 0;
}
CWndConsignmentRegister::~CWndConsignmentRegister()
{
	SAFE_DELETE_ARRAY(m_ppRegisteredItems);
}
void CWndConsignmentRegister::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pListRegistered = (CWndListBox*)GetDlgItem(WIDC_LISTBOX1);
	m_pStcApprPrice	  = (CWndStatic*)GetDlgItem(WIDC_STATIC4);
	m_pStcRegistered  = (CWndStatic*)GetDlgItem(WIDC_STATIC1);
	m_pStcApprPrice->AddWndStyle(WSS_MONEY);

	Update();
}
BOOL CWndConsignmentRegister::Initialize(CWndBase *pWndParent, DWORD dwWndId)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_TRADE_REGISTER,0,0,pWndParent);
}
void CWndConsignmentRegister::Reset()
{
	m_pListRegistered->ResetContent();
	SAFE_DELETE_ARRAY(m_ppRegisteredItems);
}
void CWndConsignmentRegister::Register(CAr &ar)
{
	__int64 nApprPrice = 0;
	char cCount;
	ar >> cCount;
	SetResultCount(cCount);
	m_ppRegisteredItems = new CConsignmentItem*[cCount];
	for( char c = 0; c < cCount; ++c )
	{
		CConsignmentItem *p = new CConsignmentItem;
		p->Serialize(ar);
		nApprPrice += p->GetPrice() * p->GetCount();

		ItemProp *pProp = prj.GetItemProp(p->GetItemId());
		m_pListRegistered->AddString(pProp->szName);

		m_ppRegisteredItems[c] = p;
	}
	SetApprPrice(nApprPrice);
}
void CWndConsignmentRegister::SetApprPrice(__int64 nPrice)
{
	CString strBuf;
	strBuf.Format("%I64d",nPrice);
	m_pStcApprPrice->SetTitle(strBuf);
}
void CWndConsignmentRegister::SetResultCount(char cCount)
{
	CString strBuf;
	strBuf.Format("%d/20",cCount);
	m_pStcRegistered->SetTitle(strBuf);
	m_cResultCount = cCount;
}
char CWndConsignmentRegister::GetTotalCount()
{
	return m_cResultCount;
}
void CWndConsignmentRegister::Update()
{
	g_DPlay.SendConsignmentGetRegisteredItems();
}
BOOL CWndConsignmentRegister::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( message == WNM_CLICKED )
	{
		switch(nID)
		{
		case WIDC_BUTTON1:
			m_bUpperCase = !m_bUpperCase;
			SortByName();
			break;
		case WIDC_BUTTON2:
			m_bUpperCase = !m_bUpperCase;
			SortByLevel();
			break;
		case WIDC_BUTTON3:
			m_bUpperCase = !m_bUpperCase;
			SortByPrice();
			break;
		case WIDC_BUTTON4:
			m_bUpperCase = !m_bUpperCase;
			SortByPricePerItem();
			break;
		case WIDC_BUTTON5:
			m_bUpperCase = !m_bUpperCase;
			SortByEndTime();
			break;
		}
	}
	else if( message == WNM_DBLCLK )
	{
		if( nID == m_pListRegistered->GetWndId() )
		{
			CConsignmentItem *pItem = GetRegistered(m_pListRegistered->GetCurSel());
			if( !pItem )
				return FALSE;
			ItemProp *pProp = prj.GetItemProp(pItem->GetItemId());
			if( !pProp )
				return FALSE;
			CWndConfirm *pConfirm = new CWndConfirm();
			CString strText;
			strText.Format(prj.GetText(TID_MMI_TRADESYSTEM_CANCELTEXT01),pProp->szName);
			pConfirm->SetText(strText);
			pConfirm->Initialize(this);
		}
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}
BOOL CWndConsignmentRegister::OnDropIcon(LPSHORTCUT pShortcut, CPoint point)
{
	CItemElem *pItem = (CItemElem*)g_pPlayer->GetItemId(pShortcut->m_dwId);
	if( pItem )
	{
		if( pItem->IsBinds() || g_pPlayer->m_vtInfo.IsTrading(pItem) || pItem->GetExtra() )
			return FALSE;
		if( m_cResultCount >= 20 )
			return FALSE;
		CWndConsignmentTrade *pWndConsignmentTrade = new CWndConsignmentTrade;
		pWndConsignmentTrade->SetItem(pItem);
		pWndConsignmentTrade->Initialize(this);
	}
	return TRUE;
}
BOOL CWndConsignmentRegister::OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase)
{
	if( pWndBase && pWndBase->GetWndId() == APP_MESSAGEBOX )
	{
		if( nID == IDYES )
		{
			int nSel = m_pListRegistered->GetCurSel();
			if( nSel < 0 || nSel >= m_cResultCount )
				return TRUE;
			if( m_ppRegisteredItems[nSel] == NULL )
				return TRUE;
			g_DPlay.SendConsignmentRemoveItem(m_ppRegisteredItems[nSel]->GetSEQ());
		}
	}
	return TRUE;
}
void CWndConsignmentRegister::Swap(int nLeft, int nRight)
{
	CConsignmentItem *pTemp = m_ppRegisteredItems[nLeft];
	m_ppRegisteredItems[nLeft] = m_ppRegisteredItems[nRight];
	m_ppRegisteredItems[nRight] = pTemp;
}
void CWndConsignmentRegister::SortByName()
{
	for(int i = 0; i < m_cResultCount; ++i)
	{
		if(!m_ppRegisteredItems[i])
			break;
		for(int j = i+1; j < m_cResultCount; ++j)
		{
			if( !m_ppRegisteredItems[j] )
				break;
			std::string strLeft, strRight;
			strLeft = prj.GetItemProp(m_ppRegisteredItems[i]->GetItemId())->szName;
			strRight = prj.GetItemProp(m_ppRegisteredItems[j]->GetItemId())->szName;
			if( m_bUpperCase && strLeft < strRight || !m_bUpperCase && strLeft > strRight )
				Swap(i,j);
		}
	}
}
void CWndConsignmentRegister::SortByLevel()
{
	for(int i = 0; i < m_cResultCount; ++i)
	{
		if(!m_ppRegisteredItems[i])
			break;
		for(int j = i+1; j < m_cResultCount; ++j)
		{
			if( !m_ppRegisteredItems[j] )
				break;
			int nLeft, nRight;
			nLeft = prj.GetItemProp(m_ppRegisteredItems[i]->GetItemId())->dwLimitLevel1;
			nRight = prj.GetItemProp(m_ppRegisteredItems[j]->GetItemId())->dwLimitLevel1;
			if( m_bUpperCase && nLeft < nRight || !m_bUpperCase && nLeft > nRight )
				Swap(i,j);
		}
	}
}
void CWndConsignmentRegister::SortByPrice()
{
	for(int i = 0; i < m_cResultCount; ++i)
	{
		if(!m_ppRegisteredItems[i])
			break;
		for(int j = i+1; j < m_cResultCount; ++j)
		{
			if( !m_ppRegisteredItems[j] )
				break;
			int nLeft, nRight;
			nLeft = m_ppRegisteredItems[i]->GetPrice() * m_ppRegisteredItems[i]->GetCount();
			nRight = m_ppRegisteredItems[j]->GetPrice() * m_ppRegisteredItems[j]->GetCount();
			if( m_bUpperCase && nLeft < nRight || !m_bUpperCase && nLeft > nRight )
				Swap(i,j);
		}
	}
}
void CWndConsignmentRegister::SortByPricePerItem()
{
	for(int i = 0; i < m_cResultCount; ++i)
	{
		if(!m_ppRegisteredItems[i])
			break;
		for(int j = i+1; j < m_cResultCount; ++j)
		{
			if( !m_ppRegisteredItems[j] )
				break;
			int nLeft, nRight;
			nLeft = m_ppRegisteredItems[i]->GetPrice();
			nRight = m_ppRegisteredItems[j]->GetPrice();
			if( m_bUpperCase && nLeft < nRight || !m_bUpperCase && nLeft > nRight )
				Swap(i,j);
		}
	}
}
void CWndConsignmentRegister::SortByEndTime()
{
	for(int i = 0; i < m_cResultCount; ++i)
	{
		if(!m_ppRegisteredItems[i])
			break;
		for(int j = i+1; j < m_cResultCount; ++j)
		{
			if( !m_ppRegisteredItems[j] )
				break;
			__int64 nLeft, nRight;
			nLeft = m_ppRegisteredItems[i]->GetEndTime();
			nRight = m_ppRegisteredItems[j]->GetEndTime();
			if( m_bUpperCase && nLeft < nRight || !m_bUpperCase && nLeft > nRight )
				Swap(i,j);
		}
	}
}

/*	Main Window
 *	Window Id:	APP_TRADE_MAIN
 *	Controls:	//search controls
 *				WIDC_CHECK1		=	Normal Items
 *				WIDC_CHECK2		=	Unique Items
 *				WIDC_CHECK3		=	Ultimate Items
 *				WIDC_CHECK4		=	Baruna Items
 *				WIDC_TREECTRL1	=	Item Kind List
 *				WIDC_EDIT1		=	Min Level
 *				WIDC_EDIT5		=	Max Level
 *				WIDC_EDIT2		=	Min Upgrade
 *				WIDC_EDIT3		=	Max Upgrade
 *				WIDC_COMBOBOX1	=	?? //TODO
 *				WIDC_EDIT4		=	Item Name Substring
 *				//output
 *				WIDC_LISTBOX1	=	Item List
 *				WIDC_STATIC4	=	Result Set Size
 *				//Buttons Start
 *				WIDC_BUTTON3	=	Start Search
 *				WIDC_BUTTON4	=	Reset Search
 *				WIDC_BUTTON2	=	Sort By Name
 *				WIDC_BUTTON20	=	Sort By Level
 *				WIDC_BUTTON21	=	Sort By Price
 *				WIDC_BUTTON22	=	Sort By Price/Item
 *				WIDC_BUTTON23	=	Sort By Vendor
 *				WIDC_BUTTON5	=	Buy
 *				WIDC_BUTTON24	=	Update
 *				WIDC_BUTTON6	=	First Page
 *				WIDC_BUTTON19	=	Last Page
 *				WIDC_BUTTON7	=	Previous 10 Pages
 *				WIDC_BUTTON18	=	Next 10 Pages
 *				WIDC_BUTTON8	=	Page 1
 *				...
 *				WIDC_BUTTON17	=	Page 10
 *	Class:		CWndConsignmentMain
 *	Implementation by WurstbrotQT
 */
CWndConsignmentMain::CWndConsignmentMain()
{
	m_pChkNormal = m_pChkUnique = m_pChkUlti = m_pChkBaruna = NULL;
	m_pTreeKind = NULL;
	m_pListResult = NULL;
	m_pEdMinLv = m_pEdMaxLv = m_pEdMinUp = m_pEdMaxUp = m_pEdSrchStr = NULL;
	for( int i = 0; i < 10; ++i )
		m_pBtnPages[i] = NULL;
	m_nCurPage = 0;
	m_nSizeResultSet = 0;
	ZeroMemory(&m_consSearch, sizeof(m_consSearch));
	m_bUpperCase = false;
	bClicked = NULL;
	ConsignmentPage *pg = CWndConsignmentMain::GetPage();
	pg->cCount = 0;
	SAFE_DELETE_ARRAY(pg->consItems);
}
BOOL CWndConsignmentMain::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_TRADE_MAIN,dwStyle,0,pWndParent);
}
void CWndConsignmentMain::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pChkNormal = (CWndButton*)GetDlgItem(WIDC_CHECK1);
	m_pChkUnique = (CWndButton*)GetDlgItem(WIDC_CHECK2);
	m_pChkUlti = (CWndButton*)GetDlgItem(WIDC_CHECK3);
	m_pChkBaruna = (CWndButton*)GetDlgItem(WIDC_CHECK4);
	m_pTreeKind = (CWndTreeCtrl*)GetDlgItem(WIDC_TREECTRL1);
	m_pListResult = (CWndListBox*)GetDlgItem(WIDC_LISTBOX1);
	m_pEdMaxLv = (CWndEdit*)GetDlgItem(WIDC_EDIT5);
	m_pEdMinLv = (CWndEdit*)GetDlgItem(WIDC_EDIT1);
	m_pEdMinUp = (CWndEdit*)GetDlgItem(WIDC_EDIT2);
	m_pEdMaxUp = (CWndEdit*)GetDlgItem(WIDC_EDIT3);
	m_pEdSrchStr = (CWndEdit*)GetDlgItem(WIDC_EDIT4);
	m_pStcResultSize = (CWndStatic*)GetDlgItem(WIDC_STATIC4);
  
	m_pComboSensitivity = (CWndComboBox*)GetDlgItem(WIDC_COMBOBOX1);
	m_pComboSensitivity->AddString(prj.GetText(TID_MMI_TRADESYSTEM_ITEMSEARCHINCLUSION01));
	m_pComboSensitivity->AddString(prj.GetText(TID_MMI_TRADESYSTEM_ITEMSEARCHACCORD01));
	int i = 0;
	m_pBtnPages[i++] = (CWndButton*)GetDlgItem(WIDC_BUTTON8 );
	m_pBtnPages[i++] = (CWndButton*)GetDlgItem(WIDC_BUTTON9 );
	m_pBtnPages[i++] = (CWndButton*)GetDlgItem(WIDC_BUTTON10);
	m_pBtnPages[i++] = (CWndButton*)GetDlgItem(WIDC_BUTTON11);
	m_pBtnPages[i++] = (CWndButton*)GetDlgItem(WIDC_BUTTON12);
	m_pBtnPages[i++] = (CWndButton*)GetDlgItem(WIDC_BUTTON13);
	m_pBtnPages[i++] = (CWndButton*)GetDlgItem(WIDC_BUTTON14);
	m_pBtnPages[i++] = (CWndButton*)GetDlgItem(WIDC_BUTTON15);
	m_pBtnPages[i++] = (CWndButton*)GetDlgItem(WIDC_BUTTON16);
	m_pBtnPages[i] =   (CWndButton*)GetDlgItem(WIDC_BUTTON17);
	m_pStcResultSize->SetTitle("0");
	LoadTreeCtrl();
	ResetSearch();
	Update();
}
BOOL CWndConsignmentMain::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	bool bUpdate = false;
	int nOldPage = m_nCurPage;
	for( int i = 0; i < 10; ++i )
	{
		if( nID == m_pBtnPages[i]->GetWndId() )
		{
			if( m_pBtnPages[i]->m_bEnable )
			{
				if( m_pBtnPages[i]->GetCheck() == FALSE )
				{
					bUpdate = true;
					m_nCurPage = (m_nCurPage - m_nCurPage % 10) + i;
				}
			}
		}
	}
	switch( nID )
	{
	case WIDC_BUTTON6: //first page
		{
			m_nCurPage = 0;
			bUpdate = true;
			break;
		}
	case WIDC_BUTTON19: //last page
		{
			m_nCurPage = m_nSizeResultSet / 10 + (m_nSizeResultSet % 10 == 0 ? 0:1) - 1;
			bUpdate = true;
			break;
		}
	case WIDC_BUTTON7: //prev 10
		{
			m_nCurPage -= 10;
			if( m_nCurPage < 0 )
				m_nCurPage = 0;
			bUpdate = true;
			break;
		}
	case WIDC_BUTTON18: //next 10
		{
			m_nCurPage += 10;
			int nMaxPages = m_nSizeResultSet / 10 + (m_nSizeResultSet % 10 == 0 ? 0:1);
			if( m_nCurPage >= nMaxPages )
				m_nCurPage = nMaxPages - 1;
			bUpdate = true;
			break;
		}
	case WIDC_BUTTON5: //buy
		{
			int nSel = m_pListResult->GetCurSel();
			if( nSel < 0 || nSel >= GetPage()->cCount )
				return FALSE;
			CConsignmentItem *pItem = &GetPage()->consItems[nSel];
			if( (UINT)g_pPlayer->GetGold() < (UINT)(pItem->GetPrice() * pItem->GetCount()) )
			{
				g_WndMng.OpenMessageBox(prj.GetText(TID_MMI_TRADESYSTEM_BUYTEXT01),MB_OK,this);
				return FALSE;
			}
			ItemProp *pProp = prj.GetItemProp(pItem->GetItemId());
			if( pProp == NULL )
				return FALSE;
			CWndConfirm *pConfirm = new CWndConfirm();
			CString strConfirmMsg;
			strConfirmMsg.Format(prj.GetText(TID_MMI_TRADESYSTEM_BUYTEXT04),pProp->szName,pItem->GetPrice() * pItem->GetCount());
			pConfirm->SetText(strConfirmMsg);
			pConfirm->Initialize(this);
			break;
		}
	case WIDC_BUTTON24:	//update
		{
			g_DPlay.SendConsignmentSearch(m_consSearch);
			break;
		}
	case WIDC_BUTTON3: //Start Search
		{
			m_consSearch.bBaruna = m_pChkBaruna->GetCheck() != FALSE;
			m_consSearch.bNormal = m_pChkNormal->GetCheck() != FALSE;
			m_consSearch.bUltimate = m_pChkUlti->GetCheck() != FALSE;
			m_consSearch.bUnique = m_pChkUnique->GetCheck() != FALSE;
			if( m_pTreeKind->GetCurSel() )
			{
				m_consSearch.dwFilter = m_pTreeKind->GetCurSel()->m_dwData;
				if( m_pTreeKind->GetCurSel()->m_lpParent )
					m_consSearch.bType1 = m_pTreeKind->GetCurSel()->m_lpParent->m_dwData == NULL_ID;
				else
					m_consSearch.dwFilter = NULL_ID;
			}
			else
				m_consSearch.dwFilter = NULL_ID;
			m_consSearch.nAbilityMax = atoi(m_pEdMaxUp->GetString());
			m_consSearch.nAbilityMin = atoi(m_pEdMinUp->GetString());
			m_consSearch.nLvMax = atoi(m_pEdMaxLv->GetString());
			m_consSearch.nLvMin = atoi(m_pEdMinLv->GetString());
			m_consSearch.nPage = 0;

			m_consSearch.bSearchSensitive = m_pComboSensitivity->GetCurSel() == 1;

			strcpy(m_consSearch.szName, m_pEdSrchStr->GetString());
			m_consSearch.szName[strlen(m_pEdSrchStr->GetString())] = 0;
			SAFE_DELETE_ARRAY(bClicked);
			Update();
			break;
		}
	case WIDC_BUTTON4: //Reset Search
		{
			ResetSearch();
			break;
		}
	case WIDC_BUTTON2: //Sort By Name
		m_bUpperCase = !m_bUpperCase;
		SortByName();
		break;
	case WIDC_BUTTON20: //Sort By Level
		m_bUpperCase = !m_bUpperCase;
		SortByLevel();
		break;
	case WIDC_BUTTON21: //Sort By Price
		m_bUpperCase = !m_bUpperCase;
		SortByPrice();
		break;
	case WIDC_BUTTON22: //Sort By Price/Item
		m_bUpperCase = !m_bUpperCase;
		SortByPricePerItem();
		break;
	case WIDC_BUTTON23:	//Sort By Vendor
		m_bUpperCase = !m_bUpperCase;
		SortByVendor();
		break;
	}
	if( message == EN_CHANGE )
		OnTextChanged(nID);

	if( bUpdate && nOldPage != m_nCurPage )
	{
		bClicked[nOldPage] = true; 
		m_consSearch.nPage = m_nCurPage;
		Update();
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}

BOOL CWndConsignmentMain::OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase)
{
	if( pWndBase && pWndBase->GetWndId() == APP_MESSAGEBOX )
	{
		if( nID == IDYES )
		{
			int nSel = m_pListResult->GetCurSel();
			if( nSel < 0 || nSel >= GetPage()->cCount )
				return FALSE;
			CConsignmentItem *pItem = &GetPage()->consItems[nSel];
			g_DPlay.SendConsignmentBuyItem(pItem->GetSEQ());
		}
	}
	return TRUE;
}

void CWndConsignmentMain::Swap(int nLeft, int nRight)
{
	ConsignmentPage *pPage = CWndConsignmentMain::GetPage();
	CConsignmentItem consTemp = pPage->consItems[nLeft];
	pPage->consItems[nLeft] = pPage->consItems[nRight];
	pPage->consItems[nRight] = consTemp;
}

void CWndConsignmentMain::SortByName()
{
	ConsignmentPage *pPage = CWndConsignmentMain::GetPage();
	for(int i = 0; i < pPage->cCount; ++i )
	{
		for(int j = i+1; j < pPage->cCount; ++j)
		{
			std::string strLeft, strRight;
			strLeft = prj.GetItemProp(pPage->consItems[i].GetItemId())->szName;
			strRight = prj.GetItemProp(pPage->consItems[j].GetItemId())->szName;
			if( strLeft > strRight && m_bUpperCase || strLeft < strRight && !m_bUpperCase )
				Swap(i,j);
		}
	}
}

void CWndConsignmentMain::SortByLevel()
{
	ConsignmentPage *pPage = CWndConsignmentMain::GetPage();
	for(int i = 0; i < pPage->cCount; ++i )
	{
		for(int j = i+1; j < pPage->cCount; ++j)
		{
			ItemProp *pPropLeft = prj.GetItemProp(pPage->consItems[i].GetItemId());
			ItemProp *pPropRight = prj.GetItemProp(pPage->consItems[j].GetItemId());
			if( pPropLeft->dwLimitLevel1 > pPropRight->dwLimitLevel1 && m_bUpperCase || pPropLeft->dwLimitLevel1 < pPropRight->dwLimitLevel1 && !m_bUpperCase )
				Swap(i,j);
		}
	}
}

void CWndConsignmentMain::SortByPrice()
{
	ConsignmentPage *pPage = CWndConsignmentMain::GetPage();
	for(int i = 0; i < pPage->cCount; ++i )
	{
		for(int j = i+1; j < pPage->cCount; ++j)
		{
			if( pPage->consItems[i].GetPrice()*pPage->consItems[i].GetCount() > pPage->consItems[j].GetPrice()*pPage->consItems[j].GetCount() && m_bUpperCase || pPage->consItems[i].GetPrice()*pPage->consItems[i].GetCount() < pPage->consItems[j].GetPrice()*pPage->consItems[j].GetCount() && !m_bUpperCase )
				Swap(i,j);
		}
	}
}


void CWndConsignmentMain::SortByPricePerItem()
{
	ConsignmentPage *pPage = CWndConsignmentMain::GetPage();
	for(int i = 0; i < pPage->cCount; ++i )
	{
		for(int j = i+1; j < pPage->cCount; ++j)
		{
			if( pPage->consItems[i].GetPrice() > pPage->consItems[j].GetPrice() && m_bUpperCase || pPage->consItems[i].GetPrice() < pPage->consItems[j].GetPrice() && !m_bUpperCase )
				Swap(i,j);
		}
	}
}

void CWndConsignmentMain::SortByVendor()
{
	ConsignmentPage *pPage = CWndConsignmentMain::GetPage();
	for(int i = 0; i < pPage->cCount; ++i )
	{
		for(int j = i+1; j < pPage->cCount; ++j)
		{
			std::string strLeft = CPlayerDataCenter::GetInstance()->GetPlayerData(pPage->consItems[i].GetVendor(),TRUE)->szPlayer;
			std::string strRight = CPlayerDataCenter::GetInstance()->GetPlayerData(pPage->consItems[j].GetVendor(),TRUE)->szPlayer;
			if( strLeft > strRight && m_bUpperCase || strLeft < strRight && !m_bUpperCase )
				Swap(i,j);
		}
	}
}

void CWndConsignmentMain::UpdateButtons()
{
	int nMaxPages = m_nSizeResultSet / 10 + (m_nSizeResultSet % 10 == 0 ? 0:1);
	int nBtnId = m_nCurPage % 10;
	int nStartPg = m_nCurPage - nBtnId;
	int nCount = 10;
	if( nMaxPages - nStartPg < 10 )
		nCount = nMaxPages - nStartPg;
	if( bClicked == NULL )
	{
		bClicked = new bool[nMaxPages];
		ZeroMemory(bClicked,sizeof(bClicked));
	}
	for( int i = 0; i < nCount; ++i )
	{
		CString strTitle;
		strTitle.Format("%d", nStartPg + i + 1);
		if( bClicked[nStartPg+i] )
			m_pBtnPages[i]->m_dwColor = 0xffff0000;
		else
			m_pBtnPages[i]->m_dwColor = 0xff000000;
		m_pBtnPages[i]->SetTitle(strTitle);
		m_pBtnPages[i]->SetCheck(FALSE);
		m_pBtnPages[i]->EnableWindow(TRUE);
	}
	for( int i = nCount; i < 10; ++i )
	{
		m_pBtnPages[i]->SetTitle("");
		m_pBtnPages[i]->EnableWindow(FALSE);
	}
	m_pBtnPages[nBtnId]->SetCheck(TRUE);

}
void CWndConsignmentMain::UpdatePage(int nSizeResultSet)
{
	//main point: get it work, the graphical design isn't important atm
	m_nSizeResultSet = nSizeResultSet;
	m_nCurPage = m_consSearch.nPage;
	UpdateButtons();
	CString strResultSize;
	strResultSize.Format("%d",m_nSizeResultSet);
	m_pStcResultSize->SetTitle(strResultSize);
	m_pListResult->ResetContent();
	for( int i = 0; i < GetPage()->cCount; ++i )
	{
		ItemProp *pProp = prj.GetItemProp(GetPage()->consItems[i].GetItemId());
		if( !pProp )
			continue;
		m_pListResult->AddString(pProp->szName);
	}

}

void CWndConsignmentMain::LoadTreeCtrl()
{
	DWORD dwColor = 0xFFFFFFFF;
	DWORD dwSelectColorV19 = 0xFF46ec47;
	LPTREEELEM pTop = m_pTreeKind->InsertItem(NULL,prj.GetText(TID_DIAG_0063), NULL_ID,  TRUE, FALSE,dwColor,dwSelectColorV19);
	pTop->m_bOpen = TRUE;
	m_pTreeKind->SetCurSel(NULL_ID);

	LPTREEELEM pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTWEAPON01), TYPE1_WEAPON, TRUE, FALSE,dwColor,dwSelectColorV19);

	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST08), TYPE2_WEAPON_ONESWORD, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST09), TYPE2_WEAPON_TWOSWORD, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST10), TYPE2_WEAPON_ONEAXE, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST11), TYPE2_WEAPON_TWOAXE, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST12), TYPE2_WEAPON_KNUCKLE, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST13), TYPE2_WEAPON_STICK, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST14), TYPE2_WEAPON_BOW, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST15), TYPE2_WEAPON_STAFF, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST16), TYPE2_WEAPON_YOYO, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST17), TYPE2_WEAPON_WAND, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST18), TYPE2_ARMOR_FORCEZEM, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST19), TYPE2_ARMOR_MAGICBOOK, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST20), TYPE2_NONE, TRUE, FALSE,dwColor,dwSelectColorV19);//ändern

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTAOMOR02), TYPE1_ARMOR, TRUE, FALSE,dwColor,dwSelectColorV19);

	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST21), TYPE2_ARMOR_HELMET, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST22), TYPE2_ARMOR_SUIT, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST23), TYPE2_ARMOR_SUIT, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST24), TYPE2_ARMOR_BOOTS, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST25), TYPE2_ARMOR_SHIELD, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTACCESSORY03), TYPE1_ACCESSORY, TRUE, FALSE,dwColor,dwSelectColorV19);

	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST26), TYPE2_ACCESSORY_RING, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST27), TYPE2_ACCESSORY_EARRING, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST28), TYPE2_ACCESSORY_NECKLACE, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTMATERIAL04), TYPE1_MATERIAL, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTMATERIAL04), TYPE2_ACCESSORY_NECKLACE, TRUE, FALSE,dwColor,dwSelectColorV19);//ändern

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTCONSUME05), TYPE1_CONSUME, TRUE, FALSE,dwColor,dwSelectColorV19);

	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST30), TYPE2_CONSUME_POTION, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST31), TYPE2_CONSUME_SCROLL, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST32), TYPE2_CONSUME_POSTER, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST33), TYPE2_NONE, TRUE, FALSE,dwColor,dwSelectColorV19);//ändern

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTCOSTUME07), TYPE1_COSTUME, TRUE, FALSE,dwColor,dwSelectColorV19);
	
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST35), TYPE2_COSTUME_MASK, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST36), TYPE2_COSTUME_CLOAK, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST37), TYPE2_COSTUME_HAT, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST38), TYPE2_COSTUME_CLOTH, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST39), TYPE2_COSTUME_GLOVE, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST40), TYPE2_COSTUME_SHOES, TRUE, FALSE,dwColor,dwSelectColorV19);

/*	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST41), TYPE1_ALLEXCEPTION, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST42), TYPE2_PET_PICKUP, TRUE, FALSE,dwColor,dwSelectColorV19);//ändern
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST43), TYPE2_PET_EGG, TRUE, FALSE,dwColor,dwSelectColorV19);//ändern
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST44), TYPE2_PET_REAR, TRUE, FALSE,dwColor,dwSelectColorV19);//ändern
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST45), TYPE2_PET_BUFF, TRUE, FALSE,dwColor,dwSelectColorV19);//ändern*/

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTALLEXCEPTION06), TYPE1_ALLEXCEPTION, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST34), TYPE2_CONSUME_POSTER, TRUE, FALSE,dwColor,dwSelectColorV19);//ändern
}

void CWndConsignmentMain::Update()
{
	g_DPlay.SendConsignmentSearch(m_consSearch);
}
void CWndConsignmentMain::ResetSearch()
{
	m_pChkBaruna->SetCheck(TRUE);
	m_pChkNormal->SetCheck(TRUE);
	m_pChkUlti->SetCheck(TRUE);
	m_pChkUnique->SetCheck(TRUE);

	m_pComboSensitivity->SetCurSel(0);

	m_pEdMaxUp->SetString("20");
	m_pEdMinUp->SetString("0");
	m_pEdMaxLv->SetString("200");
	m_pEdMinLv->SetString("1");

	m_pEdMaxUp->m_string.SetColor(0xff18b102);
	m_pEdMinUp->m_string.SetColor(0xff18b102);
	m_pEdMaxLv->m_string.SetColor(0xff18b102);
	m_pEdMinLv->m_string.SetColor(0xff18b102);

	m_pEdSrchStr->SetString("");

	m_pTreeKind->SetCurSel(NULL_ID);

	m_consSearch.bBaruna = true;
	m_consSearch.bNormal = true;
	m_consSearch.bUnique = true;
	m_consSearch.bUltimate = true;

	m_consSearch.bSearchSensitive = false;

	m_consSearch.dwFilter = NULL_ID;

	m_consSearch.nAbilityMax = 20;
	m_consSearch.nAbilityMin = 0;
	m_consSearch.nLvMax = (char)200;
	m_consSearch.nLvMin = 1;

	m_consSearch.nPage = 0;

	ZeroMemory(m_consSearch.szName,sizeof(m_consSearch.szName));
}

/*				WIDC_EDIT1		=	Min Level
 *				WIDC_EDIT5		=	Max Level
 *				WIDC_EDIT2		=	Min Upgrade
 *				WIDC_EDIT3		=	Max Upgrade
 */
void CWndConsignmentMain::OnTextChanged(UINT nID)
{
	if( nID != WIDC_EDIT1 && nID != WIDC_EDIT2 && nID != WIDC_EDIT3 && nID != WIDC_EDIT5 )
		return;

	CString str = ((CWndEdit*)GetDlgItem(nID))->GetString();
	if( str.GetLength() == 0 )
		((CWndEdit*)GetDlgItem(nID))->SetString("0");
	else if( str.GetAt(str.GetLength()-1) < '0' || str.GetAt(str.GetLength()-1) > '9' )
	{
		str.Delete(str.GetLength()-1);
		if( str.GetLength() == 0 )
			str = "0";
		((CWndEdit*)GetDlgItem(nID))->SetString(str);
	}
	if( strlen(str) == 2 && str.GetAt(0) == '0' )
	{
		str.Delete(0);
		((CWndEdit*)GetDlgItem(nID))->SetString(str);
	}

	if( nID == WIDC_EDIT1 || nID == WIDC_EDIT5 )
	{
		int nMin = atoi(m_pEdMinLv->GetString());
		int nMax = atoi(m_pEdMaxLv->GetString());
		if( nMin <= nMax && nMin >= 0 && nMin <= 200 )
			m_pEdMinLv->m_string.SetColor(0xff18b102);
		else
			m_pEdMinLv->m_string.SetColor(0xffd80050);
		if( nMin <= nMax && nMax >= 0 && nMax <= 200 )
			m_pEdMaxLv->m_string.SetColor(0xff18b102);
		else
			m_pEdMaxLv->m_string.SetColor(0xffd80050);
	}else if( nID == WIDC_EDIT2 || nID == WIDC_EDIT3 )
	{
		int nMin = atoi(m_pEdMinUp->GetString());
		int nMax = atoi(m_pEdMaxUp->GetString());
		if( nMin <= nMax && nMin >= 0 && nMin <= 20 )
			m_pEdMinUp->m_string.SetColor(0xff18b102);
		else
			m_pEdMinUp->m_string.SetColor(0xffd80050);
		if( nMin <= nMax && nMax >= 0 && nMax <= 20 )
			m_pEdMaxUp->m_string.SetColor(0xff18b102);
		else
			m_pEdMaxUp->m_string.SetColor(0xffd80050);
	}
}

/*	Payout Window
 *	Window Id:	APP_TRADE_MASSAGE
 *	Controls:	WIDC_LISTBOX1	List of items
 *				WIDC_STATIC4	Entire amount
 *				//buttons
 *				WIDC_BUTTON1	Sort by name
 *				WIDC_BUTTON2	Sort by price
 *				WIDC_BUTTON3	Sort by date
 *				WIDC_BUTTON4	Pay out everything
 *	Class:		CWndConsignmentMassage
 *	Implementation by WurstbrotQT
 */

CWndConsignmentMassage::CWndConsignmentMassage()
{
	m_ppConsItems = NULL;
	m_pEntireAmount = NULL;
	m_pListItems = NULL;
	m_bUpperCase = true;
	m_nTotalCount = 0;
}

CWndConsignmentMassage::~CWndConsignmentMassage()
{
	SAFE_DELETE_ARRAY(m_ppConsItems);
}
void CWndConsignmentMassage::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pEntireAmount = (CWndStatic*)GetDlgItem(WIDC_STATIC4);
	m_pListItems = (CWndListBox*)GetDlgItem(WIDC_LISTBOX1);

	m_pEntireAmount->AddWndStyle(WBS_MONEY);

	Update();
}
BOOL CWndConsignmentMassage::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( message == WNM_CLICKED )
	{
		switch( nID )
		{
		case WIDC_BUTTON1:
			{
				SortByName();
				m_bUpperCase = !m_bUpperCase;
				break;
			}
		case WIDC_BUTTON2:
			{
				SortByPrice();
				m_bUpperCase = !m_bUpperCase;
				break;
			}
		case WIDC_BUTTON3:
			{
				SortByDate();
				m_bUpperCase = !m_bUpperCase;
				break;
			}
		case WIDC_BUTTON4:
			{
				CWndConfirm *pWndConfirm = new CWndConfirm();
				pWndConfirm->SetText(TID_MMI_TRADESYSTEM_SUMTEXT03);
				pWndConfirm->Initialize(this);
				break;
			}
		}
	}
	else if( message == WNM_DBLCLK )
	{
		if( nID == m_pListItems->GetWndId() )
		{
			CWndConfirm *pWndConfirm = new CWndConfirm();
			pWndConfirm->SetText(TID_MMI_TRADESYSTEM_SUMTEXT03);
			pWndConfirm->Initialize(this);
		}
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}
BOOL CWndConsignmentMassage::OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase)
{
	if( pWndBase && pWndBase->GetWndId() == APP_MESSAGEBOX )
	{
		if( nID == IDYES )
		{
			int nSel = m_pListItems->GetCurSel();
			DWORD dwSEQ = NULL_ID;
			if( nSel >= 0 && nSel < m_nTotalCount )
				dwSEQ = m_ppConsItems[nSel]->GetSEQ();
			g_DPlay.SendConsignmentPayOut(dwSEQ);
		}
	}
	return TRUE;
}

void CWndConsignmentMassage::Serialize(CAr &ar)
{
	__int64 nEntireAmount = 0;
	u_char ucCount;
	ar >> ucCount;
	m_nTotalCount = (int)ucCount;
	m_ppConsItems = new CConsignmentItem*[ucCount];
	for( u_char c = 0; c < ucCount; ++c )
	{
		CConsignmentItem *p = new CConsignmentItem;
		p->Serialize(ar);
		nEntireAmount += (UINT)(p->GetPrice() * p->GetCount());
		m_ppConsItems[c] = p;
		m_pListItems->AddString(prj.GetItemProp(p->GetItemId())->szName);
	}
	CString strBuf;
	strBuf.Format("%I64d",nEntireAmount);
	m_pEntireAmount->SetTitle(strBuf);
}

void CWndConsignmentMassage::Update()
{
	g_DPlay.SendConsignmentGetSoldList();
}

int CWndConsignmentMassage::GetTotalCount()
{
	return m_nTotalCount;
}

CConsignmentItem *CWndConsignmentMassage::GetItem(int index)
{
	if( index < 0 || index > GetTotalCount() )
		return NULL;
	return m_ppConsItems[index];
}

void CWndConsignmentMassage::Swap(int nLeft, int nRight)
{
	CConsignmentItem *pTmp = m_ppConsItems[nLeft];
	m_ppConsItems[nLeft] = m_ppConsItems[nRight];
	m_ppConsItems[nRight] = pTmp;
}

void CWndConsignmentMassage::SortByDate()
{
	for( int i = 0; i < m_nTotalCount; ++i )
	{
		for( int j = i+1; j < m_nTotalCount; ++j )
		{
			if( m_bUpperCase && m_ppConsItems[i]->GetEndTime() < m_ppConsItems[j]->GetEndTime() )
				Swap(i,j);
			else if( !m_bUpperCase && m_ppConsItems[i]->GetEndTime() > m_ppConsItems[j]->GetEndTime() )
				Swap(i,j);
		}
	}
}

void CWndConsignmentMassage::SortByName()
{
	for( int i = 0; i < m_nTotalCount; ++i )
	{
		for( int j = i+1; j < m_nTotalCount; ++j )
		{
			std::string strLeft = prj.GetItemProp(m_ppConsItems[i]->GetItemId())->szName;
			std::string strRight = prj.GetItemProp(m_ppConsItems[j]->GetItemId())->szName;
			if( m_bUpperCase && strLeft < strRight )
				Swap(i,j);
			else if( !m_bUpperCase && strLeft > strRight )
				Swap(i,j);
		}
	}
}

void CWndConsignmentMassage::SortByPrice()
{
	for( int i = 0; i < m_nTotalCount; ++i )
	{
		for( int j = i+1; j < m_nTotalCount; ++j )
		{
			UINT nLeft = (UINT)(m_ppConsItems[i]->GetCount() * m_ppConsItems[i]->GetPrice());
			UINT nRight = (UINT)(m_ppConsItems[j]->GetCount() * m_ppConsItems[j]->GetPrice());
			if( m_bUpperCase && nLeft < nRight )
				Swap(i,j);
			else if( !m_bUpperCase && nLeft > nRight )
				Swap(i,j);
		}
	}

}

#endif //__CONSIGNMENT_OLD
#endif //__VER >= 19