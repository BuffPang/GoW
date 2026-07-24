#include "stdafx.h"
#include "WndTransAwa.h"
#include "ResData.h"
#include "randomoption.h"

#include "DPClient.h"

extern CDPClient g_DPlay;

#ifdef __TRANSFER_AWAKE
CWndTransAwa::CWndTransAwa()
{
	m_pTroll = CWndBase::m_textureMng.AddTexture( g_Neuz.m_pd3dDevice, MakePath( DIR_THEME, "WndChgElemItem.bmp" ), 0xffff00ff );
	m_pDest = NULL;
	m_pSource = NULL;
	m_pMaterial = NULL;
	m_pSrcTex = NULL;
	m_pDestTex = NULL;
	m_pMatTex = NULL;
}

CWndTransAwa::~CWndTransAwa()
{
	if(m_pMaterial)m_pMaterial->SetExtra(0);
	if(m_pDest)m_pDest->SetExtra(0);
	if(m_pSource)m_pSource->SetExtra(0);
}

void CWndTransAwa::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	MoveParentCenter();
	if(!g_WndMng.GetApplet(APP_INVENTORY))
		g_WndMng.CreateApplet(APP_INVENTORY);
}

BOOL CWndTransAwa::OnChildNotify(UINT message,UINT nID,LRESULT *pLResult)
{
	if(nID == WIDC_BUTTON1)
	{
		if(!m_pDest || !m_pSource || !m_pMaterial)
			return FALSE;
		if(g_xRandomOptionProperty->GetRandomOptionKind(m_pDest) != g_xRandomOptionProperty->GetRandomOptionKind(m_pSource))
			return FALSE;
		if(m_pMaterial->m_dwItemId != II_SYS_SYS_SCR_PRO_AWATRANS)
			return FALSE;
		g_DPlay.SendTransferAwake(m_pDest->m_dwObjId,m_pSource->m_dwObjId,m_pMaterial->m_dwObjId);
		m_pMaterial->SetExtra(0);
		m_pMaterial = NULL;
		m_pMatTex = NULL;
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}

BOOL CWndTransAwa::Initialize(CWndBase *pWndParent,DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_AWATRANS,dwStyle,CPoint(0,0),pWndParent);
}

void CWndTransAwa::OnDraw(C2DRender *p2dRender)
{
	LPWNDCTRL pCtrl = GetWndCtrl(WIDC_CUSTOM1);
	if(pCtrl)
	{
		CPoint DrawPoint = pCtrl->rect.TopLeft();
		DrawPoint.y-=2;
		m_pTroll->Render(p2dRender,DrawPoint,CPoint(32,32));
		if(m_pSrcTex)
		{
			m_pSrcTex->Render(p2dRender,DrawPoint,CPoint(32,32));
		}
	}

	pCtrl = GetWndCtrl(WIDC_CUSTOM2);
	if(pCtrl)
	{
		CPoint DrawPoint = pCtrl->rect.TopLeft();
		DrawPoint.y-=2;
		m_pTroll->Render(p2dRender,DrawPoint,CPoint(32,32));
		if(m_pDestTex)
		{
			m_pDestTex->Render(p2dRender,DrawPoint,CPoint(32,32));
		}
	}

	pCtrl = GetWndCtrl(WIDC_CUSTOM3);
	if(pCtrl)
	{
		CPoint DrawPoint = pCtrl->rect.TopLeft();
		DrawPoint.y-=2;
		m_pTroll->Render(p2dRender,DrawPoint,CPoint(32,32));
		if(m_pMatTex)
		{
			m_pMatTex->Render(p2dRender,DrawPoint,CPoint(32,32));
		}
	}
}

BOOL CWndTransAwa::OnDropIcon(LPSHORTCUT pShortcut,CPoint point)
{
	LPWNDCTRL pCtrl = GetWndCtrl(WIDC_CUSTOM1);
	CItemElem *pItem = (CItemElem*)g_pPlayer->GetItemId(pShortcut->m_dwId);
	if(!pItem)
		return FALSE;
	if(pCtrl && pCtrl->rect.PtInRect(point))
	{
		if(m_pSource)
		{
			m_pSource->SetExtra(0);
			m_pSource = NULL;
		}
		if(m_pSrcTex)
			m_pSrcTex = NULL;;
		if(pItem->GetRandomOptItemId() > 0)
		{
			m_pSource = pItem;
			pItem->SetExtra(1);
			m_pSrcTex = CWndBase::m_textureMng.AddTexture(D3DDEVICE,MakePath(DIR_ITEM,m_pSource->GetProp()->szIcon),0xffff00ff);
			return TRUE;
		}
		else
		{
			g_WndMng.PutString("The item should be awaked!");
			return FALSE;
		}
	}

	pCtrl = GetWndCtrl(WIDC_CUSTOM2);
	if(pCtrl && pCtrl->rect.PtInRect(point))
	{
		if(m_pDest)
		{
			m_pDest->SetExtra(0);
			m_pDest = NULL;
		}
		if(m_pDestTex)
			m_pDestTex = NULL;;
		if(pItem->GetRandomOptItemId() <= 0)
		{
			m_pDest = pItem;
			pItem->SetExtra(1);
			m_pDestTex = CWndBase::m_textureMng.AddTexture(D3DDEVICE,MakePath(DIR_ITEM,m_pDest->GetProp()->szIcon),0xffff00ff);
			return TRUE;
		}
		else
		{
			g_WndMng.PutString("The item shouldn't be awaked!");
			return FALSE;
		}
	}

	pCtrl = GetWndCtrl(WIDC_CUSTOM3);
	if(pCtrl && pCtrl->rect.PtInRect(point))
	{
		if(m_pMaterial)
		{
			m_pMaterial->SetExtra(0);
			m_pMaterial = NULL;
		}
		if(m_pMatTex)
			m_pMatTex = NULL;
		if(pItem->m_dwItemId == II_SYS_SYS_SCR_PRO_AWATRANS)
		{
			m_pMaterial = pItem;
			pItem->SetExtra(1);
			m_pMatTex = CWndBase::m_textureMng.AddTexture(D3DDEVICE,MakePath(DIR_ITEM,m_pMaterial->GetProp()->szIcon),0xffff00ff);
			return TRUE;
		}
		else
		{
			g_WndMng.PutString("The item should be a transfer awakening scroll!");
			return FALSE;
		}
	}
	return TRUE;
}

void CWndTransAwa::OnLButtonDblClk(UINT nFlags,CPoint point)
{
	LPWNDCTRL pCtrl = GetWndCtrl(WIDC_CUSTOM1);
	if(pCtrl && pCtrl->rect.PtInRect(point) && m_pSource)
	{
		m_pSrcTex = NULL;
		m_pSource->SetExtra(0);
		m_pSource = NULL;
		return;
	}

	pCtrl = GetWndCtrl(WIDC_CUSTOM2);
	if(pCtrl && pCtrl->rect.PtInRect(point) && m_pDest)
	{
		m_pDestTex = NULL;
		m_pDest->SetExtra(0);
		m_pDest = NULL;
		return;
	}

	pCtrl = GetWndCtrl(WIDC_CUSTOM3);
	if(pCtrl && pCtrl->rect.PtInRect(point) && m_pMaterial)
	{
		m_pMatTex = NULL;
		m_pMaterial->SetExtra(0);
		m_pMaterial = NULL;
		return;
	}
}

void CWndTransAwa::OnMouseWndSurface(CPoint point)
{
	LPWNDCTRL pCtrl = GetWndCtrl(WIDC_CUSTOM1);
	CRect Draw;
	CPoint p2;
	if(pCtrl && pCtrl->rect.PtInRect(point))
	{
		if(!m_pSource)
			return;
		p2 = point;
		Draw = pCtrl->rect;
		ClientToScreen(&p2);
		ClientToScreen(&Draw);
		g_WndMng.PutToolTip_Item(m_pSource,p2,&Draw);
		return;
	}
	
	pCtrl = GetWndCtrl(WIDC_CUSTOM2);
	if(pCtrl && pCtrl->rect.PtInRect(point))
	{
		if(!m_pDest)
			return;
		p2 = point;
		Draw = pCtrl->rect;
		ClientToScreen(&p2);
		ClientToScreen(&Draw);
		g_WndMng.PutToolTip_Item(m_pDest,p2,&Draw);
		return;
	}
	
	pCtrl = GetWndCtrl(WIDC_CUSTOM3);
	if(pCtrl && pCtrl->rect.PtInRect(point))
	{
		if(!m_pMaterial)
			return;
		p2 = point;
		Draw = pCtrl->rect;
		ClientToScreen(&p2);
		ClientToScreen(&Draw);
		g_WndMng.PutToolTip_Item(m_pMaterial,p2,&Draw);
		return;
	}
}
#endif