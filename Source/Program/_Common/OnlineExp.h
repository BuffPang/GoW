#ifndef _ONLINE_EXP_H
#define _ONLINE_EXP_H

class COnlineExp
{
public:
	COnlineExp(){m_nGold = m_nBaseValue = m_nMinLevel = m_nTime = m_nInterval = 0;m_bOpen = FALSE;m_fPercent = 0.0f;}
	~COnlineExp(){}
private:
	int m_nGold;//需要多少钱
	int m_nTime;//泡多久s
	int m_nInterval;//每次获取经验间隔s
	int m_nMinLevel;//最小等级
	BOOL m_bOpen;
	//////////////////////////////////////////////////////////////////////////
	byte m_chType;//经验增加类型
	FLOAT m_fPercent;//百分比类型
	int m_nBaseValue;//固定数值类型
public:
	BOOL LoadScript(LPCTSTR lpszFileName);
	BOOL IsOpen(){return ((m_nTime > 0 && m_bOpen) ? TRUE : FALSE);}
	int GetNeedGold(){return m_nGold;}
	int GetTime(){return m_nTime;}
	int GetInterval(){return m_nInterval;}
	int GetMinLevel(){return m_nMinLevel;}
	__int64 GetExp(CUser* pUser);
};
#endif