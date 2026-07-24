#ifndef __CONSIGNMENT__H__
#define __CONSIGNMENT__H__
#ifdef __CONSIGNMENT
#include "piercing.h"

#ifndef __DBSERVER
#ifdef __MERCHANT_AGREEMENT
#define MAX_SALES		3
#define MAX_SALES_MA	50
#elif defined __VIP
#define MAX_SALES		25
#define MAX_SALES_VIP	25
#else
#define MAX_SALES 50
#endif
enum CONS_ACTIONS
{
	CONS_ADDITEM, 
	CONS_REMOVEITEM, 
	CONS_BUYITEM,
	CONS_PAYOUT,
	CONS_SEARCH,
	CONS_REGISTERED,
	CONS_SOLD
};
typedef struct _CONSIGNMENTSEARCH{
	bool bNormal;
	bool bUnique;
	bool bUltimate;
	bool bBaruna;
	char nLvMin;
	char nLvMax;
	char nAbilityMax;
	char nAbilityMin;
	char szName[32];
	UINT nPage;
	DWORD dwFilter;
	bool bType1;
	bool bSearchSensitive;
} ConsignmentSearch;
#endif

class CConsignmentItem
{
private:
	DWORD m_dwSEQ;
#ifdef __WORLDSERVER
	char m_chState;
#endif // not defined __WORLDSERVER
	u_long m_idPlayer;
	DWORD m_dwItemId;
	BYTE m_byFlag;
	USHORT m_nOption;
	USHORT m_nResistOpt;
	BYTE m_byResist;
	__int64 m_iRandomOpt;
	CTime	m_tmEnd;
	UINT m_nPrice;
	CPiercing m_piercing;
	int m_nCount;
	CPet *m_pPet;
	BOOL m_bTransformVisPet;
	BOOL m_bCharged;
#ifdef __MODEL_CHANGE
	DWORD m_dwLook;
#endif
#ifdef __WEAPON_LEVELING
	DWORD	m_dwWeaponExp;
	int		m_nWeaponLevel;
#endif
#ifdef __OLD_NEW_GLOW_V2
	BOOL	m_bGlowNew;
#endif//__SWITCH_GLOW_OLDNEW

#ifdef __CONSIGNMENT_CURRENCY
	char	m_chCurrency;		// N normal, P perin, C chips
#endif
public:
	CConsignmentItem();
#ifdef __WORLDSERVER
	CConsignmentItem(CItemElem *ie);
#endif
	~CConsignmentItem();

	//CConsignmentItem& operator = (CItemElem *ie);

	void	Serialize(CAr &ar);
	u_long	GetVendor()					{ return m_idPlayer; }
	void	SetVendor(u_long ul)		{ m_idPlayer = ul; }
#ifdef __WORLDSERVER
	char	GetState()					{ return m_chState; }
	void	SetState(char ch);
#endif
	DWORD	GetSEQ()					{ return m_dwSEQ; }
	void	SetSEQ(DWORD dw)			{ m_dwSEQ = dw; }
	DWORD	GetItemId()					{ return m_dwItemId; }
	void	SetItemId(DWORD dw)			{ m_dwItemId = dw; }
	BYTE	GetFlag()					{ return m_byFlag; }
	void	SetFlag(BYTE by)			{ m_byFlag = by; }
	USHORT	GetOption()					{ return m_nOption; }
	void	SetOption(USHORT us)		{ m_nOption = us; }
	USHORT	GetResistOpt()				{ return m_nResistOpt; }
	void	SetResistOpt(USHORT us)		{ m_nResistOpt = us; }
	BYTE	GetResist()					{ return m_byResist; }
	void	SetResist(BYTE by)			{ m_byResist = by; }
	__int64 GetRandomOpt()				{ return m_iRandomOpt; }
	void	SetRandomOpt(__int64 i64)	{ m_iRandomOpt = i64; }
	CTime	GetEndTime()				{ return m_tmEnd; }
	void	SetEndTime(CTime tm)		{ m_tmEnd = tm; }
	UINT	GetPrice()					{ return m_nPrice; }
	void	SetPrice(UINT ui)			{ m_nPrice = ui; }
	CPiercing GetPiercing()				{ return m_piercing; }
	void	CopyPiercing(const CPiercing &p){ m_piercing = p; }
	int		GetCount()					{ return m_nCount; }
	void	SetCount(int i)				{ m_nCount = i; }
	CPet	*GetPet()					{ return m_pPet; }
	void	SetPet(CPet *pPet)			{ m_pPet = pPet; }
	BOOL	IsTransformVisPet()			{ return m_bTransformVisPet; }
	void	SetTransformVisPet(BOOL b)	{ m_bTransformVisPet = b;    }
	BOOL	IsCharged()					{ return m_bCharged;	}
	void	SetCharged(BOOL b)			{ m_bCharged = b;		}
#ifdef __MODEL_CHANGE
	DWORD	GetLook()					{ return m_dwLook; }
	void	SetLook(DWORD dw)			{ m_dwLook = dw; }
#endif

#ifdef __WEAPON_LEVELING
	DWORD	GetWeaponExp()				{ return m_dwWeaponExp; }
	void	SetWeaponExp(DWORD dw)		{ m_dwWeaponExp = dw; }
	int		GetWeaponLevel()			{ return m_nWeaponLevel; }
	void	SetWeaponLevel(int n)		{ m_nWeaponLevel = n; }
#endif
#ifdef __OLD_NEW_GLOW_V2
	BOOL	IsGlowNew()					{ return m_bGlowNew; }
	void	SetGlowNew(BOOL b = TRUE)	{ m_bGlowNew = b; }
#endif//__SWITCH_GLOW_OLDNEW
#ifdef __CONSIGNMENT_CURRENCY
	char	GetCurrency()				{ return m_chCurrency; }
	void	SetCurrency(char c)			{ m_chCurrency = c;    }
#endif
};

#ifdef __CLIENT
typedef struct _CONSIGNMENTPAGE{
	char cCount;
	CConsignmentItem *consItems;
} ConsignmentPage;

#endif //__CLIENT

#ifdef __WORLDSERVER
class CConsignmentMng{
private:
	map<DWORD, CConsignmentItem*> m_mapItems; // map dwSEQ & ItemInfo
	vector<DWORD> m_vecVendibleWorlds;
	int m_nSaleHour;
	int m_nTaxRate;
	int m_nQueryIntervalTick;
	clock_t tmQuery;
	bool m_bOpened;

	CConsignmentMng();
	~CConsignmentMng();
public:
	static CConsignmentMng *Instance()
	{
		static CConsignmentMng _Instance;
		return &_Instance;
	}

	bool			IsOpened(){ return m_bOpened; }
	void			Open(bool b = true){ m_bOpened = b; }
	bool			Load();
	void			Process();
	bool			Search( CUser *pRequest, ConsignmentSearch &srch );
	void			CleanUp();

	CConsignmentItem *GetItem(DWORD dwSEQ);
	bool			RemoveItem(CConsignmentItem *pItem, bool bSend = true);
	bool			RemoveItem(CUser *pVendor, DWORD dwSEQ);
	void			RemoveItemCore(DWORD dwSEQ);
	void			RemoveAllItem(u_long idPlayer);
	bool			BuyItem(CUser *pBuyer, DWORD dwSEQ, DWORD *pItemId);
	bool			Remove(DWORD dwSEQ);
	bool			Remove(CConsignmentItem *pItem);
#ifdef __CONSIGNMENT_CURRENCY
	bool			AddItem(DWORD dwItemId, UINT nPrice, int nCount, CUser *pVendor, char chCurrency);
#else
	bool			AddItem(DWORD dwItemId, UINT nPrice, int nCount, CUser *pVendor);
#endif
	bool			AddItem(CConsignmentItem *pItem);
	bool			AddItemCore(CConsignmentItem *pItem);
	bool			PayMoney(CUser *pVendor, DWORD dwSEQ = NULL_ID);
	bool			PayMoneyItem(CUser *pVendor, DWORD dwSEQ);
	bool			GetRegisteredItems( CUser *pVendor );
	bool			GetSoldItems( CUser *pVendor );
#ifdef __MERCHANT_AGREEMENT
	void			Lock(u_long idPlayer);
	void			UnLock(u_long idPlayer);
	void			LockItem(DWORD dwSEQ, BOOL bLock);
#endif

	void			Serialize(CAr &ar);
	void			Save();
	void			SaveItem(DWORD dwSEQ);

	bool			IsVendibleWorld(DWORD dwWorld);
};


#define g_pConsMng CConsignmentMng::Instance()
#endif

#endif //__CONSIGNMENT
#endif // __CONSIGNMENT__H__