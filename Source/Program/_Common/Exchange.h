// Exchange.h: interface for the CExchange class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_EXCHANGE_H__24DC28E3_B7E1_44DE_99C9_197B1B1F4AA4__INCLUDED_)
#define AFX_EXCHANGE_H__24DC28E3_B7E1_44DE_99C9_197B1B1F4AA4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef __TRADESYS
class CExchange  
{
public:
	enum { EXCHANGE_SUCCESS, EXCHANGE_FAILED, EXCHANGE_INVENTORY_FAILED, EXCHANGE_CONDITION_FAILED };
	
	struct __ITEM
	{
		DWORD	dwItemId;
		int		nItemNum;
		int		nPayProb;
		BYTE	byFalg;
/*#if __VER >= 19
		int		nMinJewel;
		int		nMaxJewel;
		int		nMinAbility;
		int		nMaxAbility;
#endif*/		
		__ITEM()
		{
			dwItemId = NULL_ID;
			nItemNum = 0;
			nPayProb = 0;
			byFalg = 0;
/*#if __VER >= 19
			nMinJewel = 0;
			nMaxJewel = 0;
			nMinAbility = 0;
			nMaxAbility = 0;
#endif*/		
		};
	};

#if __VER >= 15 // __CAMPUS
	struct __POINT
	{
		BYTE	nType;
		int		nPoint;
		__POINT() : nType( 0 ), nPoint( 0 )	{}
	};
#endif // __CAMPUS

	struct __SET
	{
		UINT	nSetTextId;
		vector<int>    vecResultMsg;
		vector<__ITEM> vecCondItem;
		vector<__ITEM> vecRemoveItem;
#if __VER >= 15 // __CAMPUS
		vector<__POINT> vecCondPoint;
		vector<__POINT> vecRemovePoint;
#endif // __CAMPUS
		vector<__ITEM> vecPayItem;
		int		nPayNum;
/*#if __VER >= 19
		BOOL bIsSmelt;
#endif*/		
		__SET()
		{
			nSetTextId = NULL_ID;
			nPayNum = 0;
/*#if __VER >= 19
			bIsSmelt = FALSE;
#endif*/		
		};
	};

	typedef struct __SETLIST
	{
		vector<int>		vecDesciprtionId;
		vector<__SET>	vecSet;
	} SETLIST, *PSETLIST;

	CExchange();
	virtual ~CExchange();

	BOOL			Load_Script();					// Load Script
	vector<int>		GetListTextId( int nMMIId );	// 각 리스트별 설명 TEXT ID 목록
	vector<int>		GetDescId( int nMMIId );		// 전체 설명 TEXT ID 목록
	vector<int>		GetResultMsg( int nMMIId, int nListNum );
	PSETLIST		FindExchange( int nMMIID );		
#ifdef __WORLDSERVER
	int				ResultExchange( CUser* pUser, int nMMIid, int nListNum ); // 최종 결과
	BOOL			CheckCondition( CUser* pUser, int nMMIId, int nListNum ); // 조건 비교
	BOOL			IsFull( CUser* pUser, vector<__ITEM> vecRemoveItem, vector<__ITEM> vecPayItem ); // 인벤 공간
	vector<__ITEM>	GetRemoveItemList( int nMMIId, int nListNum ); // 삭제 아이템 리스트
	vector<__ITEM>	GetPayItemList( int nMMIId, int nListNum ); // 지급 아이템 리스트
#if __VER >= 15 // __CAMPUS
	vector<__POINT>	GetRemovePointList( int nMMIId, int nListNum ); // 차감 포인트 리스트
#endif // __CAMPUS
#endif // __WORLDSERVER
		
	map<int, __SETLIST> m_mapExchange;
};

#endif // __TRADESYS

#endif // !defined(AFX_EXCHANGE_H__24DC28E3_B7E1_44DE_99C9_197B1B1F4AA4__INCLUDED_)
