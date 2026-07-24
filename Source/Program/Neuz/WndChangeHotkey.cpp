#include "stdafx.h"

#ifdef __CHANGE_HOTKEY

#include "WndChangeHotkey.h"
#include "resdata.h"

CWndChangeHotkeyList::CWndChangeHotkeyList()
{
	m_mapApplet.clear();
}

CWndChangeHotkeyList::~CWndChangeHotkeyList()
{
	Clear();
}

void CWndChangeHotkeyList::OnInitialUpdate()
{
	CWndListBox::OnInitialUpdate();
	m_nFontHeight = 30;

	ResetContent();
	Init();

}

void CWndChangeHotkeyList::OnDraw(C2DRender *p2DRender)
{
	m_nFontHeight = 30;
	CPoint pt(8,10);
	CRect rectClient = GetClientRect();
	CString strBuff;

	CPoint ptMouse = GetMousePoint();
	CRect rectToolTip(3,3,rectClient.right-10,33);
	int nPage = rectClient.Height() / m_nFontHeight;
	m_wndScrollBar.SetScrollRange( 0, m_listItemArray.GetSize() );
	m_wndScrollBar.SetScrollPage( nPage );

	if( g_Neuz.m_bKeyListening )
	{
		strBuff = "Waiting for key input...";
		CSize s = p2DRender->m_pFont->GetTextExtent(strBuff);
		pt.x = rectClient.Width() / 2 - s.cx / 2;
		pt.y = rectClient.Height() / 2 - s.cy / 2;
		p2DRender->TextOut(pt.x,pt.y,strBuff);
	}else{
		for( int i = m_wndScrollBar.GetScrollPos(); i < m_listItemArray.GetSize(); ++i )
		{
			LPLISTITEM pItem = (LPLISTITEM)m_listItemArray.GetAt(i);
			if( rectToolTip.PtInRect(ptMouse) )
			{
				p2DRender->RenderFillRect(rectToolTip,0xFF022202);
				p2DRender->RenderRect(rectToolTip,0xFF077707);
			}
			rectToolTip.top += m_nFontHeight;
			rectToolTip.bottom += m_nFontHeight;
			if( pItem )
			{
				p2DRender->TextOut(pt.x,pt.y,pItem->m_strWord);
				map<DWORD,char*>::iterator it = m_mapApplet.find(pItem->m_dwData);
				if( it != m_mapApplet.end() )
				{
					strBuff.Format("%c",*it->second);
					strBuff.MakeUpper();
					p2DRender->TextOut(rectClient.right-40,pt.y,strBuff);
				}
			}
			pt.y += m_nFontHeight;
		}
	}
}

void CWndChangeHotkeyList::OnLButtonUp(UINT nFlags, CPoint point)
{
	if( !g_Neuz.m_bKeyListening )
	{
		CRect rectClient = GetClientRect();
		CRect rectToolTip(3,3,rectClient.right-20,33);

		for( int i = m_wndScrollBar.GetScrollPos(); i < m_listItemArray.GetSize(); ++i )
		{
			if( rectToolTip.PtInRect(point) )
			{
				m_nCurSelect = i;
				break;
			}
			rectToolTip.top += m_nFontHeight;
			rectToolTip.bottom += m_nFontHeight;
		}
	}
}

void CWndChangeHotkeyList::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	if( !g_Neuz.m_bKeyListening )
	{
		CRect rectClient = GetClientRect();
		CRect rectToolTip(3,3,rectClient.right-20,33);

		for( int i = m_wndScrollBar.GetScrollPos(); i < m_listItemArray.GetSize(); ++i )
		{
			if( rectToolTip.PtInRect(point) )
			{
				m_nCurSelect = i;
				g_Neuz.m_bKeyListening = true;
				break;
			}
			rectToolTip.top += m_nFontHeight;
			rectToolTip.bottom += m_nFontHeight;
		}
	}
}

void CWndChangeHotkeyList::OnKeyInput(int nVirtKey)
{
	if( g_Neuz.m_bKeyListening )
	{
		if( nVirtKey >= 'A' && nVirtKey <= 'Z' )
		{
			if( m_nCurSelect != -1 )
			{
				DWORD dwData = GetItemData(m_nCurSelect);
				map<DWORD,char*>::iterator it = m_mapApplet.find(dwData);
				if( it != m_mapApplet.end() )
				{
					if( *it->second != nVirtKey )
					{
						// get current occupied item
						DWORD dwOccupied = NULL_ID;
						map<DWORD,char*>::iterator it2;
						for( it2 = m_mapApplet.begin(); it2 != m_mapApplet.end(); ++it2 )
						{
							if( *it2->second == nVirtKey )
							{
								dwOccupied = it2->first;
								break;
							}
						}
						if( dwOccupied != NULL_ID )
						{
							if( dwOccupied == CH_KEY_DOWN || dwOccupied == CH_KEY_UP || dwOccupied == CH_KEY_LEFT || dwOccupied == CH_KEY_RIGHT )
								return;
							if( dwOccupied == APP_QUEST_EX_LIST )
								g_Neuz.Key.chQuest = 0;
							*it2->second = 0;
						}
						*it->second = (char)nVirtKey;
					}
				}
			}
		}
	}
}
void CWndChangeHotkeyList::Apply()
{
	AppletFunc *pApplet;
	for( map<DWORD,char*>::iterator it = m_mapApplet.begin(); it != m_mapApplet.end(); ++it )
	{
		if( it->first == CH_KEY_DOWN )
			g_Neuz.Key.chBack = *it->second;
		else if( it->first == CH_KEY_UP )
			g_Neuz.Key.chUp = *it->second;
		else if( it->first == CH_KEY_LEFT )
			g_Neuz.Key.chLeft = *it->second;
		else if( it->first == CH_KEY_RIGHT )
			g_Neuz.Key.chRight = *it->second;
		else if( it->first == CH_KEY_WALK )
			g_Neuz.Key.chWalk = *it->second;
		else if( it->first == CH_KEY_TRACE )
			g_Neuz.Key.chTrace = *it->second;
		else
		{
			if( it->first == APP_QUEST_EX_LIST )
				g_Neuz.Key.chQuest = *it->second;
			if( g_WndMng.m_mapAppletFunc.Lookup(it->first,(void*&)pApplet) )
				pApplet->m_cHotkey = *it->second;
		}
	}
	g_WndMng.SaveHotkey();
}

void CWndChangeHotkeyList::Init()
{
	if( !m_mapApplet.empty() )
		Clear();

	ResetContent();
	AppletFunc *pApplet;
	DWORD dwAppletId;
	char *p = NULL;
	POSITION pos = g_WndMng.m_mapAppletFunc.GetStartPosition();
	int nIndex = 0;

	while( pos )
	{
		g_WndMng.m_mapAppletFunc.GetNextAssoc(pos,dwAppletId,(void*&)pApplet);

		if( g_pPlayer->m_dwAuthorization >= pApplet->m_dwAppletAuth )
		{
			if( pApplet->m_pAppletText )
			{
				p = new char;
				*p = pApplet->m_cHotkey;
				m_mapApplet.insert(make_pair(dwAppletId,p));
				nIndex = AddString(pApplet->m_pAppletText);
				SetItemData(nIndex,dwAppletId);
			}
		}
	}
	p = new char;
	*p = g_Neuz.Key.chUp;
	m_mapApplet.insert(make_pair(CH_KEY_UP,p));
	nIndex = AddString("Move forward");
	SetItemData(nIndex,CH_KEY_UP);
	
	p = new char;
	*p = g_Neuz.Key.chBack;
	m_mapApplet.insert(make_pair(CH_KEY_DOWN,p));
	nIndex = AddString("Move backward");
	SetItemData(nIndex,CH_KEY_DOWN);
	
	p = new char;
	*p = g_Neuz.Key.chLeft;
	m_mapApplet.insert(make_pair(CH_KEY_LEFT,p));
	nIndex = AddString("Turn left");
	SetItemData(nIndex,CH_KEY_LEFT);
	
	p = new char;
	*p = g_Neuz.Key.chRight;
	m_mapApplet.insert(make_pair(CH_KEY_RIGHT,p));
	nIndex = AddString("Turn right");
	SetItemData(nIndex,CH_KEY_RIGHT);
	
	p = new char;
	*p = g_Neuz.Key.chWalk;
	m_mapApplet.insert(make_pair(CH_KEY_WALK,p));
	nIndex = AddString("Walk/Run");
	SetItemData(nIndex,CH_KEY_WALK);
	
	p = new char;
	*p = g_Neuz.Key.chTrace;
	m_mapApplet.insert(make_pair(CH_KEY_TRACE,p));
	nIndex = AddString("Trace");
	SetItemData(nIndex,CH_KEY_TRACE);
}

void CWndChangeHotkeyList::Clear()
{
	for( map<DWORD,char*>::iterator it = m_mapApplet.begin(); it != m_mapApplet.end(); ++it )
		SAFE_DELETE(it->second);
	m_mapApplet.clear();
}


void CWndChangeHotkey::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	CRect rectList;
	rectList.left = 30;
	rectList.right = m_rectClient.Width() - 30;
	rectList.top = 30;
	rectList.bottom = 330;

	m_wndHKList.Create(WBS_VSCROLL | WLBS_NOSEL,rectList,this,WIDC_LISTBOX1);
	m_wndHKList.m_bTile = TRUE;
	m_wndHKList.m_strTexture = "WndEditTile00.tga";
}

BOOL CWndChangeHotkey::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(),APP_OPTEX_HOTKEY,0,0,pWndParent);
}

void CWndChangeHotkey::OnKeyInput(int nVirtKey)
{
	m_wndHKList.OnKeyInput(nVirtKey);
}

void CWndChangeHotkey::Save()
{
	m_wndHKList.Apply();
}

void CWndChangeHotkey::Reset()
{
	m_wndHKList.Init();
}
#endif // __CHANGE_HOTKEY