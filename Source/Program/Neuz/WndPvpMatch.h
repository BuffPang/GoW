#pragma once

#ifdef __ARENA_SEASON
#include "ArenaSeason.h"

#include "PlayerData.h"
#include "WndWeaponMerge.h" // confirm wnd
#endif // __ARENA_SEASON

#ifdef __PVP_MATCH

typedef struct __PVPMATCHPROP
{
	int nMinLevel;
	int nMaxLevel;
	int nReqEntryStart;
#ifdef __PVP_MATCH_REV
	DWORD dwType;
	int nPlayerCount;
	DWORD dwMatchId;
#endif // __PVP_MATCH_REV
	int nEndTime;
	DWORD dwWorldId;
} PVPMATCHPROP, *PPVPMATCHPROP;


class CWndPvpMatchRanking: public CWndNeuz
{
private:
	//Members
	vector<PPVPMATCHDATA> *m_pvecData;
	bool m_bFlagMatch;
	//~Members
public:
	//Methods
	CWndPvpMatchRanking();
	virtual void OnInitialUpdate();
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnDestroy();
	virtual void OnDraw(C2DRender *p2DRender);
private:
	void TxtDump();
	//~Methods
};
class CWndPvpMatchQueue: public CWndNeuz
{
private:
	//Members
	int m_nPointCount;
	clock_t m_tmTimeOut;
public:
	static int m_nMaxPlayer;
	//~Members
public:
	//Methods
	CWndPvpMatchQueue();

	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnInitialUpdate();
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual void OnDraw(C2DRender *p2DRender);
	virtual BOOL Process();
	//~Methods
};

#ifdef __PVP_MATCH_REV
class CWndPvpMatchCreate: public CWndNeuz
{
private:
	CWndComboBox *m_pComboType;
	CWndComboBox *m_pComboTime;
	CWndComboBox *m_pComboWorld;
	CWndComboBox *m_pComboPlayer;
	CWndEdit	 *m_pEditMinLv;
	CWndEdit	 *m_pEditMaxLv;

	map<DWORD,vector<DWORD> > m_mapAvailableWorlds;
public:
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnInitialUpdate();
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);

	void SerializeMatchData(CAr & ar);
};
class CWndPvpMatch: public CWndNeuz
{
private:
	//Members
	bool m_bUpperCase;
	CWndListBox *m_pListQueueing;
	CWndButton *m_pBtnJoin;
	CWndButton *m_pBtnJoinAsParty;
	CWndPvpMatchCreate *m_pWndCreateMatch;
	vector<PPVPMATCHPROP> m_vecQueueing;
	//~Members
public:
	//Methods
	CWndPvpMatch();
	virtual ~CWndPvpMatch();
	
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);

	virtual void OnInitialUpdate();
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual BOOL Process();

	void SerializeQueueingMatches(CAr &ar);
	void Clear();

	vector<PPVPMATCHPROP> *GetQueueingMatches(){ return &m_vecQueueing; }
	//~Methods
};
#else // __PVP_MATCH_REV
class CWndPvpMatch: public CWndNeuz
{
private:
	//Members
	int m_nSelIdx;

	CWndButton	*m_pBtnJoin;
	CWndButton	*m_pBtnJoinAsParty;
	CWndListBox *m_pListTypes;
	LPWNDCTRL	m_pRenderCtrl;
	PPVPMATCHPROP m_pProp;
	//~Members
public:
	//Methods
	CWndPvpMatch();
	
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);

	virtual void OnInitialUpdate();
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);

	virtual void OnDraw(C2DRender *p2DRender);

	void SerializeMatchData(CAr &ar);
	//~Methods
};
#endif // __PVP_MATCH_REV

#endif // __PVP_MATCH

#ifdef __ARENA_SEASON
class CWndCreateArenaTeam : public CWndNeuz
{
private:
	CWndEdit *m_pEditName;

public:
	CWndCreateArenaTeam();
	
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnInitialUpdate();

	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
};

#ifdef __PVP_INFO
class CWndTeamInviteConfirm : public CWndConfirm
{
public:
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
};

class CWndListTeam : public CWndListBox
{
private:
	PARENATEAM m_pArenaTeam;
public:
	CWndListTeam();
	virtual void OnDraw(C2DRender *p2DRender);

	void SetArenaTeam(PARENATEAM pArenaTeam);
};

class CWndArenaTeam : public CWndNeuz
{
private:
	PARENATEAM m_pArenaTeam;
	CWndListTeam m_wndListTeam;
public:
	CWndArenaTeam();
	virtual ~CWndArenaTeam();

	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnInitialUpdate();
	virtual void OnDraw(C2DRender *p2DRender);
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual BOOL OnCommand(UINT nID, DWORD dwMessage, CWndBase *pWndBase);

	void SetTeam(PARENATEAM pTeam);
	void RenderPlayer(C2DRender *p2DRender, int x, int y, PlayerData *pPlayerData);
	void DeleteArenaTeam();
};
#endif // __PVP_INFO
#endif // __ARENA_SEASON

#ifdef __PVP_INFO
class CWndPvpGeneralInfo : public CWndNeuz
{
private:
	CMover *m_pMover;
public:
	CWndPvpGeneralInfo();

	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnInitialUpdate();
	virtual void OnDraw(C2DRender *p2DRender);

	void SetMover(CMover *pMover);
};

class CWndPvpInfo : public CWndNeuz
{
private:
	CMover *m_pMover;
#ifdef __ARENA_SEASON
	PARENATEAM m_pArenaTeam;
#endif // __ARENA_SEASON
	CWndTabCtrl *m_pTabs;
	CWndPvpGeneralInfo m_wndPvpGeneralInfo;
#ifdef __ARENA_SEASON
	CWndArenaTeam m_wndArenaTeam;
#endif // __ARENA_SEASON

public:
	CWndPvpInfo();

	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnInitialUpdate();
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);

	void SetMover(CMover *pMover);
	void ResetTitle();
#ifdef __ARENA_SEASON
	void SetArenaTeam(PARENATEAM pTeam);
	void DeleteArenaTeam();
#endif // __ARENA_SEASON
};
#endif // __PVP_INFO