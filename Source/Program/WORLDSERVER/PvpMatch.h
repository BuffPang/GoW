#ifndef __PVP_MATCH____HEADER
#define __PVP_MATCH____HEADER


#ifdef __ARENA_SEASON
#include "ArenaSeason.h"
#endif

#ifdef __PVP_MATCH
typedef struct __PVPMATCHDATA
{
	DWORD m_dwTickRespawn;
	int nTeam;
	int nKills;
	int nDeads;
	int nSpree;
#ifdef __PVP_MATCH_FLAG
	int nBaseFlags;
	int nBackFlags;
#endif
	__PVPMATCHDATA()
	{
		nTeam = -1;
		m_dwTickRespawn = NULL_ID;
		nKills = 0;
		nDeads = 0;
		nSpree = 0;
#ifdef __PVP_MATCH_FLAG
		nBaseFlags = 0;
		nBackFlags = 0;
#endif
	}
} PVPMATCHDATA, *PPVPMATCHDATA;

#ifdef __PVP_MATCH_REV
typedef struct __POSITIONSETTING
{
	D3DXVECTOR3 vPos[2];
	DWORD dwWorldId;
	CString strConfigFileName;
}POSITIONSETTING, *PPOSITIONSETTING;
#endif // __PVP_MATCH_REV

typedef struct __PVPMATCHPROP
{
#ifdef __PVP_MATCH_REV
	vector<PPOSITIONSETTING> vecPositionSetting;
#else // __PVP_MATCH_REV
	int nMinLevel;
	int nMaxLevel;
	int nReqEntryStart;
	int nEndTime;
	DWORD dwWorldId;
	D3DXVECTOR3 vPos[2];
	CString strConfigFileName;
#endif // __PVP_MATCH_REV
} PVPMATCHPROP, *PPVPMATCHPROP;


/*	Class CPvpMatch
 *	Base Class for every 
 *	new pvp event
 *	just an interface!
 */
#define PLAYER_LOOP(x) map<u_long,PPVPMATCHDATA>::iterator it = m_mapPlayer[x].begin(); it != m_mapPlayer[x].end(); ++it 
#define PLAYER_LOOP1 map<u_long,PPVPMATCHDATA>::iterator it = m_mapPlayer[0].begin(); it != m_mapPlayer[0].end(); ++it
#define PLAYER_LOOP2 map<u_long,PPVPMATCHDATA>::iterator it = m_mapPlayer[1].begin(); it != m_mapPlayer[1].end(); ++it
class CPvpMatch
{
// match state enumeration
public:
	enum { STATE_QUEUE, STATE_START, STATE_END, STATE_WAIT, STATE_EMPTY, STATE_CREATE };
	enum { TEAM_BLUE, TEAM_RED, TEAM_BOTH };

protected:
#ifdef __PVP_MATCH_REV
	int m_nReqEntryStart;
	int m_nEndTime;
	int m_nMinLv;
	int m_nMaxLv;
	PPOSITIONSETTING m_pPositionSetting;
#endif

	map<u_long,PPVPMATCHDATA>	m_mapPlayer[2]; // team blue and team red
	//vector<BOOL>				m_vecTeam[2];
	DWORD	m_dwMatchType;
	DWORD	m_dwMatchId;
	int		m_nState;
	DWORD	m_dwTickWait;
	DWORD	m_dwTickEnd;
	int		m_nLayer;
	int		m_nWinner;
public:
	CPvpMatch();
	virtual ~CPvpMatch();
	virtual void LoadProp(){}
	virtual void Init();
	// processes match
	BOOL Process();
	BOOL ProcessQueue();
	virtual BOOL ProcessStart();
	virtual BOOL ProcessEnd();
	BOOL ProcessWait();
	virtual BOOL ProcessRespawn();
	virtual void ProcessDead(CUser *pAttacker, CUser *pDead);
	virtual void ProcessNPCDie(CMover *pAttacker, DWORD dwObjId){ return; }
	virtual void InitializeWaitState();
	virtual void InitializeMatch();

#ifndef __PVP_MATCH_REV
	PPVPMATCHPROP GetProp();
#endif // __PVP_MATCH_REV

	virtual bool IsEndCondition();
	virtual void EndMatch();
	virtual int GetWinner(){ return m_nWinner; }

	bool IsPossiblePlayer(u_long idPlayer);

	DWORD GetType(){ return m_dwMatchType; }
	void SetType(DWORD dwType){ m_dwMatchType = dwType; }
	void SetMatchId(DWORD dwId){ m_dwMatchId = dwId; }
	int	GetState(){ return m_nState; }
	int GetTeam( u_long idPlayer );
	void TeleportToSpawn( CUser *pUser );

#ifdef __PVP_MATCH_REV
	bool IsEntryAllowed(CUser *pUser);
	bool AddPlayer(CUser *pUser);
	bool AddParty(CParty *pParty);

#else // __PVP_MATCH_REV
	bool AddPlayer(CUser *pUser, int nSlot = -1);
#endif // __PVP_MATCH_REV
	virtual void RemovePlayer(CUser *pUser);
	virtual void Empty();
	bool CreateLinkMap(int nLayer);
	void AddCaption(int nTeam, LPCTSTR strCaption, ...);

	int GetSpace();
#ifndef __PVP_MATCH_REV
	int GetFreePartySpace(int *nSlot);
#endif // __PVP_MATCH_REV

	PPVPMATCHDATA FindPlayerData(u_long idPlayer);

	virtual void OnEvent(CMover *pMover, DWORD dwId, DWORD dwMessage = MESSAGE_NONE){ }

	void UpdatePlayerCount();

	virtual void AddData(CUser *pUser = NULL);
	virtual void Serialize(CAr &ar);
	virtual void SerializePlayerData(CAr &ar);
	virtual void AddKillCount(u_long idPlayerAttack, u_long idPlayerDead);

	void CreatePvpParty();

	void Revive(PPVPMATCHDATA pData, CUser *pUser);

	void SetState(int nState);

	virtual void Spawn(){}

	void Queue(){ m_nState = STATE_QUEUE; }

	void AddBlock(CAr &ar);

#ifdef __PVP_MATCH_REV
	int GetEndTime(){ return m_nEndTime; }
	int GetReqEntryStart(){ return m_nReqEntryStart; }
	PPOSITIONSETTING GetPositionSet(){ return m_pPositionSetting; }
	int GetMinLv(){ return m_nMinLv; }
	int GetMaxLv(){ return m_nMaxLv; }

	void SetLevelRange(int nMin, int nMax) { m_nMinLv = nMin; m_nMaxLv = nMax; }
	void SetEndTime( int nEndTime ) { m_nEndTime = nEndTime; }
	void SetPositionSetting(PPOSITIONSETTING pSet) { m_pPositionSetting = pSet; }
	void SetReqEntryStart(int nReqEntryStart) { m_nReqEntryStart = nReqEntryStart; }
#endif

	int GetLayer(){ return m_nLayer; }
};

#ifdef __PVP_MATCH_DM

class CPvpMatchDM : public CPvpMatch
{
private:
	//Member

	//~Member
public:
	//Methods
	//virtual int GetWinner();
	virtual void EndMatch();
	//~Methods
};

#endif

#ifdef __PVP_MATCH_LMS
class CPvpMatchLMS : public CPvpMatch
{
private:
	//Member

	//~Member
public:
	//Methods
	virtual bool IsEndCondition();
	virtual void EndMatch();
	virtual BOOL ProcessRespawn();
	//~Methods
};
#endif

#ifdef __PVP_MATCH_TD


typedef struct __TOWERDATA
{
	CObj *pObj;
	DWORD dwMonsterId;
	int nTeam;
	bool bAlive;
	D3DXVECTOR3 vPos;
	__TOWERDATA()
	{
		dwMonsterId = NULL_ID;
		pObj = NULL;
		nTeam = -1;
		bAlive = false;
		vPos = D3DXVECTOR3(0,0,0);
	}
} TOWERDATA, *PTOWERDATA;

class CPvpMatchTD : public CPvpMatch
{
private:
	//Member
	vector<PTOWERDATA>	m_vecTower;
	//~Member
public:
	//Methods
	CPvpMatchTD();
	virtual ~CPvpMatchTD();

	virtual void LoadProp();
	virtual void ProcessNPCDie(CMover *pAttacker, DWORD dwObjId);
	virtual bool IsEndCondition();
	virtual void EndMatch();

	virtual void Spawn();
	//~Methods
};
#endif
#ifdef __PVP_MATCH_FLAG
typedef struct __FLAGDATA
{
	D3DXVECTOR3 vPos;
	CCommonCtrl *pCtrl;
	int nTeam;
	DWORD dwInternId;
	DWORD dwData;
	__FLAGDATA()
	{
		vPos = D3DXVECTOR3(0,0,0);
		pCtrl = NULL;
		nTeam = -1;
		dwInternId = NULL_ID;
		dwData = NULL_ID;
	}
} FLAGDATA, *PFLAGDATA;

class CPvpMatchFLAG: public CPvpMatch
{
protected:
	//Member
	vector<PFLAGDATA> m_vecFlag;
	DWORD	m_dwFlagCtrlId[2];
	//~Member
public:
	//Methods
	CPvpMatchFLAG();
	virtual ~CPvpMatchFLAG();
	
	virtual void LoadProp();
	virtual void Spawn();
	virtual void Spawn(PFLAGDATA pData);
	virtual void ProcessDead(CUser *pAttacker, CUser *pDead);

	virtual void Serialize(CAr &ar);
	
	void SerializeFlagData(CAr &ar);

	bool IsValidFlag(int nTeam, DWORD dwObjid);
	void AddFlagCaption(int nTeam, CString strName);
	void AddFlagCoolTime(CUser *pUser,DWORD objidCtrl,DWORD dwTime);
	void AddFlagCancelCoolTime(DWORD objidCtrl,DWORD objidMover,DWORD dwIntern);
	void CancelCoolTime(CMover *pMover);
	void AddFlagPoints(u_long idPlayer,bool bBack = false);

	//~Methods

};

#ifdef __PVP_MATCH_HTL

class CPvpMatchHTL: public CPvpMatchFLAG
{
private:
	//Member
	DWORD	m_dwTickUlti;
	//~Member
public:
	//Methods
	CPvpMatchHTL();
	
	virtual bool IsEndCondition();
	virtual void EndMatch();
	virtual void OnEvent(CMover *pMover, DWORD dwId, DWORD dwMessage = MESSAGE_NONE);

	void AddFlagTeam(DWORD dwIntern,int nTeam);
	void AddUltimatum();
	//~Methods
};

#endif //__PVP_MATCH_HTL

#ifdef __PVP_MATCH_CTF

class CPvpMatchCTF: public CPvpMatchFLAG
{
private:
	//Member
	int			m_nTouchdown[2];
	//~Member
public:
	//Methods
	CPvpMatchCTF();

	virtual void EndMatch();
	virtual void OnEvent(CMover *pMover, DWORD dwId, DWORD dwMessage = MESSAGE_NONE);
	virtual void ProcessDead(CUser *pAttacker, CUser *pDead);
	virtual void Spawn();
	virtual void Serialize(CAr &ar);
	virtual BOOL ProcessRespawn();
	virtual BOOL ProcessStart();

	void ProcessFlagPosition();
	void FlagToEnemiesBase(CUser *pUser);

	void AddMoverFlag(CMover *pMover, BOOL bTouchDown = FALSE);
	void AddFlagPosition(PFLAGDATA pData);

	void DropFlag(CUser *pUser);
	//~Methods
};

#endif

#endif // __PVP_MATCH_FLAG

#ifdef __ARENA_SEASON

class CPvpMatchArena : public CPvpMatchLMS
{
public:
	CPvpMatchArena();
	virtual void EndMatch();

	bool AddTeam(CParty *pParty);
	virtual void RemovePlayer(CUser *pUser);
};

#endif // __ARENA_SEASON

/*	Class CPvpMatchMng
 *	Class Manages every pvp match
 *	Process method is called in threadmng
 */
#define MATCH_LOOP map<DWORD,CPvpMatch*>::iterator it = m_mapMatches.begin(); it != m_mapMatches.end(); ++it
class CPvpMatchMng
{
private:
	map<DWORD,CPvpMatch*>	m_mapMatches;
	map<DWORD,PVPMATCHPROP> m_mapMatchProp;
	bool m_bOpen;
	int m_nError;
#ifdef __PVP_MATCH_REV
	vector<u_int> m_vecReqEntryTable;
	vector<u_int> m_vecEndTimeTable;
#endif // __PVP_MATCH_REV

	DWORD m_dwIdCounter;

	//singleton definition, static instance
	CPvpMatchMng();
	~CPvpMatchMng();
public:
	static CPvpMatchMng *Instance(){ static CPvpMatchMng instance; return &instance; }

	bool ValidateProp(PVPMATCHPROP &pvpProp);
	BOOL Load();
	// Process function, processes every single match
	BOOL Process();
	void ProcessDead(CUser *pAttacker, CUser *pDead);
	void ProcessNPCDie(CMover *pAttacker, DWORD dwObjDead);
	DWORD IsPossibleMatchPlayer(u_long idPlayer);
	bool IsMatchLayer(DWORD dwWorld, int nLayer);
	DWORD GenerateMatchId();
#ifdef __PVP_MATCH_REV
	void GetQueueingList(CAr & ar);
	CPvpMatch *AddMatch(CUser *pUser, DWORD dwMatchType, int nReqEntryStart, int nEndTime, int nMinLv, int nMaxLv, DWORD dwWorldId);
	bool AddPlayer(CUser *pUser, DWORD dwMatchId);
	bool AddParty(CParty *pParty, DWORD dwMatchId);
	
	void SerializeMatchCreateInfo( CAr & ar );
#else // __PVP_MATCH_REV
	CPvpMatch *FindQueueingMatch(DWORD dwMatchType);
	CPvpMatch *AddMatch(DWORD dwMatchType);
	bool AddPlayer(CUser *pUser, DWORD dwMatchType);
	bool AddParty(CParty *pParty, DWORD dwMatchType);
#endif // __PVP_MATCH_REV
#ifdef __ARENA_SEASON
	bool EnqueueArenaTeam(CParty *pParty);
#endif

	void RemovePlayer(CUser *pUser);

	bool EntryAllowed(CUser *pUser, DWORD dwMatchType, bool bParty = false);
	PPVPMATCHPROP GetProp(DWORD dwMatchType);

	void RemoveMatch(DWORD dwMatchId);

	CPvpMatch *GetMatch(DWORD dwMatchId);

	void OnEvent(CMover *pMover, DWORD dwId, DWORD dwMessage);

	int GetLastError();
};
#endif // __PVP_MATCH
#endif // __PVP_MATCH____HEADER