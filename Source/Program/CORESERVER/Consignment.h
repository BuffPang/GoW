#ifndef __CONSIGNMENT__H
#define __CONSIGNMENT__H
#ifdef __CONSIGNMENT

#include "ar.h"

class CConsignmentMng
{
private:
	map<DWORD,char*> m_mapItems;
	
	CConsignmentMng();
	~CConsignmentMng();

public:
	static CConsignmentMng *Instance();

	void AddItem(DWORD dwSEQ);
	void RemoveItem(DWORD dwSEQ);
	void OpenItem(DWORD dwSEQ);
	bool IsBuyable(DWORD dwSEQ);
#ifdef __MERCHANT_AGREEMENT
	void LockItem(DWORD dwSEQ, BOOL bLock);
#endif

	void Serialize(CAr &ar);
};

#endif // __CONSIGNMENT
#endif // __CONSIGNMENT__H