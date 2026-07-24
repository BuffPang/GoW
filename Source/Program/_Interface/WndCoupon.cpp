#include "stdafx.h"
#include "resData.h"
#include "DPClient.h"
#include "WndManager.h"
#include "defineText.h"
#include "defineitemtype.h"

extern CDPClient g_DPlay;
#ifdef __FLY_COUPON
CWndFlyCoupon::CWndFlyCoupon()
{
	nIndex = 0;
	//ZeroMemory(&prj.m_aCouponList, sizeof(prj.m_aCouponList));
	m_bUpperCase = true;
	m_vecCouponList.clear();
}
CWndFlyCoupon::~CWndFlyCoupon()
{
	nIndex = 0;
	//ZeroMemory(&prj.m_aCouponList, sizeof(prj.m_aCouponList));
}
void CWndFlyCoupon::LoadScript( LPCTSTR lpszFileName )
{
	CScript script;

	if( script.Load( lpszFileName ) == FALSE )
	{
		Error("Could not load propflyffpiece.inc!");
		return;
	}

	CWndTreeCtrl * pWndTreeCtrl = (CWndTreeCtrl*)GetDlgItem(WIDC_TREECTRL1);
	DWORD dwData = 0;
	DWORD dwType = 0;
	CString szpName = "";
	LPTREEELEM pParentElem = NULL;

	dwData = script.GetNumber();

	while( script.tok != FINISHED )
	{
		script.GetToken(); // {
		while( script.Token != _T( "}" ) )
		{
			script.GetToken();
			if(script.Token == _T("parent"))
			{
				script.GetToken();//(
				DWORD mdwData = script.GetNumber();
				pParentElem = pWndTreeCtrl->FindTreeElem( mdwData );
				script.GetToken(); script.GetToken();
			}
			else
			if(script.Token == _T("title"))
			{
				script.GetToken(); // (
				script.GetToken();
				szpName = CString(CScript::m_mapString.find(script.token)->second.c_str());
				script.GetToken(); script.GetToken();
			} 
			else 
			if(script.Token == _T("type1"))
			{
				script.GetToken(); // (
				dwType = script.GetNumber();
				script.GetToken(); script.GetToken();
			}
			else 
			if(script.Token == _T("type2"))
			{
				script.GetToken(); // (
				dwType = script.GetNumber();
				script.GetToken(); script.GetToken();
			}
		}
		pWndTreeCtrl->InsertItem( pParentElem, szpName, dwData, FALSE, FALSE,0xFFFFFFFF,0xFF46ec47 );
		pWndTreeCtrl->FindTreeElem( dwData )->m_dwType = dwType;

		szpName = "";
		pParentElem = NULL;

		dwData = script.GetNumber();
	}

}
void CWndFlyCoupon::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	LoadScript("propflyffpiece.inc");//Tree CTRL Script

	CWndButton * pWndButton = (CWndButton*)GetDlgItem(WIDC_BUTTON6);
	pWndButton->EnableWindow(FALSE);//Tausch button deaktivieren

	MoveParentCenter();
}
void CWndFlyCoupon::Serialize( CAr & ar )
{
	CouponList pCouponList;
	ZeroMemory(&pCouponList, sizeof(pCouponList));
	m_vecCouponList.clear();
	//einlesen der Coupon Liste vom Server
	int nCount;
	ar >> nCount;
	for(int i = 0; i < nCount; i++)
	{
		 ar >> pCouponList.nIndex;
		 ar >> pCouponList.dwID;
		 ar >> pCouponList.dwProvidecount;
		 ar >> pCouponList.dwFlyffCoupon;
		 ar >> pCouponList.dwFlyffCouponcount;
		 ar >> pCouponList.dwLockdown;
		 ItemProp *pProp = prj.GetItemProp(pCouponList.dwID);
		 if( pProp )
		 {
			 if( g_pPlayer->IsInteriorityJob(pProp->dwItemJob) || pProp->dwItemJob == NULL_ID )
			 {
				 if( pProp->dwItemSex == SEX_SEXLESS || pProp->dwItemSex == NULL_ID || pProp->dwItemSex == g_pPlayer->GetSex() )
				 {
					prj.m_aCouponList.insert(make_pair(pCouponList.nIndex, pCouponList));
					//m_vecCouponList.push_back(make_pair<DWORD,CouponList>(pCouponList.nIndex, pCouponList) );
				 }
			 }
		}
	}
}
void CWndFlyCoupon::ReOrderCouponVector()
{
	m_vecCouponList.clear();
	CWndTreeCtrl* pWndTreeCtrl = (CWndTreeCtrl*)GetDlgItem(WIDC_TREECTRL1);
	LPTREEELEM pSel = pWndTreeCtrl->GetCurSel();
	if( pSel )
	{
		if( pSel->m_lpParent )
		{
			for( map<DWORD,CouponList>::iterator it = prj.m_aCouponList.begin(); it != prj.m_aCouponList.end(); ++it )
			{
				CouponList *pList = &it->second;
				if( pList )
					if( CheckTypes(pList->dwID) )
						m_vecCouponList.push_back(make_pair<DWORD,CouponList>(it->first, it->second));
			}
		}
	}
}
BOOL CWndFlyCoupon::CheckTypes(DWORD dwItemID)
{
	//Prüfen ob Item Types in der Liste mit der Kategorie Stimmen
	ItemProp * pItemProp = prj.GetItemProp(dwItemID);
		if(!pItemProp)
			return FALSE;

		if( ((CWndTreeCtrl*)GetDlgItem(WIDC_TREECTRL1))->GetCurSel()->m_lpParent )
		{
			if(pItemProp->dwSubCategory != ((CWndTreeCtrl*)GetDlgItem(WIDC_TREECTRL1))->GetCurSel()->m_dwType)//hat ein parent? Dann -> unterkategorie
				return FALSE;
		}
		else
		{
			//if(pItemProp->dwMainCategory != ((CWndTreeCtrl*)GetDlgItem(WIDC_TREECTRL1))->GetCurSel()->m_dwType)//ist ein oberpunkt -> oberkategorie 
			return FALSE;
		}
		//if( !CanWear(((CWndTreeCtrl*)GetDlgItem(WIDC_TREECTRL1))->GetCurSel()->m_dwType) )
		//	return FALSE;

	return TRUE;
}
void CWndFlyCoupon::OnDraw( C2DRender* p2DRender )
{
		/*CWndTreeCtrl* pWndTreeCtrl = (CWndTreeCtrl*)GetDlgItem(WIDC_TREECTRL1);
		LPTREEELEM pSel = pWndTreeCtrl->GetCurSel();
		if(!pSel || pSel && !pSel->m_lpParent)//sofern nix gewählt wurde
		{
			CTexture * pTexture = CWndBase::m_textureMng.AddTexture( g_Neuz.m_pd3dDevice, MakePath( DIR_THEME, "WndFlyffCouponGuideImage.tga"), 0xffff00ff );
			if( pTexture )
			{
				CPoint p = CPoint(GetWndCtrl(WIDC_LISTBOX2)->rect.left+2,GetWndCtrl(WIDC_LISTBOX2)->rect.top+2);
				pTexture->Render(p2DRender,p,255);
				CRect rect = ((CWndTreeCtrl*)GetDlgItem(WIDC_TREECTRL1))->GetClientRect( TRUE ); 
				//p2DRender->RenderTexture( CPoint( rect.left+135, rect.top - 1 ), &m_pCouponShopTexture );
				p2DRender->TextOut( rect.left+150, rect.top + 115, prj.GetText(TID_MMI_FLYFFCOUPONSHOP_TEXT01), 0xffffffff );
				p2DRender->TextOut( rect.left+202, rect.top + 150, prj.GetText(TID_MMI_FLYFFCOUPONSHOP_TEXT03), 0xffffffff );  
			}
		}else if(pSel && pSel->m_lpParent)
		{
			if( m_vecCouponList.empty() )
			{
				CTexture * pTexture = CWndBase::m_textureMng.AddTexture( g_Neuz.m_pd3dDevice, MakePath(DIR_THEME, "WndFlyffCouponGuideImage.tga"), 0xffff00ff );
				if( pTexture )
				{
					CPoint p = CPoint(GetWndCtrl(WIDC_LISTBOX2)->rect.left+2,GetWndCtrl(WIDC_LISTBOX2)->rect.top+2);
					pTexture->Render(p2DRender,p,255);
					CRect rect = ((CWndTreeCtrl*)GetDlgItem(WIDC_TREECTRL1))->GetClientRect(  ); 
					//p2DRender->RenderTexture( CPoint( rect.left+135, rect.top - 1 ), &m_pCouponShopTexture );
					int nPosRelativeX = rect.left + rect.Width() / 2 - p2DRender->GetFont()->GetTextExtent(prj.GetText(TID_MMI_FLYFFCOUPONSHOP_TEXT04)).cx / 2;
					p2DRender->TextOut( nPosRelativeX, rect.top + 115, prj.GetText(TID_MMI_FLYFFCOUPONSHOP_TEXT04), 0xffffffff );
					p2DRender->TextOut( rect.left+202, rect.top + 150, prj.GetText(TID_MMI_FLYFFCOUPONSHOP_TEXT05), 0xffffffff );  
				}
			}
		}*/
}

bool CWndFlyCoupon::CanWear(DWORD dwType)
{
	int nJob = g_pPlayer->GetJob();
	switch( dwType )
	{
		case TYPE2_WEAPON_ONESWORD: // blade, slayer
			return (nJob == JOB_BLADE || nJob - 10 == JOB_BLADE || nJob - 18 == JOB_BLADE || nJob - 26 == JOB_BLADE);
		case TYPE2_WEAPON_TWOSWORD: // knight, templer
			return (nJob == JOB_KNIGHT || nJob - 10 == JOB_KNIGHT || nJob - 18 == JOB_KNIGHT || nJob - 26 == JOB_KNIGHT);
		case TYPE2_WEAPON_ONEAXE:   // blade, slayer
			return (nJob == JOB_BLADE || nJob - 10 == JOB_BLADE || nJob - 18 == JOB_BLADE || nJob - 26 == JOB_BLADE);
		case TYPE2_WEAPON_TWOAXE:   // knight, templer
			return (nJob == JOB_KNIGHT || nJob - 10 == JOB_KNIGHT || nJob - 18 == JOB_KNIGHT || nJob - 26 == JOB_KNIGHT);
		case TYPE2_WEAPON_KNUCKLE:  // billposter, forcemaster
			return (nJob == JOB_BILLPOSTER || nJob - 10 == JOB_BILLPOSTER || nJob - 18 == JOB_BILLPOSTER || nJob - 26 == JOB_BILLPOSTER);
		case TYPE2_WEAPON_STICK:    // ringmaster, seraph
			return (nJob == JOB_RINGMASTER || nJob - 10 == JOB_RINGMASTER || nJob - 18 == JOB_RINGMASTER || nJob - 26 == JOB_RINGMASTER);
		case TYPE2_WEAPON_BOW:		// ranger, crackshooter
			return (nJob == JOB_RANGER || nJob - 10 == JOB_RANGER || nJob - 18 == JOB_RANGER || nJob - 26 == JOB_RANGER);
		case TYPE2_WEAPON_STAFF:	// elementor, arcanist
			return (nJob == JOB_ELEMENTOR || nJob - 10 == JOB_ELEMENTOR || nJob - 18 == JOB_ELEMENTOR || nJob - 26 == JOB_ELEMENTOR);
		case TYPE2_WEAPON_YOYO:		// jester, harlequin
			return (nJob == JOB_JESTER || nJob - 10 == JOB_JESTER || nJob - 18 == JOB_JESTER || nJob - 26 == JOB_JESTER);
		case TYPE2_WEAPON_WAND:		// psykeeper, mentalist
			return (nJob == JOB_PSYCHIKEEPER|| nJob - 10 == JOB_PSYCHIKEEPER || nJob - 18 == JOB_PSYCHIKEEPER || nJob - 26 == JOB_PSYCHIKEEPER);
	}
	return true;
}

BOOL CWndFlyCoupon::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{
	switch(nID)
	{
		case WIDC_TREECTRL1:
		{
			CWndListBox* pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX2 );
			pWndListBox->ResetContent();
			pWndListBox->SetCurSel(-1);
			nIndex = 0;
			CWndButton* pWndButton = (CWndButton*)GetDlgItem(WIDC_BUTTON6);
			pWndButton->EnableWindow(TRUE);
			ReOrderCouponVector();
			//for( map<DWORD, CouponList>::iterator i = prj.m_aCouponList.begin(); i != prj.m_aCouponList.end(); i++ )
			for( unsigned i = 0; i < m_vecCouponList.size(); ++i )
			{
				//CouponList* pCouponList = (CouponList*)&i->second;	
				CouponList *pCouponList = &m_vecCouponList[i].second;
				if(!pCouponList)
					 continue;
				pWndListBox->AddString(" ");
			}
		}
		break;
		case WIDC_LISTBOX2: 
				{
					CWndListBox*	pWndListBox = (CWndListBox*)GetDlgItem( WIDC_LISTBOX2 );
	
					if(pWndListBox->GetCurSel() != -1)
					{
						CWndButton* pWndButton = (CWndButton*)GetDlgItem(WIDC_BUTTON6);
						pWndButton->EnableWindow(TRUE);
					}
				}
				break;
		case WIDC_BUTTON6:
			{
				CouponList * pCouponList = prj.GetCoupon(nIndex);
				if(!pCouponList)
					g_WndMng.PutString("Du hast kein Item ausgewählt!",0,0xFFFF0000);
				else
				{
					g_DPlay.SendExChangeCoupon(nIndex);
				}
			}
			break;
		case WIDC_BUTTON7:
			{
				Destroy();
			}
			break;
		case WIDC_BUTTON1: //sort by name
			{
				m_bUpperCase = !m_bUpperCase;
				SortByName();
			}
			break;
		case WIDC_BUTTON2: //sort by level
			{
				m_bUpperCase = !m_bUpperCase;
				SortByLevel();
			}
			break;
		case WIDC_BUTTON3://sort by coupon type
			{
				m_bUpperCase = !m_bUpperCase;
				SortByCoupon();
			}
			break;
		case WIDC_BUTTON4://sort by price
			{
				m_bUpperCase = !m_bUpperCase;
				SortByPrice();
			}
			break;
	}
	return TRUE;
}
BOOL CWndFlyCoupon::Initialize(CWndBase* pWndParent,DWORD dwWndId)
{
	return InitDialog( g_Neuz.GetSafeHwnd(), APP_FLYFFCOUPONTRADE );
}

bool SortByCouponUpper(const pair<DWORD,CouponList> a, const pair<DWORD,CouponList> b)
{
	return a.second.dwFlyffCoupon > b.second.dwFlyffCoupon;
}

bool SortByCouponLower(const pair<DWORD,CouponList> a, const pair<DWORD,CouponList> b)
{
	return a.second.dwFlyffCoupon > b.second.dwFlyffCoupon;
}

void CWndFlyCoupon::SortByCoupon()
{
	sort(m_vecCouponList.begin(),m_vecCouponList.end(),(m_bUpperCase ? SortByCouponUpper : SortByCouponLower));
}

bool SortByLevelUpper(const pair<DWORD,CouponList> a, const pair<DWORD,CouponList> b)
{
	ItemProp *pLeft = prj.GetItemProp(a.second.dwID);
	ItemProp *pRight = prj.GetItemProp(b.second.dwID);
	return pLeft->dwLimitLevel1 > pRight->dwLimitLevel1;
}

bool SortByLevelLower(const pair<DWORD,CouponList> a, const pair<DWORD,CouponList> b)
{
	ItemProp *pLeft = prj.GetItemProp(a.second.dwID);
	ItemProp *pRight = prj.GetItemProp(b.second.dwID);
	return pLeft->dwLimitLevel1 < pRight->dwLimitLevel1;
}

void CWndFlyCoupon::SortByLevel()
{
	sort(m_vecCouponList.begin(),m_vecCouponList.end(),(m_bUpperCase ? SortByLevelUpper : SortByLevelLower));
}

bool SortByNameUpper(const pair<DWORD,CouponList> a, const pair<DWORD,CouponList> b)
{
	std::string strLeft, strRight;
	strLeft = prj.GetItemProp(a.second.dwID)->szName;
	strRight = prj.GetItemProp(b.second.dwID)->szName;
	return strLeft > strRight;
}

bool SortByNameLower(const pair<DWORD,CouponList> a, const pair<DWORD,CouponList> b)
{
	std::string strLeft, strRight;
	strLeft = prj.GetItemProp(a.second.dwID)->szName;
	strRight = prj.GetItemProp(b.second.dwID)->szName;
	return strLeft < strRight;
}

void CWndFlyCoupon::SortByName()
{
	sort(m_vecCouponList.begin(),m_vecCouponList.end(),(m_bUpperCase ? SortByNameUpper : SortByNameLower));
}

bool SortByPriceUpper(const pair<DWORD,CouponList> a, const pair<DWORD,CouponList> b)
{
	return a.second.dwFlyffCouponcount > b.second.dwFlyffCouponcount;
}

bool SortByPriceLower(const pair<DWORD,CouponList> a, const pair<DWORD,CouponList> b)
{
	return a.second.dwFlyffCouponcount < b.second.dwFlyffCouponcount;
}

void CWndFlyCoupon::SortByPrice()
{
	sort(m_vecCouponList.begin(),m_vecCouponList.end(),(m_bUpperCase ? SortByPriceUpper : SortByPriceLower));
}
#endif