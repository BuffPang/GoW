#include "stdafx.h"
#include "defineObj.h"
#include "defineText.h"
#include "AppDefine.h"
#include "DPClient.h"
#include "wndmplayer.h"
#include <windows.h>
#include <stdio.h>
#include <iostream>
#include "windows.h"
#include "atlbase.h"
#include "atlwin.h"
//#import "wmp.dll" no_namespace named_guids high_method_prefix( "I" )
//#include "wmp.h"
//#pragma comment(lib, "User32.lib")
//#import "C:\Windows\SysWOW64/wmp.dll" no_namespace named_guids high_method_prefix( "I" )
//using namespace WindowsMediaPlayer;

//#undef GetFreeSpace 
//#import "C:\Program Files\iTunes/iTunesMiniPlayer.dll"
//using namespace iTunesLib;


HWND hwndWMP;

class CWMP
{
private:
    public:
		void Pause();
        void Play();
        void Stop();
        void Rewind();
        void FastForward();
        void PreviousTrack();
        void NextTrack();
        void Shuffle();
        void Repeat();
        void RaiseVolume();
        void LowerVolume();
};
CWMP WMP;

void CWMP::Pause()
{
	int pCommand = 47;
	SendMessage(hwndWMP, WM_APPCOMMAND, 0x00000000, pCommand << 16);
    //SendMessage(hwndWMP, WM_COMMAND, 32808, 1);
}

void CWMP::Play()
{
	int pCommand = 46;
	SendMessage(hwndWMP, WM_APPCOMMAND, 0x00000000, pCommand << 16);
    //SendMessage(hwndWMP, WM_COMMAND, 18808, 0);
}

void CWMP::Stop()
{
    SendMessage(hwndWMP, WM_COMMAND, 18809, 0);
}

void CWMP::Rewind()
{
    SendMessage(hwndWMP, WM_COMMAND, 18812, 0);
}

void CWMP::FastForward()
{
    SendMessage(hwndWMP, WM_COMMAND, 18813, 0);
}

void CWMP::PreviousTrack()
{
    SendMessage(hwndWMP, WM_COMMAND, 18810, 0);
}

void CWMP::NextTrack()
{
    SendMessage(hwndWMP, WM_COMMAND, 18811, 0);
}

void CWMP::Shuffle()
{
    SendMessage(hwndWMP, WM_COMMAND, 18842, 0);
}

void CWMP::Repeat()
{
    SendMessage(hwndWMP, WM_COMMAND, 18843, 0);
}

void CWMP::RaiseVolume()
{
	SendMessage(hwndWMP, WM_COMMAND, 18815, 0);
}

void CWMP::LowerVolume()
{
	SendMessage(hwndWMP, WM_COMMAND, 18816, 0);
}

extern	CDPClient	g_DPlay;

CWndMPlayer::CWndMPlayer()
{
	
}
CWndMPlayer::~CWndMPlayer()
{
}
void CWndMPlayer::OnDraw( C2DRender* p2DRender )
{

}

BOOL CWndMPlayer::Process()
{
	return 1;
}


void CWndMPlayer::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	CRect rect = GetClientRect();

	CWndButton* pLeft  = (CWndButton*)GetDlgItem( WIDC_LEFT );
	CWndButton* pRight = (CWndButton*)GetDlgItem( WIDC_RIGHT );
	CWndButton* pPlay = (CWndButton*)GetDlgItem( WIDC_PLAY );
	CWndComboBox* pPlayers = (CWndComboBox*)GetDlgItem( WIDC_PLAYERS );
	int cIndex = pPlayers->AddString("WMPlayer");
	pPlayers->SetItemData(cIndex, 0);
	

}
BOOL CWndMPlayer::Initialize(CWndBase* pWndParent,DWORD dwStyle)
{
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_MPLAYER, 0, CPoint( 300, 300 ), pWndParent );
}


BOOL CWndMPlayer::OnChildNotify(UINT message,UINT nID,LRESULT* pLResult)
{
	CWndComboBox* pPlayers = (CWndComboBox*)GetDlgItem( WIDC_PLAYERS );
	if ( hwndWMP == NULL )
	{
		hwndWMP = FindWindow("WMPlayerApp","Windows Media Player");
	}

	SetVolume(0.0f);
	switch(nID)
	{
	case WIDC_BUTTON5://VolUp
		switch ( pPlayers->GetCurSel() )
		{

			case 0:
			{
				if ( hwndWMP == NULL )
				{
					g_WndMng.PutString( "Windows Media Player could not be found!", NULL, 0x00FFE500, CHATSTY_GENERAL );
				}
				else
				{
					WMP.RaiseVolume();
				}
				break;
			}

			case 1:
			{
				
			}

			case 2:
			{
				
			}

		}
		break;
	case WIDC_BUTTON6://VolDown
		switch ( pPlayers->GetCurSel() )
		{

			case 0:
			{
				if ( hwndWMP == NULL )
				{
					g_WndMng.PutString( "Windows Media Player could not be found!", NULL, 0x00FFE500, CHATSTY_GENERAL );
				}
				else
				{
					WMP.LowerVolume();
				}
				break;
			}

			case 1:
			{
				
			}

			case 2:
			{
				
			}

		}
		break;
	case WIDC_PAUSE:
		switch ( pPlayers->GetCurSel() )
		{

			case 0:
			{
				if ( hwndWMP == NULL )
				{
					g_WndMng.PutString( "Windows Media Player could not be found!", NULL, 0x00FFE500, CHATSTY_GENERAL );
				}
				else
				{
					WMP.Pause();
				}
				break;
			}

			case 1:
			{
				
			}

			case 2:
			{
				
			}

		}
		break;
	case WIDC_LEFT:
		switch ( pPlayers->GetCurSel() )
		{

			case 0:
			{
				if ( hwndWMP == NULL )
				{
					g_WndMng.PutString( "Windows Media Player could not be found!", NULL, 0x00FFE500, CHATSTY_GENERAL );
				}
				else
				{
					WMP.PreviousTrack();
				}
				break;
			}

			case 1:
			{
				
			}

			case 2:
			{
				
			}

		}
		break;
	case WIDC_RIGHT:
		switch ( pPlayers->GetCurSel() )
		{

			case 0:
			{
				if ( hwndWMP == NULL )
				{
					g_WndMng.PutString( "Windows Media Player could not be found!", NULL, 0x00FFE500, CHATSTY_GENERAL );
				}
				else
				{
					WMP.NextTrack();
				}
				break;
			}

			case 1:
			{
				
			}

			case 2:
			{
				
			}

		}
		break;
	case WIDC_PLAY:
		switch ( pPlayers->GetCurSel() )
		{

			case 0:
			{
				if ( hwndWMP == NULL )
				{
					g_WndMng.PutString( "Windows Media Player could not be found!", NULL, 0x00FFE500, CHATSTY_GENERAL );
				}
				else
				{
					WMP.Play();
				}
				break;
			}

			case 1:
			{
				
			}

			case 2:
			{
				
			}

		}
		break;
	case WIDC_PLAYERS:
		switch ( pPlayers ->GetCurSel() )
		{
			case 0:
				if ( hwndWMP == NULL )
				{
					g_WndMng.PutString( "Windows Media Player could not be found!", NULL, 0x00FFE500, CHATSTY_GENERAL );
					g_WndMng.SetFocus();
				}
				break;
			case 1:
				
			case 2:
				
				break;
		}
		break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult );
}
void CWndMPlayer::OnLButtonUp(UINT nFlags, CPoint point)
{
	if(IsWndRoot())
		return;
}

void CWndMPlayer::OnLButtonDown(UINT nFlags, CPoint point)
{
	if(IsWndRoot())
		return;
}
BOOL CWndMPlayer::OnCommand(UINT nID,DWORD dwMessage, CWndBase* pWndBase )
{
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase );
}
void CWndMPlayer::OnSize(UINT nType, int cx, int cy)
{
	CWndNeuz::OnSize(nType,cx,cy);
}
