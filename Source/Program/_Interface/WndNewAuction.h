

class CWndConsigment : public CWndNeuz
{
public:
	LPTREEELEM lpTreeFILTER[MAX_STRING_TREE];
    CString sTitle[MAX_STRING_TREE];
	DWORD FilterType1[MAX_STRING_TREE];
	DWORD FilterType2[MAX_STRING_TREE];
	INT TreeID[MAX_STRING_TREE];
	vector<AUCTIONPROP>	m_mapItem;
	int						m_nSelected;
	int						m_nSortType;
	BOOL					m_bIsGreater;
	vector<AUCTIONPROP>	m_mapFilter;

	DWORD				m_dwPage;
	WORD				wLvMin;
	WORD				wLvMax;
	DWORD				dwKind;
	DWORD				dwJob;
	TCHAR				szSort[64];
	bool				bSearch;
	DWORD				dwTickUpdate;
	DWORD				dwTickAuction;
	int TreeMaxID;
public:
	DWORD dwTextureAlpha;
	CTexture* pTexFlyForFun;
	DWORD TextColor;
public:
	int m_nChoiceNum;
	FlyffPieceProp* pPiece;
	ItemProp* pPieceItem;
	ItemProp* pPieceCond;
public:
	CEditString m_strKeyword;
	CWndListBox* pWndListBox;
	CWndTreeCtrl* pWndTreeCtrl;
public:
	CWndConsigment();
	virtual ~CWndConsigment(); 
	
	BOOL ErroRecebido(DWORD LogID);

	virtual void OnDestroy();
	virtual BOOL Initialize( CWndBase* pWndParent = NULL,DWORD dwWndId = 0 ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	void RefreshItemList( vector<AUCTIONPROP> m_tmp );
	void RefreshFilter();
	void Sort();
	BOOL LoadPropFlyffPiece_Inc( void );
	void ReqSearch( WORD wLvMin, WORD wLvMax, DWORD dwSortType, DWORD dwSortJobType, LPTSTR szSort );
	virtual BOOL Process();

	
};

