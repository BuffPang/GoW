#include "StdAfx.h"
#include "OnlineExp.h"

BOOL COnlineExp::LoadScript( LPCTSTR lpszFileName )
{
		//从文件载入
	//CScanner s;
	CScript s;
	if( !s.Load( lpszFileName) ) 
		return FALSE;
	//Clear();//先清除
	m_bOpen = FALSE;//初始化时先不开放
	//////////////////////////////////////////////////////////////////////////
	//先获取基本配置
	/*
	dwSelltime	86400
	dwSellLevel	60
	dwSellChargePercent 1
	dwBuyLevel	20
	*/
	//////////////////////////////////////////////////////////////////////////
	s.GetToken();
	while (s.tok != FINISHED)
	{
		if (s.Token == "nTime")
		{
			m_nTime = s.GetNumber();
		}else if (s.Token == "nMinLevel")
		{
			m_nMinLevel = s.GetNumber();
		}else if (s.Token == "nGold")
		{
			m_nGold = s.GetNumber();
		}else if (s.Token == "nInterval")
		{
			m_nInterval = s.GetNumber();
		}else if (s.Token == "chType")
		{
			m_chType = (byte)s.GetNumber();
		}else if (s.Token == "nPercent")
		{
			m_fPercent = s.GetFloat();
		}else if (s.Token == "nBase")
		{
			m_nBaseValue = s.GetNumber();
		}
		s.GetToken();
	}
	if (m_chType != 1 && m_chType != 2)
	{
		return FALSE;
	}
	if (m_nInterval < 1)
	{
		return FALSE;
	}
	m_bOpen = TRUE;
	return TRUE;
}


__int64 COnlineExp::GetExp( CUser* pUser )
{
	if (m_chType == 1)
	{
		return m_nBaseValue;
	}else{
		return 0;
	}
	return 0;
}

