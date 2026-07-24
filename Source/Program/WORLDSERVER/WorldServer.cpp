#include "StdAfx.h"
#include "Resource.h"
#include "GlobalTime.h"
#include "DPSrvr.h"
#include "DPCoreClient.h"
#include "DPDatabaseClient.h"
#include "User.h"
#include "WorldMng.h"
#include "WorldServer.h"
#include "ThreadMng.h"
#include "AIBear.h"
#include "AIBigMuscle.h"
#include "AIClockWorks.h"
#include "AIGuard.h"
#include "AIKrrr.h"
#include "AIPet.h"
#include "guild.h"
#include "guildwar.h"
#include "party.h"
#include "Chatting.h"
#include "MiniDumper.h"
#include "spevent.h"
#include "ItemScript.h"
#include "WorldDialog.h"
#include "WScript.h"


#ifdef __ANTIHACK
#include <windows.h>
#include <stdio.h>
#include <fcntl.h>
#include <io.h>
#include <iostream>
#include <fstream> 
#endif // __ANTIHACK

#ifdef __VM_0819
#include "vmlog.h"
#endif	// __VM_0819

#if __VER >= 13 // __COUPLE_1117
#include "couple.h"
#endif	// __COUPLE_1117
#if __VER >= 13 // __HOUSING
#include "housing.h"
#endif	// __HOUSING

#if __VER >= 12 // __ITEMCREATEMON_S0602
#if __VER < 12 // __NEW_ITEMCREATEMON_SERVER
#include "CreateMonster.h"
#endif // __NEW_ITEMCREATEMON_SERVER
#endif // __ITEMCREATEMON_S0602

#if __VER >= 12 // __LORD
#include "slord.h"
#endif	// __LORD

/*
#ifdef __GIFTBOX0213
#include "dpaccountclient.h"
#endif	// __GIFTBOX0213
*/

#ifdef __NEW_PROFILE
#include "ProfileInfo.h"
#endif // __NEW_PROFILE

#ifdef __LANG_1013
#include "langman.h"
#endif	// __LANG_1013

LRESULT	CALLBACK	WndProc(HWND, UINT, WPARAM, LPARAM);
ATOM				MyRegisterClass(HINSTANCE hInstance);
BOOL				InitInstance(HINSTANCE, int);
BOOL				Script( LPCSTR lpszFileName );
void				ExitInstance( void );
void				SetTitle();
extern BOOL			LoadAIScript();
#if __VER >= 12 // __ITEMCREATEMON_S0602
#if __VER < 12 // __NEW_ITEMCREATEMON_SERVER
BOOL				LoadScriptCreateMonster( void );
#endif // __NEW_ITEMCREATEMON_SERVER
#endif // __ITEMCREATEMON_S0602

const int			MAX_LOADSTRING = 100;
static TCHAR		g_szTitle[MAX_LOADSTRING];			
static TCHAR		g_szWindowClass[MAX_LOADSTRING];	
static HWND			g_hMainWnd;
static char			g_szBuffer[LOGTYPE_MAX][256] = {0, };
char				g_szCoreAddr[16];
/*
#ifdef __GIFTBOX0213
static char			s_szAccountAddr[16];
#endif	
*/

#ifdef __IDC
static char  		g_szINI[] = "..\\script\\WorldServer.ini";
#ifdef __ANTIHACK
static char  		g_szINIg[] = "..\\script\\Detection.ini";
#endif
#else	
static char  		g_szINI[] = "WorldServer.ini";
#endif	

extern	CGuildMng			g_GuildMng;
extern	CGuildWarMng		g_GuildWarMng;
extern	CChattingMng		g_ChattingMng;


extern	CPartyMng			g_PartyMng;
extern	char				g_szDBAddr[16];
extern	char				g_sHeartbeat[32];
extern	CDPSrvr				g_DPSrvr;
extern	CDPCoreClient		g_DPCoreClient;
extern	CDPDatabaseClient	g_dpDBClient;
extern	CUserMng			g_UserMng;
extern	CWorldMng			g_WorldMng;
extern CGuildCombat			g_GuildCombatMng;
#if __VER >= 12 // __ITEMCREATEMON_S0602
#if __VER < 12 // __NEW_ITEMCREATEMON_SERVER
extern	CCreateMonster		g_CreateMonster;
#endif // __NEW_ITEMCREATEMON_SERVER
#endif 


#if !defined( __MINIDUMP )
	#ifndef _DEBUG
		#pragma comment(lib, "../_UnhandledException/neuzd.lib") 
	#endif  // _DEBUG
#endif // !__MINIDUMP

#if defined(__LUASCRIPT060908)
	#ifdef _DEBUG
		#pragma comment(lib, "../lua/luaD.lib" )	
	#else
		#pragma comment(lib, "../lua/lua.lib" )
	#endif
#endif



//////////////////////////////////////////////////////////////////////////
//	BEGINTEST100111	FFL_DUMP
#include "../__ffl_dump/include/ffl_dump_unexception_filter.h"

#ifdef	_DEBUG
#pragma comment( lib, "../__lib/win32/msvc71/ffl_dumpd.lib" )
#else
#pragma comment( lib, "../__lib/win32/msvc71/ffl_dumpr.lib" )
#endif
//	ENDTEST100111	FFL_DUMPk
//////////////////////////////////////////////////////////////////////////



void InitLanguageFromResource( HINSTANCE hInstance )
{
	char szLang[16], szSubLang[16];
	LoadString(hInstance, IDS_LANG, szLang, 16);	
	LoadString(hInstance, IDS_SUBLANG, szSubLang, 16);	
	
	char szCodePage[16];
	LoadString(hInstance, IDS_CODEPAGE, szCodePage, 16);	
	g_codePage = atoi( szCodePage );

	::SetLanguageInfo( atoi( szLang ), atoi( szSubLang ) );
}

extern void md5( char* out, const char* in );

#ifdef __ANTIHACK
const WORD MAX_CONSOLE_LINES = 500;

void RedirectIOToConsole()
{
    int hConHandle;
    long lStdHandle;
    CONSOLE_SCREEN_BUFFER_INFO coninfo;
    FILE *fp;

    // allocate a console for this app
    AllocConsole();

    // set the screen buffer to be big enough to let us scroll text
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE),    &coninfo);
    coninfo.dwSize.Y = MAX_CONSOLE_LINES;
    SetConsoleScreenBufferSize(GetStdHandle(STD_OUTPUT_HANDLE),    coninfo.dwSize);

    // redirect unbuffered STDOUT to the console
    lStdHandle = (long)GetStdHandle(STD_OUTPUT_HANDLE);
    hConHandle = _open_osfhandle(lStdHandle, _O_TEXT);

    fp = _fdopen( hConHandle, "w" );

    *stdout = *fp;
    setvbuf( stdout, NULL, _IONBF, 0 );

    // redirect unbuffered STDIN to the console
    lStdHandle = (long)GetStdHandle(STD_INPUT_HANDLE);
    hConHandle = _open_osfhandle(lStdHandle, _O_TEXT);

    fp = _fdopen( hConHandle, "r" );

    *stdin = *fp;
    setvbuf( stdin, NULL, _IONBF, 0 );

    // redirect unbuffered STDERR to the console
    lStdHandle = (long)GetStdHandle(STD_ERROR_HANDLE);
    hConHandle = _open_osfhandle(lStdHandle, _O_TEXT);

    fp = _fdopen( hConHandle, "w" );

    *stderr = *fp;
    setvbuf( stderr, NULL, _IONBF, 0 );

    // make cout, wcout, cin, wcin, wcerr, cerr, wclog and clog
    // point to console as well
    ios::sync_with_stdio();
} 
#endif // __ANTIHACK

int APIENTRY WinMain(HINSTANCE hInstance,
                     HINSTANCE hPrevInstance,
                     LPSTR     lpCmdLine,
                     int       nCmdShow)
{
#ifdef __ANTIHACK
	AllocConsole();
	SetConsoleTitle(__C_T __GVER);
	RedirectIOToConsole();
	std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
	std::cout << "~~~~~~~~~~"__C_T "~~" __GVER "~~~~~~~~" << endl;
	std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
#endif
	//////////////////////////////////////////////////////////////////////////
	//	BEGINTEST100111	FFL_DUMP
 	ffl_dump_unexception_filter::install( ffl_dump_level_heavy );
	//	ENDTEST100111	FFL_DUMP
	//////////////////////////////////////////////////////////////////////////


// 	char szBuffer[256] = "rlawnsgudjuventus1970";
// 	char szResult[256] = "";
// 	//rlawnsgud juventus1970
// 
// 	md5( szResult, szBuffer );



	//_CrtSetBreakAlloc( 628278 );	// memory leak 탐지
	// Initialize global strings
	LoadString(hInstance, IDS_APP_TITLE, g_szTitle, MAX_LOADSTRING);
	LoadString(hInstance, IDC_WORLDSERVER, g_szWindowClass, MAX_LOADSTRING);
	MyRegisterClass(hInstance);

	InitLanguageFromResource( hInstance );
	if( ::GetLanguage() != LANG_KOR )
		g_eLocal.SetState( EVE_18, 1 );

	// Perform application initialization:
	if (!InitInstance (hInstance, nCmdShow))
	{
		ExitInstance();
		return FALSE;
	}

	MSG msg;
	// Main message loop:
	while (GetMessage(&msg, NULL, 0, 0)) 
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	ExitInstance();

	return msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
	WNDCLASSEX wcex;

	wcex.cbSize = sizeof(WNDCLASSEX); 

	wcex.style			= CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc	= (WNDPROC)WndProc;
	wcex.cbClsExtra		= 0;
	wcex.cbWndExtra		= 0;
	wcex.hInstance		= hInstance;
	wcex.hIcon			= LoadIcon(hInstance, (LPCTSTR)IDI_WORLDSERVER);
	wcex.hCursor		= LoadCursor(NULL, IDC_ARROW);
	wcex.hbrBackground	= (HBRUSH)(COLOR_WINDOW+1);
	wcex.lpszMenuName	= (LPCSTR)IDC_WORLDSERVER;
	wcex.lpszClassName	= g_szWindowClass;
	wcex.hIconSm		= LoadIcon(wcex.hInstance, (LPCTSTR)IDI_SMALL);

	return RegisterClassEx(&wcex);
}

void SetLogInfo( LOGTYPE type, LPCTSTR lpszFormat, ... )
{
	if( type == LOGTYPE_REDRAW )
	{
		InvalidateRect( g_hMainWnd, NULL, TRUE );
		return;
	}

	va_list args;
	va_start(args, lpszFormat);

	_vsntprintf( g_szBuffer[ type ], 255, lpszFormat, args );

	va_end(args);
}


void OnPaint( HDC& hDC )
{
	int x, y;
	x = 0;
	y = 0;
	
	for( int i=0; i<LOGTYPE_MAX; ++i )
	{
		TextOut( hDC, x, y, g_szBuffer[i], strlen( g_szBuffer[i] ) );
		y += 20;
	}

#ifdef __NEW_PROFILE
	if( CProfileInfo::GetInstance()->IsToggleProfiling() )
	{
		TextOut( hDC, x, y, "Profiler : ON", 13 );
		y += 20;
	}
	/*
	for( i=0; i<CProfileInfo::GetInstance()->m_vecstrProfileInfo.size(); i++ )
	{
		TextOut( hDC, x, y, CProfileInfo::GetInstance()->m_vecstrProfileInfo[i].c_str(), CProfileInfo::GetInstance()->m_vecstrProfileInfo[i].length() );
		y += 20;
	}
	*/
#endif // __NEW_PROFILE
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	int wmId, wmEvent;
	PAINTSTRUCT ps;
	HDC hdc;

	switch (message) 
	{
		case WM_TIMER:
			{
				WORD wTimerID	= wParam;
				switch( wTimerID )
				{
					case 0:
						g_dpDBClient.SendPing();
						g_DPCoreClient.SendPing();
						break;
					case 1:
						// g_UserMng.OutputStatistics();
						break;
				}
				break;
			}
		case WM_COMMAND:
			wmId    = LOWORD(wParam);
			wmEvent = HIWORD(wParam); 
			switch (wmId)
			{
				case IDM_EXIT:
				   DestroyWindow(hWnd);
				   break;
				default:
				   return DefWindowProc(hWnd, message, wParam, lParam);
			}
			break;
		case WM_PAINT:
			hdc = BeginPaint( hWnd, &ps );
			OnPaint( hdc );
			EndPaint( hWnd, &ps );
			break;
		case WM_LBUTTONDOWN:
			CRunObject::GetInstance()->ToggleProfiling();
#ifdef __MEM_TRACE
#ifndef _DEBUG
			CMemTrace::Instance()->Print();
#endif	// _DEBUG
#endif	// __MEM_TRACE
#ifdef __VM_0819
			CVMLog::Instance()->Log();
#endif	// __VM_0819
			break;
		case WM_RBUTTONDOWN:
#ifdef __NEW_PROFILE
			CProfileInfo::GetInstance()->SetToggleProfiling();
#endif // __NEW_PROFILE
			break;
		case WM_DESTROY:
			KillTimer( g_hMainWnd, 0 );
			KillTimer( g_hMainWnd, 1 );
			PostQuitMessage(0);
			break;
		default:
			return DefWindowProc(hWnd, message, wParam, lParam);
   }
   return 0;
}

// float point 에러가 exception을 내게 한다.
void EnableFloatException()
{
	int cw = _controlfp( 0, 0 );
	cw &= ~(EM_OVERFLOW|EM_UNDERFLOW|EM_ZERODIVIDE|EM_DENORMAL);
	_controlfp( cw, MCW_EM );
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    // Set up the highest resolution timer we can manage 
//	TIMECAPS tc; 
//	UINT nPeriod;
//	if( TIMERR_NOERROR == timeGetDevCaps(&tc, sizeof(tc)) ) 
//		nPeriod = tc.wPeriodMin;
//	else
//		nPeriod = 1;  
//	timeBeginPeriod( nPeriod ); 

	HWND hWnd;
	g_hMainWnd	= hWnd	= CreateWindow(g_szWindowClass, g_szTitle, WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, NULL, NULL, hInstance, NULL);

	int x = 480, y = 0;
	SetWindowPos( hWnd, NULL, x, y, 800, 416, SWP_SHOWWINDOW );

	if (!hWnd)
		return FALSE;

	SetTimer( g_hMainWnd, 0, SEC( 60 ), NULL );	// 60
	SetTimer( g_hMainWnd, 1, MIN( 60 ), NULL );	// 3600

	CTime time = CTime::GetCurrentTime();
	SetLogInfo( LOGTYPE_TIME, "%s", time.Format( "%Y/%m/%d %H:%M:%S" ) );

	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);

#ifndef _DEBUG
// 	#if defined(__MINIDUMP)
// 		InitDumper( DUMP_LEVEL_0 );
// 	#else
// 		InitEH();
// 	#endif // !__MINIDUMP
#endif	// _DEBUG

	EnableFloatException();

	if( InitializeNetLib() == FALSE )
		return FALSE;

	if( InitializeScriptLib() == FALSE )
		return FALSE;

	xSRand( timeGetTime()  );	// 속도를 요하는 랜덤은 xRandom()을 쓰도록...

	if( Script( g_szINI ) == TRUE )
	{
#ifdef __ANTIHACK
		if( Script (g_szINIg) == TRUE )
		{
#endif
		if( !prj.OpenProject( "Masquerade.prj" ) ) 
		{
			Error( "OpenProject ERROR check Masquerade.prj" );
			return FALSE;
		}

		SetLogInfo( LOGTYPE_REDRAW, "" );
		SetTitle();

		if( CompileItemScript( "ItemScript.lua" ) == FALSE )
			return FALSE;

	#if defined(__REMOVE_SCIRPT_060712)
		if( CWorldDialog::GetInstance().Init() == FALSE )
		{
			OutputDebugString( "WorldDialog.DLL load failed\n" );
			return FALSE;
		}
	#endif
		return CRunObject::GetInstance()->Init();
#ifdef __ANTIHACK
		}
		else
		{
		char szBuffer[300] = {0,};
		char szDir[255] = {0,};
		GetCurrentDirectory( 255, szDir );
		sprintf( szBuffer, "%s\\Antihack.ini File not found", szDir );
		AfxMessageBox( szBuffer );
		return FALSE;
		}
#endif
	}
	else
	{
		char szBuffer[300] = {0,};
		char szDir[255] = {0,};
		GetCurrentDirectory( 255, szDir );
		sprintf( szBuffer, "%s\\WorldServer.ini File not found", szDir );
		AfxMessageBox( szBuffer );
		return FALSE;
	}
}

void ExitInstance( void )
{
#ifdef __CONSIGNMENT
	CConsignmentMng::Instance()->Save();
#endif
	CRunObject::GetInstance()->Close();
	/*
#ifdef __GIFTBOX0213
	CDPAccountClient::GetInstance()->DeleteDPObject();
#endif	// __GIFTBOX0213
	*/

	g_DPSrvr.DeleteDPObject();
	g_DPCoreClient.DeleteDPObject();
	g_dpDBClient.DeleteDPObject();

	g_WorldMng.Free();

#ifndef __VM_0820
#ifndef __MEM_TRACE
	SAFE_DELETE( CUser::m_pPool );	
	SAFE_DELETE( CMover::m_pPool );		
	SAFE_DELETE( CActionMover::m_pPool );
	SAFE_DELETE( CAIMonster::m_pPool );	
	SAFE_DELETE( CItem::m_pPool );	
#endif	// __MEM_TRACE
#endif	// __VM_0820

	g_PartyMng.Clear();
#ifndef __VM_0820
#ifndef __MEM_TRACE
	SAFE_DELETE( CParty::m_pPool );
#endif	// __MEM_TRACE
#endif	// __VM_0820
	g_ChattingMng.Clear();
#ifndef __VM_0820
#ifndef __MEM_TRACE
	SAFE_DELETE( CChatting::m_pPool );
#endif	// __MEM_TRACE
#endif	// __VM_0820
	g_GuildWarMng.Clear();

	g_GuildMng.Clear();

#if __VER >= 13 // __HOUSING
	CHousingMng::GetInstance()->Clear();
#endif	// __HOUSING
#ifndef __VM_0820
#ifndef __MEM_TRACE
	SAFE_DELETE( CGuildMember::sm_pPool );
	SAFE_DELETE( CGuild::sm_pPool );
	SAFE_DELETE( CAIPet::m_pPool );
	SAFE_DELETE( CAIKrrr::m_pPool );
	SAFE_DELETE( CAIGuard::m_pPool );
	SAFE_DELETE( CAIClockWorks::m_pPool );
	SAFE_DELETE( CAIBigMuscle::m_pPool );
	SAFE_DELETE( CAIBear::m_pPool );
#endif	// __MEM_TRACE
#endif	// __VM_0820
	UninitializeNetLib();
	UninitializeScriptLib();

#ifndef __VM_0820
#ifndef __MEM_TRACE
	SAFE_DELETE( CAIPet::m_pPool );
#endif	// __MEM_TRACE
#endif	// __VM_0820
	g_Object3DMng.Destroy();
	prj.m_modelMng.DeleteDeviceObjects();

#if __VER >= 12 // __LORD
	CSLord::Instance()->DestroyColleagues();
#endif	// __LORD
}


void SetTitle()
{
	char szLang[MAX_PATH]	= { 0, };
#ifdef __LANG_1013
	sprintf( szLang, CLangMan::GetInstance()->GetLangData( ::GetLanguage() )->szTitle );
#else	// __LANG_1013
	switch( ::GetLanguage() )
	{
		case 0:	sprintf( szLang, "Korean" );	break;
		case 1:	sprintf( szLang, "English" );	break;
		case 2:	sprintf( szLang, "Japanese" );	break;
		case 3:	sprintf( szLang, "Chinese" );	break;
		case 4:	sprintf( szLang, "Thailand" );	break;
		case 5:	sprintf( szLang, "Taiwan" );	break;
		default:	break;
	}
#endif	// __LANG_1013

	char szTitle[256];
	sprintf( szTitle, "%s(%d)-%s", g_szTitle, g_uKey, szLang );
	SetWindowText( g_hMainWnd, szTitle );
}

BOOL Script( LPCSTR lpszFileName )
{
#ifdef __ANTIHACK
	if( lpszFileName == g_szINI )
	{
#endif
	g_eLocal.SetState( EVE_RESPAWN, 1 );

	CScanner s;
	if( s.Load( lpszFileName ) == FALSE)
	{
		Error("Fail to open file - %s", lpszFileName );
		return FALSE;
	}

	s.GetToken();
	while( s.tok != FINISHED )
	{
		if( s.Token == "ResourceFolder" )
		{
			s.GetToken();
			if( !SetCurrentDirectory( s.Token ) )
			{
				Error( "Folder not found, %s", s.Token );
				return FALSE;
			}
		}
		else if( s.Token == "Key" )
		{
			g_uKey		 = (DWORD)s.GetNumber();
#ifdef __S8_SERVER_PORT
			g_uIdofMulti = g_uKey % 100;
#else // __S8_SERVER_PORT
			g_uIdofMulti = g_uKey / 100;
#endif // __S8_SERVER_PORT
		}
		else if( s.Token == "Core" )
		{
			s.GetToken();
			strcpy( g_szCoreAddr, s.Token );
		}
		else if( s.Token == "DB" )
		{
			s.GetToken();
			strcpy( g_szDBAddr, s.Token );
		}
		else if( s.Token == "Account" )
		{
			s.GetToken();
			/*
		#ifdef __GIFTBOX0213
			lstrcpy( s_szAccountAddr, s.Token );
		#endif	// __GIFTBOX0213
		*/
		}
		else if( s.Token == "Heartbeat" )
		{
			s.GetToken();
			strcpy( g_sHeartbeat, s.Token );
		}
		else if( s.Token == "18" )
		{
			g_eLocal.SetState( EVE_18, 1 );		// 18세 서버 
		}
		else if( s.Token == "PK" )
		{
			g_eLocal.SetState( EVE_PK, 1 );
		}
		else if( s.Token == "PKCOST" )
		{
			g_eLocal.SetState( EVE_PKCOST, 1 );
		}
		else if( s.Token == "STEAL" )
		{
			g_eLocal.SetState( EVE_STEAL, 1 );				
		}
		else if (s.Token == "GUILDBANK")
		{
			g_eLocal.SetState( ENABLE_GUILD_INVENTORY, 1 );
		}
		else if( s.Token == "GUILDWAR" )
		{
			g_eLocal.SetState( EVE_GUILDWAR, 1 );
		}
		else if( s.Token == "DROPITEM_REMOVE" )
		{
			g_eLocal.SetState( EVE_DROPITEMREMOVE, 1 );
		}			
		else if( s.Token == "SCHOOL" )
		{
			//g_eLocal.SetState( EVE_SCHOOL, 1 );
		}
		else if( s.Token == "GUILDCOMBAT")
		{
			g_eLocal.SetState( EVE_GUILDCOMBAT, 1 );
		}
		else if( s.Token == "WORMON" )
		{
			g_eLocal.SetState( EVE_WORMON, 1 );
		}
		else if( s.Token == "respawn" )
		{
			g_eLocal.SetState( EVE_RESPAWN, (BYTE)s.GetNumber() );
		}
#ifdef __S_RECOMMEND_EVE
		else if( s.Token == "RECOMMEND" )
		{
			g_eLocal.SetState( EVE_RECOMMEND, 1 );
		}
#endif // __S_RECOMMEND_EVE

#if __VER >= 11 // __GUILD_COMBAT_1TO1
		else if( s.Token == "GUILDCOMBAT1TO1" )
		{
			g_eLocal.SetState( EVE_GUILDCOMBAT1TO1, 1 );
		}
#endif // __GUILD_COMBAT_1TO1

#ifdef __JEFF_11_4
		else if( s.Token == "ARENA" )
		{
			g_eLocal.SetState( EVE_ARENA, 1 );
		}
#endif // __JEFF_11_4

#if __VER >= 12 // __SECRET_ROOM
		else if( s.Token == "SECRETROOM" )
		{
			g_eLocal.SetState( EVE_SECRETROOM, 1 );
		}
#endif // __SECRET_ROOM
#if __VER >= 13 // __RAINBOW_RACE
		else if( s.Token == "RAINBOWRACE" )
		{
			g_eLocal.SetState( EVE_RAINBOWRACE, 1 );
		}
#endif // __RAINBOW_RACE

#ifdef __CONSIGNMENT_OLD
		else if (s.Token == "AUCTIONHOUSE")
		{
			g_eLocal.SetState( EVE_AUCTIONHOUSE, 1 );
		}
#endif

#ifdef __NO_TRADE
        else if ( s.Token == "NO_TRADE")
        {
            g_eLocal.SetState( EVE_NO_TRADE, 1 );
        }
#endif

#ifdef __ONLYCONTTRADE
else if( s.Token == "TRADECONT")
{
conts.push_back(s.GetNumber());
g_eLocal.SetState(EVE_CONTTRADE, 1) ;
}
#endif

		s.GetToken();
	}
#ifdef __ANTIHACK
	}
	else if(lpszFileName == g_szINIg)
	{
			CScanner s;
				//std::cout << "Antihack.ini loading.." << endl;
	if( s.Load( lpszFileName ) == FALSE)
	{
		std::cout << "Fail to open file" << endl;
		Error("Fail to open file - %s", lpszFileName );
		return FALSE;
	}

	s.GetToken();

	while( s.tok != FINISHED )
	{
		 if( s.Token == "ChatOff" )
		 {
			 g_eLocal.SetState(EVE_CHATOFF, 1);
			 	 std::cout << "Chat Off loaded" << endl;
			
		 }
		 else if( s.Token == "speedhack")
		 {
			 g_eLocal.SetState(EVE_SPEEDOFF, 1);
			 std::cout << "Speed Awake detection loaded" << endl;
			
		 }
		 else if( s.Token == "CheatEngine")
		 {
			 g_eLocal.SetState(EVE_CHEATENGINE, 1);
			 std::cout << "Cheat Engine detection loaded" << endl;
			
		 }
		 else if( s.Token == "HACKER")
		 {
			 g_eLocal.SetState(EVE_HACKER, 1);
			 std::cout << "Hack detection was successful loaded" << endl;
			
		 }
		 else if( s.Token == "GM_TRADE")
		 {
			 g_eLocal.SetState(EVE_GMTRADE, 1);
			 std::cout << "Game Master Trade Blocked" << endl;
			
		 }
		 	s.GetToken();
	}

	}
#endif // __ANTIHACK
	return TRUE;
}
