#ifndef __TOOLS_H__
#define	__TOOLS_H__

extern	void md5( char* out, const BYTE* pbContent, DWORD cbContent );
extern void md5( char* out, const char* in );
extern	void MakeTutorialStateString( char * szOut, int nState, const char* szKey );
//extern	void FLXOR( char* byKeyIndex, char* pOutput, char* pInput, int nSize, const char* pXORTable);

#ifdef __SYSSECURITY
	extern	void Encrypt( char* out, const char* plaintext );
	extern	void Decrypt( char* out, const char* plaintext );
#endif

	static	DWORD m_dwShift = 0x00001000; //0x00000000
#endif	// __TOOLS_H__