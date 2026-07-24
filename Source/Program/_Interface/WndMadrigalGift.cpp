#include "stdafx.h"
#include "AppDefine.h"
#include "DPClient.h"
#include "MsgHdr.h"
extern	CDPClient	g_DPlay;
#include "WndMadrigalGift.h"
#include "Environment.h"
#ifdef __MADRIGAL_GIFT_POINT
CWndMadrigalGiftPoint::CWndMadrigalGiftPoint()
{
	m_pMadrigalGiftBgTexture = NULL;
	GiftPointButton = NULL;
	bRenderBg = FALSE;
	m_bVBGauge = FALSE;
	m_nRank = -1;
	m_dwExp = NULL_ID;
	//pos = CPoint(0, 0);  -> festgelegte Posi von dem Ding
}

CWndMadrigalGiftPoint::~CWndMadrigalGiftPoint()
{
}
void CWndMadrigalGiftPoint::OnMouseWndSurface( CPoint point )
{
	(GiftPointButton->GetWndRect().PtInRect(point) || GiftPointButton->IsHighLight())?bRenderBg = TRUE:bRenderBg = FALSE;
}
HRESULT CWndMadrigalGiftPoint::RestoreDeviceObjects()
{

	g_Neuz.m_pd3dDevice->CreateVertexBuffer( sizeof( DRAWVERTEX ) * 24 * 3 , D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, D3DFVF_DRAWVERTEX, D3DPOOL_DEFAULT, &m_pVBGauge, NULL );
	return S_OK;
}
HRESULT CWndMadrigalGiftPoint::InvalidateDeviceObjects()
{
	CWndBase::InvalidateDeviceObjects();

	SAFE_RELEASE( m_pVBGauge );

	return S_OK;
}
BOOL CWndMadrigalGiftPoint::MakeRoundVertex( LPDIRECT3DDEVICE9 pd3dDevice, CRect Rect, DWORD dwColor, LPDIRECT3DVERTEXBUFFER9 pVB, float fRadiusIn, float fRadiusOut, float fRatio  )
{
	WORD nVertexNum =  24*3;

	float x = (float)(Rect.Width()/2)+GetScreenRect().left+14, y = (float)(Rect.Height()/2)+GetScreenRect().top+12;

	float fWedgeAngle = (float)( (2 * D3DX_PI) / ( nVertexNum / fRatio ) );
	float fTheta;

	DRAWVERTEX* pVertices,* pVertices_;
	HRESULT hr = pVB->Lock( 0, sizeof(DRAWVERTEX) * nVertexNum, (void**) &pVertices_, D3DLOCK_DISCARD );
	if(hr != D3D_OK) return FALSE;

	pVertices = pVertices_;

	float X;
	float Y;

	for( WORD i=0; i<nVertexNum; )
	{

		fTheta = i * fWedgeAngle;
		X = (float)(x + fRadiusOut * cos(180.6f+fTheta)); 
		Y = (float)(y + fRadiusOut * sin(180.6f+fTheta));
		/*X = (float)(x + fRadiusOut + fRadiusOut * cos(180.0f+fTheta));//test 
		Y = (float)(y + fRadiusOut + fRadiusOut * sin(180.0f+fTheta));*/

		pVertices->vec.x = X;
		pVertices->vec.y = Y;
		pVertices->vec.z = 0;
		pVertices->rhw = 1.0f;
		pVertices->color = dwColor;
		pVertices++;
		i++;
		
		fTheta = (9.0f+i) * fWedgeAngle;

		X = (float)(x + fRadiusIn * cos(180.6f+fTheta)); 
		Y = (float)(y + fRadiusIn * sin(180.6f+fTheta));
		
		/*X = (float)(x + fRadiusIn + fRadiusIn * cos(180.0f+fTheta));//test 
		Y = (float)(y + fRadiusIn + fRadiusIn * sin(180.0f+fTheta));
*/
		pVertices->vec.x = X;
		pVertices->vec.y = Y;
		pVertices->vec.z = 0;
		pVertices->rhw = 1.0f;
		pVertices->color = dwColor;
		pVertices++;
		i+=2;


		fTheta = i * fWedgeAngle;

		
		X = (float)(x + fRadiusOut * cos(180.6f+fTheta)); 
		Y = (float)(y + fRadiusOut * sin(180.6f+fTheta));
		
		/*X = (float)(x + fRadiusOut + fRadiusOut * cos(180.0f+fTheta));//test 
		Y = (float)(y + fRadiusOut + fRadiusOut * sin(180.0f+fTheta));
*/
		pVertices->vec.x = X;
		pVertices->vec.y = Y;
		pVertices->vec.z = 0;
		pVertices->rhw = 1.0f;
		pVertices->color = dwColor;
		pVertices++;

	}

	pVB->Unlock(); 
	return TRUE;
}		
		
void CWndMadrigalGiftPoint::OnSize( UINT nType, int cx, int cy )
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
BOOL CWndMadrigalGiftPoint::Initialize( CWndBase* pWndParent, DWORD nType )
{ 
	m_pMadrigalGiftBgTexture = CWndBase::m_textureMng.AddTexture( g_Neuz.m_pd3dDevice, MakePath( DIR_THEME, "Madrigalgift_bg.tga"), 0xffff00ff );
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_MADRIGALGIFT, ( WBS_NOFRAME | WBS_NODRAWFRAME ), CPoint( 0, 0 ), pWndParent );
}
BOOL CWndMadrigalGiftPoint::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult )
{
	switch(nID)
	{
		case WIDC_BUTTON1:
			{
				if(g_pPlayer->GetMadrigalGiftRank() > 0) 
				{
					g_DPlay.SendMadrigalGiftPayOut();
				}
			}
			break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
}

BOOL CWndMadrigalGiftPoint::Process()
{
	//Move(pos); s.o.
					
	if( m_nRank != g_pPlayer->GetMadrigalGiftRank() )
	{
		m_nRank = g_pPlayer->GetMadrigalGiftRank();
		GiftPointButton = (CWndButton*)GetDlgItem( WIDC_BUTTON1); 

		GiftPointButton->EnableWindow(TRUE);
		switch(m_nRank) {
			case 0:
				GiftPointButton->SetTexture( D3DDEVICE, MakePath( DIR_THEME, "buttMadrigalgift01.tga" ), TRUE );
				GiftPointButton->EnableWindow(FALSE);
				break;
			case 1:
				GiftPointButton->SetTexture( D3DDEVICE, MakePath( DIR_THEME, "buttMadrigalgift01.tga" ), TRUE );
				break;
			case 2:
				GiftPointButton->SetTexture( D3DDEVICE, MakePath( DIR_THEME, "buttMadrigalgift02.tga" ), TRUE );
				break;
			case 3:
				GiftPointButton->SetTexture( D3DDEVICE, MakePath( DIR_THEME, "buttMadrigalgift03.tga" ), TRUE ); //38.0f, 40.0f,
				break;
		}
		GiftPointButton->FitTextureSize();
	}
	if( m_dwExp != g_pPlayer->GetMadrigalGiftExp() )
	{
		m_dwExp = g_pPlayer->GetMadrigalGiftExp();
		CreateVertexBuffer();
	}
	return TRUE;
}

void CWndMadrigalGiftPoint::CreateVertexBuffer()
{
	LPWNDCTRL lpWnd = GetWndCtrl( WIDC_BUTTON1);

	float fRatio = (float)(g_pPlayer->GetMadrigalGiftExp() - prj.m_dwGiftExp[0][m_nRank]) / (float)(prj.m_dwGiftExp[1][m_nRank] - prj.m_dwGiftExp[0][m_nRank]);
	switch(m_nRank) {
		case 0:	
			m_bVBGauge = MakeRoundVertex( g_Neuz.m_pd3dDevice, lpWnd->rect, 0xcc00ff00, m_pVBGauge, 5.8f, 18.3f, fRatio );
			break;
		case 1:
			m_bVBGauge = MakeRoundVertex( g_Neuz.m_pd3dDevice, lpWnd->rect, 0xFFFFFF00, m_pVBGauge, 5.8f, 18.3f, fRatio );
			break;
		case 2:
			m_bVBGauge = MakeRoundVertex( g_Neuz.m_pd3dDevice, lpWnd->rect, 0xFFFF0000, m_pVBGauge, 5.8f, 18.3f, fRatio );
			break;
		case 3:
			m_bVBGauge = MakeRoundVertex( g_Neuz.m_pd3dDevice, lpWnd->rect, 0xFFFF0000, m_pVBGauge, 5.8f, 18.3f );
			break;
	}
}

void CWndMadrigalGiftPoint::OnMove(int x, int y)
{
	CWndNeuz::OnMove(x,y);
}

void CWndMadrigalGiftPoint::OnDraw( C2DRender* p2DRender )
{
	CreateVertexBuffer();
	if(m_pMadrigalGiftBgTexture && bRenderBg )
	{
		CPoint point = CPoint(11,2);
		p2DRender->RenderTexture( point, m_pMadrigalGiftBgTexture );		
	}
	RenderCircle( g_Neuz.m_pd3dDevice, m_pVBGauge );

}

void CWndMadrigalGiftPoint::RenderCircle( LPDIRECT3DDEVICE9 pd3dDevice, LPDIRECT3DVERTEXBUFFER9 pVB )
{

	///////////////////////////////////////////////////////////////

	pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_NONE );	
	pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
    pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_MODULATE );
    pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
    pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );

	
	WORD nVertexNum = 24 * 3;
	//pd3dDevice->SetVertexShader( NULL );
	pd3dDevice->SetTexture( 0, NULL );
	pd3dDevice->SetFVF( D3DFVF_DRAWVERTEX );
	pd3dDevice->SetStreamSource( 0, pVB, 0,sizeof( DRAWVERTEX ) );
	pd3dDevice->DrawPrimitive( D3DPT_TRIANGLELIST, 0, nVertexNum / 3 );


}

void CWndMadrigalGiftPoint::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate(); 
	SetTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "Madrigalgift_bg.tga" ), TRUE );
	MoveParentCenter();
}


void CDPClient::SendMadrigalGiftPayOut()
{
	SendHdr(PACKETTYPE_APP_MADRIGAL_GIFT);
}

void CDPClient::OnMadrigalGiftExp(CAr &ar)
{
	DWORD dwExp; ar >> dwExp; g_pPlayer->AddMadrigalGiftExp(dwExp);
}
void CDPClient::OnMadrigalGiftRank(CAr &ar)
{
	int nRank; ar >> nRank; g_pPlayer->SetMadrigalGiftRank(nRank);
}
void CDPClient::OnMadrigalGiftSetExp(CAr &ar)
{
	for(int i = 0; i < 4; ++i)
	{
		for( int j = 0; j < 2; ++j )
		{
			ar >> prj.m_dwGiftExp[j][i];
		}
	}
}
#endif//__MADRIGAL_GIFT_POINT