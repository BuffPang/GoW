#ifndef __WND_TRANS_awa_H
#define __WND_TRANS_awa_H
#ifdef __TRANSFER_AWAKE
class CWndTransAwa : public CWndNeuz
{
private:
	CTexture *m_pTroll;
	CTexture *m_pSrcTex;
	CTexture *m_pDestTex;
	CTexture *m_pMatTex;

	CItemElem *m_pSource;
	CItemElem *m_pDest;
	CItemElem *m_pMaterial;
public:
	CWndTransAwa();
	virtual ~CWndTransAwa();
	virtual BOOL OnChildNotify(UINT message,UINT nID,LRESULT* pLResult);
	virtual void OnInitialUpdate();
	virtual BOOL Initialize(CWndBase *pWndParent = NULL,DWORD dwStyle = 0);
	virtual BOOL OnDropIcon(LPSHORTCUT pShortcut,CPoint point = 0);
	virtual void OnDraw(C2DRender *p2dRender);
	virtual void OnLButtonDblClk(UINT nFlags,CPoint point);
	virtual void OnMouseWndSurface(CPoint point);
};
#endif //__TRANSFER_AWAKE
#endif //__WND_TRANS_awa_H