// Baruna Spirit Level, Exp, Pic.

#ifdef __CRAFTING_NEW
class CWndCrafting : public CWndNeuz
{
public:
	CPoint m_Pointer;
	LPWNDCTRL lpWndCtrl[3];
	CWndStatic* m_pCraftingMaterialBox[3];
	CItemElem*	m_pCraftingMaterial[3];
	CTexture* m_pTexture[3];
	ItemProp* m_pItemProp[3];
	int		nNum[3];

    float m_nSmeltWidth;
	LPDIRECT3DVERTEXBUFFER9 m_pVBSmeltGauge;
	CTexture m_texGauEmptyNormal;
	BOOL m_bVBSmeltGauge;
	BOOL m_bStart;
	DWORD m_dwStartTime;
	DWORD m_dwEndTime;

	int m_nDelay;
	float m_fGaugeRate;


	CWndCrafting(); 
	virtual ~CWndCrafting();
	virtual void OnDestroy();
	virtual BOOL OnDropIcon( LPSHORTCUT pShortcut, CPoint point );
	virtual void OnDraw(C2DRender* p2DRender);
	virtual	void OnInitialUpdate();
	virtual BOOL Initialize(CWndBase* pWndParent = NULL,DWORD dwWndId = 0);
	// message
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase = NULL );
	virtual void OnSize( UINT nType, int cx, int cy );
	virtual void OnLButtonUp( UINT nFlags, CPoint point );
	virtual void OnLButtonDown( UINT nFlags, CPoint point );
	virtual void OnRButtonUp( UINT nFlags, CPoint point );
	virtual void OnRButtonDown( UINT nFlags, CPoint point );
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult );
	virtual void OnMouseWndSurface( CPoint point );
    
	virtual BOOL	Process();

	HRESULT RestoreDeviceObjects();
	HRESULT InvalidateDeviceObjects();
	HRESULT DeleteDeviceObjects();
};

#endif //__CRAFTING_NEW