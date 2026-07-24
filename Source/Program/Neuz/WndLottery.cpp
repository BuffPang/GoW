#include "stdafx.h"

#ifdef __SYS_LOTTERY

#include "resdata.h"
#include "DPClient.h"
#include "WndLottery.h"

extern CDPClient g_DPlay;

CWndRoulette::CWndRoulette()
{
	memset(m_adwPriceList,0xff,sizeof(m_adwPriceList));
	m_dwTickEnd = NULL_ID;
	m_chWin = -1;
	m_chSelected = -1;
	m_dwTickClose = NULL_ID;
	m_dwTickEnd = NULL_ID;
}

CWndRoulette::~CWndRoulette()
{

}

void CWndRoulette::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	m_pButtStart = (CWndButton*)GetDlgItem(WIDC_BUTTON1);

	DWORD dwList[12] = {WIDC_CUSTOM1,WIDC_CUSTOM2,WIDC_CUSTOM3,WIDC_CUSTOM4,
						WIDC_CUSTOM5,WIDC_CUSTOM6,WIDC_CUSTOM7,WIDC_CUSTOM8,
						WIDC_CUSTOM9,WIDC_CUSTOM10,WIDC_CUSTOM11,WIDC_CUSTOM12};

	for( int i = 0; i < 12; ++i )
	{
		m_apCustom[i] = GetWndCtrl(dwList[i]);
	}

	MoveParentCenter();
}

BOOL CWndRoulette::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_ROULETTE,0,0,pWndParent);
}

void CWndRoulette::OnDestroy()
{
	if( m_dwTickClose == NULL_ID )
	{
		CWndWorld *pWndWorld = (CWndWorld*)g_WndMng.GetWndBase(APP_WORLD);
		if( pWndWorld )
			pWndWorld->GetAdvMgr()->AddAdvButton(APP_ROULETTE);
	}
	CWndNeuz::OnDestroy();
}

void CWndRoulette::OnDraw(C2DRender *p2DRender)
{
	DWORD dwColor;
	ItemProp *pProp = NULL;
	CTexture *pIcon = NULL;
	for( int i = 0; i < 12; ++i )
	{
		dwColor = D3DCOLOR_ARGB(255,255,211,81);
		if( i % 2 )
			dwColor = D3DCOLOR_ARGB(255,224,183,71);
		p2DRender->RenderFillRect(m_apCustom[i]->rect,dwColor);

		pProp = prj.GetItemProp(m_adwPriceList[i]);
		if( pProp )
		{
			pIcon = CWndBase::m_textureMng.AddTexture(p2DRender->m_pd3dDevice,MakePath(DIR_ITEM,pProp->szIcon),0xffff00ff);
			if( pIcon )
			{
				pIcon->Render(p2DRender,CPoint(m_apCustom[i]->rect.left+16,m_apCustom[i]->rect.top+16));
			}
		}
		if( i == m_chSelected )
		{
			dwColor = D3DCOLOR_ARGB(150,93,225,71);
			p2DRender->RenderFillRect(m_apCustom[i]->rect,dwColor);
		}
	}
}

BOOL CWndRoulette::Process()
{
	if( m_chWin != -1 )
	{
		if( g_tmCurrent >= m_dwTickClose )
		{
			Destroy();
		}else if( g_tmCurrent >= m_dwTickEnd )
		{
			g_DPlay.SendRouletteEnd();
			m_chSelected = m_chWin;
			m_dwTickEnd = NULL_ID;
			m_dwTickChange = NULL_ID;
			m_dwTickClose = g_tmCurrent + SEC(2);
		}else
		{
			if( m_dwTickChange <= g_tmCurrent )
			{
				m_chSelected = (char)xRandom(12);
				m_dwTickChange += 100;
			}
		}
	}
	return TRUE;
}

BOOL CWndRoulette::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	if( nID == WIDC_BUTTON1 )
	{
		g_DPlay.SendRouletteStart();
		m_pButtStart->EnableWindow(FALSE);
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}

void CWndRoulette::OnMouseWndSurface(CPoint point)
{
	for( int i = 0; i < 12; ++i )
	{
		CRect rectItem = CRect(m_apCustom[i]->rect.left+16,m_apCustom[i]->rect.top+16,m_apCustom[i]->rect.left+48,m_apCustom[i]->rect.top+48);
		if( rectItem.PtInRect(point) )
		{
			ItemProp *pProp = prj.GetItemProp(m_adwPriceList[i]);
			if( pProp )
			{
				CItemElem itemElem;
				itemElem.m_dwItemId = pProp->dwID;
				itemElem.m_nItemNum = 1;
				itemElem.SetFlag(2);
				PUT_TOOL_TIP(rectItem,point,&itemElem);
			}
			return;
		}
	}
}

void CWndRoulette::Init(CAr & ar)
{
	vector<DWORD> vecPrice;
	for( int i = 0; i < 12; ++i )
	{
		ar >> m_adwPriceList[i];
		vecPrice.push_back(m_adwPriceList[i]);
	}
	random_shuffle(vecPrice.begin(),vecPrice.end());
	int nCount = 0;
	while( nCount < 12 && !vecPrice.empty() )
	{
		m_adwPriceList[nCount++] = vecPrice.back();
		vecPrice.pop_back();
	}
}

void CWndRoulette::BeginShuffle(CAr & ar)
{
	DWORD dwWin;
	m_dwTickEnd = g_tmCurrent + SEC(5);
	m_dwTickChange = g_tmCurrent;
	ar >> dwWin;
	for( int i = 0; i < 12; ++i )
	{
		if( dwWin == m_adwPriceList[i] )
			m_chWin = (char)i;
	}
}

#define SCRATCH_WIDTH	96
#define SCRATCH_HEIGHT	48
#define ICON_SIZE		32


CWndScratchCard::CWndScratchCard()
{
	for( int i = 0; i < 2; ++i )
	{
		m_apTex[i] = new CTexture();
		m_apTex[i]->CreateTexture( D3DDEVICE, SCRATCH_WIDTH, SCRATCH_HEIGHT, D3DX_DEFAULT, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED );
		m_dwPrice[i] = NULL_ID;
		m_dwPriceCount[i] = NULL_ID;
		m_bOK[i] = false;
		m_ptOld[i] = CPoint(-1,-1);
	}
	m_bInit = false;
	m_pItemElem = NULL;
}

CWndScratchCard::~CWndScratchCard()
{
	for( int i = 0; i < 2; ++i )
		SAFE_DELETE(m_apTex[i]);
	if( m_pItemElem )
		m_pItemElem->SetExtra(0);
}

void CWndScratchCard::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	for( int i = 0; i < 2; ++i )
	{
		HRESULT hr;
		D3DLOCKED_RECT lockedRect;
		DWORD dwOffsetDest = 0;
		if( (hr = m_apTex[i]->m_pTexture->LockRect(0,&lockedRect,0,0)) == D3D_OK )
		{
			LPDWORD lpData = (LPDWORD)lockedRect.pBits;
			for( int z = 0; z < SCRATCH_WIDTH*SCRATCH_HEIGHT; ++z )
				lpData[z] = 0xff6B6B6B;

			m_apTex[i]->m_pTexture->UnlockRect(0);
		}
	}
	CRect rectClient = GetClientRect();
	CPoint ptCenter(rectClient.Width() / 2, rectClient.Height() / 2);
	m_arectDraw[0] = CRect(ptCenter.x - 10 - SCRATCH_WIDTH, ptCenter.y - SCRATCH_HEIGHT / 2, ptCenter.x - 10, ptCenter.y + SCRATCH_HEIGHT / 2);
	m_arectDraw[1] = CRect(ptCenter.x + 10, ptCenter.y - SCRATCH_HEIGHT / 2, ptCenter.x + 10 + SCRATCH_WIDTH, ptCenter.y + SCRATCH_HEIGHT / 2);

	MoveParentCenter();
}

BOOL CWndScratchCard::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_SCRATCHCARD,WBS_MODAL,0,pWndParent);
}

void CWndScratchCard::OnDestroy()
{
	if( m_bInit )
	{
		for( int i = 0; i < 2; ++i )
		{
			if( !m_bOK[i] )
				g_DPlay.SendScratchCardGet(i);
		}
	}
	CWndNeuz::OnDestroy();
}

void CWndScratchCard::OnMouseWndSurface(CPoint point)
{
	if( m_bLButtonDown )
	{
		for( int i = 0; i < 2; ++i )
		{
			if( m_arectDraw[i].PtInRect(point) )
			{
				//SetMouseCursor(IDC_COIN);
				//if( m_bLButtonDown )
				{
					InterpretMouseJourney(point,i);

					if( !m_bOK[i] )
					{
						// check whether icon is free
						HRESULT hr;
						D3DLOCKED_RECT lockedRect;
						if( (hr = m_apTex[i]->m_pTexture->LockRect(0,&lockedRect,0,0)) == D3D_OK )
						{
							LPDWORD lpData = (LPDWORD)lockedRect.pBits;
							DWORD dwOffset = (SCRATCH_WIDTH) * ((SCRATCH_HEIGHT - ICON_SIZE) / 2) + (SCRATCH_WIDTH - ICON_SIZE) / 2;
							m_bOK[i] = true;
							for( int y = 0; y < ICON_SIZE; ++y, dwOffset += (SCRATCH_WIDTH - ICON_SIZE) )
							{
								for( int x = 0; x < ICON_SIZE; ++x, ++dwOffset )
								{
									if( lpData[dwOffset] != 0 )
									{
										m_bOK[i] = false;
										break;
									}
								}
								if( !m_bOK[i] )
									break;
							}
							m_apTex[i]->m_pTexture->UnlockRect(0);
							if( m_bOK[i] )
								g_DPlay.SendScratchCardGet(i);
						}
					}
				} // block
			}else
			{
				m_ptOld[i] = CPoint(-1,-1);
			} // if
		} // for
	} // if
}

void CWndScratchCard::OnDraw(C2DRender *p2DRender)
{
	ItemProp *pProp = NULL;
	for( int i = 0; i < 2; ++i )
	{
		p2DRender->RenderFillRect(m_arectDraw[i],D3DCOLOR_ARGB(255,93,225,71));
		pProp = prj.GetItemProp(m_dwPrice[i]);
		if( pProp )
		{
			CTexture *pIcon = CWndBase::m_textureMng.AddTexture(p2DRender->m_pd3dDevice,MakePath(DIR_ITEM,pProp->szIcon), 0xffff00ff);
			if( pIcon )
			{
				DWORD dwAlpha = 100;
				if( m_bOK[i] )
					dwAlpha = 255;
				CPoint pt(m_arectDraw[i].left+(SCRATCH_WIDTH - ICON_SIZE) / 2,m_arectDraw[i].top+(SCRATCH_HEIGHT - ICON_SIZE) / 2);
				pIcon->Render(p2DRender,pt,dwAlpha);
				if( m_dwPriceCount[i] != 1 )
				{
					CString strBuff;
					dwAlpha = 70;
					if( m_bOK[i] )
						dwAlpha = 140;
					strBuff.Format("%d",m_dwPriceCount[i]);
					CD3DFont *pOldFont = p2DRender->m_pFont;
					p2DRender->m_pFont = CWndBase::m_Theme.m_pFontCaption;
					CSize s = p2DRender->m_pFont->GetTextExtent(strBuff);
					p2DRender->TextOut(pt.x+ICON_SIZE/2-s.cx/2,pt.y+ICON_SIZE/2-s.cy/2,strBuff,D3DCOLOR_ARGB(dwAlpha,255,0,0));
					p2DRender->m_pFont = pOldFont;
				}
			}
		}
		m_apTex[i]->Render(p2DRender,CPoint(m_arectDraw[i].left,m_arectDraw[i].top));
	}
}

BOOL CWndScratchCard::Process()
{
	CPoint ptMouse = GetMousePoint();
	for( int i = 0; i < 2; ++i )
	{
		if( m_arectDraw[i].PtInRect(ptMouse) )
			SetMouseCursor(CUR_COIN);
	}
	return TRUE;
}

void CWndScratchCard::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bLButtonDown = true;
}

void CWndScratchCard::OnLButtonUp(UINT nFlags, CPoint point )
{
	m_bLButtonDown = false;
	for( int i = 0; i < 2; ++i )
		m_ptOld[i] = CPoint(-1,-1);
}

void CWndScratchCard::InterpretMouseJourney(CPoint ptNew, int nIdx)
{
	ptNew.x -= m_arectDraw[nIdx].left;
	ptNew.y -= m_arectDraw[nIdx].top;
	if( ptNew.x < 0 || ptNew.x >= SCRATCH_WIDTH )
		return;
	if( ptNew.y < 0 || ptNew.y >= SCRATCH_HEIGHT)
		return;
	if( m_ptOld[nIdx].x == -1 && m_ptOld[nIdx].y == -1 )
	{
		m_ptOld[nIdx] = ptNew;
		return;
	}
	if( ptNew.x == m_ptOld[nIdx].x )
		return;

	if( !m_bInit )
	{
		m_bInit = true;
		g_DPlay.SendScratchCardInit(m_pItemElem->m_dwObjId);
		m_pItemElem->SetExtra(0);
		m_pItemElem = NULL;
	}

	float m = (float)(ptNew.y - m_ptOld[nIdx].y) / (float)(ptNew.x - m_ptOld[nIdx].x);
	int n = ptNew.y - ptNew.x * m;
	HRESULT hr;
	D3DLOCKED_RECT lockedRect;
	if( (hr = m_apTex[nIdx]->m_pTexture->LockRect(0,&lockedRect,0,0)) == D3D_OK )
	{
		int xStart = ptNew.x < m_ptOld[nIdx].x ? ptNew.x : m_ptOld[nIdx].x;
		int xEnd = ptNew.x > m_ptOld[nIdx].x ? ptNew.x : m_ptOld[nIdx].x;
		DWORD dwOffset = 0;
		LPDWORD pData = (LPDWORD)lockedRect.pBits;
		for( int x = xStart; x <= xEnd; ++x )
		{
			if( x >= SCRATCH_WIDTH || x < 0 )
				continue;
			CalculateTransparency(x,m,n-3,pData);
			CalculateTransparency(x,m,n-2,pData);
			CalculateTransparency(x,m,n-1,pData);
			CalculateTransparency(x,m,n,pData);
			CalculateTransparency(x,m,n+1,pData);
			CalculateTransparency(x,m,n+2,pData);
			CalculateTransparency(x,m,n+3,pData);
		}

		m_apTex[nIdx]->m_pTexture->UnlockRect(0);
	}
	m_ptOld[nIdx] = ptNew;
}

void CWndScratchCard::Init(CAr & ar)
{
	for( int i = 0; i < 2; ++i )
	{
		ar >> m_dwPrice[i] >> m_dwPriceCount[i];
	}
}

void CWndScratchCard::SetItem(CItemElem *pScratchCard)
{
	m_pItemElem = pScratchCard;
	pScratchCard->SetExtra(1);
}

void CWndScratchCard::CalculateTransparency(int x, float m, int n, LPDWORD lpData)
{
	int y = x * m + n;
	if( y >= 0 && y < SCRATCH_HEIGHT )
	{
		DWORD dwOffset = y * SCRATCH_WIDTH + x;
		lpData[dwOffset] = 0;
	}
}
#endif // __SYS_LOTTERY