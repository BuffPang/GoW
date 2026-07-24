#ifndef __AUCTION__H
#define __AUCTION__H
#ifdef __CONSIGNMENT_OLD

#define MAX_AUCTIONS	50000
#define	MAX_AUCTIONS_PLAYER 50
#define CASH_VALUE		50
#define	AUCTION_MAX_DAYS 7
#define	AUCTIONHOUSE_EXTEND 5 // Time to extend in minutes


#define	FILTER_ALL			0x00000000 // FILTER ALL
#define FILTER_ARMOR		0x00000001 // IK2_ARMOR + IK2_ARMORETC
#define FILTER_SHIELD		0x00000002 // IK2_ARMOR IK3_SHIELD
#define FILTER_WEAPON		0x00000004 // IK2_WEAPON_MAGIC IK2_WEAPON_DIRECT
#define FILTER_FASHION		0x00000008 // IK2_CLOTHETC + IK2_CLOTH
#define	FILTER_WING_MASK	0x00000010 // IK2_CLOTH IK3_WING
#define	FILTER_CLOAKS		0x00000020 // IK2_CLOTH IK3_CLOAK
#define	FILTER_FLY			0x00000040 // IK2_RIDING 
#define	FILTER_BUFFPETS		0x00000080 // IK2_GENERAL IK3_PET
#define	FILTER_RAISED_PETS	0x00000100 // IK2_GENERAL IK3_EGG
#define	FILTER_JEWELS		0x00000200 // IK2_JEWELRY
#define	FILTER_CARDS		0x00000400 // IK2_MATERIAL IK3_SOCKETCARD2 + IK3_SOCKETCARD
#define	FILTER_BOSS_ORBS	0x00000800 // IK2_SYSTEM IK3_CREATE_MONSTER

#define FILTER_SOCKET		0x00001000 // IK2_MATERIAL IK3_ULTIMATE
#define FILTER_BUFF_ORBS	0x00002000 // IK3_VIS
#define FILTER_BOXES		0x00004000 // IK2_SYSTEM + IK3_SCROLL + XI_SYS_EXPAN01
#define FILTER_HOUSING		0x00008000 // IK1_HOUSING

#define FILTER_HAIRS		0x00010000 // IK2_CLOTHWIG IK3_HAT
#define FILTER_OTHER		0x00020000 
#define FILTER_CUSTOM05		0x00040000 
#define FILTER_CUSTOM06 	0x00080000 

#define FILTER_CUSTOM07		0x00100000 
#define FILTER_CUSTOM08 	0x00200000 
#define FILTER_CUSTOM09 	0x00400000 
#define FILTER_CUSTOM10		0x00800000 

#define FILTER_CUSTOM11 	0x01000000 
#define FILTER_CUSTOM12 	0x02000000
#define FILTER_CUSTOM13 	0x04000000
#define FILTER_CUSTOM14 	0x08000000

#define FILTER_CUSTOM15 	0x10000000
#define FILTER_CUSTOM16 	0x20000000
#define FILTER_FAV			0x40000000
#define FILTER_PLAYER		0x80000000


#define FILTER_TEMPLAR		0x00000002 // JOB_KNIGHT + JOB_KNIGHT_MASTER + JOB_KNIGHT_HERO + JOB_LORDTEMPLER_HERO
#define FILTER_SLAYER		0x00000004 // JOB_BLADE + JOB_BLADE_MASTER + JOB_BLADE_HERO + JOB_STORMBLADE_HERO
#define FILTER_MENTALIST	0x00000008 // JOB_PSYCHIKEEPER + JOB_PSYCHIKEEPER_MASTER + JOB_PSYCHIKEEPER_HERO + JOB_MENTALIST_HERO

#define FILTER_ARCANIST		0x00000010 // JOB_ELEMENTOR + JOB_ELEMENTOR_MASTER + JOB_ELEMENTOR_HERO + JOB_ELEMENTORLORD_HERO
#define FILTER_CRACKSHOOTER	0x00000020 // JOB_RANGER + JOB_RANGER_MASTER + JOB_RANGER_HERO + JOB_CRACKSHOOTER_HERO
#define FILTER_HARLEQUIN	0x00000040 // JOB_JESTER + JOB_JESTER_MASTER + JOB_JESTER_HERO + JOB_WINDLURKER_HERO
#define FILTER_SERAPH 		0x00000080 // JOB_RINGMASTER + JOB_RINGMASTER_MASTER + JOB_RINGMASTER_HERO + JOB_FLORIST_HERO

#define FILTER_FORCEMASTER	0x00000100 // JOB_BILLPOSTER + JOB_BILLPOSTER_MASTER + JOB_BILLPOSTER_HERO + JOB_FORCEMASTER_HERO

struct AUCTIONPROP
{
	CItemElem *pItem;
	int nPrice;
	int nPricePerin;
	int nPriceCash;
	CTime nEnd;
	u_long idPlayer;
	u_long idOffer;
	BOOL bDirectBuy;
	BOOL bBuyable;
	BOOL bExtend;
	char szdescription[128];
	BOOL bMail;
#ifdef __CLIENT
	BOOL bFollow;
	char szPlayer[MAX_NAME];
#endif // __CLIENT
};


class CAuctionManager
{
private:
	CAuctionManager(){ dwSaveTick=0; }
	~CAuctionManager(){ m_mapItems.clear(); }
	CAuctionManager operator=( const &CAuctionManager ){}

	DWORD dwSaveTick;
public:

	static CAuctionManager* GetInstance();

	void Init();
	void Serialize( CAr & ar );
	void Serialize( CAr & ar, CUser* pUser, map<DWORD,AUCTIONPROP> maptmp );
	void SaveSingle( DWORD dwId, AUCTIONPROP aAuction );
	void AddTestItem();
	void Load();
	void Save();
	void FollowAuction( DWORD dwId, u_long idPlayer );
	void RemoveAuction( DWORD dwId, u_long idPlayer );
	void SendPrice( DWORD dwObjID );
	void DenieBuy( DWORD dwId );	
	void RemoveInvalidFav( CUser* pUser );
	DWORD GetItemCount( u_long idPlayer );

	int GetAuctionQuantity( OBJID idPlayer );

	CItemElem *GetItem( DWORD dwId );

	BOOL IsDirectBuy( DWORD dwID );
	BOOL AddItem( CItemElem *pItem, int nCount, int nPriceCash, int nPricePerin, int nPrice, u_long idPlayer, BOOL bDirect, char szdescription[] );
	BOOL AddOffer( DWORD dwId, int nPerin, int nPenya, int nCash, u_long idPlayer );
	BOOL DirectBuy( DWORD dwId, u_long idPlayer );
	BOOL Process();
	BOOL AddItemDirect( CItemElem *pItem, int nCount, int nPriceCash, int nPricePerin, int nPrice, u_long idPlayer, CTime nEnd, BOOL bDirect, u_long idOffer, char szdescription[],BOOL bExtend, BOOL bBuyable );

	map<DWORD,AUCTIONPROP> GetAuctionList( WORD wLvMin, WORD wLvMax, DWORD dwSortType, DWORD dwSortJobType, LPTSTR szSort, u_long idPlayer, DWORD dwPage );

	inline int GetCount( u_long idPlayer )
	{
		map<DWORD,AUCTIONPROP>::iterator it;
		int nRet = 0;
		for( it = m_mapItems.begin(); it != m_mapItems.end(); ++it )
		{
			if( it->second.idPlayer ==	idPlayer && it->second.bBuyable )
				++nRet;
		}
		return nRet;
	}

	map<DWORD,AUCTIONPROP> m_mapItems;

};

#endif //__CONSIGNMENT_OLD
#endif