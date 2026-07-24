#pragma once

#ifdef __SYS_LOTTERY
#ifndef POINT_TO_SCREEN
#define POINT_TO_SCREEN(rect, p) CPoint point2 = p; ClientToScreen(&point2); CRect DrawRect = rect; ClientToScreen(&DrawRect);
#endif
#ifndef PUT_TOOL_TIP
#define PUT_TOOL_TIP(rect, p, itm) POINT_TO_SCREEN(rect,p) g_WndMng.PutToolTip_Item(itm, point2, &DrawRect);
#endif

class CWndRoulette : public CWndNeuz
{
private:
	LPWNDCTRL m_apCustom[12];
	CWndButton *m_pButtStart;
	DWORD	m_adwPriceList[12];
	char	m_chSelected;
	DWORD	m_dwTickEnd;
	DWORD	m_dwTickChange;
	DWORD	m_dwTickClose;
	char	m_chWin;
public:
	CWndRoulette();
	virtual ~CWndRoulette();

	virtual void OnInitialUpdate();
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnDestroy();
	virtual void OnDraw(C2DRender *p2DRender);
	virtual BOOL Process();
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual void OnMouseWndSurface(CPoint point);

	void Init(CAr & ar);
	void BeginShuffle(CAr & ar);
};


class CWndScratchCard : public CWndNeuz
{
private:
	CTexture *m_apTex[2];
	CRect m_arectDraw[2];
	DWORD m_dwPrice[2];
	DWORD m_dwPriceCount[2];
	bool m_bOK[2];
	CPoint m_ptOld[2];
	bool m_bInit;
	CItemElem *m_pItemElem;
public:
	CWndScratchCard();
	virtual ~CWndScratchCard();
	
	virtual void OnInitialUpdate();
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnDestroy();
	virtual void OnMouseWndSurface(CPoint point);
	virtual void OnDraw(C2DRender *p2DRender);
	virtual BOOL Process();
	virtual void OnLButtonDown(UINT nFlags, CPoint point);
	virtual void OnLButtonUp(UINT nFlags, CPoint point);

	void InterpretMouseJourney(CPoint ptNew, int nIdx);
	void Init(CAr & ar);
	void SetItem(CItemElem *pScratchCard);
private:
	void CalculateTransparency(int x, float m, int n, LPDWORD lpData);
};
#endif // __SYS_LOTTERY