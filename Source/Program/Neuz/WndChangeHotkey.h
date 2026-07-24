#pragma once
#ifdef __CHANGE_HOTKEY

#define CH_KEY_UP		(DWORD)0xffffff00
#define CH_KEY_DOWN		(DWORD)0xffffff01
#define CH_KEY_LEFT		(DWORD)0xffffff02
#define CH_KEY_RIGHT	(DWORD)0xffffff03
#define CH_KEY_TRACE	(DWORD)0xffffff04
#define CH_KEY_WALK		(DWORD)0xffffff05

class CWndChangeHotkeyList : public CWndListBox
{
private:
	map<DWORD,char*> m_mapApplet;

public:
	CWndChangeHotkeyList();
	virtual ~CWndChangeHotkeyList();

	virtual void OnInitialUpdate();
	virtual void OnDraw(C2DRender *p2DRender);
	virtual void OnLButtonUp(UINT nFlags, CPoint point);
	virtual void OnLButtonDblClk(UINT nFlags, CPoint point);

	void Apply();
	void Init();
	void Clear();
	void OnKeyInput( int nVirtKey );
};

class CWndChangeHotkey : public CWndNeuz
{
private:
	CWndChangeHotkeyList m_wndHKList;
public:
	virtual void OnInitialUpdate();
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);

	void Save();
	void Reset();
	void OnKeyInput( int nVirtKey );
};

#endif // __CHANGE_HOTKEY