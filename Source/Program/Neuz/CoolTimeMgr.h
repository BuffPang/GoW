#pragma once

#ifdef __TIMER

typedef struct tagDUNGEON_COOLTIME
{
	DWORD dwWorldId;
	DWORD dwCoolTime;
} DUNGEON_COOLTIME;

class CCoolTimeMgr
{
private:
	vector<DUNGEON_COOLTIME*> m_vecDungeonCoolTime;
#ifdef __PLAYER_WAR
	DWORD m_dwNextPlayerSiege;
#endif // __PLAYER_WAR
	DWORD m_dwNextGuildWar;

	CCoolTimeMgr();
	~CCoolTimeMgr();
public:
	static CCoolTimeMgr *Instance();

	void Clear();

	HANDLE FirstDCD(LPDWORD pWorldId, LPDWORD pCoolTime);
	bool NextDCD(HANDLE hFindDungeon, LPDWORD pWorldId, LPDWORD pCoolTime);
	void FindClose(HANDLE hFindDungeon);

	DWORD GetNextGuildWarTime();
#ifdef __PLAYER_WAR
	DWORD GetNextPlayerSiegeTime();
#endif // __PLAYER_WAR
	void Serialize(CAr & ar);

	void UpdateDungeonCoolTime(DWORD dwWorldId, DWORD dwCoolTime);
	void UpdateGuildWarTime(DWORD dwNextGuildWar);
#ifdef __PLAYER_WAR
	void UpdatePlayerSiegeTime(DWORD dwNextPlayerSiege);
#endif // __PLAYER_WAR
};

#endif // __TIMER