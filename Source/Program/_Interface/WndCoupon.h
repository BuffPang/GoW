#define __COUPON_SHOP_H
#ifndef __CPUPON_SHOP_H
#pragma once
#include "WndNeuz.h"
#ifdef __FLY_COUPON
class CWndFlyCoupon : public CWndNeuz
{
private:
	bool m_bUpperCase;
public:
	int nIndex;
	vector<pair<DWORD,CouponList> > m_vecCouponList;

	CWndFlyCoupon();
	virtual ~CWndFlyCoupon();

	virtual BOOL Initialize(CWndBase* pWndParent = NULL,DWORD dwWndId = 0);
	virtual	void OnInitialUpdate();
	virtual void OnDraw(C2DRender* p2DRender);
	virtual BOOL OnChildNotify(UINT message,UINT nID,LRESULT* pLResult);
	void Serialize( CAr & ar );
	void LoadScript( LPCTSTR lpszFileName );
	BOOL CheckTypes(DWORD dwItemID);

private:
	void SortByName();
	void SortByLevel();
	void SortByCoupon();
	void SortByPrice();
	bool CanWear(DWORD dwType);
	void ReOrderCouponVector();
};
#endif
#endif