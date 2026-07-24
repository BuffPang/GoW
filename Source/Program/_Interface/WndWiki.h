#pragma once

#ifdef __WIKI
class CWndWikiCreate;

class CWndWiki : public CWndNeuz
{
private:
	CWndWikiCreate *m_pCreate;
	vector<ItemProp*> m_vecItems;
	CWndListBox *m_pListItems;
	CWndComboBox *m_pComboKind;
	CWndComboBox *m_pComboJob;
	CWndEdit *m_pEditFilter;

	HANDLE m_hSortThread;

	bool m_bUpperCase;
	char m_cSortType;

public:
	CWndWiki();
	~CWndWiki();

	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);

	virtual void OnInitialUpdate();

	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);

	vector<ItemProp*>* GetItemList(){ return &m_vecItems; }
	
	void UpdateList();
	void SortByName();
	void SortByLevel();
	void SortByJob();

	void Sort();
};

class CWndWikiCreate : public CWndNeuz
{
private:
	ItemProp *m_pPropCreate;
	CWndEdit *m_pEditAmount;
	CWndEdit *m_pEditName;
	LPWNDCTRL m_pDrawCtrl;
	CWndStatic *m_pStcName;

public:
	CWndWikiCreate();

	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnInitialUpdate();
	virtual void OnDraw(C2DRender *p2DRender);
	virtual BOOL OnChildNotify(UINT message,UINT nID,LRESULT *pLResult);
	void OnMouseWndSurface(CPoint point);

	void SetItem(ItemProp *pPropCreate);
};
#endif // __WIKI