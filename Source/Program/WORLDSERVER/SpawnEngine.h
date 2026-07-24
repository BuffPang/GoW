#ifndef __SPAWNENGINE_H
#define __SPAWNENGINE_H

#ifdef __ALCHEMY

class CSpawnEngine
{
	DWORD m_dwWaitTime;
	vector<CCommonCtrl*> m_ctrlVec;
	vector<DWORD> m_ctrlTime;

	CSpawnEngine();
	~CSpawnEngine();
	static CSpawnEngine *GetInstance();
	void LoadScript();
	void Process();
}

#endif

#endif