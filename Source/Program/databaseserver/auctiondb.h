#ifndef __AUCTION__H
#define __AUCTION__H
#ifdef __CONSIGNMENT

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
};

#endif
#endif