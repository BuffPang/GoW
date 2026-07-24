#pragma once

#ifdef __MODEL_VIEW
class CWndModelView : public CWndNeuz
{
private:
	CMover				m_Mover;
	FLOAT				m_fRot;
	CModelObject*		m_pModel;
	CPoint				m_ptOld;
	BOOL				m_bLButtonDownRot;
#ifdef __PMA_WING
	CModelObject		*m_pMask;
#endif
public:
    CWndModelView( void );
    ~CWndModelView( void );

public:
    virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
    virtual void OnDraw( C2DRender* p2DRender ); 
    virtual void OnInitialUpdate(); 
	virtual BOOL Process();

	virtual void OnLButtonDown(UINT nFlags, CPoint point);
	virtual void OnLButtonUp(UINT nFlags, CPoint point);
	virtual void OnMouseMove(UINT nFlags, CPoint point);

	bool SetPart(ItemProp *pProp);
};  
#endif