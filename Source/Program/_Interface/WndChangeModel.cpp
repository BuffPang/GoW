#include "WndChangeModel.h"
#include "stdafx.h"
#include "resData.h"
#include "DPClient.h"
#include "WndManager.h"
#include "defineText.h"
#include "defineObj.h"
#include "AppDefine.h"

extern CDPClient g_DPlay;

extern BYTE  nMaleHairColor[10][3];
extern BYTE  nFeMaleHairColor[10][3];

#ifdef __CHANGE_MODEL

CWndChangeModel::CWndChangeModel( int objid )
{
	m_pMainItem = NULL;
	m_pItemElem = NULL;
	m_pSkinElem = NULL;
	m_dwMaterial = objid;

	m_Player.m_bySkinSet = SKINSET_01;
	m_Player.m_byHairMesh = HAIRMESH_01;
	m_Player.m_byHairColor = 0;
	m_Player.m_byHeadMesh = 0;
	m_Player.m_bySex = SEX_FEMALE;
	m_Player.m_byCostume = 0;
	SetPutRegInfo( FALSE );

	m_nSlot = 0;

	m_fRotate = 0.0f;
	m_fAddRot = 2.0f;
	
	m_nStatus = 0;
	m_nCount = 0;
	m_nDelay = 25;
	m_nAlpha = 0;
	m_nEyeYPos = 0.0f;
	m_bFlash = FALSE;
}

CWndChangeModel::~CWndChangeModel()
{
	InvalidateDeviceObjects();
	DeleteDeviceObjects();
	SAFE_DELETE( m_pMainItem );
}
HRESULT CWndChangeModel::InitDeviceObjects()
{
	CWndBase::InitDeviceObjects();
	if( m_pMainItem )
		m_pMainItem->InitDeviceObjects( m_pApp->m_pd3dDevice );
	return S_OK;
}
HRESULT CWndChangeModel::RestoreDeviceObjects()
{
	CWndBase::RestoreDeviceObjects();
	if( m_pMainItem )
		m_pMainItem->RestoreDeviceObjects();
	return S_OK;
}
HRESULT CWndChangeModel::InvalidateDeviceObjects()
{
	CWndBase::InvalidateDeviceObjects();
	if( m_pMainItem )
		m_pMainItem->InvalidateDeviceObjects();
	return S_OK;
}
HRESULT CWndChangeModel::DeleteDeviceObjects()
{
	CWndBase::DeleteDeviceObjects();
	//m_pModel->DeleteDeviceObjects();
	return S_OK;
}
void CWndChangeModel::OnDestroy()
{
	if(m_pSkinElem)
	{
		if( !g_pPlayer->m_vtInfo.IsTrading( m_pSkinElem ) )
			m_pSkinElem->SetExtra(0);
	}
	if(m_pItemElem != NULL)
	{
		if( !g_pPlayer->m_vtInfo.IsTrading( m_pItemElem ) )
			m_pItemElem->SetExtra(0);		
	}
}

void CWndChangeModel::OnInitialUpdate() 
{
	CWndNeuz::OnInitialUpdate(); 

	m_Player.m_byJob = JOB_VAGRANT;

	m_Player.m_byHairMesh = (char)g_pPlayer->m_dwHairMesh;
	m_Player.m_byHeadMesh = (char)g_pPlayer->m_dwHeadMesh;

	m_nSlot = WIDC_STATIC1;

	CWndStatic* pStatic = (CWndStatic*)GetDlgItem(m_nSlot);
	pStatic->EnableWindow(FALSE);

	CWndButton* pButton = (CWndButton*)GetDlgItem(WIDC_START);
	pButton->EnableWindow(FALSE);

	MoveParentCenter();
} 

BOOL CWndChangeModel::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_CHANGE_MODEL, 0, CPoint( 0, 0 ), pWndParent );
}


BOOL CWndChangeModel::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
}

void CWndChangeModel::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
}

void CWndChangeModel::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
}

void CWndChangeModel::OnLButtonDown( UINT nFlags, CPoint point ) 
{
}

BOOL CWndChangeModel::Process()
{
	if(m_pItemElem != NULL)
	{
		CWndButton* pButton;
		pButton = (CWndButton*)GetDlgItem(WIDC_START);
		
		if(m_nStatus != 1)
		{
			if( m_pSkinElem != NULL )
				pButton->EnableWindow(TRUE);
			else
				pButton->EnableWindow(FALSE);
		}
		else
			pButton->EnableWindow(FALSE);
	}

	if(m_nStatus == 1) //Start!
	{
		if(m_nStatus == 1)
		{
			if(m_nCount > m_nDelay)
			{
				m_fAddRot += 4.0f;

				
				if(m_nDelay <= 25 && m_nDelay > 16) 
					m_bFlash = TRUE;
				
				if(m_nDelay < 10)
				{
					m_nEyeYPos -= 0.4f;
					m_nAlpha += 18;
					(m_nAlpha > 230 ) ? m_nAlpha = 230 : m_nAlpha;
				}

				m_nDelay -= 1;				
				if(m_nDelay < 0)
				{
					m_nStatus = 0;
					m_nDelay = 25;
					m_fRotate = 0.0f;
					m_fAddRot = 2.0f;
					m_nAlpha = 0;
					m_nEyeYPos = 0.0f;
					
					if(m_pItemElem != NULL && m_pSkinElem != NULL )
						g_DPlay.SendChangeModel( m_pItemElem->m_dwObjId, m_pSkinElem->m_dwObjId, m_dwMaterial );
				}
				
				m_nCount = 0;
			}
			m_nCount++;
		}
	}
	return TRUE;
}

void CWndChangeModel::OnDraw( C2DRender* p2DRender ) 
{ 
	if( m_pItemElem == NULL && m_pSkinElem == NULL )
		return;

	CItemElem* pCurrentElem = (m_pSkinElem==NULL?m_pItemElem:m_pSkinElem);


	LPDIRECT3DDEVICE9 pd3dDevice = p2DRender->m_pd3dDevice;

	pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE );
	pd3dDevice->SetRenderState( D3DRS_ZENABLE, TRUE );
	pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_CCW );
	pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, FALSE );
	pd3dDevice->SetRenderState( D3DRS_FILLMODE, D3DFILL_SOLID );
	pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );

	pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
	pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );
	//pd3dDevice->SetTextureStageState( 0, D3DTSS_MINFILTER, D3DTEXF_LINEAR );
	//pd3dDevice->SetTextureStageState( 0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR );
	pd3dDevice->SetSamplerState ( 0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR );
	pd3dDevice->SetSamplerState ( 0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR );

	pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );

	pd3dDevice->SetRenderState( D3DRS_AMBIENT,  D3DCOLOR_ARGB( 255, 255,255,255) );
	pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE );

	CRect rect = GetClientRect();

	if( pCurrentElem->GetProp()->dwItemKind1 != IK1_ARMOR )
	{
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

		if( (pCurrentElem->GetProp()->dwItemKind3 == IK3_AXE || pCurrentElem->GetProp()->dwItemKind3 == IK3_SWD ) )
		{
			if(pCurrentElem->GetProp()->dwHanded == HD_ONE)
			{
				vEyePt.x = 0.0f;
				vEyePt.y = 3.0f;
				vEyePt.z = 0.0f;
				
				vLookatPt.x = 0.6f;
				vLookatPt.y = -0.2f;
				vLookatPt.z = 0.0f;
			}
			else if(pCurrentElem->GetProp()->dwHanded == HD_TWO )
			{
				vEyePt.x = 1.0f;
				vEyePt.y = 5.0f;
				vEyePt.z = 0.0f;
				
				vLookatPt.x = 1.2f;
				vLookatPt.y = -0.2f;
				vLookatPt.z = 0.0f;
			}
		}
		else if(pCurrentElem->GetProp()->dwItemKind3 == IK3_YOYO ||
				pCurrentElem->GetProp()->dwItemKind3 == IK3_KNUCKLEHAMMER ||
				pCurrentElem->GetProp()->dwItemKind3 == IK3_BOW
	#ifdef __16_DATA
				|| pCurrentElem->GetProp()->dwItemKind3 == IK3_CROSSBOW
	#endif
				)
		{
			vEyePt.x = 0.0f;
			vEyePt.y = 3.0f;
			vEyePt.z = 0.0f;
			
			vLookatPt.x = 0.01f;
			vLookatPt.y = -0.2f;
			vLookatPt.z = 0.0f;
		}
		else if(pCurrentElem->GetProp()->dwItemKind3 == IK3_WAND)
		{
			vEyePt.x = 0.0f;
			vEyePt.y = 3.0f;
			vEyePt.z = 0.0f;
			
			vLookatPt.x = 0.4f;
			vLookatPt.y = -0.2f;
			vLookatPt.z = 0.0f;
		}
		else if(pCurrentElem->GetProp()->dwItemKind3 == IK3_CHEERSTICK ||
				pCurrentElem->GetProp()->dwItemKind3 == IK3_STAFF)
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
		
		D3DXMatrixScaling(&matScale, 1.5f, 1.5f, 1.5f);	

		LPWNDCTRL lpFace = GetWndCtrl( WIDC_CUSTOM1 );

		viewport.X      = p2DRender->m_ptOrigin.x + lpFace->rect.left;
		viewport.Y      = p2DRender->m_ptOrigin.y + lpFace->rect.top;
		viewport.Width  = lpFace->rect.Width();
		viewport.Height = lpFace->rect.Height();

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
		

		m_pMainItem->Render( p2DRender->m_pd3dDevice, &matWorld );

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
	else
	{
		D3DVIEWPORT9 viewport;

		LPWNDCTRL lpFace = GetWndCtrl( WIDC_CUSTOM1 );
		/*
		viewport.X      = p2DRender->m_ptOrigin.x + 280;
		viewport.Y      = p2DRender->m_ptOrigin.y + 0;
		viewport.Width  = 550 - 280;
		viewport.Height = 320 - 15;*/
		viewport.X      = p2DRender->m_ptOrigin.x + lpFace->rect.left;
		viewport.Y      = p2DRender->m_ptOrigin.y + lpFace->rect.top;
		viewport.Width  = lpFace->rect.Width();
		viewport.Height = lpFace->rect.Height();

		viewport.MinZ   = 0.0f;
		viewport.MaxZ   = 1.0f;
		pd3dDevice->SetViewport(&viewport);
		pd3dDevice->Clear(0, NULL, D3DCLEAR_ZBUFFER, 0xffa08080, 1.0f, 0 ) ;

		POINT point = GetMousePoint();

		point.x -= 280;
		point.y -= 15;

		CRect rectViewport( 0, 0, viewport.Width, viewport.Height );
	
		D3DXMATRIX matProj;
		D3DXMatrixIdentity( &matProj );
		FLOAT fAspect = ( (FLOAT) viewport.Width ) / (FLOAT) viewport.Height ;
		FLOAT fov = D3DX_PI / 4.0f;//796.0f;
		FLOAT h = cos( fov / 2 ) / sin( fov / 2 );
		FLOAT w = h * fAspect;
		//care
		//D3DXMatrixOrthoLH( &matProj, w, h, 1.0f, 10.0f );
		D3DXMatrixPerspectiveFovLH( &matProj, D3DX_PI/4, 1.0f, 1.0f, 100.0f );

		pd3dDevice->SetTransform( D3DTS_PROJECTION, &matProj );

		// Ä«¸Þ¶ó 
		D3DXMATRIX  matView;
		D3DXVECTOR3 vecLookAt( 0.0f, 0.0f, 3.0f );
		D3DXVECTOR3 vecPos(  0.0f, 0.0f, -5.0f );
	
		if(m_nStatus == 1)
		{
			vecPos.y += m_nEyeYPos;
		}

		D3DXMatrixLookAtLH( &matView, &vecPos, &vecLookAt, &D3DXVECTOR3(0.0f,1.0f,0.0f) );

		pd3dDevice->SetTransform( D3DTS_VIEW, &matView );

		// ¿ùµå 
		D3DXMATRIXA16 matWorld;
		D3DXMATRIXA16 matScale;
		D3DXMATRIXA16 matRot;
		D3DXMATRIXA16 matTrans;

		// ÃÊ±âÈ­ 
		D3DXMatrixIdentity(&matScale);
		D3DXMatrixIdentity(&matRot);
		D3DXMatrixIdentity(&matTrans);
		D3DXMatrixIdentity(&matWorld);
		
		//care
		m_fRotate += m_fAddRot;
		D3DXMatrixRotationY(&matRot, D3DXToRadian( m_fRotate ) );

		D3DXMatrixScaling(&matScale,1.5f,1.5f,1.5f);//1.4f,1.4f,1.4f
		D3DXMatrixTranslation(&matTrans,0.0f,-1.1f,0.0f);

		D3DXMatrixMultiply(&matWorld,&matWorld,&matScale);
		D3DXMatrixMultiply(&matWorld, &matWorld,&matRot);
		D3DXMatrixMultiply(&matWorld, &matWorld, &matTrans );
		pd3dDevice->SetTransform( D3DTS_WORLD, &matWorld );

		// ·£´õ¸µ 
		pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE );
		pd3dDevice->SetRenderState( D3DRS_ZENABLE, TRUE );
		pd3dDevice->SetRenderState( D3DRS_FOGENABLE, FALSE );
		pd3dDevice->SetRenderState( D3DRS_LIGHTING, FALSE );//m_bViewLight );
		::SetLight( FALSE );
		::SetFog( FALSE );
		SetDiffuse( 1.0f, 1.0f, 1.0f );
		SetAmbient( 1.0f, 1.0f, 1.0f );
		
		m_pMainItem->FrameMove();
		D3DXVECTOR4 vConst( 1.0f, 1.0f, 1.0f, 1.0f );
	#ifdef __YENV
		g_Neuz.m_pEffect->SetVector( g_Neuz.m_hvFog, &vConst );
	#else //__YENV						
		pd3dDevice->SetVertexShaderConstantF( 95, (float*)&vConst, 1 );
	#endif //__YENV
		::SetTransformView( matView );
		::SetTransformProj( matProj );

		
		O3D_ELEMENT* pElem = m_pMainItem->GetParts( PARTS_HAIR );
		
		if( pElem && pElem->m_pObject3D )
		{
			if( m_Player.m_bySex == SEX_MALE )
			{
				pElem->m_pObject3D->m_fAmbient[0] = (nMaleHairColor[m_Player.m_byHairMesh][0])/255.f;
				pElem->m_pObject3D->m_fAmbient[1] = (nMaleHairColor[m_Player.m_byHairMesh][1])/255.f;
				pElem->m_pObject3D->m_fAmbient[2] = (nMaleHairColor[m_Player.m_byHairMesh][2])/255.f;
			}
			else
			{
				pElem->m_pObject3D->m_fAmbient[0] = (nFeMaleHairColor[m_Player.m_byHairMesh][0])/255.f;
				pElem->m_pObject3D->m_fAmbient[1] = (nFeMaleHairColor[m_Player.m_byHairMesh][1])/255.f;
				pElem->m_pObject3D->m_fAmbient[2] = (nFeMaleHairColor[m_Player.m_byHairMesh][2])/255.f;
			}
		}
		
		m_pMainItem->Render( p2DRender->m_pd3dDevice, &matWorld );

		p2DRender->m_pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
		p2DRender->m_pd3dDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_NONE );

		viewport.X      = p2DRender->m_ptOrigin.x;// + 5;
		viewport.Y      = p2DRender->m_ptOrigin.y;// + 5;
		viewport.Width  = p2DRender->m_clipRect.Width();
		viewport.Height = p2DRender->m_clipRect.Height();
		viewport.MinZ   = 0.0f;
		viewport.MaxZ   = 1.0f;
		pd3dDevice->SetViewport(&viewport);
		
	}

	if(m_pItemElem != NULL)
	{
		CTexture* pTexture;
		ItemProp* pItemProp;
		LPWNDCTRL pWndCtrl = GetWndCtrl( WIDC_STATIC1 );//main
		pItemProp = m_pItemElem->GetProp();
		if(pItemProp != NULL)
		{
			pTexture = CWndBase::m_textureMng.AddTexture( g_Neuz.m_pd3dDevice, MakePath( DIR_ITEM, pItemProp->szIcon), 0xffff00ff );
			if(pTexture != NULL)
				pTexture->Render( p2DRender, CPoint( pWndCtrl->rect.left, pWndCtrl->rect.top ) );
		}
	}
	if( m_pSkinElem != NULL )
	{
		CTexture* pTexture;
		ItemProp* pItemProp;
		LPWNDCTRL pWndCtrl = GetWndCtrl( WIDC_STATIC2 );//skin
		pItemProp = m_pSkinElem->GetProp();
		if(pItemProp != NULL)
		{
			pTexture = CWndBase::m_textureMng.AddTexture( g_Neuz.m_pd3dDevice, MakePath( DIR_ITEM, pItemProp->szIcon), 0xffff00ff );
			if(pTexture != NULL)
				pTexture->Render( p2DRender, CPoint( pWndCtrl->rect.left, pWndCtrl->rect.top ) );
		}
	}
	/*
	if(m_nStatus == 1)
	{
		color =  D3DCOLOR_ARGB( m_nAlpha, 240, 255, 255 );
				
		CRect rect;
		LPWNDCTRL lpWndCtrl;				
		lpWndCtrl = GetWndCtrl( WIDC_CUSTOM1 );
		rect = lpWndCtrl->rect;
		p2DRender->RenderFillRect( rect, color );
	}
	*/
}

BOOL CWndChangeModel::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	if(m_nStatus != 0)
		return FALSE;

	LPWNDCTRL wndCtrl = GetWndCtrl( WIDC_CUSTOM1 );
	LPWNDCTRL wndCtrl2 = GetWndCtrl( WIDC_STATIC1 );
	LPWNDCTRL wndCtrl1 = GetWndCtrl( WIDC_STATIC2 );	

	CItemElem* pItemElem = (CItemElem*)g_pPlayer->GetItemId( pShortcut->m_dwId );

	if(pItemElem && ( pItemElem->GetProp()->dwItemKind1 == IK1_WEAPON || pItemElem->GetProp()->dwItemKind1 == IK1_ARMOR ) )
	{	
		if( wndCtrl->rect.PtInRect( point ) || wndCtrl2->rect.PtInRect( point ) && ( m_pSkinElem == NULL || ( m_pSkinElem != NULL && m_pSkinElem->GetProp()->dwItemSex == pItemElem->GetProp()->dwItemSex ) ) )
		{
			m_pItemElem = pItemElem;

			if(m_pItemElem != NULL)
				m_pItemElem->SetExtra(0);
			
			if(m_pItemElem != NULL)
				m_pItemElem->SetExtra(pItemElem->GetExtra()+1);

			if( m_pSkinElem == NULL )
			{
				if( m_pItemElem->GetProp()->dwItemKind1 == IK1_WEAPON )
					LoadModel( 1 );
				else
					SetModel( );
			}
		}
		else if( wndCtrl1->rect.PtInRect( point ) )
		{
			if( m_pItemElem == 0 || m_pItemElem->GetProp()->dwItemKind3 != pItemElem->GetProp()->dwItemKind3 || m_pItemElem->GetProp()->dwItemSex != pItemElem->GetProp()->dwItemSex )
				return FALSE;

			if( pItemElem->GetProp()->dwID == m_pItemElem->GetProp()->dwID )
				return FALSE;

			m_pSkinElem = pItemElem;

			if(m_pSkinElem != NULL)
				m_pSkinElem->SetExtra(0);
			
			if(m_pSkinElem != NULL)
				m_pSkinElem->SetExtra(pItemElem->GetExtra()+1);
			
			if( m_pSkinElem->GetProp()->dwItemKind1 == IK1_WEAPON )
				LoadModel( 2 );
			else
				SetModel();
		}
			
	} 
	
	return TRUE;
}

void CWndChangeModel::OnLButtonDblClk( UINT nFlags, CPoint point )
{
	LPWNDCTRL wndCtrl = GetWndCtrl( WIDC_STATIC2 );	
	if( m_nStatus == 0 && wndCtrl != NULL && wndCtrl->rect.PtInRect( point ) )
	{
		if( m_pSkinElem )
		{
			m_pSkinElem->SetExtra(0);
			m_pSkinElem = NULL;
			if( m_pItemElem != NULL )
			{
				if( m_pItemElem->GetProp()->dwItemKind1 == IK1_WEAPON )
					LoadModel( 1 );
				else
					SetModel();
				//m_pMainItem = (CModelObject*)prj.m_modelMng.LoadModel( g_Neuz.m_pd3dDevice, OT_ITEM, m_pItemElem->m_dwItemId );
				//m_pMainItem->InitDeviceObjects( g_Neuz.GetDevice() );
			}
		}
	}
}


BOOL CWndChangeModel::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{
	if(message == WNM_CLICKED)
	{
		if(nID == WIDC_START) 
		{
			CWndButton* pButton;
			pButton = (CWndButton*)GetDlgItem( WIDC_START );
			pButton->EnableWindow(FALSE);
			
			m_nStatus = 1;
			PLAYSND( "PcSkillD-Counter01.wav" );
		}
	}
			
	return CWndNeuz::OnChildNotify( message, nID, pLResult );
}

void CWndChangeModel::ReceiveResult()
{
	g_WndMng.OpenMessageBox( "Skin erfolgreich geändert" );
	PLAYSND( "InfUpgradeSuccess.wav" );

	Destroy();
}

void CWndChangeModel::LoadModel( int cas )
{
	CItemElem* pItem = (cas == 1 ? m_pItemElem : m_pSkinElem);
	if( pItem == NULL )
		return;
/*	TCHAR szPartsName[ 32 ];
	if( pItem->GetProp()->bPartsFile == TRUE )
		prj.m_modelMng.MakePartsName( szPartsName, _T( "part" ), pItem->GetProp()->dwID, pItem->GetProp()->dwItemSex );
	else
		prj.m_modelMng.MakeModelName( szPartsName, OT_ITEM, pItem->GetProp()->dwID );

	LPMODELELEM lpModelElem = prj.m_modelMng.GetModelElem( OT_ITEM, pItem->GetProp()->dwID );
	m_pMainItem = (CModelObject*)prj.m_modelMng.LoadModel( g_Neuz.m_pd3dDevice, szPartsName, lpModelElem, OT_ITEM );
*/
	m_pMainItem = (CModelObject*)prj.m_modelMng.LoadModel( g_Neuz.m_pd3dDevice, OT_ITEM, pItem->GetProp()->dwID );
	m_pMainItem->InitDeviceObjects( g_Neuz.GetDevice() );

}



void CWndChangeModel::SetModel( )
{
	if( m_pSkinElem == NULL && m_pItemElem == NULL )
		return;

	CItemElem* pCurrentElem = (m_pSkinElem==NULL?m_pItemElem:m_pSkinElem);

	m_Player.m_bySex = (char)pCurrentElem->GetProp()->dwItemSex;
	int nMover = m_Player.m_bySex == SEX_MALE ? MI_MALE : MI_FEMALE;

	SAFE_DELETE( m_pMainItem );
	m_pMainItem = (CModelObject*)prj.m_modelMng.LoadModel( g_Neuz.m_pd3dDevice, OT_MOVER, nMover, TRUE );

	if( m_Player.m_bySex == SEX_MALE )
		prj.m_modelMng.LoadMotion( m_pMainItem,  OT_MOVER, nMover, MTI_STAND );
	else
		prj.m_modelMng.LoadMotion( m_pMainItem,  OT_MOVER, nMover, MTI_STAND2 ); // Æ÷´ÏÅ×ÀÏ ¾ÕÀ¸·Î 

	memset( m_Player.m_aEquipInfo, 0, sizeof(EQUIP_INFO) * MAX_HUMAN_PARTS );
	{
		for( int i = 0; i < MAX_HUMAN_PARTS; i++ )
			m_Player.m_aEquipInfo[i].dwId	= NULL_ID;
	}

	/*
	for( int i = 0; i < MAX_BEGINEQUIP; i++ )
	{
		DWORD dwEquip = prj.m_jobItem[ m_Player.m_byJob ].adwMale[ i ][ m_Player.m_bySex ];
		if( dwEquip != NULL_ID )
		{
			ItemProp* pItemProp = prj.GetItemProp( dwEquip );
			m_Player.m_aEquipInfo[pItemProp->dwParts].dwId = dwEquip;
		}
	}pCurrentElem
	*/
	ItemProp* pItemProp = pCurrentElem->GetProp();
	m_Player.m_aEquipInfo[pItemProp->dwParts].dwId = pCurrentElem->GetProp()->dwID;

	CMover::UpdateParts( m_Player.m_bySex, 0, m_Player.m_bySkinSet, m_Player.m_byHairMesh, m_Player.m_byHeadMesh, m_Player.m_aEquipInfo, m_pMainItem, NULL );
}

#endif