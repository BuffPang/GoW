#include "stdafx.h"
#include "WndConsignment.h"
#include "resdata.h"
#include "defineText.h"
#include "dpclient.h"

extern CDPClient g_DPlay;

#if __VER >= 19
#ifdef __CONSIGNMENT
#include "defineItemType.h"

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

	((CWndEdit*)GetDlgItem(WIDC_EDIT1))->EnableWindow(FALSE);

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
				m_pBtnRegister->SetCheck(TRUE);
			}
			m_wndRegister.Update();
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
			m_wndMain.Update();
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
 *				CONSIGNMENT_CURRENCY
 *				WIDC_COMBOBOX1	=	Currency
 *	Class:		CWndConsignmentTrade
 *	Implementation by WurstbrotQT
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
	m_pEdSellCount->AddWndStyle(EBS_NUMBER);
	m_pEdSellPrice->AddWndStyle(EBS_NUMBER);
	m_pStcSellPrice->AddWndStyle(WSS_MONEY);
	if( ::GetLanguage() != LANG_FRE )
	{
		m_pEdSellCount->AddWndStyle(EBS_READONLY);
		m_pEdSellPrice->AddWndStyle(EBS_READONLY);
	}
#ifdef __CONSIGNMENT_CURRENCY
	m_pComboCurrency = (CWndComboBox*)GetDlgItem(WIDC_COMBOBOX1);
	m_pComboCurrency->AddString("Penya");
	m_pComboCurrency->SetItemData(0,'N');
	m_pComboCurrency->AddString("Perin");
	m_pComboCurrency->SetItemData(1,'P');
	m_pComboCurrency->AddString("Monster Chip");
	m_pComboCurrency->SetItemData(2,'C');
	m_pComboCurrency->SetCurSel(0);
	m_pComboCurrency->AddWndStyle(EBS_READONLY);
	m_chCurrency = 'N';
#endif
	Reset();
	MoveParentCenter();
}
BOOL CWndConsignmentTrade::Initialize(CWndBase *pWndParent, DWORD dwWndId)
{
	if( g_WndMng.m_pWndWorld && g_WndMng.m_pWndWorld->GetMouseMode() == 1 )
	{
		g_WndMng.m_pWndWorld->SetMouseMode( 0 );
	}
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(), APP_TRADE_TRADE,0,0,pWndParent);
}
BOOL CWndConsignmentTrade::OnChildNotify(UINT message,UINT nID,LRESULT *pLResult)
{
	if( ::GetLanguage() == LANG_FRE )
	{
		if( message == EN_CHANGE )
		{
			if( nID == WIDC_EDIT1 )
			{
				CString strCount = m_pEdSellCount->GetString();
				int nCount = 1;
				m_nItemCount = 0;
				if( strCount.GetLength() )
				{
					nCount = atoi(strCount);
					unsigned int nPrice;
					sscanf(m_strPrice,"%I64d",&nPrice);

					if( nPrice > 0 )
					{
						if( (unsigned)nCount > INT_MAX / nPrice )
							nCount = INT_MAX / nPrice;
					}
					if( nCount > m_pItemSell->m_nItemNum )
						nCount = m_pItemSell->m_nItemNum;
				}
				OnCount(nCount);
			}else if( nID == WIDC_EDIT2 )
			{
				CString strPrice = m_pEdSellPrice->GetString();
				m_strPrice = "0";
				if( strPrice.GetLength() )
				{
					for( int i = 0; i < strPrice.GetLength(); ++i )
						OnChar(strPrice[i]);
				}
				else 
					OnChar('0');
			}
		}
	}
#ifdef __CONSIGNMENT_CURRENCY
	if( message == WNM_SELCHANGE )
	{
		if( nID == WIDC_COMBOBOX1 )
		{
			m_chCurrency = (char)m_pComboCurrency->GetSelectedItemData();
			Reset();
		}
	}
#endif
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
#ifdef __CONSIGNMENT_CURRENCY
			DWORD dwMax = 9999;
			if( m_chCurrency == 'N' )
				dwMax = INT_MAX;
			int nPrice = dwMax / m_nItemCount;
#else
			int nPrice = 2000000000 / m_nItemCount;
#endif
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
#ifdef __CONSIGNMENT_TAXES
#ifdef __VIP
					if( g_pPlayer->IsVIP() )
						Register();
					else
#endif
					{
						__int64 nPrice;
						sscanf(m_strPrice,"%I64d",&nPrice);
						if( nPrice != 0 )
						{
							__int64 nTaxes = nPrice * (1.0f - m_fTaxRate);
							CString strMessage;
							DWORD dwCurrency = II_GOLD_SEED1;
#ifdef __CONSIGNMENT_CURRENCY
							if( m_chCurrency == 'C' )
								dwCurrency = II_CHIP_FARM;
							else if( m_chCurrency == 'P' )
								dwCurrency = II_SYS_SYS_SCR_PERIN;
#endif
							ItemProp *pPropCurrency = prj.GetItemProp(dwCurrency);
							strMessage.Format(prj.GetText(TID_MMI_TRADESYSTEM_ITEMREGIST01),m_pItemSell->GetName(),(int)nTaxes,pPropCurrency->szName);
							CWndConfirm *pWndConfirm = new CWndConfirm();
							pWndConfirm->SetText(strMessage);
							pWndConfirm->Initialize(this);
						}
					}
#else
					__int64 nPrice;
					sscanf(m_strPrice,"%I64d",&nPrice);
#ifdef __CONSIGNMENT_CURRENCY
					DWORD dwMax = 9999;
					if( m_chCurrency == 'N' )
						dwMax = INT_MAX;
					if( nPrice * m_nItemCount <= dwMax && nPrice > 0 )
					{
						g_DPlay.SendConsignmentAddItem(m_pItemSell->m_dwObjId,(UINT)nPrice,m_nItemCount,m_chCurrency);
					}
#else
					if( nPrice * m_nItemCount <= INT_MAX && nPrice > 0 )
					{
						g_DPlay.SendConsignmentAddItem(m_pItemSell->m_dwObjId,nPrice,m_nItemCount);
					}
#endif // __CONSIGNMENT_CURRENCY
#endif // __CONSIGNMENT_TAXES
				}
			}
#ifndef __CONSIGNMENT_TAXES
			Destroy();
#endif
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

BOOL CWndConsignmentTrade::OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase)
{
	if( pWndBase && pWndBase->GetWndId() == APP_MESSAGEBOX )
	{
		if( nID == IDYES )
			Register();
		else if( nID == IDNO )
			Destroy();
	}
	return CWndNeuz::OnCommand(nID,dwMessage,pWndBase);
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
			__int64 nPrice;
			sscanf(strTemp,"%I64d",&nPrice);
#ifdef __CONSIGNMENT_CURRENCY
			DWORD dwMax = 9999;
			if( m_chCurrency == 'N' )
				dwMax = INT_MAX;
			if( nPrice * m_nItemCount <= dwMax )
#else
			if( nPrice * m_nItemCount <= INT_MAX )
#endif
			{
				m_strPrice = strTemp;
			}
		}
	}
	Set();
}
void CWndConsignmentTrade::OnCount(int nCount)
{
	__int64 nPrice;
	sscanf(m_strPrice,"%I64d",&nPrice);
#ifdef __CONSIGNMENT_CURRENCY
	DWORD dwMax = 9999;
	if( m_chCurrency == 'N' )
		dwMax = INT_MAX;
	if( nPrice * (m_nItemCount + nCount) <= dwMax && m_nItemCount + nCount <= m_pItemSell->m_nItemNum )
#else
	if( nPrice * (m_nItemCount + nCount) <= INT_MAX && m_nItemCount + nCount <= m_pItemSell->m_nItemNum )
#endif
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
	__int64 nPrice;
	sscanf(m_strPrice,"%I64d",&nPrice);
	if( m_nItemCount <= 1 )
	{
		m_nItemCount = 1;
		m_pBtnCountDown->EnableWindow(FALSE);
	}
#ifdef __CONSIGNMENT_CURRENCY
	DWORD dwMax = 9999;
	if( m_chCurrency == 'N' )
		dwMax = INT_MAX;
	if( m_nItemCount == m_pItemSell->m_nItemNum || (m_nItemCount + 1) * nPrice > dwMax )
#else
	if( m_nItemCount == m_pItemSell->m_nItemNum || (m_nItemCount + 1) * nPrice > INT_MAX )
#endif
		m_pBtnCountUp->EnableWindow(FALSE);
	strTmp.Format("%d",m_nItemCount);
	m_pEdSellPrice->SetString(m_strPrice);
	m_pEdSellCount->SetString(strTmp);
	nPrice *= m_nItemCount;
	strTmp.Format("%d",nPrice);
	m_pStcSellPrice->SetTitle(strTmp);
}

#ifdef __CONSIGNMENT_TAXES
void CWndConsignmentTrade::Register()
{
	if( m_pItemSell )
	{
		__int64 nPrice;
		sscanf(m_strPrice,"%I64d",&nPrice);
#ifdef __CONSIGNMENT_CURRENCY
		DWORD dwMax = 9999;
		if( m_chCurrency == 'N' )
			dwMax = INT_MAX;
		if( nPrice * m_nItemCount <= dwMax && nPrice > 0 )
		{
			g_DPlay.SendConsignmentAddItem(m_pItemSell->m_dwObjId,(UINT)nPrice,m_nItemCount,m_chCurrency);
		}
#else
		if( nPrice * m_nItemCount <= INT_MAX && nPrice > 0 )
		{
			g_DPlay.SendConsignmentAddItem(m_pItemSell->m_dwObjId,nPrice,m_nItemCount);
		}
#endif // __CONSIGNMENT_CURRENCY
	}
	Destroy();
}
#endif // __CONSIGNMENT_TAXES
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
	m_pWndTrade = NULL;
}
CWndConsignmentRegister::~CWndConsignmentRegister()
{
	SAFE_DELETE(m_pWndTrade);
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
#ifdef __CONSIGNMENT_TAXES
	ar >> m_fTaxRate;
#endif
	ar >> cCount;
	SetResultCount(cCount);
	m_ppRegisteredItems = new CConsignmentItem*[cCount];
	for( char c = 0; c < cCount; ++c )
	{
		CConsignmentItem *p = new CConsignmentItem;
		p->Serialize(ar);
#ifdef __CONSIGNMENT_CURRENCY
		if( p->GetCurrency() == 'N' )
#endif
#ifdef __CONSIGNMENT_TAXES
		{
			DWORD dwPenya = p->GetPrice() * p->GetCount();
#ifdef __VIP
			if( !g_pPlayer->IsVIP() )
#endif
				dwPenya *= m_fTaxRate;
			nApprPrice += dwPenya;
		}
#else
		nApprPrice += p->GetPrice() * p->GetCount();
#endif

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
#ifdef __MERCHANT_AGREEMENT
	if( g_pPlayer->HasBuffByIk3(IK3_TRADEREGISTERITEM) )
		strBuf.Format(prj.GetText(TID_MMI_TRADESYSTEM_ADMITITEMNUMBER),cCount,MAX_SALES_MA);
	else
#elif defined __VIP
	if( g_pPlayer->IsVIP() )
		strBuf.Format(prj.GetText(TID_MMI_TRADESYSTEM_ADMITITEMNUMBER),cCount,MAX_SALES_VIP);
	else
#endif
	strBuf.Format(prj.GetText(TID_MMI_TRADESYSTEM_ADMITITEMNUMBER),cCount,MAX_SALES);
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
		DWORD dwText = TID_MMI_TRADESYSTEM_SELLTEXT02;
		int nMax = MAX_SALES;
#ifdef __MERCHANT_AGREEMENT
		if( g_pPlayer->HasBuffByIk3( IK3_TRADEREGISTERITEM ) )
		{
			nMax = MAX_SALES_MA;
			dwText = TID_MMI_TRADESYSTEM_SELLTEXT03;
		}
#elif defined __VIP
		if( g_pPlayer->IsVIP() )
		{
			nMax = MAX_SALES_VIP;
			dwText = TID_MMI_TRADESYSTEM_SELLTEXT02;
		}
#endif
		if( m_cResultCount >= nMax )
		{
			g_WndMng.OpenMessageBox(prj.GetText(dwText));
			return FALSE;
		}
		SAFE_DELETE(m_pWndTrade);
		m_pWndTrade = new CWndConsignmentTrade;
		m_pWndTrade->SetItem(pItem);
#ifdef __CONSIGNMENT_TAXES
		m_pWndTrade->SetTaxes(m_fTaxRate);
#endif
		m_pWndTrade->Initialize(this);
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
#ifdef __CONSIGNMENT_CURRENCY
void CWndConsignmentRegister::OnSetFocus(CWndBase *pOldWnd)
{
	if( m_pWndTrade )
	{
		//if( m_pWndTrade == pOldWnd )
		{
			m_pWndTrade->SetFocus();
		}
	}
}
#endif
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
			nLeft = m_ppRegisteredItems[i]->GetEndTime().GetTime();
			nRight = m_ppRegisteredItems[j]->GetEndTime().GetTime();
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
CWndConsignmentMain::~CWndConsignmentMain()
{
	SAFE_DELETE_ARRAY(bClicked);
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
	m_pComboSensitivity->AddWndStyle(EBS_READONLY);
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
	if( message == WNM_DBLCLK )
	{
		if( nID == WIDC_LISTBOX1 )
		{
			nID = WIDC_BUTTON5;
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
#ifdef __CONSIGNMENT_CURRENCY
			bool bLackMoney = false;
			if( pItem->GetCurrency() == 'N' )
			{
				bLackMoney = ((UINT)g_pPlayer->GetGold() < (UINT)(pItem->GetPrice() * pItem->GetCount()));
			}
			else
			{
				DWORD dwItemId = (pItem->GetCurrency() == 'P' ? II_SYS_SYS_SCR_PERIN : II_CHIP_FARM);
				bLackMoney = ((UINT)g_pPlayer->m_Inventory.GetAtItemNum(dwItemId) < (UINT)(pItem->GetPrice() * pItem->GetCount()));
			}
			if( bLackMoney )
#else
			if( (UINT)g_pPlayer->GetGold() < (UINT)(pItem->GetPrice() * pItem->GetCount()) )
#endif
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
		ZeroMemory(bClicked,sizeof(bool) * nMaxPages);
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


//#ifdef __IK_FILTER_FU_JON
/*	LPTREEELEM pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTWEAPON01), IK1_WEAPON, TRUE, FALSE,dwColor,dwSelectColorV19);

	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST08), IK3_SWD, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST09), IK3_THSWD, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST10), IK3_AXE, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST11), IK3_THAXE, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST12), IK3_KNUCKLEHAMMER, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST13), IK3_CHEERSTICK, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST14), IK3_BOW, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST15), IK3_STAFF, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST16), IK3_YOBO, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST17), IK3_WAND, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST18), IK3_SHIELD, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST19), IK3_SHIELD, TRUE, FALSE,dwColor,dwSelectColorV19);
	//m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST20), IK3_NONE, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTAOMOR02), IK1_ARMOR, TRUE, FALSE,dwColor,dwSelectColorV19);

	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST21), IK3_HELMET, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST22), IK3_SUIT, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST23), IK3_GAUNTLET, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST24), IK3_BOOTS, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST25), IK3_SHIELD, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTACCESSORY03), IK1_GENERAL, TRUE, FALSE,dwColor,dwSelectColorV19);

	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST26), IK3_RING, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST27), IK3_EARRING, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST28), IK3_NECKLACE, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTMATERIAL04), TYPE1_MATERIAL, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTMATERIAL04), TYPE2_ACCESSORY_NECKLACE, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTCONSUME05), IK1_GENERAL, TRUE, FALSE,dwColor,dwSelectColorV19);

	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST30), IK3_COOKING, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST31), IK3_SCROLL, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST32), IK3_BCHARM, TRUE, FALSE,dwColor,dwSelectColorV19);
	//m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST33), NULL_ID, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTCOSTUME07), IK1_ARMOR, TRUE, FALSE,dwColor,dwSelectColorV19);
	
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST35), IK3_MASK, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST36), IK3_CLOAK, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST37), IK3_HAT, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST38), IK3_CLOTH, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST39), IK3_GLOVE, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST40), IK3_SHOES, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST41), IK1_GENERAL, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST42), IK3_PET, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST43), IK3_PET, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST44), IK3_PET, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST45), IK3_PET, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTALLEXCEPTION06), TYPE1_ALLEXCEPTION, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST34), TYPE2_CONSUME_POSTER, TRUE, FALSE,dwColor,dwSelectColorV19);*/
//#else
	// TODO Filter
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
	//m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST20), TYPE2_NONE, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTAOMOR02), TYPE1_ARMOR, TRUE, FALSE,dwColor,dwSelectColorV19);

	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST21), TYPE2_ARMOR_HELMET, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST22), TYPE2_ARMOR_SUIT, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST23), TYPE2_ARMOR_GUNTLET, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST24), TYPE2_ARMOR_BOOTS, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST25), TYPE2_ARMOR_SHIELD, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTACCESSORY03), TYPE1_ACCESSORY, TRUE, FALSE,dwColor,dwSelectColorV19);

	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST26), TYPE2_ACCESSORY_RING, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST27), TYPE2_ACCESSORY_EARRING, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST28), TYPE2_ACCESSORY_NECKLACE, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTMATERIAL04), TYPE1_MATERIAL, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTMATERIAL04), TYPE2_MATERIAL_EXCEPTION, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTCONSUME05), TYPE1_CONSUME, TRUE, FALSE,dwColor,dwSelectColorV19);

	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST30), TYPE2_CONSUME_POTION, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST31), TYPE2_CONSUME_SCROLL, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST32), TYPE2_CONSUME_POSTER, TRUE, FALSE,dwColor,dwSelectColorV19);
	//m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST33), TYPE2_NONE, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTCOSTUME07), TYPE1_COSTUME, TRUE, FALSE,dwColor,dwSelectColorV19);
	
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST35), TYPE2_COSTUME_MASK, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST36), TYPE2_COSTUME_CLOAK, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST37), TYPE2_COSTUME_HAT, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST38), TYPE2_COSTUME_CLOTH, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST39), TYPE2_COSTUME_GLOVE, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST40), TYPE2_COSTUME_SHOES, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST41), TYPE1_PET, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST42), TYPE2_PET_PICKUP, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST43), TYPE2_PET_EGG, TRUE, FALSE,dwColor,dwSelectColorV19);
	//m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST44), TYPE2_PET_REAR, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST45), TYPE2_PET_BUFF, TRUE, FALSE,dwColor,dwSelectColorV19);

	pParent = m_pTreeKind->InsertItem(pTop,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLISTALLEXCEPTION06), TYPE1_ALLEXCEPTION, TRUE, FALSE,dwColor,dwSelectColorV19);
	m_pTreeKind->InsertItem(pParent,prj.GetText(TID_MMI_TRADESYSTEM_ITEMLIST34), TYPE2_ALLEXCEPTION_ALLEXCEPTION, TRUE, FALSE,dwColor,dwSelectColorV19);
//#endif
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
	m_bPayAll = false;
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
				m_bPayAll = true;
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
			m_bPayAll = false;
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
			if( nSel >= 0 && nSel < m_nTotalCount && !m_bPayAll )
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
#ifdef __CONSIGNMENT_TAXES
	ar >> m_fTaxRate;
#endif
	ar >> ucCount;
	m_nTotalCount = (int)ucCount;
	m_ppConsItems = new CConsignmentItem*[ucCount];
	for( u_char c = 0; c < ucCount; ++c )
	{
		CConsignmentItem *p = new CConsignmentItem;
		p->Serialize(ar);
#ifdef __CONSIGNMENT_CURRENCY
		if( p->GetCurrency() == 'N' )
#endif
#ifdef __CONSIGNMENT_TAXES
		{
			DWORD dwPenya = p->GetPrice() * p->GetCount();
#ifdef __VIP
			if( !g_pPlayer->IsVIP() )
#endif
				dwPenya *= m_fTaxRate;
			nEntireAmount += dwPenya;
		}
#else
		nEntireAmount += (UINT)(p->GetPrice() * p->GetCount());
#endif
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

#endif //__CONSIGNMENT
#endif //__VER >= 19