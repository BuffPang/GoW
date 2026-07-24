#ifndef __WND_CONSIGNMENT__H
#define __WND_CONSIGNMENT__H
#if __VER >= 19
#pragma once
#include "WndNeuz.h"
#include "Consignment.h"
#include "WndGold.h"
#ifdef __CONSIGNMENT

class CWndConsignmentMain : public CWndNeuz
{
private:
	CWndButton *m_pChkNormal, *m_pChkUnique, *m_pChkUlti, *m_pChkBaruna;
	CWndButton *m_pBtnPages[10];
	CWndTreeCtrl* m_pTreeKind;
	CWndListBox* m_pListResult;
	CWndEdit *m_pEdMinLv, *m_pEdMaxLv, *m_pEdMinUp, *m_pEdMaxUp, *m_pEdSrchStr;
	CWndStatic *m_pStcResultSize;
	CWndComboBox *m_pComboSensitivity;
	ConsignmentSearch m_consSearch;

	int m_nCurPage, m_nSizeResultSet;
	bool m_bUpperCase;
	bool *bClicked;

public:
	CWndConsignmentMain();
	virtual ~CWndConsignmentMain();
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnInitialUpdate();
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual BOOL OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase);

	static ConsignmentPage *GetPage(){ static ConsignmentPage pg; return &pg; }

	void UpdatePage(int nSizeResultSet);
	void LoadTreeCtrl();

	void Update();
private:
	void SortByName();
	void SortByLevel();
	void SortByPrice();
	void SortByPricePerItem();
	void SortByVendor();
	void Swap(int nLeft, int nRight);
	void UpdateButtons();
	void ResetSearch();
	void OnTextChanged(UINT nID);
};
#ifdef __CONSIGNMENT_CURRENCY
class CWndConsignmentTrade;
#endif
class CWndConsignmentRegister : public CWndNeuz
{
	//MEMBER DEFINITION
private:
	CWndListBox *m_pListRegistered;
	CWndStatic *m_pStcApprPrice;
	CWndStatic *m_pStcRegistered;
#ifdef __CONSIGNMENT_CURRENCY
	CWndConsignmentTrade *m_pWndTrade;
#endif
	char m_cResultCount;

	CConsignmentItem **m_ppRegisteredItems;

	bool m_bUpperCase;
#ifdef __CONSIGNMENT_TAXES
	float m_fTaxRate;
#endif
	//END MEMBER
	//METHODS DEFINITION
public:
	CWndConsignmentRegister();
	virtual ~CWndConsignmentRegister();

	virtual void OnInitialUpdate();
	virtual BOOL Initialize(CWndBase *pWndParent = 0, DWORD dwWndId = 0);

	void Reset();
	void Register(CAr &ar);
	CConsignmentItem* GetRegistered(char cIndex){ if( cIndex >= m_cResultCount || cIndex < 0 ) return NULL; return m_ppRegisteredItems[cIndex]; }
	void Update();

	char GetTotalCount();

	//HANDLER
	virtual BOOL OnChildNotify(UINT message,UINT nID, LRESULT *pLResult);
	virtual BOOL OnDropIcon(LPSHORTCUT pShortcut, CPoint point = 0);
	virtual BOOL OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase);
#ifdef __CONSIGNMENT_CURRENCY
	virtual void OnSetFocus(CWndBase *pOldWnd);
#endif
private:
	//SORT
	void Swap(int nLeft, int nRight);
	void SortByName();
	void SortByLevel();
	void SortByPrice();
	void SortByPricePerItem();
	void SortByEndTime();
	void SetApprPrice(__int64 nPrice);
	void SetResultCount(char cCount);
	//END METHODS
};
class CWndConsignmentMassage : public CWndNeuz
{
private:
	CConsignmentItem **m_ppConsItems;
	CWndStatic *m_pEntireAmount;
	CWndListBox *m_pListItems;

	bool m_bUpperCase;
	int m_nTotalCount;
	bool m_bPayAll;
#ifdef __CONSIGNMENT_TAXES
	float m_fTaxRate;
#endif

public:
	CWndConsignmentMassage();
	virtual ~CWndConsignmentMassage();

	virtual void OnInitialUpdate();
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual BOOL OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase = NULL);

	void Serialize(CAr &ar);
	void Update();

	int GetTotalCount();
	CConsignmentItem *GetItem(int index);

private:
	void Swap( int nLeft, int nRight );
	void SortByName();
	void SortByPrice();
	void SortByDate();
};
class CWndConsignmentTrade : public CWndNeuz
{
	//MEMBER DEFINITIONS
private:
	CItemElem *m_pItemSell;
	CWndEdit *m_pEdSellCount, *m_pEdSellPrice;
	CWndStatic *m_pStcSellPrice;
	CWndButton *m_pBtnCountDown, *m_pBtnCountUp;
#ifdef __CONSIGNMENT_CURRENCY
	CWndComboBox *m_pComboCurrency;
	char m_chCurrency;
#endif
#ifdef __CONSIGNMENT_TAXES
	float m_fTaxRate;
#endif
	CString m_strPrice;
	short m_nItemCount;
	//END MEMBER
	//METHODS DEFINITION
public:
	//virtual
	CWndConsignmentTrade();

	void OnInitialUpdate();
	BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwWndId = 0);

	//HANDLER
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
#ifdef __CONSIGNMENT_TAXES
	virtual BOOL OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndParent);
#endif

	//SET-/GET
	void SetItem(CItemElem *pItem){ m_pItemSell = pItem; }
#ifdef __CONSIGNMENT_TAXES
	void SetTaxes(float fTaxRate){ m_fTaxRate = fTaxRate; }
#endif

private:
	void OnChar(char cChar);
	void OnCount(int nCount);
	void Reset();
	void Set();

#ifdef __CONSIGNMENT_TAXES
	void Register();
#endif
	//END METHODS
};
class CWndConsignmentBG : public CWndNeuz
{
private:
	CWndButton *m_pBtnMain;
	CWndButton *m_pBtnRegister;
	CWndButton *m_pBtnMassage;

	CWndTabCtrl m_wndTabCtrl;
	CWndConsignmentRegister m_wndRegister;
	CWndConsignmentMassage m_wndMassage;
	CWndConsignmentMain m_wndMain;

	CRect m_rectRender;
public:
	CWndConsignmentBG();
	virtual ~CWndConsignmentBG();
	virtual void OnInitialUpdate();
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);

	CWndConsignmentRegister *GetWndRegister(){ return &m_wndRegister; }
	CWndConsignmentMassage *GetWndMassage(){ return &m_wndMassage; }
	CWndConsignmentMain *GetWndMain(){ return &m_wndMain; }

private:
	void InitWindow(UINT nID = -1);
};
#endif //__CONSIGNMENT
#endif // __VER >= 19
#endif // __WND_CONSIGNMENT__H