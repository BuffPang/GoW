#ifndef __HEADER_MADRIGAL_GIFT
#define __HEADER_MADRIGAL_GIFT
#ifdef __MADRIGAL_GIFT_POINT
class CWndMadrigalGiftPoint : public CWndNeuz
{
public:
	BOOL	bRenderBg;
	CTexture* m_pMadrigalGiftBgTexture;
	CWndButton* GiftPointButton;
	BOOL m_bVBGauge;
	LPDIRECT3DVERTEXBUFFER9 m_pVBGauge;
	int m_nRank;
	DWORD m_dwExp;
	//CPoint pos; s.m.d
public:
	CWndMadrigalGiftPoint();
	virtual ~CWndMadrigalGiftPoint();
	virtual BOOL	Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL	OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void	OnDraw( C2DRender* p2DRender ); 
	virtual	void	OnInitialUpdate(); 
	virtual BOOL	Process();
	virtual void	OnMouseWndSurface( CPoint point );
	virtual void	OnSize( UINT nType, int cx, int cy );
	virtual HRESULT RestoreDeviceObjects();
	virtual HRESULT InvalidateDeviceObjects();
	virtual void OnMove(int x, int y);
	void	RenderCircle( LPDIRECT3DDEVICE9 pd3dDevice, LPDIRECT3DVERTEXBUFFER9 pVB );
	BOOL MakeRoundVertex( LPDIRECT3DDEVICE9 pd3dDevice, CRect Rect, DWORD dwColor, LPDIRECT3DVERTEXBUFFER9 pVB, float fRadiusIn, float fRadiusOut, float fRatio = 1.0f );
	void CreateVertexBuffer();
	

};
#endif//__MADRIGAL_GIFT_POINT
#endif//__HEADER_MADRIGAL_GIFT