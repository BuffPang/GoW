#ifndef __WNDAUCTIONHOUSE__H
#define __WNDAUCTIONHOUSE__H
#pragma once

#if __VER >= 13 

struct AUCTIONPROP
{
	DWORD dwId;
	CItemElem *pItem;
	int nPrice;
	int nPricePerin;
	int nPriceCash;
	CTime nEnd;
	u_long idPlayer;
	u_long idOffer;
	BOOL bDirectBuy;
	BOOL bBuyable;
	BOOL bExtend;
	char szdescription[128];
#ifdef __CLIENT
	BOOL bFollow;
	char szPlayer[MAX_NAME];
#endif // __CLIENT
};

class CWndSellAuctionConfirm : public CWndNeuz 
{	
public: 
	CWndSellAuctionConfirm(); 
	virtual ~CWndSellAuctionConfirm(); 

	float fTax;
	int nTaxPenya;
	int nTaxPerin;
	CWndMenu			m_wndMenuPlace;
	
	virtual void OnDestroy();
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
}; 

class CWndAuctionSub1 : public CWndNeuz 
{
private:

	int						m_nSortType;
	BOOL					m_bIsGreater;
	int						m_nSelected;
	BYTE m_nItem;
	CItemElem*				m_pItem;
public: 

	vector<AUCTIONPROP>	m_mapItem;
	vector<AUCTIONPROP>	m_mapFilter;


	CWndAuctionSub1(); 
	virtual ~CWndAuctionSub1(); 
	
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
	virtual BOOL OnMouseWheel( UINT nFlags, short zDelta, CPoint pt );
	virtual BOOL OnEraseBkgnd(C2DRender* p2DRender);

	void ReqSearch( WORD wLvMin, WORD wLvMax, DWORD dwSortType, DWORD dwSortJobType, LPTSTR szSort );	
	void RefreshItemList( vector<AUCTIONPROP> m_tmp );
	void Sort();
	void RefreshFilter();
	DWORD GetSortData();
	DWORD GetSortJob();
	
}; 

class CWndAuctionSub2 : public CWndNeuz 
{
private:

	int						m_nSortType;
	BOOL					m_bIsGreater;
	int						m_nSelected;
	CItemElem*				m_pItem;
	CRect					m_Rect;
	float					m_fRot;

protected:
		CModelObject*			m_pModel;
public: 

	vector<AUCTIONPROP>	m_mapItem;

	CWndConfirmSell* m_pWndConfirmSell;

	CWndAuctionSub2(); 
	virtual ~CWndAuctionSub2(); 
	

	virtual HRESULT InvalidateDeviceObjects();
	virtual HRESULT DeleteDeviceObjects();
	virtual HRESULT RestoreDeviceObjects();

	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
	virtual void OnRButtonUp( UINT nFlags, CPoint point );
	virtual BOOL OnMouseWheel( UINT nFlags, short zDelta, CPoint pt );
	virtual	BOOL OnDropIcon( LPSHORTCUT pShortcut, CPoint point );
	virtual void OnDestroy();

	void ReqSearch( WORD wLvMin, WORD wLvMax, DWORD dwSortType, DWORD dwSortJobType, LPTSTR szSort );
	void RefreshItemList( vector<AUCTIONPROP> m_tmp );
	void Sort();
	void UpdateModel( DWORD dwId );	
	void SendCreateAuction();
	
}; 

class CWndAuctionSub3 : public CWndNeuz 
{
private:

	int						m_nSortType;
	BOOL					m_bIsGreater;
	int						m_nSelected;
public: 

	vector<AUCTIONPROP>	m_mapItem;
	vector<AUCTIONPROP>	m_mapFilter;
	vector<DWORD>		m_mapFollowList;
	
	CWndAuctionSub3(); 
	virtual ~CWndAuctionSub3(); 
	
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
	virtual BOOL OnMouseWheel( UINT nFlags, short zDelta, CPoint pt );

	void ReqSearch( WORD wLvMin, WORD wLvMax, DWORD dwSortType, DWORD dwSortJobType, LPTSTR szSort );
	void RefreshItemList( vector<AUCTIONPROP> m_tmp );
	void Sort();
	void RefreshFilter();
	DWORD GetSortData();
	DWORD GetSortJob();
	
}; 


class CWndAuctionTotal : public CWndNeuz 
{ 
public: 
	CWndAuctionTotal(); 
	virtual ~CWndAuctionTotal(); 


	CWndAuctionSub1		m_Auction_1;
	CWndAuctionSub2		m_Auction_2;
	CWndAuctionSub3		m_Auction_3;
	DWORD				dwTickUpdate;
	DWORD				dwTickAuction;
	DWORD				m_dwPage;
	WORD				wLvMin;
	WORD				wLvMax;
	DWORD				dwKind;
	DWORD				dwJob;
	TCHAR				szSort[64];
	CWndSellAuctionConfirm* m_pWndConfirmSell;

	bool				bSearch;
	DWORD				dwCount;
	vector<AUCTIONPROP>	m_mapItem;

	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual void OnLButtonUp( UINT nFlags, CPoint point ); 
	virtual void OnLButtonDown( UINT nFlags, CPoint point ); 
	virtual void OnDestroy( void );
	virtual BOOL Process();

	void	RefreshItemList( );
}; 

#endif 
#endif