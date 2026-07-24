#pragma once

#ifdef __SYS_LOTTERY

typedef struct tagROULETTEPRICE
{
	DWORD dwItemId;
	DWORD dwProbability;
}ROULETTEPRICE;

class CRoulette
{
private:
	ROULETTEPRICE m_arPriceList[12];
	int m_nDaysNext;

	CRoulette();
public:
	static CRoulette *Instance();
	BOOL Load();
	void SerializePriceList(CAr & ar);
	DWORD GetRandomPrice();

	int GetDelay(){ return m_nDaysNext; }
};

typedef struct tagSCRATCHCARDPRICE
{
	DWORD dwItemId;
	short nItemCount;
	DWORD dwProbability;
}SCRATCHCARDPRICE;
class CScratchCard
{
private:
	map<DWORD, vector<SCRATCHCARDPRICE*> > m_mapPriceList;

	CScratchCard();
	~CScratchCard();
public:
	static CScratchCard *Instance();
	BOOL Load();
	void GetRandomScratchPrice(DWORD dwScratchId, PDWORD pPrice,PDWORD pCount);
};

#endif // __SYS_LOTTERY