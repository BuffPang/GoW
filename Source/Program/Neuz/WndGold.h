#ifndef __WND_GOLD___HEADER
#define __WND_GOLD___HEADER

#if __VER >= 19
#ifdef __CONSIGNMENT_OLD
#include "Consignment.h"
#endif // __CONSIGNMENT_OLD

#define POINT_TO_SCREEN(rect, p) CPoint point2 = p; ClientToScreen(&point2); CRect DrawRect = rect; ClientToScreen(&DrawRect);
#define PUT_TOOL_TIP(rect, p, itm) POINT_TO_SCREEN(rect,p) g_WndMng.PutToolTip_Item(itm, point2, &DrawRect);

class CWndConfirm: public CWndNeuz
{
public:
	CWndButton m_wndButton1;
	CWndButton m_wndButton2;
	
protected:
	CString m_strText;
	CWndText m_wndText;
public:
	virtual void OnInitialUpdate();
	virtual BOOL Initialize( CWndBase *pWndParent = NULL, DWORD dwStyle = 0 );
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult );

	void SetText(CString strText);
	void SetText(int nID);
};

#ifdef __WEAPON_MERGE
class CWndWeaponMergeCancel : public CWndNeuz
{
private:
	LPWNDCTRL m_CtrlWeapon;
	CWndStatic *m_pStCost;
	LPWNDCTRL m_CtrlGauge;
	CWndButton *m_pStart;
	CItemElem *m_pItemSource;
	CItemElem *m_pItemDest;
	CItemElem *m_pItemProt;
	
	CModelObject *m_pDestModel;

	CItemElem *m_pItemElem;

	CTexture m_TexGaugeProcess;
	LPDIRECT3DVERTEXBUFFER9 m_pVBProcess;

	char m_nStatus;
	int m_nCost;



	BOOL m_bRenderGauge;

	clock_t m_clkEnd;
public:
	CWndWeaponMergeCancel();
	virtual ~CWndWeaponMergeCancel();
	virtual void OnInitialUpdate(); //OK
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwWndId = 0); //OK
	virtual BOOL Process(); //PACKET
	virtual void OnDestroy();
	virtual void OnDraw(C2DRender *p2DRender);
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual BOOL OnDropIcon(LPSHORTCUT pShortcut, CPoint point = 0);
	virtual void OnMouseWndSurface(CPoint point);
	virtual BOOL OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase);
	virtual HRESULT RestoreDeviceObjects();
	virtual HRESULT DeleteDeviceObjects();
	virtual HRESULT InvalidateDeviceObjects();

	BOOL SetItem( CItemElem *pItem );
private:
	void CalcCancelCosts();
		void Clear(bool bProt = false);
};

class CWndWeaponMerge : public CWndNeuz
{
private:
	LPWNDCTRL m_CtrlWeaponDest;
	LPWNDCTRL m_CtrlWeaponSource;
	LPWNDCTRL m_CtrlProtScroll;
	LPWNDCTRL m_CtrlRenderWeapon;
	LPWNDCTRL m_CtrlOutputStats;
	CItemElem *m_pItemSource;
	CItemElem *m_pItemDest;
	CItemElem *m_pItemProt;
	CWndButton *pButtonStart;
	CModelObject *m_pDestModel;
	CEditString m_editSwordOption;
	//CWndConfirm *m_pWndConfirm;

	float m_fRotate;
	char m_nStatus;
	int m_nCount;
	int m_nDelay;
	float m_nEyeYPos;
	float m_fAddRot;
public:
	CWndWeaponMerge();
	virtual BOOL OnDropIcon(LPSHORTCUT pShortcut, CPoint point = 0);
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual void OnInitialUpdate();
	virtual BOOL Initialize(CWndBase *pWndParent = 0, DWORD dwWndId = 0);
	virtual void OnDraw(C2DRender *p2DRender);
	virtual void OnMouseWndSurface(CPoint point);
	virtual void OnRButtonUp(UINT nFlags, CPoint point);
	virtual BOOL OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase = NULL );
	virtual BOOL Process();

	virtual void OnDestroy();

	BOOL SetItem(CItemElem *pItem, short nSlot = -1);
private:
	int RegisterWeapon(CItemElem *pItem, CItemElem *pOther);
	bool CompareItemLevel(ItemProp *pPropSource, ItemProp *pPropDest);
	void Clear(bool bProt = false);
};
#endif // __WEAPON_MERGE

#ifdef __LOOKCHANGE
class CWndLookChange : public CWndNeuz
{
private:
	CItemElem *m_pItemSource;
	CItemElem *m_pItemDest;

	CRect *m_pRectDest;
	CRect *m_pRectSource;
	CRect *m_pRectResult;

	CWndButton *m_pStart;
public:
	CWndLookChange();
	virtual void OnDestroy();

	virtual void OnInitialUpdate();
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual BOOL OnDropIcon(LPSHORTCUT pShortcut, CPoint point = 0);
	virtual void OnMouseWndSurface(CPoint point);
	virtual void OnDraw(C2DRender *p2DRender);
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual void OnRButtonUp(UINT nFlags, CPoint point);

	BOOL SetItem(CItemElem *pItem);

private:
	int IsValidItem(CItemElem *pItem);
};
#endif //__LOOKCHANGE
#ifdef __ELLDINPOTION
class CWndElldinPotion : public CWndNeuz
{
private:
	CItemElem *m_pMat[2];
	CItemElem *m_pPotion;

	CRect *m_prectJarPicture;
	CRect *m_prectJarPictureSmall;
	CRect *m_prectInput[2];
	CWndStatic *m_pstcCurrentHP;
	CWndStatic *m_pstcEntireHP;
	CWndButton *m_pbtnStart;
	int m_nCurHP;
public:
	CWndElldinPotion();

	virtual void OnDestroy();
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnInitialUpdate();
	virtual BOOL OnDropIcon(LPSHORTCUT pShortcut, CPoint point = 0);
	virtual void OnMouseWndSurface(CPoint point);
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual void OnDraw(C2DRender *p2DRender);
	virtual void OnRButtonUp(UINT nFlags, CPoint point);

	bool SetItem(CItemElem *pItem, short nSlot = -1);
private:
	bool CalculateCurrentHP(); // lolxdfly

	void RenderNum(C2DRender *p2DRender, CItemElem *pItemElem, CPoint tl);
};

class CWndElldinPotionConfirm : public CWndConfirm
{
private:
	CItemElem *m_pScissor;

public:
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);

	void SetItem(CItemElem *pScissor);
};
#endif





//TODO
#ifdef __CONSIGNMENT_OLD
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
class CWndConsignmentRegister : public CWndNeuz
{
	//MEMBER DEFINITION
private:
	CWndListBox *m_pListRegistered;
	CWndStatic *m_pStcApprPrice;
	CWndStatic *m_pStcRegistered;
	char m_cResultCount;

	CConsignmentItem **m_ppRegisteredItems;

	bool m_bUpperCase;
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

	//SET-/GET
	void SetItem(CItemElem *pItem){ m_pItemSell = pItem; }

private:
	void OnChar(char cChar);
	void OnCount(int nCount);
	void Reset();
	void Set();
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
#endif //__CONSIGNMENT_OLD
#endif // __VER >= 19

#endif //__WND_GOLD___HEADER