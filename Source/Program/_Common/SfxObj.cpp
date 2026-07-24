#include "stdafx.h"
#include "Sfx.h"

#ifdef __CLIENT
#include "dpclient.h"
extern	CDPClient	g_DPlay;
#endif	// __CLIENT

#include "defineObj.h"


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSfx::CSfx()
{
	m_dwType = OT_SFX;
	m_idSrc = NULL_ID;
	m_idDest = NULL_ID;
	m_vPosDest = D3DXVECTOR3( 0, 0, 0 );
	m_nFrame = 0;
	m_nSec = -1;
#ifdef __CLIENT
	m_idSfxHit	= 0;
	m_nMagicPower = 0;
	m_dwSkill = NULL_ID;
//	m_dwSkillLevel = 0;
#endif	// __CLIENT
	m_pSfxObj = NULL;
}
CSfx::CSfx( int nIndex, const OBJID idSrc, const D3DXVECTOR3& vPosSrc, const OBJID idDest, const D3DXVECTOR3& vPosDest )
{
//	SetSfx( nIndex, idSrc, vPosSrc, idDest, vPosDest );
#ifdef __CLIENT
	m_idSfxHit	= 0;
	m_nMagicPower = 0;
#endif	// __CLIENT
	m_pSfxObj = NULL;
}
CSfx::~CSfx()
{
#ifdef __CLIENT
	if( m_idSfxHit )
	{
		if( m_idSrc == NULL_ID )	// ÀÌ·±»óÈ²ÀÌ »ý°Ü¼± ¾ÈµÈ´Ù.
		{
			LPCTSTR szErr = Error( "CSfx::~CSfx : %d %d %d", m_dwIndex, m_idSfxHit, m_idSrc );
			ADDERRORMSG( szErr );
		} 
	#ifdef __CLIENT
		else
			g_DPlay.SendSfxClear( m_idSfxHit, m_idSrc );	// m_idSfxHit°¡ ÀÖ´Â °Å¿´À¸¸é ¼­¹ö¿¡ ¿ä³ð Áö¿ì¶ó°í º¸³»ÀÚ 
	#endif//__CLIENT
	}
#endif // __CLIENT
}

BOOL CSfx::SetIndex( LPDIRECT3DDEVICE9 pd3dDevice, DWORD dwIndex, BOOL bInitProp )
{
	BOOL bResult = FALSE;
	m_idSrc = NULL_ID;
	m_idDest = NULL_ID;
	m_vPosDest = D3DXVECTOR3( 0, 0, 0);

	if( dwIndex >= 0 ) 
	{
#ifndef __WORLDSERVER
		bResult = SetTypeIndex( pd3dDevice, OT_SFX, dwIndex, bInitProp );
		m_pSfxObj = (CSfxModel*)m_pModel;
#endif	// __WORLDSERVER
	}
	UpdateLocalMatrix();
	return bResult;
}

int	CSfx::SetSfx( LPDIRECT3DDEVICE9 pd3dDevice, int nIndex, 
				   D3DXVECTOR3& vPosSrc, OBJID idSrc, D3DXVECTOR3& vPosDest, OBJID idDest, int nSec )
{
	m_idSrc = idSrc;
	m_idDest = idDest;
	m_vPosDest = vPosDest;
	m_nSec = nSec;

	vPosSrc.y += 0.01f; // Áö¸é¿¡¼­ ¾à°£ ¶ç¿öÁÖÀÚ. ¾È±×·¯¸é ¹Ø¿¡ ¹·Çô¼­ Áö±Û°Å¸².
	SetPos( vPosSrc );
	
	if( nIndex >= 0 ) 
	{
#ifndef __WORLDSERVER
		SetTypeIndex( pd3dDevice, OT_SFX, nIndex,TRUE);
		m_pSfxObj = (CSfxModel*)m_pModel;
#endif	// __WORLDSERVER
		return 1;
	}
	UpdateLocalMatrix();

	if( m_pSfxObj )
		return 1;

	return 0;
}

//
// nDmgCnt : ÀÏ¹ÝÀûÀ¸·Ð 0 : Áö¼Óµ¥¹ÌÁö¸¦ »ç¿ëÇÒ°æ¿ì¿¡ 0ÀÌ ¾Æ´Ñ°ªÀÌ µé¾î¿Â´Ù.
//
void CSfx::DamageToTarget( int nDmgCnt, float fDmgAngle, float fDmgPower, int nMaxDmgCnt )
{
	CMover* pObjSrc = (CMover*)prj.GetCtrl( m_idSrc );
	CCtrl* pObjDest = prj.GetCtrl( m_idDest );
	
	if( IsInvalidObj(pObjSrc) )		return;		// Áö±ÝÀº °Á ¸®ÅÏÇÏÁö¸¸ ÀÌ·¸°Ô ½ÇÆÐÇÑ°æ¿ì´Â m_idSfxHitÀ» ClearÇØÁÖ´ÂÀÛ¾÷ÀÌ ÇÊ¿äÇÏ´Ù.
	if(	IsInvalidObj(pObjDest) )	return;

	if( pObjDest->GetType() == OT_MOVER )
	{
		CMover* pMover = (CMover*) pObjDest;
#ifdef __CLIENT
		PLAYSND( pMover->GetProp()->dwSndDmg2, &pMover->GetPos() );	// ¸¶¹ý·ù ¸ÂÀ»¶§ Å¸°ÝÀ½.	
#endif 

#ifdef __CLIENT
		// ½ð³ðÀÌ ÇÃ·¹ÀÌ¾îÀÌ°Å³ª / ½ð³ðÀº ÇÃ·¹ÀÌ¾î°¡ ¾Æ´Ñµ¥ ¸ÂÀº³ðÀÌ ÇÃ·¹ÀÌ¾îÀÏ°æ¿ì Àü¼Û
		if( pObjSrc->IsActiveMover() || (pObjSrc->IsPlayer() == FALSE && pObjDest->IsActiveObj()) )
		{
			pMover->SetDmgCnt( 10 );	// ¹ß»çÃ¼ ¸Â¾Æµµ ÀÌÁ¦ Èçµé¸°´Ù,
			g_DPlay.SendSfxHit( m_idSfxHit, m_nMagicPower, m_dwSkill, pObjSrc->GetId(), nDmgCnt, fDmgAngle, fDmgPower );
			if( nMaxDmgCnt == 1 )	// ÇÑ¹æÂ¥¸® µ¥¹ÌÁö¸¸ id¸¦ Å¬¸®¾î ÇÔ.
				m_idSfxHit = 0;		// 0À¸·Î ÇØ³ö¾ß this°¡ »èÁ¦µÉ¶§ SendSfxClear¸¦ ¶Ç º¸³»Áö ¾Ê´Â´Ù.
		}
#endif	// __CLIENT
	}
}
void CSfx::Process()
{
#ifdef _DEBUG
	if( m_dwIndex == XI_SKILL_MAG_FIRE_HOTAIR01 )	// µð¹ö±ë ÇÏ·Á¸é ÀÌ°É ¹Ù²ã ¾²¼¼¿ä.
	{
		int a = 0;
	}
#endif
	m_nFrame++;
	if( m_nSec == 0 )	// 0Àº 1È¸ ÇÃ·¹ÀÌÈÄ Á¾·á.
	{
		if( m_pSfxObj->Process() )		// return true´Â ¾Ö´Ï¸ÞÀÌ¼Ç ³¡.
			Delete();
	}
	else
	{
		// ¹Ýº¹ ¾Ö´Ï¸ÞÀÌ¼Ç
		if( m_pSfxObj->Process() )		
			m_pSfxObj->m_nCurFrame = 0;
		if( m_nSec != -1 )		// ¹«ÇÑ¹Ýº¹(-1)ÀÌ ¾Æ´Ï¸é
		{
			if( m_nFrame > ( m_nSec * 60 ) )	// ½Ã°£ Ã¼Å©¸¦ ÇÑ´Ù.
				Delete();
		}
	}

#ifdef __CLIENT
	if(m_pSfxObj->m_pSfxBase != NULL)
	{
		for( int j=0; j<m_pSfxObj->m_pSfxBase->m_apParts.GetSize(); j++ )
		{
			if( m_pSfxObj->m_pSfxBase->Part(j)->m_nType != SFXPARTTYPE_MESH )
				continue;
			
			CModelObject* pMesh = NULL;
			
			pMesh = g_SfxMeshMng.Mesh( m_pSfxObj->m_pSfxBase->Part(j)->m_strTex );
			
			if( pMesh )
				pMesh->FrameMove();
		}
	}
#endif //__CLIENT

	if( m_idDest != NULL_ID )		// Dest°¡ ÁöÁ¤µÇ¾î ÀÖÀ»¶§.
	{
		CMover* pObjDest = (CMover*)prj.GetCtrl( m_idDest );
		if( IsValidObj( pObjDest ) )		// À¯È¿ÇÑ³ÑÀÎ°¡?
			m_vPosDest = pObjDest->GetPos();	// ´ç½Ã ÁÂÇ¥¸¦ °è¼Ó ¹Þ¾ÆµÒ.  Invalid»óÅÂ°¡ µÇ¸é ¸¶Áö¸· ÁÂÇ¥·Î ¼¼ÆÃµÈ´Ù.
		
		SetPos( m_vPosDest );	// Å¸°Ù¿¡ ¿ÀºêÁ§Æ® ¹ßµ¿.
#ifdef __CLIENT
	#if __VER >= 11 // __MA_VER11_06				// È®À²½ºÅ³ È¿°ú¼öÁ¤ world,neuz
		if( m_dwIndex == XI_SKILL_PSY_HERO_STONE02 )
		{
			if( IsValidObj( pObjDest ) )		// À¯È¿ÇÑ³ÑÀÎ°¡?
			{
				DWORD dwTmpID =  pObjDest->GetRemoveSfxObj(XI_SKILL_PSY_HERO_STONE02 );
				if( dwTmpID && m_nFrame > 0)
				{
					Delete();
					return;
				}
			}
		}
	#endif // __MA_VER11_06				// È®À²½ºÅ³ È¿°ú¼öÁ¤ world,neuz
		// 091022 mirchang - ÇÁ·ÎÅØ¼Ç, Ææ¹Ù¸®¾î ½ºÅ³ ¹öÇÁ ÇØÁ¦ ½Ã sfx »èÁ¦
		if( m_dwIndex == XI_SKILL_MER_SHIELD_PANBARRIER02 )
		{
			if( IsValidObj( pObjDest ) )		// À¯È¿ÇÑ³ÑÀÎ°¡?
			{
				DWORD dwTmpID =  pObjDest->GetRemoveSfxObj( XI_SKILL_MER_SHIELD_PANBARRIER02 );
				if( dwTmpID && m_nFrame > 0)
				{
					Delete();
					return;
				}
			}
		}
		if( m_dwIndex == XI_SKILL_MER_SHIELD_PROTECTION02 )
		{
			if( IsValidObj( pObjDest ) )		// À¯È¿ÇÑ³ÑÀÎ°¡?
			{
				DWORD dwTmpID =  pObjDest->GetRemoveSfxObj( XI_SKILL_MER_SHIELD_PROTECTION02 );
				if( dwTmpID && m_nFrame > 0)
				{
					Delete();
					return;
				}
			}
		}
#endif	// __CLIENT
	} else
	{
		// Dest°¡ ÁöÁ¤µÇ¾î ÀÖÁö ¾ÊÀ»¶§. Src·Î...
		if( m_idSrc != NULL_ID )
		{
			CMover* pObjSrc = (CMover*)prj.GetCtrl( m_idSrc );
			if( IsValidObj( pObjSrc ) )			// ¼Ò½º¾ÆÀÌµð°¡ ÁöÁ¤µÇ¾î ÀÖÀ¸¸é
				SetPos( pObjSrc->GetPos() );	// ¼Ò½ºÃø¿¡ ÀÌÆå ¹ßµ¿.
			else
				Delete();
		}
	}
}
#ifndef __WORLDSERVER
// yÃàÀ¸·Î¸¸ È¸Àüµµ´Â ¹öÀü.
void CSfx::Render( LPDIRECT3DDEVICE9 pd3dDevice )
{
	if( !IsVisible() || ( IsCull() && GetType() != 1 ))
		return;
	if( IsUpdateMatrix() )
		UpdateMatrix();
	
	LPMODELELEM lpModelElem = prj.m_modelMng.GetModelElem( m_dwType, m_dwIndex );
	// ModelÀÌ ¾øÀ¸¸é Ãâ·ÂÇÏÁö ¾ÊÀ½ 
	if( lpModelElem == NULL )
		return;
#ifdef __3RD_LEGEND16
	CMover* pObjDest = prj.GetMover( m_idDest );
	CMover* pObjSrc = prj.GetMover( m_idSrc );
/*
// pObj für TP-Mode	
	if( pObjSrc && ( pObjSrc->IsMode( TRANSPARENT_MODE ) || pObjSrc->HasBuff( BUFF_SKILL, 193 ) ) )
		return;
	else
	if( pObjDest && ( pObjDest->IsMode( TRANSPARENT_MODE ) || pObjDest->HasBuff( BUFF_SKILL, 193 ) ) )
		return;
	else
	if( !pObjSrc )
	{
		m_pSfxObj->DeleteAll();
		return;
		//SAFE_DELETE( m_pSfxObj );
		//return;
	}
*/
	m_pSfxObj->m_vPos = GetPos();
	switch( m_dwIndex )
	{
	case XI_SKILL_MENT_DARKNESSSCREAM03:
	case XI_SKILL_ELE_SLEEPING02:
		if( IsValidObj( pObjDest ) )
		{
			m_pSfxObj->m_vPos = pObjDest->GetPos();
			m_pSfxObj->m_vPos.y += ((pObjDest->m_pModel->GetMaxHeight()*pObjDest->GetScale().y) - (pObjDest->GetScale().y*0.7f));
		}
		else
			return;
		break;
	default: m_pSfxObj->m_vPos.y += 0.2f;	 break;
	}
	switch( m_dwIndex )
	{
	case XI_SKILL_CRACK_HWAKEYE01:
	case XI_SKILL_CRACK_HWAKEYE02:
		if( IsValidObj( pObjSrc ))
		{
			m_pSfxObj->m_vRotate.y = -pObjSrc->GetAngle();
		}
		break;
	default: m_pSfxObj->m_vRotate.y = GetAngle();
	}
#else // __3RD_LEGEND16
	m_pSfxObj->m_vPos = GetPos();
	m_pSfxObj->m_vPos.y += 0.2f;		// 0.2¾¿ÀÌ³ª ¿Ã¸±ÇÊ¿ä°¡ ÀÖ³²?
	m_pSfxObj->m_vRotate.y = GetAngle();
#endif // __3RD_LEGEND16

#ifdef __GLOW_PANEL
	m_pSfxObj->m_dwColor = m_dwColor;
#endif

	m_pSfxObj->m_vScale = GetScale();
	m_pSfxObj->m_matScale = m_matScale;
#ifdef __PMA_GLOW_COL
	//m_pSfxObj->m_dwColor = m_dwColor;
	m_pSfxObj->Render( pd3dDevice, NULL, m_dwColor );
#else
	m_pSfxObj->Render( pd3dDevice, NULL );
#endif
	
}
#endif // not worldserver

