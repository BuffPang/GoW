#include "stdafx.h"

#ifdef __CONSIGNMENT

#include "Consignment.h"

CConsignmentMng::CConsignmentMng()
{
	m_mapItems.clear();
}

CConsignmentMng::~CConsignmentMng()
{
	for( map<DWORD,char*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
		SAFE_DELETE(it->second);
	m_mapItems.clear();
}

CConsignmentMng *CConsignmentMng::Instance()
{
	static CConsignmentMng instance;
	return &instance;
}

void CConsignmentMng::AddItem(DWORD dwSEQ)
{
	map<DWORD,char*>::iterator it = m_mapItems.find(dwSEQ);
	if( it != m_mapItems.end() )
	{
		if( *it->second != 'R' )
			return;
		*it->second = 'O';
		return;
	}
	char *pState = new char;
	*pState = 'O';
	m_mapItems.insert(make_pair(dwSEQ,pState));
}
void CConsignmentMng::RemoveItem(DWORD dwSEQ)
{
	map<DWORD,char*>::iterator it = m_mapItems.find(dwSEQ);
	if( it != m_mapItems.end() )
		*(it->second) = 'R';
}
void CConsignmentMng::OpenItem(DWORD dwSEQ)
{
	map<DWORD,char*>::iterator it = m_mapItems.find(dwSEQ);
	if( it != m_mapItems.end() )
		*(it->second) = 'O';
}
bool CConsignmentMng::IsBuyable(DWORD dwSEQ)
{
	map<DWORD,char*>::iterator it = m_mapItems.find(dwSEQ);
	if( it != m_mapItems.end() )
	{
		if( *(it->second) == 'O' )
		{
			*(it->second) = 'B';	// temporary lock item
			return true;
		}
	}
	return false;
}

#ifdef __MERCHANT_AGREEMENT
void CConsignmentMng::LockItem(DWORD dwSEQ, BOOL bLock)
{
	map<DWORD,char*>::iterator it = m_mapItems.find(dwSEQ);
	if( it != m_mapItems.end() )
	{
		if( bLock )
			*it->second = 'L';
		else
			*it->second = 'O';
	}
}
#endif

void CConsignmentMng::Serialize(CAr &ar)
{
	if( ar.IsStoring() )
	{
		if( m_mapItems.empty() )
		{
			ar << (int)0;
			return;
		}
		ar << (int)m_mapItems.size();
		for( map<DWORD,char*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
		{
			ar << it->first << *it->second;
		}
	}else
	{
		for( map<DWORD,char*>::iterator it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
			SAFE_DELETE(it->second);

		m_mapItems.clear();
		int nSize;
		ar >> nSize;
		char *cState = NULL, cTemp;
		DWORD dwSEQ;
		for( int i = 0; i < nSize; ++i )
		{
			cState = new char;
			ar >> dwSEQ >> cTemp;
			*cState = cTemp;
			m_mapItems.insert(make_pair(dwSEQ,cState));
		}
	}
}
#endif