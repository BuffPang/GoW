#ifndef __WNDFUSIONELEMENT_H__
#define __WNDFUSIONELEMENT_H__
#ifdef __FUSION_ELEM
class CWndFusionElem : public CWndNeuz 
{ 
public:
	CItemElem*	m_pItemElem[2];
	CSfx*      m_pSfx;
	CRect      m_Rect[2];

	CWndFusionElem(); 
	virtual ~CWndFusionElem(); 
	virtual BOOL OnDropIcon( LPSHORTCUT pShortcut, CPoint point );
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual	void OnInitialUpdate(); 
	virtual void OnSize( UINT nType, int cx, int cy );
	virtual void OnDestroy( void );
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual	void OnLButtonDown( UINT nFlags, CPoint point );
	virtual void OnRButtonUp( UINT nFlags, CPoint point );
}; 
#endif // __FUSION_ELEM
#endif