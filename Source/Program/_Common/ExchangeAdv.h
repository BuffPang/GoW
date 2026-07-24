#ifndef __EXCHANGEADV_H__
#define __EXCHANGEADV_H__

#define MAX_EXCHANGE_ITEMS 100
struct EXCHANGE_ITEM
{
	DWORD	m_dwItemId;
	int		m_nPrice;
	DWORD	m_dwItemNeed;
	TCHAR	m_szNpcKeyName[32];
	short	m_nItemNum;
	// wurstbrotqt
	DWORD	m_dwKey;
#ifdef __CLIENT
	CRect	m_Rect[2];
	int		m_nListIndex;
#endif

	//EXCHANGE_ITEM( DWORD dwItemId, int nPrice, DWORD dwItemNeed, const char* szNpcKeyName, short nItemNum );
	EXCHANGE_ITEM( DWORD dwItemId, int nPrice, DWORD dwItemNeed, const char* szNpcKeyName, short nItemNum, DWORD dwKey );
};

typedef map< DWORD, EXCHANGE_ITEM*> MAP_EXCHANGE_ITEM;
class CExchangeMng
{
private:
	// current exchange index.
	DWORD m_dwExchangeIndex;
public:
	CExchangeMng(); // konstruktor
	~CExchangeMng(); // destruktor

	// get the static pointer from class CExchangeMng.
	static CExchangeMng* Get() { static CExchangeMng s; return &s; }
	BOOL LoadScript();
	// functions
	// wurstbrotqt
	BOOL InsertItem( DWORD dwKey, DWORD dwItemId, int nPrice, DWORD dwItemNeed, TCHAR *syNpcKeyName, short nItemNum );
	BOOL DeleteItem( DWORD dwKey );
	EXCHANGE_ITEM* FindExchangeItem( DWORD dwKey, const char *szNpcKeyName );
	//BOOL InsertItem( DWORD dwItemId, int nPrice, DWORD dwItemNeed, TCHAR* szNpcKeyName, short nItemNum );
	//BOOL DeleteItem( DWORD dwItemId );
	//EXCHANGE_ITEM* FindExchangeItem( DWORD dwItemId, const char* szNpcKeyName );
#ifdef __WORLDSERVER
	//Exchange Main Function.
	// wurstbrotqt
	BOOL DoExchange( CUser * pUser, DWORD dwKey );
	//BOOL DoExchange( CUser* pUser, DWORD dwItemId );
#endif
	// return all npc items
	vector<	EXCHANGE_ITEM* > GetAllNpcItemsByKey( const char* szNpcKeyName );
	// map that saving the Items from Resource.
	MAP_EXCHANGE_ITEM m_mapExchangeItems;

};

#ifdef __CLIENT
class CWndExchangeAdv: public CWndNeuz 
{
private:
	TCHAR					m_szNpcKey[32];
	CWndListBox*			m_pListBox;
	int						m_nSelected;
	int						m_nListedItems;
	CWndScrollBar			m_WndScrollBar;
	BOOL					m_bFirstTime;
	vector<	EXCHANGE_ITEM* > m_vecNPCItems;
public:
	CWndExchangeAdv( const char* szNpcKey ); 
	virtual ~CWndExchangeAdv(); 

	// tab Ctrl

	virtual	void OnInitialUpdate(); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual BOOL OnMouseWheel( UINT nFlags, short zDelta, CPoint pt );	
	virtual void OnLButtonDblClk( UINT nFlags, CPoint point );
	virtual BOOL OnDropIcon( LPSHORTCUT pShortcut, CPoint point = 0 );
	virtual void OnLButtonDown( UINT nFlags, CPoint point );
	virtual void OnLButtonUp( UINT nFlags, CPoint point );


	void PutInfos( C2DRender* p2D, EXCHANGE_ITEM* pExchangeItem, ItemProp* pItemProp, int x, int y );
	void RenderIcon( C2DRender* p2D, CString strPath, int x, int y );
	EXCHANGE_ITEM* GetExchangeItemByListIndex( int nIndex );
};

class CWndExchangeAdvConfirm: public CWndNeuz 
{
private:
	EXCHANGE_ITEM* m_pExchangeItem;
public:
	CWndExchangeAdvConfirm( EXCHANGE_ITEM* pItem ); 
	virtual ~CWndExchangeAdvConfirm(); 

	virtual	void OnInitialUpdate(); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
};
#endif
#endif