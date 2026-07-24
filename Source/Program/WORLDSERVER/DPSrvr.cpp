#include "stdafx.h"
#include "defineText.h"
#include "defineItem.h"

/*
#if __VER >= 19
#include "defineItemGrade.h"
#include "defineItemType.h"
#endif//__VER >= 19
*/

#include "defineSkill.h"
#include "dpcoreclient.h"
#include "dpdatabaseclient.h"
#include "dpsrvr.h"
#include "definesound.h"
#include "defineObj.h"
#include "user.h"
#include "worldmng.h"
#include "misc.h"
#include "lang.h"
#include "npchecker.h"
#include "guild.h"
#include "..\_Common\Ship.h"
#ifdef __ANTIHACK
#include <iostream>
#endif
#include "Party.h"
#include "Chatting.h"
#include "post.h"
#include "..\_Network\ErrorCode.h"
#include "WantedListSnapshot.h"
#include "definequest.h"
#include "..\_AIInterface\AIPet.h"

#if __VER >= 12 // __PET_0519
#include "pet.h"
#endif	// __PET_0519

#if __VER >= 12 // __LORD
#include "slord.h"
#include "lordskillexecutable.h"
#endif	// __LORD

#if __VER >= 11 // __SYS_IDENTIFY
#include "randomoption.h"
#endif	// __SYS_IDENTIFY

#if __VER >= 11 // __SYS_PLAYER_DATA
#include "playerdata.h"
#endif	// __SYS_PLAYER_DATA

#if __VER >= 12 // __ITEMCREATEMON_S0602
	#include "CreateMonster.h"
#endif // __ITEMCREATEMON_S0602

#if __VER >= 13 // __HONORABLE_TITLE			// ´ÞÀÎ
	#include "honor.h"
#endif	// __HONORABLE_TITLE			// ´ÞÀÎ

#if __VER >= 12 // __SECRET_ROOM
#include "SecretRoom.h"
#endif // __SECRET_ROOM

#if __VER >= 12 // __TAX
#include "Tax.h"
#endif // __TAX

#if __VER >= 12 // __EXT_PIERCING
#include "ItemUpgrade.h"
#endif // __EXT_PIERCING

#include "tools.h"

#if __VER >= 13 // __COUPLE_1117
#include "couplehelper.h"
#endif	// __COUPLE_1117

#ifdef __QUIZ
#include "Quiz.h"
#endif // __QUIZ

#if __VER >= 15 // __GUILD_HOUSE
#include "GuildHouse.h"
#endif // __GUILD_HOUSE

#if __VER >= 15 // __CAMPUS
#include "CampusHelper.h"
#endif // __CAMPUS

#ifdef __SHOPPING_CART
#include "ShoppingCart.h"
#endif //__SHOPPING_CART

#ifdef	__COLOSSEUM
#include "Colosseum.h"
#endif // __COLOSSEUM

#ifdef __CRASH_0404
#include "crashstatus.h"
#endif	// __CRASH_0404

#ifdef __CONSIGNMENT_OLD
#include "auction.h"
#endif

#if __VER >= 8 //__CSC_VER8_5
struct ItemCountSet{
	OBJID itemid;
	int extracount;
};
#endif //__CSC_VER8_5

#define	MAX_RANGE_ASYNC			1024
#define	MAX_RANGE_NPC_MENU		1024

extern	CGuildMng			g_GuildMng;
extern	CPartyMng			g_PartyMng;
extern	CUserMng			g_UserMng;
extern	CDPDatabaseClient	g_dpDBClient;
extern	CDPCoreClient		g_DPCoreClient;
extern	CWorldMng			g_WorldMng;
extern	CChattingMng		g_ChattingMng;
extern	CGuildCombat		g_GuildCombatMng;

#if __VER >= 12 // __ITEMCREATEMON_S0602
#if __VER < 12 // __NEW_ITEMCREATEMON_SERVER
extern	CCreateMonster		g_CreateMonster;
#endif // __NEW_ITEMCREATEMON_SERVER
#endif // __ITEMCREATEMON_S0602

CCommonCtrl* CreateExpBox( CUser* pUser );
CDPSrvr		g_DPSrvr;

// dwGold°ú nPlusÀ» ´õ ÇÒ ¼ö ÀÖ´Â°¡?
BOOL CanAdd( DWORD dwGold, int nPlus )
{
#ifdef __SYSSECURITY
try{
#endif
	if( nPlus <= 0 )		// ´õÇÏ·Á´Â °ªÀÌ 0ÀÌÇÏÀÌ¸é ³Í¼¾½º 
		return FALSE;

	int nGold = dwGold;
	ASSERT( nGold >= 0 );
	return ( (nGold + nPlus) > nGold );		// ´õÇÑ °ªÀÌ overflowÀÌ¸é ¸·¾Æ¾ßÇÑ´Ù.
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
	return FALSE;
}
#endif
}

CDPSrvr::CDPSrvr()
{
	BEGIN_MSG;
/*#ifdef __GLOW_PANEL
	ON_MSG( PACKETTYPE_GLOW_COL, OnGlowCol );
#endif*/

	ON_MSG(  PACKETTYPE_INFILTRATION, OnInfiltration );

#ifdef __RANGE_FIXES_02122012
	ON_MSG( PACKETTYPE_SEND_REMOVEUSER, OnRemoveHackUser );
#endif // __RANGE_FIXES_02122012

#ifdef __TRANSFER_AWAKE
	ON_MSG( PACKETTYPE_TRANSAWA, OnTransferAwake );
#endif

#ifdef __PMA_GLOW_COL
	ON_MSG( PACKETTYPE_GLOW_COL, OnGlowCol );
	/*ON_MSG( PACKETTYPE_GLOW_COL_COST, OnGlowColCost );*/
#endif

#ifdef __PLAYER_WAR
	ON_MSG( PACKETTYPE_PLAYERWAR_JOIN, OnPlayerSiegeJoin );
	ON_MSG( PACKETTYPE_PLAYERWAR_RANKING, OnGetSiegeRanking );
#endif // __PLAYER_WAR

#ifdef __REBIRTH
	ON_MSG( PACKETTYPE_SEND_DOREB, OnDoReb );
#endif

#ifdef __VIP
	ON_MSG( PACKETTYPE_VIP_GET, OnGetVIP );
#endif

#ifdef __EXCHANGE_ADV
	ON_MSG( PACKETTYPE_SEND_EXCHANGEADV, OnExchangeAdv );
#endif

#ifdef __USER_OWN_TITLE 
	ON_MSG( PACKETTYPE_CREATE_OWN_TITLE, OnCreateOwnTitle );
#endif

#ifdef __PMA_PARTYFINDER
	ON_MSG( PACKETTYPE_PARTYALLOWJOIN, OnPartyAllowJoin );
	ON_MSG( PACKETTYPE_JOIN_PARTY_REQ, OnPartyList );
#endif

#ifdef __FASTJOBCHANGE	
	ON_MSG( PACKETTYPE_UPDATE_JOB, OnUpdateJob );
#endif // __FASTJOBCHANGE

#ifdef __HACK_FIXXES
	ON_MSG( PACKETTYPE_REPORT_HACK, OnReportHacker );
#endif

#ifdef __SPEED_FIX	
	ON_MSG( PACKETTYPE_SEND_GETSPEED, OnGetSpeed );
#endif

#ifdef __GLOW_EXTENDED
	ON_MSG( PACKETTYPE_GLOW_CHANGE_EX, OnGlowChangeEx );
#endif

#ifdef __RESIZE_CHARACTER
	ON_MSG( PACKETTYPE_RESIZE_CHARACTER, OnResizeChar);
#endif

#ifdef __APP_TELEPORTER
	ON_MSG( PACKETTYPE_APP_TELEPORT, OnTeleportByAPP );
#endif

#ifdef __MARKET_V19
	ON_MSG (PACKETTYPE_MARKETV19_ENTER, OnMarketJoin);
	ON_MSG (PACKETTYPE_MARKETV19_EXIT, OnMarketExit);
#endif

#ifdef	__USER_PANEL
	ON_MSG( PACKETTYPE_BUFFBYBUTTON, OnBuffbyButton );
#endif

#ifdef __FLY_COUPON
	ON_MSG( PACKETTYPE_OPENCOUPON, OnSendOpenCoupon);
	ON_MSG( PACKETTYPE_EXCHANGECOUPON, OnSendExChangeCoupon);
#endif

#ifdef __PERIN_CONVERTER
	ON_MSG( PACKETTYPE_GETPERIN, OnGetPerin );
#endif
	ON_MSG( PACKETTYPE_JOIN, OnAddUser );
	ON_MSG( PACKETTYPE_LEAVE, OnRemoveUser );
	ON_MSG( PACKETTYPE_REPLACE, OnReplace );
	ON_MSG( PACKETTYPE_SUMMONPLAYER, OnSummonPlayer );
	ON_MSG( PACKETTYPE_TELEPORTPLAYER, OnTeleportPlayer );
	ON_MSG( PACKETTYPE_CORR_REQ, OnCorrReq );
	ON_MSG( PACKETTYPE_SCRIPTDLG, OnScriptDialogReq );
	ON_MSG( PACKETTYPE_TRADEPUT, OnTradePut );
	ON_MSG( PACKETTYPE_TRADEPULL, OnTradePull );
	ON_MSG( PACKETTYPE_TRADEPUTGOLD, OnTradePutGold );
//raiders.2006.11.28
//	ON_MSG( PACKETTYPE_TRADECLEARGOLD, OnTradeClearGold );
	ON_MSG( PACKETTYPE_SFX_ID, OnSfxID );
	ON_MSG( PACKETTYPE_SFX_CLEAR, OnSfxClear );
	ON_MSG( PACKETTYPE_CREATE_GUILDCLOAK, OnCreateGuildCloak );
	ON_MSG( PACKETTYPE_CHAT, OnChat );
	ON_MSG( PACKETTYPE_CTRL_COOLTIME_CANCEL, OnCtrlCoolTimeCancel );
	ON_MSG( PACKETTYPE_DOEQUIP, OnDoEquip );
	ON_MSG( PACKETTYPE_MOVEITEM, OnMoveItem );
	ON_MSG( PACKETTYPE_SNAPSHOT, OnSnapshot );
	ON_MSG( PACKETTYPE_INC_STAT_LEVEL, OnIncStatLevel );
	ON_MSG( PACKETTYPE_SEND_TO_SERVER_CHANGEJOB, OnChangeJob );
	ON_MSG( PACKETTYPE_SETLODELIGHT, OnSetLodelight );
	ON_MSG( PACKETTYPE_MODIFYMODE, OnModifyMode );
	ON_MSG( PACKETTYPE_REVIVAL, OnRevival );
	ON_MSG( PACKETTYPE_REVIVAL_TO_LODESTAR, OnRevivalLodestar );
	ON_MSG( PACKETTYPE_REVIVAL_TO_LODELIGHT, OnRevivalLodelight );
	ON_MSG( PACKETTYPE_OPENSHOPWND, OnOpenShopWnd );
	ON_MSG( PACKETTYPE_CLOSESHOPWND, OnCloseShopWnd );
	ON_MSG( PACKETTYPE_SEND_TO_SERVER_EXP, OnExpUp );
	ON_MSG( PACKETTYPE_OPENBANKWND, OnOpenBankWnd );
	ON_MSG( PACKETTYPE_GUILD_BANK_WND, OnOpenGuildBankWnd );
	ON_MSG( PACKETTYPE_PUTITEMGUILDBANK, OnPutItemGuildBank );
	ON_MSG( PACKETTYPE_GETITEMGUILDBANK, OnGetItemGuildBank );
	ON_MSG( PACKETTYPE_GUILD_BANK_WND_CLOSE, OnCloseGuildBankWnd );
	ON_MSG( PACKETTYPE_GUILD_BANK_MOVEITEM, OnGuildBankMoveItem );
	ON_MSG( PACKETTYPE_CLOSEBANKWND, OnCloseBankWnd );
	ON_MSG( PACKETTYPE_PUTITEMBACK, OnPutItemBank );
	ON_MSG( PACKETTYPE_DOUSESKILLPOINT, OnDoUseSkillPoint );
	ON_MSG( PACKETTYPE_PUTBACKTOBANK, OnBankToBank );
	ON_MSG( PACKETTYPE_GETITEMBACK, OnGetItemBank );
	ON_MSG( PACKETTYPE_PUTGOLDBACK, OnPutGoldBank );
	ON_MSG( PACKETTYPE_GETGOLDBACK, OnGetGoldBank );
	ON_MSG( PACKETTYPE_MOVEBANKITEM, OnMoveBankItem );
	ON_MSG( PACKETTYPE_CHANGEBANKPASS, OnChangeBankPass );
	ON_MSG( PACKETTYPE_CONFIRMBANK, OnConfirmBank );	
	ON_MSG( PACKETTYPE_PLAYERMOVED, OnPlayerMoved );
	ON_MSG( PACKETTYPE_PLAYERBEHAVIOR, OnPlayerBehavior );
	ON_MSG( PACKETTYPE_PLAYERMOVED2, OnPlayerMoved2 );
	ON_MSG( PACKETTYPE_PLAYERBEHAVIOR2, OnPlayerBehavior2 );
	ON_MSG( PACKETTYPE_PLAYERANGLE, OnPlayerAngle );
	ON_MSG( PACKETTYPE_PLAYERCORR, OnPlayerCorr );
	ON_MSG( PACKETTYPE_PLAYERCORR2, OnPlayerCorr2 );
	ON_MSG( PACKETTYPE_PLAYERSETDESTOBJ, OnPlayerSetDestObj );
	ON_MSG( PACKETTYPE_TRADE, OnTrade );
	ON_MSG( PACKETTYPE_CONFIRMTRADE, OnConfirmTrade );
	ON_MSG( PACKETTYPE_CONFIRMTRADECANCEL, OnConfirmTradeCancel )
	ON_MSG( PACKETTYPE_TRADECANCEL, OnTradeCancel );
	ON_MSG( PACKETTYPE_DOUSEITEM, OnDoUseItem );
#if __VER >= 11 // __SYS_IDENTIFY
	ON_MSG( PACKETTYPE_DO_USE_ITEM_TARGET, OnDoUseItemTarget );
	ON_MSG( PACKETTYPE_REMOVE_ITEM_LEVEL_DOWN, OnRemoveItemLevelDown );
	ON_MSG( PACKETTYPE_AWAKENING, OnAwakening );
	ON_MSG( PACKETTYPE_BLESSEDNESS_CANCEL, OnBlessednessCancel );
#endif	// __SYS_IDENTIFY
#ifdef __AZRIA_1023
	ON_MSG( PACKETTYPE_DO_USE_ITEM_INPUT, OnDoUseItemInput );
#endif	// __AZRIA_1023
#ifdef __PET_1024
	ON_MSG( PACKETTYPE_CLEAR_PET_NAME, OnClearPetName );
#endif	// __PET_1024
#if __VER >= 11 // __SYS_POCKET
	ON_MSG( PACKETTYPE_AVAIL_POCKET, OnAvailPocket );
	ON_MSG( PACKETTYPE_MOVE_ITEM_POCKET, OnMoveItemOnPocket );
#endif	// __SYS_POCKET

#ifdef __JEFF_11
	ON_MSG( PACKETTYPE_QUE_PETRESURRECTION, OnQuePetResurrection );
#endif	// __JEFF_11

#ifdef __JEFF_11_4
	ON_MSG( PACKETTYPE_ARENA_ENTER, OnArenaEnter );
	ON_MSG( PACKETTYPE_ARENA_EXIT, OnArenaExit );	
#endif	// __JEFF_11_4

	ON_MSG( PACKETTYPE_TRADECONFIRM, OnTradelastConfrim );
	ON_MSG( PACKETTYPE_MOVERFOCOUS, OnMoverFocus );
	ON_MSG( PACKETTYPE_DROPITEM, OnDropItem );
	ON_MSG( PACKETTYPE_DROPGOLD, OnDropGold );
	ON_MSG( PACKETTYPE_BUYITEM, OnBuyItem );
#if __VER >= 11 // __GUILDCOMBATCHIP
	ON_MSG( PACKETTYPE_BUYCHIPITEM, OnBuyChipItem );
#endif // __GUILDCOMBATCHIP

#ifdef __MADRIGAL_GIFT_POINT
	ON_MSG( PACKETTYPE_APP_MADRIGAL_GIFT, OnMadrigalGiftByAPP );
#endif//__MADRIGAL_GIFT_POINT
	ON_MSG( PACKETTYPE_SELLITEM, OnSellItem );
	ON_MSG( PACKETTYPE_TRADEOK, OnTradeOk );
	ON_MSG( PACKETTYPE_MELEE_ATTACK, OnMeleeAttack );
	ON_MSG( PACKETTYPE_MELEE_ATTACK2, OnMeleeAttack2 );
	ON_MSG( PACKETTYPE_MAGIC_ATTACK, OnMagicAttack );
	ON_MSG( PACKETTYPE_RANGE_ATTACK, OnRangeAttack );
	ON_MSG( PACKETTYPE_SFX_HIT, OnSfxHit );
	ON_MSG( PACKETTYPE_USESKILL, OnUseSkill );
	ON_MSG( PACKETTYPE_SETTARGET, OnSetTarget );	// Core¿¡ º¸³»¾ß ÇÏ´ÂÁö È®ÀÎÇØ ÁÙ°Í.
	ON_MSG( PACKETTYPE_TELESKILL, OnTeleSkill );	
	ON_MSG( PACKETTYPE_SKILLTASKBAR, OnSkillTaskBar );
	ON_MSG( PACKETTYPE_ADDAPPLETTASKBAR, OnAddAppletTaskBar );
	ON_MSG( PACKETTYPE_REMOVEAPPLETTASKBAR, OnRemoveAppletTaskBar );
	ON_MSG( PACKETTYPE_ADDITEMTASKBAR, OnAddItemTaskBar );
	ON_MSG( PACKETTYPE_REMOVEITEMTASKBAR, OnRemoveItemTaskBar );
	ON_MSG( PACKETTYPE_QUERYGETPOS, OnQueryGetPos );
	ON_MSG( PACKETTYPE_GETPOS, OnGetPos );
	ON_MSG( PACKETTYPE_QUERYGETDESTOBJ, OnQueryGetDestObj );
	ON_MSG( PACKETTYPE_GETDESTOBJ, OnGetDestObj );
	ON_MSG( PACKETTYPE_MEMBERREQUEST, OnPartyRequest );
	ON_MSG( PACKETTYPE_MEMBERREQUESTCANCLE, OnPartyRequestCancle );
	ON_MSG( PACKETTYPE_PARTYSKILLUSE, OnPartySkillUse );
	ON_MSG( PACKETTYPE_ADDFRIENDREQEST, OnAddFriendReqest );
	ON_MSG( PACKETTYPE_ADDFRIENDNAMEREQEST, OnAddFriendNameReqest );
	ON_MSG( PACKETTYPE_ADDFRIENDCANCEL, OnAddFriendCancel );
	ON_MSG( PACKETTYPE_DUELREQUEST, OnDuelRequest );
	ON_MSG( PACKETTYPE_DUELYES, OnDuelYes );
	ON_MSG( PACKETTYPE_DUELNO, OnDuelNo );
	ON_MSG( PACKETTYPE_DUELPARTYREQUEST, OnDuelPartyRequest );
	ON_MSG( PACKETTYPE_DUELPARTYYES, OnDuelPartyYes );
	ON_MSG( PACKETTYPE_DUELPARTYNO, OnDuelPartyNo );
#ifndef __NEW_TASKBAR_V19
	ON_MSG( PACKETTYPE_SEND_TO_SERVER_AP, OnActionPoint );
#endif
#if __VER >= 11 // __SYS_PLAYER_DATA
	ON_MSG( PACKETTYPE_QUERY_PLAYER_DATA, OnQueryPlayerData );
	ON_MSG( PACKETTYPE_QUERY_PLAYER_DATA2, OnQueryPlayerData2 );
#else	// __SYS_PLAYER_DATA
	ON_MSG( PACKETTYPE_QUERYPLAYERSTRING, OnQueryPlayerString );
	ON_MSG( PACKETTYPE_QUERYPLAYERLISTSTRING, OnQueryPlayerListString );
	ON_MSG( PACKETTYPE_GETFRIENDNAME, OnGetFriendName );
#endif	// __SYS_PLAYER_DATA
	ON_MSG( PACKETTYPE_GUILD_INVITE, OnGuildInvite );
	ON_MSG( PACKETTYPE_IGNORE_GUILD_INVITE, OnIgnoreGuildInvite );
	ON_MSG( PACKETTYPE_NW_GUILDLOGO, OnGuildLogo );			// ·Î°í º¯°æ 
	ON_MSG( PACKETTYPE_NW_GUILDCONTRIBUTION, OnGuildContribution );		// °øÇåµµ 
	ON_MSG( PACKETTYPE_NW_GUILDNOTICE, OnGuildNotice );		// °øÁö»çÇ×  
	ON_MSG( PACKETTYPE_REQUEST_GUILD_RANKING, OnRequestGuildRank );
	ON_MSG( PACKETTYPE_PVENDOR_OPEN, OnPVendorOpen );
	ON_MSG( PACKETTYPE_PVENDOR_CLOSE, OnPVendorClose );
	ON_MSG( PACKETTYPE_REGISTER_PVENDOR_ITEM, OnRegisterPVendorItem );
	ON_MSG( PACKETTYPE_UNREGISTER_PVENDOR_ITEM, OnUnregisterPVendorItem );
	ON_MSG( PACKETTYPE_QUERY_PVENDOR_ITEM, OnQueryPVendorItem );
	ON_MSG( PACKETTYPE_BUY_PVENDOR_ITEM, OnBuyPVendorItem );
	ON_MSG( PACKETTYPE_REPAIRITEM, OnRepairItem );
	ON_MSG( PACKETTYPE_SET_HAIR, OnSetHair );
	ON_MSG( PACKETTYPE_BLOCK, OnBlock );
	ON_MSG( PACKETTYPE_MOTION, OnMotion );
	ON_MSG( PACKETTYPE_SHIP_ACTMSG, OnShipActMsg );
	ON_MSG( PACKETTYPE_LOCALPOSFROMIA, OnLocalPosFromIA );
	ON_MSG( PACKETTYPE_UPGRADEBASE, OnUpgradeBase );
	ON_MSG( PACKETTYPE_ENCHANT, OnEnchant );
#if __VER >= 14 // __SMELT_SAFETY
	ON_MSG( PACKETTYPE_SMELT_SAFETY, OnSmeltSafety );
#endif // __SMELT_SAFETY
#if __VER >= 10 // __REMOVE_ATTRIBUTE
	ON_MSG( PACKETTYPE_REMVOE_ATTRIBUTE, OnRemoveAttribute );
#endif // __REMOVE_ATTRIBUTE
#if __VER >= 13 // __EXT_ENCHANT
	ON_MSG( PACKETTYPE_CHANGE_ATTRIBUTE, OnChangeAttribute );
#endif // __EXT_ENCHANT
	ON_MSG( PACKETTYPE_PIERCING_SIZE, OnPiercingSize );
	ON_MSG( PACKETTYPE_EXPBOXINFO, OnExpBoxInfo );
	ON_MSG( PACKETTYPE_RANDOMSCROLL, OnRandomScroll );
	ON_MSG( PACHETTYPE_ITEMTRANSY, OnItemTransy );
	ON_MSG( PACKETTYPE_PIERCING, OnPiercing );
#if __VER >= 11 // __PIERCING_REMOVE
	ON_MSG( PACKETTYPE_PIERCINGREMOVE, OnPiercingRemove );
#endif // __PIERCING_REMOVE
	ON_MSG( PACKETTYPE_BUYING_INFO, OnBuyingInfo );
	ON_MSG( PACKETTYPE_ENTERCHTTING, OnEnterChattingRoom );
	ON_MSG( PACKETTYPE_CHATTING, OnChatting );
	ON_MSG( PACKETTYPE_OPENCHATTINGROOM, OnOpenChattingRoom );
	ON_MSG( PACKETTYPE_CLOSECHATTINGROOM, OnCloseChattingRoom );
	ON_MSG( PACKETTYPE_COMMONPLACE, OnCommonPlace );
	ON_MSG( PACKETTYPE_SETNAVIPOINT, OnSetNaviPoint );
	ON_MSG( PACKETTYPE_DO_ESCAPE, OnDoEscape );
	ON_MSG( PACKETTYPE_LOG_GAMEMASTER_CHAT, OnGameMasterWhisper );
	ON_MSG( PACKETTYPE_RETURNSCROLL, OnReturnScroll );
	ON_MSG( PACKETTYPE_ENDSKILLQUEUE, OnEndSkillQueue );
	ON_MSG( PACKETTYPE_FOCUSOBJ, OnFoucusObj );

	ON_MSG( PACKETTYPE_REMOVEQUEST, OnRemoveQuest );
	ON_MSG( PACKETTYPE_COMMERCIALELEM, OnCommercialElem );
//	ON_MSG( PACKETTYPE_DO_COLLECT, OnDoCollect );

	ON_MSG( PACKETTYPE_NW_WANTED_GOLD, OnNWWantedGold );
	ON_MSG( PACKETTYPE_NW_WANTED_LIST, OnNWWantedList );
	ON_MSG( PACKETTYPE_NW_WANTED_INFO, OnNWWantedInfo );
	ON_MSG( PACKETTYPE_NW_WANTED_NAME, OnNWWantedName );
	ON_MSG( PACKETTYPE_REQ_LEAVE, OnReqLeave );
	ON_MSG( PACKETTYPE_RESURRECTION_OK, OnResurrectionOK );
	ON_MSG( PACKETTYPE_RESURRECTION_CANCEL, OnResurrectionCancel );
	ON_MSG( PACKETTYPE_MODE, OnChangeMode );

	ON_MSG( PACKETTYPE_STATEMODE, OnStateMode );
	ON_MSG( PACKETTYPE_QUERYSETPLAYERNAME, OnQuerySetPlayerName );
	ON_MSG( PACKETTYPE_QUERYSETGUILDNAME, OnQuerySetGuildName );
	ON_MSG( PACKETTYPE_CHEERING, OnCheering );
	ON_MSG( PACKETTYPE_QUERYEQUIP, OnQueryEquip );
	ON_MSG( PACKETTYPE_QUERYEQUIPSETTING, OnQueryEquipSetting );
	ON_MSG( PACKETTYPE_QUERYPOSTMAIL, OnQueryPostMail );
	ON_MSG( PACKETTYPE_QUERYREMOVEMAIL, OnQueryRemoveMail );
	ON_MSG( PACKETTYPE_QUERYGETMAILITEM, OnQueryGetMailItem );
	ON_MSG( PACKETTYPE_QUERYGETMAILGOLD, OnQueryGetMailGold );
	ON_MSG( PACKETTYPE_READMAIL, OnQueryReadMail );
	ON_MSG( PACKETTYPE_QUERYMAILBOX, OnQueryMailBox );
	ON_MSG( PACKETTYPE_CHANGEFACE, OnChangeFace );

#if __VER >= 12 // __ITEMCREATEMON_S0602
	ON_MSG( PACKETTYPE_CREATEMONSTER, OnCreateMonster );
#endif // __ITEMCREATEMON_S0602

	ON_MSG( PACKETTYPE_IN_GUILDCOMBAT, OnGCApp );
	ON_MSG( PACKETTYPE_OUT_GUILDCOMBAT, OnGCCancel );	
	ON_MSG( PACKETTYPE_REQUEST_STATUS, OnGCRequestStatus );
	ON_MSG( PACKETTYPE_SELECTPLAYER_GUILDCOMBAT, OnGCSelectPlayer );
	ON_MSG( PACKETTYPE_SELECTMAP_GUILDCOMBAT, OnGCSelectMap );
	ON_MSG( PACKETTYPE_JOIN_GUILDCOMBAT, OnGCJoin );	
	ON_MSG( PACKETTYPE_GETPENYAGUILD_GUILDCOMBAT, OnGCGetPenyaGuild );
	ON_MSG( PACKETTYPE_GETPENYAPLAYER_GUILDCOMBAT, OnGCGetPenyaPlayer );
#if __VER < 8 // #ifndef __GUILDCOMBAT_85
	ON_MSG( PACKETTYPE_GETITEM_GUILDCOMBAT, OnGCGetItem );
#endif // __VER < 8
	ON_MSG( PACKETTYPE_TELE_GUILDCOMBAT, OnGCTele );
	ON_MSG( PACKETTYPE_PLAYERPOINT_GUILDCOMBAT, OnGCPlayerPoint );
	ON_MSG( PACKETTYPE_SUMMON_FRIEND, OnSummonFriend );
	ON_MSG( PACKETTYPE_SUMMON_FRIEND_CONFIRM, OnSummonFriendConfirm );
	ON_MSG( PACKETTYPE_SUMMON_FRIEND_CANCEL, OnSummonFriendCancel );
	ON_MSG( PACKETTYPE_SUMMON_PARTY, OnSummonParty );
	ON_MSG( PACKETTYPE_SUMMON_PARTY_CONFIRM, OnSummonPartyConfirm );

	ON_MSG( PACKETTYPE_REMOVEINVENITEM, OnRemoveInvenItem );
	////////////////////////////////////////////////////////////////////////
#if __VER >= 8 //__CSC_VER8_5
	ON_MSG( PACKETTYPE_CREATEANGEL, OnCreateAngel );
	ON_MSG( PACKETTYPE_ANGELBUFF, OnAngleBuff );
#endif //__CSC_VER8_5
	
#ifdef __EVE_MINIGAME
	ON_MSG( PACKETTYPE_KAWIBAWIBO_START, OnKawibawiboStart );
	ON_MSG( PACKETTYPE_KAWIBAWIBO_GETITEM, OnKawibawiboGetItem );
	ON_MSG( PACKETTYPE_REASSEMBLE_START, OnReassembleStart );
	ON_MSG( PACKETTYPE_REASSEMBLE_OPENWND, OnReassembleOpenWnd );
	ON_MSG( PACKETTYPE_ALPHABET_OPENWND, OnAlphabetOpenWnd );
	ON_MSG( PACKETTYPE_ALPHABET_START, OnAlphabetStart );
	ON_MSG( PACKETTYPE_FIVESYSTEM_OPENWND, OnFiveSystemOpenWnd );
	ON_MSG( PACKETTYPE_FIVESYSTEM_BET, OnFiveSystemBet );
	ON_MSG( PACKETTYPE_FIVESYSTEM_START, OnFiveSystemStart );
	ON_MSG( PACKETTYPE_FIVESYSTEM_DESTROYWND, OnFiveSystemDestroyWnd );
#endif // __EVE_MINIGAME

#if __VER >= 9 // __ULTIMATE
	ON_MSG( PACKETTYPE_ULTIMATE_MAKEITEM, OnUltimateMakeItem );
	ON_MSG( PACKETTYPE_ULTIMATE_MAKEGEM, OnUltimateMakeGem );
	ON_MSG( PACKETTYPE_ULTIMATE_TRANSWEAPON, OnUltimateTransWeapon );
	ON_MSG( PACKETTYPE_ULTIMATE_SETGEM, OnUltimateSetGem );
	ON_MSG( PACKETTYPE_ULTIMATE_REMOVEGEM, OnUltimateRemoveGem );
	ON_MSG( PACKETTYPE_ULTIMATE_ENCHANTWEAPON, OnUltimateEnchantWeapon );
#endif // __ULTIMATE

#ifdef __TRADESYS
	ON_MSG( PACKETTYPE_EXCHANGE, OnExchange );
#endif // __TRADESYS

#if __VER >= 9	// __PET_0410
	ON_MSG( PACKETTYPE_PET_RELEASE, OnPetRelease );
	ON_MSG( PACKETTYPE_USE_PET_FEED, OnUsePetFeed );
	ON_MSG( PACKETTYPE_MAKE_PET_FEED, OnMakePetFeed );
	ON_MSG( PACKETTYPE_PET_TAMER_MISTAKE, OnPetTamerMistake );
	ON_MSG( PACKETTYPE_PET_TAMER_MIRACLE, OnPetTamerMiracle );
	ON_MSG( PACKETTYPE_FEED_POCKET_INACTIVE, OnFeedPocketInactive );
#endif	// __PET_0410

#if __VER >= 10 // __LEGEND	//	9Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans
	ON_MSG( PACKETTYPE_LEGENDSKILLUP_START, OnLegendSkillStart );
#endif	//__LEGEND	//	9Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans

#if __VER >= 9 // __CSC_VER9_2
	ON_MSG( PACKETTYPE_MODIFY_STATUS, OnModifyStatus );
#endif //__CSC_VER9_2

#if __VER >= 11 // __GUILD_COMBAT_1TO1
	ON_MSG( PACKETTYPE_GC1TO1_TENDEROPENWND, OnGC1to1TenderOpenWnd );
	ON_MSG( PACKETTYPE_GC1TO1_TENDERVIEW, OnGC1to1TenderView );
	ON_MSG( PACKETTYPE_GC1TO1_TENDER, OnGC1to1Tender );	
	ON_MSG( PACKETTYPE_GC1TO1_TENDERCANCEL, OnGC1to1CancelTender );
	ON_MSG( PACKETTYPE_GC1TO1_TENDERFAILED, OnGC1to1FailedTender );
	ON_MSG( PACKETTYPE_GC1TO1_MEMBERLINEUPOPENWND, OnGC1to1MemberLineUpOpenWnd );
	ON_MSG( PACKETTYPE_GC1TO1_MEMBERLINEUP, OnGC1to1MemberLineUp );
	ON_MSG( PACKETTYPE_GC1TO1_TELEPORTTONPC, OnGC1to1TeleportToNPC );
	ON_MSG( PACKETTYPE_GC1TO1_TELEPORTTOSTAGE, OnGC1to1TeleportToStage );	
#endif // __GUILD_COMBAT_1TO1

#if __VER >= 11 // __MA_VER11_04	// ±æµå Ã¢°í ·Î±× ±â´É world,database,neuz
	ON_MSG( PACKETTYPE_GUILDLOG_VIEW, OnQueryGuildBankLogList );
#endif //__MA_VER11_04	// ±æµå Ã¢°í ·Î±× ±â´É world,database,neuz
#if __VER >= 11 // __MA_VER11_05	// ÄÉ¸¯ÅÍ ºÀÀÎ °Å·¡ ±â´É world,database,neuz
	ON_MSG( PACKETTYPE_SEALCHAR_REQ, OnSealCharReq );
	ON_MSG( PACKETTYPE_SEALCHARCONM_REQ, OnSealCharConmReq );
	ON_MSG( PACKETTYPE_SEALCHARGET_REQ, OnSealCharGetReq );
#endif // __MA_VER11_05	// ÄÉ¸¯ÅÍ ºÀÀÎ °Å·¡ ±â´É world,database,neuz
#if __VER >= 13 // __HONORABLE_TITLE			// ´ÞÀÎ
	ON_MSG( PACKETTYPE_HONOR_LIST_REQ, OnHonorListReq );
	ON_MSG( PACKETTYPE_HONOR_CHANGE_REQ, OnHonorChangeReq );
#endif	// __HONORABLE_TITLE			// ´ÞÀÎ

#if __VER >= 11 // __SYS_COLLECTING
	ON_MSG( PACKETTYPE_QUERY_START_COLLECTING, OnQueryStartCollecting );
	ON_MSG( PACKETTYPE_QUERY_STOP_COLLECTING, OnQueryStopCollecting );
#endif	// __SYS_COLLECTING

#ifdef __NPC_BUFF
	ON_MSG( PACKETTYPE_NPC_BUFF, OnNPCBuff );
#endif // __NPC_BUFF

#if __VER >= 12 // __SECRET_ROOM
	ON_MSG( PACKETTYPE_SECRETROOM_TENDEROPENWND, OnSecretRoomTenderOpenWnd );
	ON_MSG( PACKETTYPE_SECRETROOM_TENDER, OnSecretRoomTender );
	ON_MSG( PACKETTYPE_SECRETROOM_TENDERCANCELRETURN, OnSecretRoomTenderCancelReturn );
	ON_MSG( PACKETTYPE_SECRETROOM_LINEUPOPENWND, OnSecretRoomLineUpOpenWnd );
	ON_MSG( PACKETTYPE_SECRETROOM_LINEUPMEMBER, OnSecretRoomLineUpMember );
	ON_MSG( PACKETTYPE_SECRETROOM_ENTRANCE, OnSecretRoomEntrance );
	ON_MSG( PACKETTYPE_SECRETROOM_TELEPORTTONPC, OnSecretRoomTeleportToNPC );
	ON_MSG( PACKETTYPE_SECRETROOM_TENDERVIEW, OnSecretRoomTenderView );
	ON_MSG( PACKETTYPE_SECRETROOM_TELEPORTTODUNGEON, OnTeleportSecretRoomDungeon );
#endif // __SECRET_ROOM

#if __VER >= 12 // __LORD
	ON_MSG( PACKETTYPE_ELECTION_ADD_DEPOSIT, OnElectionAddDeposit );
	ON_MSG( PACKETTYPE_ELECTION_SET_PLEDGE, OnElectionSetPledge );
	ON_MSG( PACKETTYPE_ELECTION_INC_VOTE, OnElectionIncVote );
	ON_MSG( PACKETTYPE_L_EVENT_CREATE, OnLEventCreate );
	ON_MSG( PACKETTYPE_LORD_SKILL_USE, OnLordSkillUse );
#endif	// __LORD
#if __VER >= 12 // __PET_0519
	// ¾Ëº¯È¯ ÇÚµé·¯
	ON_MSG( PACKETTYPE_TRANSFORM_ITEM, OnTransformItem );
#endif	// __PET_0519

#if __VER >= 12 // __TAX
	ON_MSG( PACKETTYPE_TAX_SET_TAXRATE, OnSetTaxRate );
#endif // __TAX

#if __VER >= 12 // __HEAVEN_TOWER
	ON_MSG( PACKETTYPE_HEAVENTOWER_TELEPORT, OnTeleportToHeavenTower );
#endif // __HEAVEN_TOWER

#if __VER >= 12 // __MOD_TUTORIAL
	ON_MSG( PACKETTYPE_TUTORIAL_STATE, OnTutorialState );
#endif	// __MOD_TUTORIAL

#if __VER >= 12 // __PET_0519
	ON_MSG( PACKETTYPE_PICKUP_PET_AWAKENING_CANCEL, OnPickupPetAwakeningCancel );
#endif	// __PET_0519

#if __VER >= 12 // __UPDATE_OPT
	ON_MSG( PACKETTYPE_OPTION_ENABLE_RENDER_MASK, OnOptionEnableRenderMask );
#endif	// __UPDATE_OPT

#if __VER >= 13 // __RAINBOW_RACE
	ON_MSG( PACKETTYPE_RAINBOWRACE_PREVRANKING_OPENWND, OnRainbowRacePrevRankingOpenWnd );
	ON_MSG( PACKETTYPE_RAINBOWRACE_APPLICATION_OPENWND, OnRainbowRaceApplicationOpenWnd );
	ON_MSG( PACKETTYPE_RAINBOWRACE_APPLICATION, OnRainbowRaceApplication );
	ON_MSG( PACKETTYPE_RAINBOWRACE_MINIGAME_PACKET, OnRainbowRaceMiniGamePacket );
	ON_MSG( PACKETTYPE_RAINBOWRACE_REQ_FINISH, OnRainbowRaceReqFinish );
#endif // __RAINBOW_RACE

#if __VER >= 13 // __HOUSING
	ON_MSG( PACKETTYPE_HOUSING_SETUPFURNITURE, OnHousingSetupFurniture );
	ON_MSG( PACKETTYPE_HOUSING_SETVISITALLOW, OnHousingSetVisitAllow );
	ON_MSG( PACKETTYPE_HOUSING_VISITROOM, OnHousingVisitRoom );
	ON_MSG( PACKETTYPE_HOUSING_REQVISITABLELIST, OnHousingVisitableList );
	ON_MSG( PACKETTYPE_HOUSING_GOOUT, OnHousingGoOut );

#endif // __HOUSING

#if __VER >= 13 // __QUEST_HELPER
	ON_MSG( PACKETTYPE_QUESTHELPER_REQNPCPOS, OnReqQuestNPCPos );
#endif // __QUEST_HELPER

#if __VER >= 13 // __COUPLE_1117
	ON_MSG( PACKETTYPE_PROPOSE, OnPropose );
	ON_MSG( PACKETTYPE_REFUSE, OnRefuse );
	ON_MSG( PACKETTYPE_COUPLE, OnCouple );
	ON_MSG( PACKETTYPE_DECOUPLE, OnDecouple );
#endif	// __COUPLE_1117
#ifdef __MAP_SECURITY
	ON_MSG( PACKETTYPE_MAP_KEY, OnMapKey );
#endif // __MAP_SECURITY
#ifdef __QUIZ
	ON_MSG( PACKETTYPE_QUIZ_ENTRANCE, OnQuizEventEntrance );
	ON_MSG( PACKETTYPE_QUIZ_TELEPORT, OnQuizEventTeleport );
#endif // __QUIZ

#if __VER >= 15 // __PETVIS
	ON_MSG( PACKETTYPE_VISPET_REMOVEVIS, OnRemoveVis );
	ON_MSG( PACKETTYPE_VISPET_SWAPVIS, OnSwapVis );
#endif // __PETVIS
#if __VER >= 15 // __GUILD_HOUSE
	ON_MSG( PACKETTYPE_GUILDHOUSE_BUY, OnBuyGuildHouse );
	ON_MSG( PACKETTYPE_GUILDHOUSE_PACKET, OnGuildHousePacket );
	ON_MSG( PACKETTYPE_GUILDHOUSE_ENTER, OnGuildHouseEnter );
	ON_MSG( PACKETTYPE_GUILDHOUSE_GOOUT, OnGuildHouseGoOut );
#endif // __GUILD_HOUSE
#if __VER >= 15 // __TELEPORTER
	ON_MSG( PACKETTYPE_TELEPORTER, OnTeleporterReq );
#endif // __TELEPORTER
#if __VER >= 15 // __IMPROVE_QUEST_INTERFACE
	ON_MSG( PACKETTYPE_QUEST_CHECK, OnCheckedQuest );
#endif // __IMPROVE_QUEST_INTERFACE
#if __VER >= 15 // __CAMPUS
	ON_MSG( PACKETTYPE_CAMPUS_INVITE, OnInviteCampusMember );
	ON_MSG( PACKETTYPE_CAMPUS_ACCEPT, OnAcceptCampusMember );
	ON_MSG( PACKETTYPE_CAMPUS_REFUSE, OnRefuseCampusMember );
	ON_MSG( PACKETTYPE_CAMPUS_REMOVE_MEMBER, OnRemoveCampusMember );
#endif // __CAMPUS


	//	mulcom	BEGIN100405	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸®
	ON_MSG( PACKETTYPE_ITEM_SELECT_AWAKENING_VALUE, OnItemSelectAwakeningValue );
	//	mulcom	END100405	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸®

#ifdef __GUILD_HOUSE_MIDDLE
	ON_MSG( PACKETTYPE_GUILDHOUSE_TENDER_MAINWND, OnGuildHouseTenderMainWnd );
	ON_MSG( PACKETTYPE_GUILDHOUSE_TENDER_INFOWND, OnGuildHouseTenderInfoWnd );
	ON_MSG( PACKETTYPE_GUILDHOUSE_TENDER_JOIN, OnGuildHouseTenderJoin );
#endif // __GUILD_HOUSE_MIDDLE

#ifdef __BURNOUT_SYSTEM
	ON_MSG( PACKETTYPE_SENDBURNOUT, OnActivateBurnout );
#endif //__BURNOUT_SYSTEM

#ifdef  __PETFILTER
	ON_MSG (PACKETTYPE_PETFILTER, OnSetPetfilter );
#endif 

#ifdef __CRAFTING_NEW
	ON_MSG( PACKETTYPE_SEND_CRAFTING, OnCraftingCMD );
#endif // __CRAFTING_NEW

#ifdef __ANTIHACK_EXTENDED  
	ON_MSG( 0xde4d833f, OnInfiltration );
	ON_MSG( 0x88100242, OnInfiltration );
	ON_MSG( 0xdeadbeef, OnInfiltration );
	ON_MSG( 0xda696661, OnInfiltration ); 
	ON_MSG( 0xdb666694, OnInfiltration ); 
#endif

#ifdef __ONLINEEXP 
	ON_MSG( PACKETTYPE_ONLINEEXP_DO,OnDoOnlineExp);//ÅÝµã
	ON_MSG( PACKETTYPE_ONLINEEXP_STOP,OnStopOnlineExp);//Í£Ö¹ÅÝµã
#endif //__ONLINEEXP 

#ifdef	__COLOSSEUM
	ON_MSG( PACKETTYPE_COLOSSEUM, OnColosseum );
#endif // __COLOSSEUM

#ifdef __TREASUREBOX
	ON_MSG( PACKETTYPE_OPENBOX, OnTreasureBoxOpen );
#endif

#ifdef __ITEMLINK
	ON_MSG( PACKETTYPE_ITEMLINK, OnItemLink );
#endif

#ifdef __NEW_ITEM_VARUNA
	ON_MSG( PACKETTYPE_BARUNA, OnBaruna );
#endif // __NEW_ITEM_VARUNA

#ifdef __FASHION_COMBINE
	ON_MSG( PACKETTYPE_COMBINE_FASHION, OnFashionCombine );
#endif // __FASHION_COMBINE

#ifdef __SHOPPING_CART
	ON_MSG( PACKETTYPE_BUYITEMCART, OnBuyItemCart );
#endif //__SHOPPING_CART

#ifdef __MODEL_CHANGE
	ON_MSG( PACKETTYPE_MODEL_CHANGE, OnSendModelChange );
#endif

#ifdef __COUNTRY_ICON
	ON_MSG( PACKETTYPE_SENDCOUNTRY, OnSendCountry );
#endif // __COUNTRY_ICON

#ifdef __CRASH_0404
	CCrashStatus::GetInstance()->RegisterDPMng( "CDPSrvr", this );
#endif	// __CRASH_0404

#ifdef __ELLDINPOTION
	ON_MSG( PACKETTYPE_ELLDINPOTION_FILL, OnFillElldinPotion );
#endif

#ifdef __NEW_TASKBAR_V19
	ON_MSG( PACKETTYPE_SCROLLTASKBAR, OnScrollTaskBar );
#endif

#ifdef __CONSIGNMENT_OLD
	ON_MSG( PACKETTYPE_AUCTION_REQ, OnReqAuctionList );
	ON_MSG( PACKETTYPE_AUCTION_BID, OnAuctionBid );
	ON_MSG( PACKETTYPE_AUCTION_BUY, OnAuctionBuy );
	ON_MSG( PACKETTYPE_AUCTION_FOLLOW, OnAuctionFollow );
	ON_MSG( PACKETTYPE_AUCTION_CREATE, OnAuctionCreate );
	ON_MSG( PACKETTYPE_REMV_AUCTION, OnAuctionRemove );
#endif
#ifdef __SYS_280514
	ON_MSG(PACKETTYPE_HIDE_COAT, OnHideCoat);
#endif
#ifdef __CONSIGNMENT
	ON_MSG( PACKETTYPE_CONSIGNMENT, OnConsignment );
	ON_MSG( PACKETTYPE_TELEPORT, OnConsignmentTeleport );
#endif
#ifdef __PVP_MATCH
	ON_MSG( PACKETTYPE_PVPMATCH_GETDATA, OnGetPvpMatchData) ;
	ON_MSG( PACKETTYPE_PVPMATCH_JOIN, OnJoinPvpMatch );
	ON_MSG( PACKETTYPE_PVPMATCH_CANCEL, OnCancelPvpMatch );
#ifdef __PVP_MATCH_REV
	ON_MSG( PACKETTYPE_PVPMATCH_QUEUE, OnGetQueueingMatches );
	ON_MSG( PACKETTYPE_PVPMATCH_CREATE, OnCreatePvpMatch );
#endif // __PVP_MATCH_REV
#endif // __PVP_MATCH
#ifdef __SYS_LOTTERY
	ON_MSG( PACKETTYPE_ROULETTE_START, OnRouletteStart );
	ON_MSG( PACKETTYPE_ROULETTE_INIT, OnRouletteInit );
	ON_MSG( PACKETTYPE_ROULETTE_END, OnRouletteEnd );
	ON_MSG( PACKETTYPE_SCRATCH_INIT, OnScratchCardInit );
	ON_MSG( PACKETTYPE_SCRATCH_GET, OnScratchCardGet );
#endif
#ifdef __WIKI
	ON_MSG(PACKETTYPE_WIKICI,OnWikiCreateItem);
#endif // __WIKI
}

CDPSrvr::~CDPSrvr()
{
	m_dpidCache = DPID_UNKNOWN;			// Ä³½¬¼­¹ö DPID
}

void CDPSrvr::SysMessageHandler( LPDPMSG_GENERIC lpMsg, DWORD dwMsgSize, DPID idFrom )
{
#ifdef __SYSSECURITY
try{
#endif
	switch( lpMsg->dwType )
	{
		case DPSYS_CREATEPLAYERORGROUP:
			{
#ifdef __CRASH_0404
				CCrashStatus::GetInstance()->SetLastPacket( this, 0xCCCCCCCC );
#endif	// __CRASH_0404
				LPDPMSG_CREATEPLAYERORGROUP lpCreatePlayer	= (LPDPMSG_CREATEPLAYERORGROUP)lpMsg;
				OnAddConnection( lpCreatePlayer->dpId );
				break;
			}
		case DPSYS_DESTROYPLAYERORGROUP:
			{
#ifdef __CRASH_0404
				CCrashStatus::GetInstance()->SetLastPacket( this, 0xDDDDDDDD );
#endif	// __CRASH_0404
				LPDPMSG_DESTROYPLAYERORGROUP lpDestroyPlayer	= (LPDPMSG_DESTROYPLAYERORGROUP)lpMsg;
				OnRemoveConnection( lpDestroyPlayer->dpId );
				break;
			}
	}
#ifdef __CRASH_0404
	CCrashStatus::GetInstance()->SetLastPacket( this, 0xFFFFFFFF );
#endif	// __CRASH_0404

#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s [MESSAGE HANDLER, SYSTEM]..[TESTLOG]",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::UserMessageHandler( LPDPMSG_GENERIC lpMsg, DWORD dwMsgSize, DPID idFrom )
{
//#ifdef __SYSSECURITY
//try{
//#endif
	LPBYTE lpBuffer		= (LPBYTE)lpMsg + sizeof(DPID);
	u_long uBufSize		= dwMsgSize - sizeof(DPID);

#ifdef __CRASH_0404
	CCrashStatus::GetInstance()->SetLastPacket( this, 0xEEEEEEEE );
#endif	// __CRASH_0404
	CAr ar( lpBuffer, uBufSize );
	GETTYPE( ar )

	void ( theClass::*pfn )( theParameters )	=	GetHandler( dw );

#ifdef __CRASH_0404
	CCrashStatus::GetInstance()->SetLastPacket( this, dw );
#endif	// __CRASH_0404
	if( pfn ) 
	{
		( this->*( pfn ) )( ar, idFrom, *(UNALIGNED LPDPID)lpMsg, lpBuffer, uBufSize );
	}
//#ifdef __SYSSECURITY
//}
//catch(...)
//{
	//Error("Error on Line %d in %s",__LINE__,__FILE__);
//	Error("Error on Line %d in %s [MESSAGE HANDLER, USER] ..[TESTLOG]",__LINE__,__FILE__);
//}
//#endif
}

void CDPSrvr::OnAddConnection( DPID dpid )
{
#ifdef __SYSSECURITY
try{
#endif
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRemoveConnection( DPID dpid )
{
#ifdef __SYSSECURITY
try{
#endif
	// ½ÇÁ¦ Ä³½¬ ¼­¹ö°¡ ºÙÀ» °æ¿ìµµ ÀÖ°í, Å×½ºÆ® ¿ëÀ¸·Î telnetÀÌ ºÙÀ» °æ¿ìµµ ÀÖ´Ù.
	// Ä³½¬¼­¹ö¿Í ¿¬°áÀÌ ²÷±â¸é, Ä³½¬ ¼­¹ö¿Í ¿¬°èµÈ À¯ÀúµéÀ» ²÷¾î¾ß ÇÑ´Ù.
	// À§ 2°¡Áö¸¦ °í·ÁÇØ¼­, À¯Àú°¡ µî·ÏµÈ ¿¬°á¸¸À» ½ÇÁ¦ Ä³½¬¼­¹ö·Î °£ÁÖÇÏ°í
	// µî·ÏÇÏ°Ô ÇÑ´Ù.
	if( dpid == m_dpidCache )
	{
		g_UserMng.RemoveAllUsers();		
		m_dpidCache = DPID_UNKNOWN;	
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnAddUser( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	m_dpidCache = dpidCache;			// Ä³½¬¼­¹öÀÇ DPID¸¦ º¸°üÇÑ´Ù.

	TCHAR	lpszAccount[MAX_ACCOUNT], lpszpw[MAX_PASSWORD], lpAddr[16];
	DWORD	dwAuthKey;
	u_long	idPlayer;
	BYTE	nSlot;
	DPID	dpidSocket;

	ar >> dwAuthKey >> idPlayer >> nSlot;
	ar >> dpidSocket;
	ar.ReadString( lpszAccount, MAX_ACCOUNT );
	ar.ReadString( lpszpw, MAX_PASSWORD );
	ar.ReadString( lpAddr, 16 );

#ifdef __HOT_EDIT
	if( nSlot >= 3 || nSlot < 0)
	{
		CString strPacket;
		strPacket.Format( "[RGuard][Cheat] Slots: %s , Player ID %s -> Type: Character Check! ", nSlot, idPlayer);
		RGuardLog( strPacket, "..\\RGuard\\Logs\\_bloquer.txt" );
		return;
	}
#endif // __HOT_EDIT
	
	if( nSlot >= 3 )
		return;

	CUser* pUser = (CUser*)prj.GetUserByID( idPlayer );
	if( pUser )
	{
		//WriteLog( "CDPSrvr::OnAddUser idPlayer:%d account:%s DPID:%d", idPlayer, lpszAccount, dpidUser );
		// Ä³½¬¼­¹ö¿¡´Â socket¹øÈ£¸¦ º¸³»¾ß ÇÑ´Ù. ( pUser->m_Snapshot.dpidUser´Â ¼ÒÄÏ¹øÈ£ )
		QueryDestroyPlayer( pUser->m_Snapshot.dpidCache, pUser->m_Snapshot.dpidUser, pUser->m_dwSerial, pUser->m_idPlayer ); // pUser->m_Snapshot.dpidUser¿¡´Â ¼ÒÄÏ¹øÈ£°¡ µé¾î°¡ ÀÖ´Ù.
		QueryDestroyPlayer( dpidCache, dpidSocket, dpidUser, idPlayer );	
		return;
	}

	pUser = g_UserMng.AddUser( dpidCache, dpidUser, dpidSocket );
	if( pUser == NULL )
		return;

	pUser->m_dwAuthKey = dwAuthKey;
	memcpy( pUser->m_playAccount.lpAddr, lpAddr, 16 );

	//	TRANS
	BEFORESENDDUAL( arJoin, PACKETTYPE_JOIN, dpidCache, dpidUser );
	arJoin << dwAuthKey;
	arJoin.WriteString( lpszAccount );
	arJoin.WriteString( lpszpw );
	arJoin << nSlot << idPlayer;
	SEND( arJoin, &g_dpDBClient, DPID_SERVERPLAYER );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnRemoveUser( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
#ifdef __ANTIHACK	
/*
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );

	CString str;
	long sek;
	time( &sek);

    string zeit = ctime( &sek); 
	str.Format("%s leaved the Game.", pUser->GetName());
	std::cout << zeit << str << endl;
*/
#endif 	
	g_UserMng.RemoveUser( (DWORD)dpidUser ); // dpidUser´Â CACHE¿¡¼­ »ç¿ëµÇ´Â serialÇÑ °ª 
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s ... CDPSrvr::OnRemoveUser()",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnChat( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	static	TCHAR	sChat[1024];
	if( uBufSize > 1031 )	// 4 + 4 + 1024 - 1		= 1031
		return;

	ar.ReadString( sChat, 1024 );
	CString strChat	= sChat;
	strChat.Replace( "\\n", " " );
	
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
#ifdef __ANTIHACK	
	if(!g_eLocal.GetState(EVE_CHATOFF))
	{
	long sek;
    time( &sek);
    string zeit = ctime( &sek); 
	CString strChatCon;
	strChatCon.Format( "%s : %s",pUser->GetName(), strChat);
	std::cout << zeit << strChatCon << endl;
	}
#endif // __ANTIHACK
	if( IsValidObj( pUser ) ) 
	{
		if( pUser->m_dwAuthorization >= AUTH_LOGCHATTING )		// ÀÏ¹ÝÀ¯Àú°¡ ¾Æ´Ï¸é ·Î±×³²±è ¸ðµç ·Î±×³²±è
		{
			g_dpDBClient.SendLogGamemaChat( pUser, strChat );
		}
		if( sChat[0] == '/'  && ParsingCommand( strChat, (CMover*)pUser ) )
		{
#ifdef  __ANTIHACK_EXTENDED
// Command Loggs		
		if( pUser->m_dwAuthorization >= AUTH_GAMEMASTER )		// ÀÏ¹ÝÀ¯Àú°¡ ¾Æ´Ï¸é ·Î±×³²±è ¸ðµç ·Î±×³²±è
		{
		CString strPacket;
		CString strPatch;
		strPacket.Format( "[RGuard] Command-GM -> %s", sChat);
		strPatch.Format( "..\\RGuard\\Logs\\Command-GM\\%s.txt", pUser->GetName() );
		RGuardLog( strPacket, strPatch );
		}else
		{
//Chat loggs 
		CString strPacket;
		CString strPatch;
		strPacket.Format( "[RGuard] Command -> %s", sChat);
		strPatch.Format( "..\\RGuard\\Logs\\Command\\%s.txt", pUser->GetName() );
		RGuardLog( strPacket, strPatch );
		}
#endif			
			return;
		}
		if( pUser->IsMode( TALK_MODE ) )
		{
#ifdef  __ANTIHACK_EXTENDED
//Command Chat loggs	
		if( pUser->m_dwAuthorization >= AUTH_GAMEMASTER )		// ÀÏ¹ÝÀ¯Àú°¡ ¾Æ´Ï¸é ·Î±×³²±è ¸ðµç ·Î±×³²±è
		{
		CString strPacket;
		CString strPatch;
		strPacket.Format( "[RGuard] Chat -> %s", strChat);
		strPatch.Format( "..\\RGuard\\Logs\\Chat-GM\\%s.txt", pUser->GetName() );
		RGuardLog( strPacket, strPatch );
		}else{
// Chat Loggs
		CString strPacket;
		CString strPatch;
		strPacket.Format( "[RGuard] Chat -> %s", strChat);
		strPatch.Format( "..\\RGuard\\Logs\\Chat\\%s.txt", pUser->GetName() );
		RGuardLog( strPacket, strPatch );

		}
#endif
			return;
		}
#ifdef __JEFF_9_20
#if __VER >= 12 // __LORD
		int nText	= pUser->GetMuteText();
		if(  nText )
		{
			pUser->AddDefinedText( nText );
			return;
		}
#else	// __LORD
		if( pUser->IsMute() )
			return;
#endif	// __LORD
#endif	// __JEFF_9_20

		if( !( pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_FONTEDIT ) ) )
		{
//			strChat		= sChat;
//			strChat.Replace( "\\n", " " );
			ParsingEffect( sChat, strlen(sChat) );
		}
		strChat	= sChat;
		
//		RemoveCRLF( sChat );
#ifdef  __ANTIHACK_EXTENDED
// Command Loggs
		if( pUser->m_dwAuthorization >= AUTH_GAMEMASTER )		// ÀÏ¹ÝÀ¯Àú°¡ ¾Æ´Ï¸é ·Î±×³²±è ¸ðµç ·Î±×³²±è
		{
		CString strPacket;
		CString strPatch;
		strPacket.Format( "[RGuard] Chat -> %s", strChat);
		strPatch.Format( "..\\RGuard\\Logs\\Chat-GM\\%s.txt", pUser->GetName() );
		RGuardLog( strPacket, strPatch );
		}else{
// Chat loggs
		CString strPacket;
		CString strPatch;
		strPacket.Format( "[RGuard] Chat -> %s", strChat);
		strPatch.Format( "..\\RGuard\\Logs\\Chat\\%s.txt", pUser->GetName() );
		RGuardLog( strPacket, strPatch );

		}
#endif
		strChat.Replace( "\\n", " " );
		g_UserMng.AddChat( pUser, strChat );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnCtrlCoolTimeCancel( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser;
	CCommonCtrl* pCtrl;
	pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

#ifdef __PVP_MATCH
	if( pUser->GetMatchId() != NULL_ID && (pUser->GetMatchType() == PVP_MATCH_HTL || pUser->GetMatchType() == PVP_MATCH_CTF ) )
	{
		CPvpMatchFLAG *pMatch = (CPvpMatchFLAG*)CPvpMatchMng::Instance()->GetMatch(pUser->GetMatchId());
		if( pMatch )
		{
			pMatch->CancelCoolTime((CMover*)pUser);
		}
	}
#endif
	
	((CMover*)pUser)->m_dwCtrlReadyTime = 0xffffffff;

	pCtrl = (CCommonCtrl*)prj.GetCtrl( ((CMover*)pUser)->m_dwCtrlReadyId );
	if( IsValidObj( pCtrl ) == FALSE )
		return;

	((CMover*)pUser)->m_dwCtrlReadyId = NULL_ID;

	pCtrl->m_dwCtrlReadyTime = 0xffffffff;
	pCtrl->m_bAction         = FALSE;
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnDoEquip( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD nId;
	int nPart;

	ar >> nId;
	ar >> nPart;		
	
	if( nPart >= MAX_HUMAN_PARTS )	
		return;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == FALSE )
		return;

#ifdef __SWITCH_FIX
    if( pUser->GetHitPoint() >  pUser->GetMaxHitPoint() )
		pUser->SetHitPoint( pUser->GetMaxHitPoint());

	if( pUser->GetManaPoint() >  pUser->GetMaxManaPoint() )
		pUser->SetManaPoint( pUser->GetMaxManaPoint() );

	if( pUser->GetFatiguePoint() >  pUser->GetMaxFatiguePoint() )
		pUser->SetFatiguePoint( pUser->GetMaxFatiguePoint() );
#endif

	CItemElem* pItemElem = pUser->m_Inventory.GetAtId( nId );
	if( IsUsableItem( pItemElem ) == FALSE )
			return;
	if( nPart > 0 )
	{
		if( pUser->m_Inventory.IsEquip( nId ) )
		{
			if( pItemElem != pUser->m_Inventory.GetEquip( nPart ) )
				return;
		}
	}
	else
	{
		if( pUser->m_Inventory.IsEquip( nId ) )
			return;
	}
#ifdef __HACK_1023
	ItemProp* pItemProp		= pItemElem->GetProp();
	if( pItemProp && pItemProp->dwParts == PARTS_RIDE )
	{
		if( !pUser->m_Inventory.IsEquip( nId ) )
		{
			FLOAT fVal;
			ar >> fVal;
			if( fVal != pItemProp->fFlightSpeed )
			{
				pUser->AddDefinedText( TID_GAME_MODIFY_FLIGHT_SPEED );
				return;
			}
		}
	}
#endif	// __HACK_1023

	if( pUser->IsDie() == FALSE )
	{
		pUser->DoUseEquipmentItem( pItemElem, nId, nPart );

		if( pUser->m_nJob == JOB_FORCEMASTER_HERO )
		{
			if( pUser->GetHitPoint() > pUser->GetMaxHitPoint() )
				pUser->SetHitPoint(pUser->GetMaxHitPoint());
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnMoveItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nItemType, nSrcIndex, nDstIndex;
	ar >> nItemType >> nSrcIndex >> nDstIndex;

	if( nSrcIndex == nDstIndex )
		return;
	if( nDstIndex >= MAX_INVENTORY || nSrcIndex >= MAX_INVENTORY )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == FALSE )
		return;

	CItemElem* pItemSrc = pUser->m_Inventory.GetAt( nSrcIndex );
	CItemElem* pItemDst = pUser->m_Inventory.GetAt( nDstIndex );
	if( pItemDst == NULL || IsUsableItem( pItemDst ) ) // ºó °ø°£ or °Å·¡ÁßÀÌÁö ¾Ê´Â ¾ÆÀÌÅÛ ?			
	{	
		if( IsUsableItem( pItemSrc ) )					// °Å·¡ÁßÀÌÁö ¾Ê´Â ¾ÆÀÌÅÛ ?
		{
			pUser->m_Inventory.Swap( nSrcIndex, nDstIndex );
			pUser->AddMoveItem( 0, nSrcIndex, nDstIndex );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnDropItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwItemType;
	DWORD dwItemId;
	short nDropNum;
	D3DXVECTOR3 vPos;

	ar >> dwItemType >> dwItemId >> nDropNum >> vPos;

	if( nDropNum <= 0 )
		return;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj(pUser) )
	{
		CItemElem* pItemElem	= (CItemElem*)pUser->GetItemId( dwItemId );
		if( g_eLocal.GetState( EVE_DROPITEMREMOVE ) )
		{
			if( IsUsableItem( pItemElem ) && pUser->IsDropable( pItemElem, FALSE ) )
				pUser->RemoveItem( (BYTE)dwItemId, nDropNum );
		}
		else
		{
			pUser->DropItem( (DWORD)dwItemId, nDropNum, vPos );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnDropGold( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
#if __VER >= 8  	//8Â÷°ÔÀÓ³»µ·µå·Ó±ÝÁö

	return;

#else	//  __VER >= 8  

	DWORD dwGold;
	D3DXVECTOR3 vPos;
	ar >> dwGold >> vPos;

	BOOL bLimit = FALSE;
	if( dwGold > 30000 )	// 3¸¸ Æä³Ä ÀÌ»óÀº ¶¥¿¡ ¶³¾î¶ß¸± ¼ö ¾ø½À´Ï´Ù. 
	{
		dwGold = 30000;
		bLimit = TRUE;
	}

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( g_eLocal.GetState( EVE_DROPITEMREMOVE ) )
		{
			if( pUser->GetGold() >= (int)dwGold )	// raiders.2006.11.28
				pUser->AddGold( -dwGold );
		}
		else
		{
			if( pUser->DropGold( dwGold, vPos ) != NULL && bLimit )
				pUser->AddDefinedText( TID_GAME_LIMITMONEY, "" );
		}
	}

#endif	//	  __VER >= 8  
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnReplace( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	ASSERT( 0 );
	Error("CDPSrvr::OnReplace called\n");
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnScriptDialogReq( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	static TCHAR lpKey[256];
	OBJID objid;
	int nGlobal1, nGlobal2, nGlobal3, nGlobal4;

	ar >> objid;
 	ar.ReadString( lpKey, 256 );

	ar >> nGlobal1 >> nGlobal2 >> nGlobal3 >> nGlobal4;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __QUEST_1208
		DWORD dwTickCount	= GetTickCount();
		if( dwTickCount < pUser->m_tickScript + 400 )
			return;
		pUser->m_tickScript	= dwTickCount;
#endif	// __QUEST_1208
		CMover* pMover	= prj.GetMover( objid );
		if( IsValidObj( pMover ) )
		{
#ifdef __HACK_1130
			char lpOutputString[512]	= { 0,};
			sprintf( lpOutputString, "npc = %s, key = %s, n1 = %d, n2 = %d, n3 = %d, n4 = %d",
				pMover->GetName(), lpKey, nGlobal1, nGlobal2, nGlobal3, nGlobal4 );
			OutputDebugString( lpOutputString );
#endif	// __HACK_1130

			D3DXVECTOR3 vOut	= pUser->GetPos() - pMover->GetPos();
			if( fabs( (double)D3DXVec3LengthSq( &vOut ) ) > MAX_LEN_MOVER_MENU )
			{
				return;
			}
		#if !defined(__REMOVE_SCIRPT_060712)
			CScriptDialog::SetLatestDialog( pMover->GetName(), lpKey );
		#endif
			if( pMover->m_pNpcProperty &&
				pMover->m_pNpcProperty->IsDialogLoaded() )
			{
				if( lstrlen( lpKey ) == 0 )
					lstrcpy( lpKey, _T( "#init" ) );
				if( nGlobal3 == 0 )	
					nGlobal3 = (int)pMover->GetId();
				if( nGlobal4 == 0 )	
					nGlobal4 = (int)pUser->GetId();

				pMover->m_pNpcProperty->RunDialog( lpKey, NULL, nGlobal1, (int)pMover->GetId(), (int)pUser->GetId(), nGlobal2 );

				// Äù½ºÆ® Á¶°Ç ´ëÈ­¿¡ ¸Â´Â Å°ÀÏ °æ¿ì´Â ´ëÈ­ ¼º°ø ÇÃ·ºÀ» ¼¼ÆÃÇÏ°í Äù½ºÆ® Á¤º¸¸¦ Å¬¶óÀÌ¾ðÆ®¿¡ º¸³»ÁØ´Ù.
				for( int i = 0; i < pUser->m_nQuestSize; i++ )
				{
					LPQUEST lpQuest = &pUser->m_aQuest[ i ];
					QuestProp* pQuestProp = pUser->m_aQuest[ i ].GetProp();
					if( pQuestProp )
					{
						if( strcmp( pQuestProp->m_szEndCondDlgCharKey, pMover->m_szCharacterKey ) == 0 )
						{
							if( strcmp( pQuestProp->m_szEndCondDlgAddKey, lpKey ) == 0 )
							{
								lpQuest->m_bDialog = TRUE;
								pUser->AddSetQuest( lpQuest );
								break;
							}
						}
					}
				}
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRevival( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CWorld* pWorld;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) )
	{
		pUser->m_Resurrection_Data.bUseing = FALSE;

		if( pUser->IsDie() == FALSE )
		{
			Error( "OnRevival\t// %s is not dead", pUser->GetName() );
			return;
		}
		
		BOOL bGuildCombat = FALSE;

		CItemElem* pItemElem = pUser->m_Inventory.GetAtItemId( II_SYS_SYS_SCR_RESURRECTION );
		if( IsUsableItem( pItemElem ) )
		{
			pUser->m_nDead = PROCESS_COUNT * 5;		// Á×Àº ÈÄ 5ÃÊ°£Àº ¹«Àû

#if __VER >= 8 // __S8_PK
			if( pUser->IsChaotic() )
			{
				pUser->SubDieDecExp( TRUE, 0, TRUE );		// Á×¾î¼­ ºÎÈ°ÇÏ¸é °âÄ¡ ±ðÀÓ,.
			}
			else
			{
#if __VER < 12 // __ANGEL_NODIE
				if( !pUser->m_bLastPK && !pUser->m_bGuildCombat )
					pUser->RemoveAngel();
#endif // __ANGEL_NODIE
			}
#endif // __VER >= 8 // __S8_PK
			float fRate = 0.1f;
#if __VER >= 9 // __S_9_ADD
			fRate = 0.2f;
#else // __S_9_ADD
			
			int nLevel	= pUser->GetLevel();
			if( nLevel == 1 )		{ fRate	= 0.8f; }
			else if( nLevel == 2 )	{ fRate	= 0.6f; }
			else if( nLevel <= 5 )	{ fRate	= 0.5f; }
			else if( nLevel <= 10 )	{ fRate	= 0.4f; }
			else if( nLevel <= 15 )	{ fRate	= 0.3f; }
#endif // __S_9_ADD

			pUser->m_pActMover->ClearState();

			if( pWorld->GetID() == WI_WORLD_GUILDWAR )
				fRate = 1.0f;
#ifdef __PLAYER_WAR
			if( pWorld->GetID() == WI_WORLD_RHYOS )
				fRate = 1.0f;
#endif

#if __VER < 9 // __S_9_ADD	// ¾Æ·¡¿¡¼­ Ã¤¿öÁÖ°í ÆÐÅ¶±îÁö º¸³»¹ö¸®´Â °ÍÀ¸·Î ¼öÁ¤
			pUser->SetHitPoint( (int)(pUser->GetMaxHitPoint() * fRate) );	// hp È¸º¹

			int nVal	= (int)(pUser->GetMaxManaPoint() * fRate);			// mp È¸º¹
			if( pUser->GetManaPoint() < nVal )
				pUser->SetManaPoint( nVal );
			
			nVal	= (int)(pUser->GetMaxFatiguePoint() * fRate);			// fp È¸º¹
			if( pUser->GetFatiguePoint() < nVal )
				pUser->SetFatiguePoint( nVal );
#endif // __S_9_ADD

			if( pWorld->GetID() == WI_WORLD_GUILDWAR )
			{
				g_UserMng.AddHdr( pUser, SNAPSHOTTYPE_REVIVAL );
				g_GuildCombatMng.JoinObserver( pUser );
			}
#ifdef __PLAYER_WAR
			else if( pWorld->GetID() == WI_WORLD_RHYOS	 )
			{
				g_UserMng.AddHdr( pUser, SNAPSHOTTYPE_REVIVAL );
				g_War.TeleportToWaitArea( pUser );
			}
#endif
			else
			{
				g_UserMng.AddHdr( pUser, SNAPSHOTTYPE_REVIVAL );

				ItemProp* pItemProp = pItemElem->GetProp();
				if( pItemProp && pItemProp->dwSfxObj3 != -1 )
					g_UserMng.AddCreateSfxObj((CMover *)pUser, pItemElem->GetProp()->dwSfxObj3 );

				// »ó¿ëÈ­ ¾ÆÀÌÅÛ »ç¿ë ·Î±× »ðÀÔ
				g_dpDBClient.SendLogSMItemUse( "1", pUser, pItemElem, pItemProp );
				pUser->RemoveItem( (BYTE)pItemElem->m_dwObjId, 1 );
			}

#if __VER >= 9 // __S_9_ADD
			pUser->SetPointParam( DST_HP, (int)( pUser->GetMaxHitPoint() * fRate ) );
					
			int nVal	= (int)(pUser->GetMaxManaPoint() * fRate);			// mp È¸º¹
			if( pUser->GetManaPoint() < nVal )
				pUser->SetPointParam( DST_MP, nVal );
			
			nVal	= (int)(pUser->GetMaxFatiguePoint() * fRate);			// fp È¸º¹
			if( pUser->GetFatiguePoint() < nVal )
				pUser->SetPointParam( DST_FP, nVal );			
#endif // __S_9_ADD
		}
		else
		{
			Error( "Error CMover::OnRevival Not Inventory RevivalItem" );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRevivalLodestar( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CWorld* pWorld;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) )
	{
#ifdef __PVP_MATCH
		if( pUser->GetMatchId() != NULL_ID )
			return;
#endif
		pUser->m_Resurrection_Data.bUseing = FALSE;

		if( pUser->IsDie() == FALSE )
		{
			// ÀÌ¸®·Î µé¾î¿À´Â °æ¿ì°¡ »ý±ä´Ù. »ý°¢¿£ ÀÌ¹Ì ÇÑ¹ø ¿©±æ µé¾î¿Ô´Ù°¡ ·º °É¸°µ¿¾È 
			// ·Îµå½ºÅ¸¸¦ ¶Ç ´©¸£¸é µé¾î¿À´Â°Ô ¾Æ´Ñ°¡ ½Í´Ù.
			return;
		}
//#if __VER < 9 
		CCommonCtrl* pCtrl	= CreateExpBox( pUser );
		if( pCtrl )
		{
			pCtrl->AddItToGlobalId();
			pWorld->ADDOBJ( pCtrl, FALSE, pUser->GetLayer() );
			g_dpDBClient.SendLogExpBox( pUser->m_idPlayer, pCtrl->GetId(), pCtrl->m_nExpBox );
		}
//#endif
		
		BOOL bGuildCombat = FALSE;
		
		g_dpDBClient.SendLogLevelUp( (CMover*)pUser, 9 );	// ·Îµå½ºÅ¸·Î ºÎÈ° ·Î±×

		pUser->m_nDead = PROCESS_COUNT * 5;		// Á×Àº ÈÄ 5ÃÊ°£Àº ¹«Àû
		float fRate		= pUser->SubDieDecExp();		// Á×¾î¼­ ºÎÈ°ÇÏ¸é °âÄ¡ ±ðÀÓ,.
		pUser->m_pActMover->ClearState();

		if( pWorld->GetID() == WI_WORLD_GUILDWAR )
			fRate = 1.0f;
#ifdef __PLAYER_WAR
		if( pWorld->GetID() == WI_WORLD_RHYOS )
			fRate = 1.0f;
#endif
#if __VER >= 11 // __GUILD_COMBAT_1TO1
		else if( g_GuildCombat1to1Mng.IsPossibleUser( pUser ) )
			fRate = 1.0f;
#endif // __GUILD_COMBAT_1TO1
#if __VER >= 9 // __S_9_ADD
		else
			fRate = 0.2f;
#endif // __S_9_ADD
		
#if __VER < 9 // __S_9_ADD	// ¾Æ·¡¿¡¼­ Ã¤¿öÁÖ°í ÆÐÅ¶±îÁö º¸³»¹ö¸®´Â °ÍÀ¸·Î ¼öÁ¤
		pUser->SetHitPoint( (int)(pUser->GetMaxHitPoint() * fRate) );	// hp È¸º¹
		
		int nVal	= (int)(pUser->GetMaxManaPoint() * fRate);			// mp È¸º¹
		if( pUser->GetManaPoint() < nVal )
			pUser->SetManaPoint( nVal );
		
		nVal	= (int)(pUser->GetMaxFatiguePoint() * fRate);			// fp È¸º¹
		if( pUser->GetFatiguePoint() < nVal )
			pUser->SetFatiguePoint( nVal );
#endif // __S_9_ADD
/*
#ifdef __COLOSSEUM
  if( pWorld->GetID() == WI_WORLD_COLOSSEUM )
	{
		CParty* pParty;
		pParty	= g_PartyMng.GetParty( pUser->m_idparty );
		CColosseumMatch* pColoMatch = CColosseumMng::GetInstance()->GetMatchByParty( pParty );
		if( pColoMatch )
		{
			pColoMatch->KickUser( pUser->GetId());
		}
	}
#endif // __COLOSSEUM
*/
		if( pWorld->GetID() == WI_WORLD_GUILDWAR )
		{
			g_UserMng.AddHdr( pUser, SNAPSHOTTYPE_REVIVAL );
			g_GuildCombatMng.JoinObserver( pUser );
		}
#ifdef __PLAYER_WAR
		else if( pWorld->GetID() == WI_WORLD_RHYOS )
		{
			g_UserMng.AddHdr( pUser, SNAPSHOTTYPE_REVIVAL );
			g_War.TeleportToWaitArea( pUser );
		}
#endif
		else
		{
			g_UserMng.AddHdr( pUser, SNAPSHOTTYPE_REVIVAL_TO_LODESTAR );
		}		

#if __VER >= 9 // __S_9_ADD
		pUser->SetPointParam( DST_HP, (int)(pUser->GetMaxHitPoint() * fRate) );	// hp È¸º¹
		
		int nVal	= (int)(pUser->GetMaxManaPoint() * fRate);			// mp È¸º¹
		//if( pUser->GetManaPoint() < nVal )
			pUser->SetPointParam( DST_MP, nVal );
		
		nVal	= (int)(pUser->GetMaxFatiguePoint() * fRate);			// fp È¸º¹
		//if( pUser->GetFatiguePoint() < nVal )
			pUser->SetPointParam( DST_FP, nVal );
#endif // __S_9_ADD

		if( pWorld->GetID() == WI_WORLD_GUILDWAR )
			return;
#ifdef __PLAYER_WAR
		if( pWorld->GetID() == WI_WORLD_RHYOS )
			return;
#endif
			
#ifdef __PVP_MATCH
		if( pUser->GetMatchId() != NULL_ID )
			return;
#endif

#if __VER >= 12 // __SECRET_ROOM
		if( CSecretRoomMng::GetInstance()->IsInTheSecretRoom( pUser ) )
		{
			pUser->REPLACE( g_uIdofMulti, WI_WORLD_MADRIGAL, CSecretRoomMng::GetInstance()->GetRevivalPos( pUser ), REPLACE_NORMAL, nDefaultLayer );
			return;
		}
#endif // __SECRET_ROOM
		
		// º¸½º¸÷ ¸Ê¿¡¼­ Á×¾ú´Ù...
		// ±×·¯¸é ºÎÈ°Àº ¸¶À»¿¡¼­...
		if( pWorld->GetID() == WI_DUNGEON_MUSCLE || pWorld->GetID() == WI_DUNGEON_KRRR || pWorld->GetID() == WI_DUNGEON_BEAR )
		{			
			pUser->REPLACE( g_uIdofMulti, WI_WORLD_MADRIGAL, D3DXVECTOR3( 6968.0f, 0.0f, 3328.8f ), REPLACE_NORMAL, nDefaultLayer );
			return;
		}

		PRegionElem	pRgnElem	= NULL;
		if( pUser->IsChaotic()
#ifdef __JEFF_11_4
			&& !pWorld->IsArena()
#endif	// __JEFF_11_4
			)
		{
#if __VER >= 8 // __S8_PK
			if( pWorld->GetID() != pWorld->m_dwIdWorldRevival && pWorld->m_dwIdWorldRevival != 0 )
				pRgnElem	= g_WorldMng.GetRevivalPosChao( pWorld->m_dwIdWorldRevival, pWorld->m_szKeyRevival );
			if( NULL == pRgnElem )	// Find near revival pos
				pRgnElem	= g_WorldMng.GetNearRevivalPosChao( pWorld->GetID(), pUser->GetPos() );	
#else // __VER >= 8 // __S8_PK
			pRgnElem	= g_WorldMng.GetNearRevivalPosChao( pWorld->GetID(), pUser->GetPos() );
#endif // __VER >= 8 // __S8_PK
		}
		else
		{
			if( pWorld->GetID() != pWorld->m_dwIdWorldRevival && pWorld->m_dwIdWorldRevival != 0 )
				pRgnElem	= g_WorldMng.GetRevivalPos( pWorld->m_dwIdWorldRevival, pWorld->m_szKeyRevival );
			
			if( NULL == pRgnElem )	// Find near revival pos
				pRgnElem	= g_WorldMng.GetNearRevivalPos( pWorld->GetID(), pUser->GetPos() );	
		}

		if( pRgnElem ) 
			pUser->REPLACE( g_uIdofMulti, pRgnElem->m_dwWorldId, pRgnElem->m_vPos, REPLACE_FORCE, nRevivalLayer );
		else 
			pUser->REPLACE( g_uIdofMulti, pWorld->GetID(), pUser->GetPos(), REPLACE_FORCE, pUser->GetLayer() );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRevivalLodelight( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnSetLodelight( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_MARKING, pUser->GetWorld(), pUser->GetPos() ) )
			return;
		pUser->SetMarkingPos();
		pUser->AddDefinedText( TID_GAME_LODELIGHT, "" );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnIncStatLevel( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CHAR chID;
	ar >> chID;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		long nValue;
		
		switch( chID )
		{
			case 100:	
				pUser->IncStrLevel();
				nValue	= pUser->m_nStr;
				break;
			case 101:
				pUser->IncStaLevel();
				nValue	= pUser->m_nSta;
				break;
			case 102:
				pUser->IncDexLevel();
				nValue	= pUser->m_nDex;
				break;
			case 103:
				pUser->IncIntLevel();
				nValue	= pUser->m_nInt;
				break;
			default:
				return;			
		}
//		pUser->AddSetStatLevel( chID, nValue, pUser->m_nRemainGP );
		g_UserMng.AddSetStateLevel( pUser, chID, nValue );
		g_dpDBClient.SendLogLevelUp( pUser, 2 );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnCorrReq( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID idObj;
	ar >> idObj;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );		// ¾î´ÀÀ¯Àú·ÎºÎÅÍ ³¯¾Æ¿Â°Å³Ä.
	if( IsValidObj( pUser ) )
	{
		CMover *pMover = prj.GetMover( idObj );	// ¼±ÅÃµÈ ¿ÀºêÁ§Æ®ÀÇ Æ÷ÀÎÅÍ
		if( IsValidObj( pMover ) )
		{
			pUser->AddCorrReq( pMover );	// ¿äÃ»ÇÑ Å¬¶ó¿¡°Ô ¼±ÅÃµÈ ¿ÀºêÁ§Æ®ÀÇ Á¤º¸¸¦ º¸³¿.
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnCreateGuildCloak( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	if( g_eLocal.GetState( ENABLE_GUILD_INVENTORY ) == FALSE )		
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );		// ¾î´ÀÀ¯Àú·ÎºÎÅÍ ³¯¾Æ¿Â°Å³Ä.
	if( IsValidObj( pUser ) )
	{
		CGuild *pGuild = pUser->GetGuild();
		if( pGuild == NULL )
			return;
		if( pGuild->m_dwLogo == 0 ||							//  ·Î°í°¡ ÁöÁ¤µÇ¾î ÀÖÁö ¾Ê°Å³ª
			pGuild->IsMaster( pUser->m_idPlayer ) == FALSE )	// ¸¶½ºÅÍ°¡ ¾Æ´Ï°Å³ª
		{
			if( pGuild->m_dwLogo == 0 )
			{
				// ·Î±×°¡ ÁöÁ¤µÇÁö ¾Ê¾Æ¼­ ¸ø¸¸µë
				pUser->AddDefinedText( TID_GAME_GUILDSETTINGLOGO, "" );
			}
			else
			{
				// ¸¶½ºÅÍ°¡ ¾Æ´Ï¹Ç·Î ¸¸µé¼ö°¡ ¾øÀ½.
				pUser->AddDefinedText( TID_GAME_GUILDONLYMASTERLOGO, "" );
			}
			return;
		}

		// ±æµåÃ¢°í°¡ ¸ÁÅä¸¦ ³ÖÀ» °ø°£ÀÌ ÃæºÐÇÑÁö Ã¼Å©ÇÑ´Ù. ¹°·Ð ±æµå ¸ÁÅä¸¦ ±æµå Ã¢°í¿¡ ³ÖÀ»¶§ÀÌ´Ù. ¾Æ´Ï¶ó¸é ÁÖ¼®Ã³¸® ÇØÁÖ¼¼¿ë
		if ( MAX_BANK <= pGuild->m_GuildBank.GetCount() )
		{
			pUser->AddDefinedText( TID_GAME_GUILDBANKFULL, "" );		// ±æµåÃ¢°í°¡ ²ËÃ¡½ÃÀ¯~
			return;
		}

		if ( pGuild->m_nGoldGuild >= 10000 )	 // ±æµåÃ¢°í¿¡ µ·ÀÌ ÃæºÐÇÏ³Ä?
		{
			pGuild->m_nGoldGuild -= 10000;

			// ±æµåÃ¢°í¿¡¼­ µ· ÁöºÒÇÏ°í, ±æµå ¸ÁÅä¸¦ ±æµåÃ¢°í¿¡ »ý¼º½ÃÅ´.
//			BYTE nId;
			CItemElem itemElem;
			if( pGuild->m_dwLogo == 999 )	// Ä¿½ºÅÒ ·Î°í·Î ¼³Á¤µÇ¾î ÀÖÀ»¶§.
				itemElem.m_dwItemId	= II_ARM_S_CLO_CLO_BLANK;		// Ä¿½ºÅÒ¿ë ¹ÎÂ¥ ¸ÁÅä»ý¼º.
			else
			{
				if(pUser->IsAuthHigher(AUTH_GAMEMASTER) && pGuild->m_dwLogo > CUSTOM_LOGO_MAX - 7) // GM Guild Logo»ç¿ë ½Ã ÀÓÀÇ·Î ¸ÁÅä »ý¼º
					itemElem.m_dwItemId	= II_ARM_S_CLO_CLO_SYSCLOAK01;
				else
					itemElem.m_dwItemId	= II_ARM_S_CLO_CLO_SYSCLOAK01 + (pGuild->m_dwLogo - 1);
			}
			itemElem.m_nItemNum		= 1;
			// ±æµå ¾ÆÀÌµð¸¦ ¸ÁÅä¿¡ ¹ÚÀ½. Å¬¶ó¿¡¼± ¼ýÀÚ¸¦ ±â¹ÝÀ¸·Î Ä¿½ºÅÒ ¸ÁÅä¸¦ ÀÐ´Â´Ù.
			// Ä¿½ºÅÒ ¸ÁÅä°¡ ¾Æ´Ñ°æ¿ì´Â ÀÌ¹øÈ£·Î ±æµåÀÌ¸§À» º¸¿©ÁØ´Ù.
			itemElem.m_idGuild	= pGuild->m_idGuild;			
			

			// a. ¿äÃ»ÇÑ Å¬¶ó¿¡°Ô ±æµåÃ¢°í Æä³Ä°¡ ¼Ò¸ðµÇ¾úÀ½À» ¾Ë¸°´Ù.
			// b. ÇöÀç °°Àº ¼­¹ö¿¡ ÀÖ´Â °°Àº ±æµå¿øÀÎ Å¬¶óÀÌ¾ðÆ®¿¡°Ô Æä³Ä°¡ ¼Ò¸ðµÇ¾úÀ½À» ¾Ë¸°´Ù.
			// c. ´Ù¸¥ ¸ÖÆ¼¼­¹ö¼Â¿¡ ÀÖ´Â °°Àº ±æµå¿øÀÎ Å¬¶óÀÌ¾ðÆ®¿¡°Ô Æä³Ä°¡ ¼Ò¸ðµÇ¾úÀ»À» ¾Ë¸°´Ù.
			itemElem.SetSerialNumber();
			ItemProp* pItemProp		= itemElem.GetProp();
			if( pItemProp )
				itemElem.m_nHitPoint	= pItemProp->dwEndurance;
			else
				itemElem.m_nHitPoint	= 0;

			pUser->AddPutItemGuildBank( &itemElem );
			pGuild->m_GuildBank.Add( &itemElem );
			g_UserMng.AddPutItemElem( pUser, &itemElem );
						
			// ÀÚ½ÅÀÇ ±æµå¿øµéÀÇ ·çÇÁ¸¦ µ¹¸é¼­ ±æµå¸ÁÅä¸¦ »ç¼­ 10000Æä³Ä°¡ ¼Ò¸ðµÇ¾ú´Ù°í ¾Ë·ÁÁØ´Ù.
			// ¹°·Ð ·çÇÁ¿¡¼­ ¿äÃ»ÇÑ Å¬¶óÀÌ¾ðÆ®¿¡°Ôµµ ¸Þ½ÃÁö¸¦ ÇÔ²² º¸³½´Ù.
			CGuildMember*	pMember;
			CUser*			pUsertmp;
			CGuild*			pGuild = pUser->GetGuild();
			for( map<u_long, CGuildMember*>::iterator i = pGuild->m_mapPMember.begin();
			i != pGuild->m_mapPMember.end(); ++i )
			{
				pMember		= i->second;
				pUsertmp	= (CUser*)prj.GetUserByID( pMember->m_idPlayer );
				if( IsValidObj( pUsertmp ) )
				{
					pUsertmp->AddGetGoldGuildBank( 10000, 2, pMember->m_idPlayer, 1 );	// 2´Â ¾÷µ¥ÀÌÆ® ÇØ¾ßÇÒ Å¬¶óÀÌ°Ô
				}
			}
			// Çö ¸ÖÆ¼¼Â ¼­¹ö¿¡´Â À§ ·çÆ¾ÀÌ ¸ðµÎ 10000Æä³Ä°¡ ¼Ò¸ðµÊÀ» ¾Ë·ÈÀ¸¹Ç·Î DPCoreClient·Î Ä³½Ã¼­¹ö¿¡ ¿äÃ»ÇÏ¿© 
			// ¸ðµç ¸ÖÆ¼¼Â¿¡ 10000Æä³Ä°¡ ¼Ò¸ðµÇ¾ú´Ù°í ¾Ë¸°´Ù. ¹°·Ð º¸³»´Â ÀÌ ¸ÖÆ¼¼Â ¼­¹ö´Â ÀÌ ¸Þ½ÃÁö¸¦ ¹«½ÃÇØ¾ß ÇÑ´Ù. ( ¹«½ÃÇÏ°Ô ÇØ³ùÁö¸¸ Àß µÉ·±Áö -_- )
			g_DPCoreClient.SendGuildMsgControl_Bank_Penya( pUser, 10000, 2, 1 ); 	// 2´Â ¾÷µ¥ÀÌÆ® ÇØ¾ßÇÒ ´Ù¸¥ ¿ùµå¼­¹öÀÇ Å¬¶óÀÌ¾ðÆ®
			UpdateGuildBank(pGuild, GUILD_CLOAK, 0, pUser->m_idPlayer, &itemElem, 10000, 1 ); // 0Àº ±æµå Æä³Ä¸¦ ¾÷µ¥ÀÌÆ® ÇÑ´Ù´Â °ÍÀÌ´Ù.(½ÇÀº ¸ðµç°ÍÀ» ¾÷µ¥ÀÌÆ®ÇÏÁö¸¸ -_-)
			pUser->AddDefinedText( TID_GAME_GUILDCREATECLOAK, "" );
		} 
		else
		{
			pUser->AddDefinedText( TID_GAME_GUILDNEEDGOLD, "" );		// ±æµåÃ¢°í¿¡ µ·ÀÌ ¾ö¶º!
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryGetDestObj( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objid;
	ar >> objid;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CMover* pMover	= prj.GetMover( objid );
		if( IsValidObj( pMover ) && !pMover->IsEmptyDestObj() )
			pUser->AddGetDestObj( objid, pMover->GetDestId(), pMover->m_fArrivalRange );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGetDestObj( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objid, objidDest;
	ar >> objid >> objidDest;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
		pUser->SetDestObj( objidDest );
/*
	{
		if( NULL_ID == objid )
		{
			pUser->SetDestObj( objidDest );
		}
		else
		{
			CUser* ptr	= prj.GetUser( objid );
			if( IsValidObj( ptr ) )
				ptr->AddGetDestObj( pUser->GetId(), objidDest, ptr->m_fArrivalRange );
		}
	}
*/
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryGetPos( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objid;
	ar >> objid;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CMover* pMover	= prj.GetMover( objid );
		if( IsValidObj( pMover ) )
		{
			if( FALSE == pMover->IsPlayer() )
			{
				pUser->AddGetPos( objid, pMover->GetPos(), pMover->GetAngle() );
			}
			else
			{
				( (CUser*)pMover )->AddQueryGetPos( pUser->GetId() );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGetPos( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	D3DXVECTOR3 vPos;
	float fAngle;
	OBJID objid;
	ar >> vPos >> fAngle >> objid;
	
	if( _isnan((double)fAngle) )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		D3DXVECTOR3 vDistance	= pUser->GetPos() - vPos;
		if( D3DXVec3LengthSq( &vDistance ) > 1000000.0F )
		{
//			Error( "PACKETTYPE_GETPOS" );
			return;
		}

		if( NULL_ID == objid )
		{
			pUser->SetPos( vPos );
			pUser->SetAngle( fAngle );
			
			pUser->m_fWaitQueryGetPos	= FALSE;
			
			if( FALSE == pUser->IsEmptyDestPos() )
				pUser->SetDestPos( pUser->GetDestPos(), pUser->m_bForward, FALSE );
		}
		else
		{
			CUser* ptr	= prj.GetUser( objid );
			if( IsValidObj( ptr ) )
				ptr->AddGetPos( pUser->GetId(), vPos, fAngle );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPartyRequest( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uLeaderid, uMemberid;
	BOOL bTroup;
	ar >> uLeaderid >> uMemberid;
	ar >> bTroup;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
//	CUser* pPartyLeader = static_cast<CUser*>( prj.GetUserByID( uLeaderid ) );
//#ifdef __NO_TRADE
//    if(g_eLocal.GetState(EVE_NO_TRADE))
//  	{		
//		if( !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER) && !pPartyLeader->m_dwAuthorization == AUTH_GENERAL )
//		{		
//			pUser->AddText("Unauthorized Action.");
//			return;
//		}
//	}
//#endif // _NO_TRADE
	if( IsValidObj( pUser ) && pUser->m_idPlayer == uLeaderid )
		InviteParty( uLeaderid, uMemberid, bTroup );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPartyRequestCancle( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uLeaderid, uMemberid;
	int nMode;
	ar >> uLeaderid >> uMemberid >> nMode;

	CUser* pUser = g_UserMng.GetUserByPlayerID( uLeaderid );
	if( IsValidObj( pUser ) )
		pUser->AddPartyRequestCancel( uLeaderid, uMemberid, nMode );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPartySkillUse( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uLeaderid;
	int nSkill;
	ar >> uLeaderid >> nSkill;	

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsInvalidObj( pUser ) )		
		return;
	
	CParty* pParty	= g_PartyMng.GetParty( pUser->m_idparty );
	if( pParty )
	{
		if( pParty->IsLeader( pUser->m_idPlayer ) )
			pParty->DoUsePartySkill( pUser->m_idparty, pUser->m_idPlayer, nSkill );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnAddFriendReqest( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uLeaderid, uMemberid;
	ar >> uLeaderid >> uMemberid;
	
	CUser* pLeader	= g_UserMng.GetUserByPlayerID( uLeaderid );
	CUser* pMember	= g_UserMng.GetUserByPlayerID( uMemberid );
	if( IsValidObj( pMember ) && IsValidObj( pLeader ) )
	{

#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
		if( pLeader->m_nDuel || pMember->m_nDuel )
		{
			return;
		}
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma

		// ±æµå´ëÀüÀå¿¡´Â Ä£±¸Ãß°¡¸¦ ÇÒ¼ö ¾ø½À´Ï´Ù
		CWorld* pWorldLeader = pLeader->GetWorld();
		CWorld* pWorldMember = pMember->GetWorld();
		if( ( pWorldLeader && pWorldLeader->GetID() == WI_WORLD_GUILDWAR ) ||
			( pWorldMember && pWorldMember->GetID() == WI_WORLD_GUILDWAR ) )
		{			
			pLeader->AddText( prj.GetText(TID_GAME_GUILDCOMBAT_CANNOT_FRIENDADD) );
			return;
		}

#ifdef __PVP_MATCH
		if( pLeader->GetMatchId() != NULL_ID || pMember->GetMatchId() != NULL_ID )
		{
			pLeader->AddDefinedText(TID_GAME_PVPMATCH_ADDFRIEND);
			return;
		}
#endif

#if __VER >= 11 // __GUILD_COMBAT_1TO1
		if( g_GuildCombat1to1Mng.IsPossibleUser( pLeader ) || g_GuildCombat1to1Mng.IsPossibleUser( pMember ) )
		{
			pLeader->AddText( prj.GetText(TID_GAME_GUILDCOMBAT_CANNOT_FRIENDADD) );
			return;
		}
#endif // __GUILD_COMBAT_1TO1

#ifdef __RT_1025
		if( !pLeader->m_RTMessenger.GetFriend( uMemberid ) )
#else	// __RT_1025
		if( FALSE == pLeader->m_Messenger.IsFriend( uMemberid ) )
#endif	// __RT_1025
		{
			if( pMember->IsAttackMode() )
				pLeader->AddDefinedText( TID_GAME_BATTLE_NOTFRIEND, "" );
			else
				pMember->AddFriendReqest( uLeaderid, pLeader->m_nJob, (BYTE)pLeader->GetSex(), pLeader->GetName() );	// Ä£±¸ µî·Ï ¿©ºÎ ÁúÀÇ
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// ´Ù¸¥ ¸ÖÆ¼¼­¹ö¿¡ ÀÖ´Â Ä³¸¯À» Ãß°¡ ½ÃÅ°·Á¸é ÄÚ¾î·Î º¸³»¾ß ÇÑ´Ù.
// ÀÌ¸§À¸·Î ¿À¹Ç·Î ¿ùµå¿¡¼­ idPlayer·Î ¹Ù²ã¼­ º¸³¿
void CDPSrvr::OnAddFriendNameReqest( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uLeaderid, uMember;
	char szMemberName[64] = {0,};

	ar >> uLeaderid;

	CUser* pLeader	= g_UserMng.GetUserByPlayerID( uLeaderid );	

	if( IsValidObj( pLeader ) )
	{
		ar.ReadString( szMemberName, 64 );
#if __VER >= 11 // __SYS_PLAYER_DATA
	uMember	= CPlayerDataCenter::GetInstance()->GetPlayerId( szMemberName );
#else	// __SYS_PLAYER_DATA
	uMember = prj.GetPlayerID( szMemberName );
#endif	// __SYS_PLAYER_DATA
		if( uMember > 0 )
		{
#ifdef __RT_1025
			if( !pLeader->m_RTMessenger.GetFriend( uMember ) )
#else	// __RT_1025
			if( pLeader->m_Messenger.IsFriend( uMember ) == FALSE )
#endif	// __RT_1025
				g_DPCoreClient.SendAddFriendNameReqest( uLeaderid, pLeader->m_nJob, (BYTE)pLeader->GetSex(), uMember, pLeader->GetName(), szMemberName );
			else
				pLeader->AddFriendError( 1, szMemberName );
		}
		else
		{
			// ÀÌ ÀÌ¸§À» °¡Áö°í ÀÕ´Â Ä³¸¯Àº ¾øÀ½.
			pLeader->AddFriendError( 2, szMemberName );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnAddFriendCancel( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uLeaderid, uMemberid;
	ar >> uLeaderid >> uMemberid;

	CUser* pLeader = g_UserMng.GetUserByPlayerID( uLeaderid );
	if( IsValidObj( pLeader ) )
		pLeader->AddFriendCancel();	// uMemberid
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#ifndef __NEW_TASKBAR_V19
void CDPSrvr::OnActionPoint( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nAP;
	ar >> nAP;

	if( nAP < 0 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		pUser->m_playTaskBar.m_nActionPoint = nAP;
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

void CDPSrvr::OnRemoveQuest( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwQuestCancelID;
	ar >> dwQuestCancelID;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __QUEST_1208
		DWORD dwTickCount	= GetTickCount();
		if( dwTickCount < pUser->m_tickScript + 400 )
			return;
		pUser->m_tickScript	= dwTickCount;
#endif	// __QUEST_1208
		LPQUEST lpQuest = pUser->GetQuest( dwQuestCancelID );
		if( lpQuest )
		{
			if( lpQuest->m_nState != QS_END )
			{
				QuestProp* pQuestProp	= prj.m_aPropQuest.GetAt( lpQuest->m_wId );
				if( pQuestProp && pQuestProp->m_bNoRemove == FALSE )
				{
					pUser->RemoveQuest( dwQuestCancelID );
					pUser->AddCancelQuest( dwQuestCancelID );
					g_dpDBClient.CalluspLoggingQuest( pUser->m_idPlayer, dwQuestCancelID, 30 );
					// ½ÃÀÛ½Ã º¯½ÅÀ» ÇßÀ¸¸é Äù½ºÆ® »èÁ¦½Ã º¯½Å ÇØÁ¦½ÃÅ²´Ù.
					if( pQuestProp->m_nBeginSetDisguiseMoverIndex )
					{
						pUser->NoDisguise();
						g_UserMng.AddNoDisguise( pUser );
					}
				}
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#if __VER >= 11 // __SYS_PLAYER_DATA
void CDPSrvr::OnQueryPlayerData( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long idPlayer;
	ar >> idPlayer;
	int nVer;
	ar >> nVer;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		PlayerData* pPlayerData	= CPlayerDataCenter::GetInstance()->GetPlayerData( idPlayer );
		if( pPlayerData && pPlayerData->data.nVer != nVer )
			pUser->AddQueryPlayerData( idPlayer, pPlayerData );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryPlayerData2( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nSize;
//	u_long idPlayer;
	ar >> nSize;

	if( nSize > 1024 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		for( int i = 0; i < nSize; i++ )
		{
			PDVer	pdv;
			ar.Read( &pdv, sizeof(PDVer) );
			PlayerData* pPlayerData		= CPlayerDataCenter::GetInstance()->GetPlayerData( pdv.idPlayer );
			if( pPlayerData && pPlayerData->data.nVer != pdv.nVer )
				pUser->AddQueryPlayerData( pdv.idPlayer, pPlayerData );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#else	// __SYS_PLAYER_DATA
void CDPSrvr::OnQueryPlayerString( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long idPlayer;
	BYTE nQuery;
	ar >> idPlayer >> nQuery;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		LPCSTR lpszPlayer	= prj.GetPlayerString( idPlayer );
		if( lpszPlayer )
			pUser->AddQueryPlayerString( idPlayer, lpszPlayer, nQuery );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryPlayerListString( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nSize;
	u_long idPlayer;
	BYTE nQuery;
	ar >> nSize >> nQuery;

	if( nSize > 1024 )
		return;
		
	CUser* pUser;

	pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) )
	{
		for( int i=0; i<nSize; i++ )
		{
			ar >> idPlayer;
			
			LPCSTR lpszPlayer	= prj.GetPlayerString( idPlayer );
			if( lpszPlayer )
			{
				pUser->AddQueryPlayerString( idPlayer, lpszPlayer, nQuery );
			}
			else
			{
				pUser->AddQueryPlayerString( idPlayer, "Unknown", nQuery );
			}
		}

		if( nSize > 0 )
			pUser->AddQueryPlayerListString( nQuery );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGetFriendName( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nCount;
	ar >> nCount;		
	if( nCount <= 0 || nCount > MAX_FRIEND )
		return;

	FRIEND aFriend[MAX_FRIEND];
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		for( int i = 0 ; i < nCount ; i++ )
		{
			ar >> aFriend[i].dwUserId;
#if __VER >= 11 // __SYS_PLAYER_DATA
//			LPCSTR lpszPlayer	= CPlayerDataCenter::GetInstance()->GetPlayerString( aFriend[i].dwUserId );
#else	// __SYS_PLAYER_DATA
			LPCSTR lpszPlayer	= prj.GetPlayerString( aFriend[i].dwUserId );
			strcpy( aFriend[i].szName, lpszPlayer? lpszPlayer: "" );
#endif	// __SYS_PLAYER_DATA
			
		}
		pUser->AddGetFriendName( nCount, aFriend );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __SYS_PLAYER_DATA

void CDPSrvr::OnGuildInvite( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objid;
	ar >> objid;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

#ifdef __NO_TRADE		
	if(g_eLocal.GetState(EVE_NO_TRADE))
	{	
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
	}
#endif // __NO_TRADE

	InviteCompany( pUser, objid );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnIgnoreGuildInvite( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long idPlayer;
	ar >> idPlayer;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CUser* pPlayer	= g_UserMng.GetUserByPlayerID( idPlayer );		// kingpin
		if( IsValidObj( pPlayer ) )
		{
			pPlayer->AddDefinedText( TID_GAME_COMACCEPTDENY, "%s", pUser->GetName( TRUE ) );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// ·Î°í º¯°æ 
void CDPSrvr::OnGuildLogo( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwLogo;
	ar >> dwLogo;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == FALSE )
		return;

	if( dwLogo > CUSTOM_LOGO_MAX )
		return;

	if( dwLogo > 20 && !pUser->IsAuthHigher( AUTH_GAMEMASTER ) )
		return;

	g_DPCoreClient.SendGuildStat( pUser, GUILD_STAT_LOGO, dwLogo );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// °øÇåµµ 
void CDPSrvr::OnGuildContribution( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE cbPxpCount, cbItemFlag;
	int nGold;

	cbItemFlag = 0;
	ar >> cbPxpCount >> nGold;
	ar >> cbItemFlag;

	if( g_eLocal.GetState( ENABLE_GUILD_INVENTORY ) == FALSE )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == FALSE ) 
		return;

	if( nGold > 0 )
	{
		if( pUser->GetGold() >= nGold ) 
		{
			if( g_DPCoreClient.SendGuildStat( pUser, GUILD_STAT_PENYA, nGold ) )
			{
				pUser->AddGold( -nGold );

				LogItemInfo aLogItem;
				aLogItem.Action = "W";
				aLogItem.SendName = pUser->GetName();
				aLogItem.RecvName = "GUILDBANK";
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetGold() + nGold;
				aLogItem.Gold2 = pUser->GetGold();
				//aLogItem.ItemName = "SEED";
				_stprintf( aLogItem.szItemName, "%d", II_GOLD_SEED1 );
				aLogItem.itemNumber = nGold;
				OnLogItem( aLogItem );
			}
		} 
		else
		{
			pUser->AddDefinedText( TID_GAME_GUILDNOTENGGOLD, "" );	// ÀÎº¥¿¡ µ·ÀÌºÎÁ·
		}
	}
	else if( cbItemFlag )
	{
		for( int i=0; i< pUser->m_Inventory.GetMax(); ++i )
		{
			CItemElem* pItemElem = pUser->m_Inventory.GetAtId( i );
			if( IsUsableItem( pItemElem ) == FALSE )
				continue;

			if( pItemElem->GetProp()->dwItemKind3 != IK3_GEM )
				continue;

			int nValue = 0;

			if( pItemElem->m_nItemNum > 0 )
			{
				// ¾ÆÀÌÅÛ ·¹º§¿¡ µû¶ó¼­ °øÇåµµ¸¦ ´Ù¸£°Ô ÇÑ´Ù.
				nValue = (pItemElem->GetProp()->dwItemLV + 1) / 2;	
				nValue *= pItemElem->m_nItemNum;					
			}

			if( nValue > 0 )
			{
				if( g_DPCoreClient.SendGuildStat( pUser, GUILD_STAT_PXPCOUNT, nValue ) )
				{
					LogItemInfo aLogItem;
					aLogItem.Action = "V";
					aLogItem.SendName = pUser->GetName();
					aLogItem.RecvName = "GUILDBANK";
					aLogItem.WorldId = pUser->GetWorld()->GetID();
					aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
					OnLogItem( aLogItem, pItemElem, pItemElem->m_nItemNum );
					pUser->RemoveItem( (BYTE)i, pItemElem->m_nItemNum );
				}
			}
		}

	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// °øÁö»çÇ×
void CDPSrvr::OnGuildNotice( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	char szNotice[MAX_BYTE_NOTICE];
	ar.ReadString( szNotice, MAX_BYTE_NOTICE );
	szNotice[MAX_BYTE_NOTICE-1] = '\0';

	if( strlen( szNotice ) == 0 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == FALSE )
		return;

	g_DPCoreClient.SendGuildStat( pUser, GUILD_STAT_NOTICE, (DWORD)szNotice );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnDuelRequest( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uidSrc, uidDst;
	ar >> uidSrc >> uidDst;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	CUser* pDstUser = g_UserMng.GetUserByPlayerID( uidDst );
	if( IsValidObj( pUser ) && IsValidObj( pDstUser ) )
	{
		if( 0 < pUser->m_idparty && pUser->m_idparty == pDstUser->m_idparty )
		{
			pUser->AddDefinedText( TID_PK_PARTY_LIMIT, "" );	// °°ÀºÆÄÆ¼¿ø
			return;
		}

#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
		if( 0 < pUser->m_idparty ||  0 < pDstUser->m_idparty )
			return;
		if( pUser->m_vtInfo.GetOther() )	// °Å·¡Áß ÀÌ¸é µà¾ó ºÒ°¡ 
			return;
		if( pDstUser->m_vtInfo.GetOther() )	// °Å·¡Áß ÀÌ¸é µà¾ó ºÒ°¡ 
			return;
	
		int	nState = pUser->GetSummonState();
		if( nState != 0 )
			return;
		nState = pUser->GetSummonState();
		if( nState != 0 )
			return;

#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma

		if( pUser->IsPVPInspection( pDstUser, 1 ) )
		{
			if( pDstUser->IsMode( PVPCONFIRM_MODE ) )
			{
				pUser->AddDefinedText( TID_PK_MODE_REJECT, "" );	// PVP°ÅÀý ¸ðµåÀÔ´Ï´Ù
			}
			else
			{
#ifdef __HACK_1130
				pUser->m_tmDuelRequest	= GetTickCount();
#endif	// __HACK_1130
				pDstUser->AddDuelRequest( uidSrc, uidDst );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// µà¾ó½Â¶ôÀ» ¹ÞÀ½.  µÎÄ³¸¯ÅÍ¿¡°Ô ½ÃÀÛÇÏ¶ó°í º¸³»Áà¾ß ÇÔ.
/***************************************DUEL CHECK AGAIN!******************************************/
void CDPSrvr::OnDuelYes( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uidSrc;
	ar >> uidSrc;

	CUser* pSrc = g_UserMng.GetUserByPlayerID( uidSrc );
	CUser* pDst	=	g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj(pSrc) && IsValidObj(pDst) )
	{
		if( 0 < pSrc->m_idparty && pSrc->m_idparty == pDst->m_idparty )
		{
			pSrc->AddDefinedText( TID_PK_PARTY_LIMIT, "" );	// °°ÀºÆÄÆ¼¿ø
			pDst->AddDefinedText( TID_PK_PARTY_LIMIT, "" );	// °°ÀºÆÄÆ¼¿ø
			return;
		}

#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
		if( 0 < pSrc->m_idparty ||  0 < pDst->m_idparty )
		{
			return;
		}
		//°³ÀÎ»óÁ¡ Áß¿¡´Â µà¾ó ºÒ°¡ 
		if( pSrc->m_vtInfo.VendorIsVendor() || pSrc->m_vtInfo.IsVendorOpen() ||
            pDst->m_vtInfo.VendorIsVendor() || pDst->m_vtInfo.IsVendorOpen() )
		{
			return;	//
		}
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma


		if( pSrc->IsPVPInspection( pDst, 1 ) )
		{
#ifdef __HACK_1130
			if( pSrc->m_tmDuelRequest + SEC( 10 ) < GetTickCount() )	// µà¾ó ½ÅÃ» ½Ã°£À» 10ÃÊ ÃÊ°úÇÏ¸é
			{
				pSrc->m_tmDuelRequest	= 0;
				return;
			}
#endif	// __HACK_1130
			pSrc->m_nDuel = 1;
			pSrc->m_nDuelState = 104;
			pSrc->m_idDuelOther = pDst->GetId();
			pDst->m_nDuel = 1;
			pDst->m_nDuelState = 104;
			pDst->m_idDuelOther = pSrc->GetId();
			pSrc->AddDuelStart( pDst->m_idPlayer );
			pDst->AddDuelStart( uidSrc );
			pSrc->m_dwTickEndDuel = ::timeGetTime() + NEXT_TICK_ENDDUEL;
			pDst->m_dwTickEndDuel = ::timeGetTime() + NEXT_TICK_ENDDUEL;
			pSrc->SetPosChanged( TRUE );
			pDst->SetPosChanged( TRUE );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// pUser°¡ µà¾ó ½ÅÃ»À» °ÅºÎÇß´Ù. pSrc¿¡°Ô ¾Ë·Á¾ß ÇÑ´Ù.
void CDPSrvr::OnDuelNo( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uidSrc; //, uidDst;
	ar >> uidSrc;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj(pUser) )
	{
		CUser* pSrc = g_UserMng.GetUserByPlayerID( uidSrc );
		if( IsValidObj(pSrc) )
			pSrc->AddDuelNo( pUser->GetId() );	// pSrc¿¡°Ô pUser°¡ °ÅºÎÇß´Ù´Â°É ¾Ë¸².
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// ÆÄÆ¼µà¾ó ----------------------------------------------------------------
// Src°¡ Dst¿¡°Ô ÇÑÆÇ ºÙÀÚ°í ½ÅÃ»ÇØ¿Ô´Ù.
void CDPSrvr::OnDuelPartyRequest( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long /*uidSrc,*/ uidDst;
	ar >> /*uidSrc >>*/ uidDst;
	
	CUser* pSrcUser	= g_UserMng.GetUser( dpidCache, dpidUser );	// ½ÅÃ»ÀÚ À¯Àú.
	CUser* pDstUser	= g_UserMng.GetUserByPlayerID( uidDst );	// »ó´ë À¯Àú
	if( IsValidObj( pDstUser ) && IsValidObj( pSrcUser ) )
	{
		if( pDstUser->IsMode( PVPCONFIRM_MODE ) )
		{
			pSrcUser->AddDefinedText( TID_PK_MODE_REJECT, "" );	// PVP°ÅÀý ¸ðµåÀÔ´Ï´Ù
		}
		else
		{

			if( pSrcUser->IsPVPInspection( pDstUser, 2 ) )
			{
				CParty* pSrcParty = g_PartyMng.GetParty( pSrcUser->m_idparty );		// ½ÅÃ»ÀÚÀÇ ÆÄÆ¼²¨³¿
				if( pSrcParty == NULL || pSrcParty->IsLeader( pSrcUser->m_idPlayer ) == FALSE )
				{
					pSrcUser->AddDefinedText( TID_PK_NO_IPARTYLEADER, "" );	// ÆÄÆ¼ÀåÀÌ ¾Æ´Õ´Ï´Ù
					return;
				}
				CParty *pDstParty = g_PartyMng.GetParty( pDstUser->m_idparty );		// µµÀü¹Þ´ÂÀÚÀÇ ÆÄÆ¼²¨³¿.
				if( pDstParty == NULL || pDstParty->IsLeader( pDstUser->m_idPlayer ) == FALSE )
				{
					pSrcUser->AddDefinedText( TID_PK_NO_UPARTYLEADER, "" );		// »ó´ë¹æÀÌ ÆÄÆ¼ÀåÀÌ ¾Æ´Õ´Ï´Ù
					return;
				}
				pDstUser->AddDuelPartyRequest( pSrcUser->m_idPlayer, uidDst );
			}
		}

	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// ÆÄÆ¼µà¾ó½Â¶ôÀ» ¹ÞÀ½.  ¸ðµç ¾çÃø ÆÄÆ¼¿øµé¿¡°Ô µà¾óÀÌ ½ÃÀÛµÊÀ» ¾Ë¸².
void CDPSrvr::OnDuelPartyYes( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uidSrc;
	ar >> uidSrc;
	
	CUser* pSrc = g_UserMng.GetUserByPlayerID( uidSrc );
	CUser *pDst = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsValidObj(pSrc) && IsValidObj(pDst) )
	{

		if( pSrc->IsPVPInspection( pDst, 2 ) )
		{
			CParty* pSrcParty = g_PartyMng.GetParty( pSrc->m_idparty );		// ½ÅÃ»ÀÚÀÇ ÆÄÆ¼²¨³¿
			if( pSrcParty == NULL || pSrcParty->IsLeader( pSrc->m_idPlayer ) == FALSE )
			{
				Error( "CDPSrvr::OnDuelPartyYes : PLAYER NO LEADER SOURCE  %d %s", pSrc->m_idparty, pSrc->GetName() );
				return;
			}
			CParty *pDstParty = g_PartyMng.GetParty( pDst->m_idparty );		// µµÀü¹Þ´ÂÀÚÀÇ ÆÄÆ¼²¨³¿.
			//			if( pDstParty == NULL || pDstParty->IsMember( pDst->m_idPlayer ) == FALSE )
			if( pDstParty == NULL || pDstParty->IsLeader( pDst->m_idPlayer ) == FALSE )
			{
				Error( "CDPSrvr::OnDuelPartyYes : PLAYER NO LEADER DESTINATION %d %s", pDst->m_idparty, pDst->GetName() );
				return;
			}

			pSrc->m_dwTickEndDuel = ::timeGetTime() + NEXT_TICK_ENDDUEL;
			pDst->m_dwTickEndDuel = ::timeGetTime() + NEXT_TICK_ENDDUEL;
			pSrc->SetPosChanged( TRUE );	// UpdateRegionAttr
			pDst->SetPosChanged( TRUE );

			g_DPCoreClient.SendSetPartyDuel( pSrcParty->m_uPartyId, pDstParty->m_uPartyId, TRUE );

			pSrcParty->DoDuelPartyStart( pDstParty );		// »ó´ëÆÄÆ¼¿Í °áÅõ°¡ ½ÃÀÛµÆ´Ù´Â°É ¼¼ÆÃ.
			pDstParty->DoDuelPartyStart( pSrcParty );		// »ó´ëÆÄÆ¼¿Í °áÅõ°¡ ½ÃÀÛµÆ´Ù´Â°É ¼¼ÆÃ.
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// pUser°¡ µà¾ó ½ÅÃ»À» °ÅºÎÇß´Ù. pSrc¿¡°Ô ¾Ë·Á¾ß ÇÑ´Ù.
void CDPSrvr::OnDuelPartyNo( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uidSrc; //, uidDst;
	ar >> uidSrc;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj(pUser) )
	{
		CUser* pSrc = g_UserMng.GetUserByPlayerID( uidSrc );
		if( IsValidObj(pSrc) )
			pSrc->AddDuelPartyNo( pUser->GetId() );		// pSrc¿¡°Ô pUser°¡ °ÅºÎÇß´Ù´Â°É ¾Ë¸².
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
/**************************************DUEL CHECK AGAIN END********************************************/
void CDPSrvr::OnMoverFocus( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uidPlayer;
	ar >> uidPlayer;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj(pUser) )
	{
		CUser* pFocus = g_UserMng.GetUserByPlayerID( uidPlayer );
		if( IsValidObj(pFocus) )
			pUser->AddMoverFocus( pFocus );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnSkillTaskBar( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nCount;
	ar >> nCount;

	if( nCount > MAX_SLOT_QUEUE || nCount <= 0 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		for( int i = 0 ; i < nCount ; i++)
		{
			BYTE nIndex;
			ar >> nIndex;

			if( nIndex >= MAX_SLOT_QUEUE )
				return;

			ar >> pUser->m_playTaskBar.m_aSlotQueue[nIndex].m_dwShortcut >> pUser->m_playTaskBar.m_aSlotQueue[nIndex].m_dwId >> pUser->m_playTaskBar.m_aSlotQueue[nIndex].m_dwType;
			ar >> pUser->m_playTaskBar.m_aSlotQueue[nIndex].m_dwIndex >> pUser->m_playTaskBar.m_aSlotQueue[nIndex].m_dwUserId >> pUser->m_playTaskBar.m_aSlotQueue[nIndex].m_dwData;
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnAddAppletTaskBar( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nIndex;
	ar >> nIndex;

	if( nIndex >= MAX_SLOT_APPLET )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ar >> pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_dwShortcut >> pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_dwId >> pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_dwType;
		ar >> pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_dwIndex >> pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_dwUserId >> pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_dwData;
		if( pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_dwShortcut == SHORTCUT_CHAT )
		{
			ar.ReadString( pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_szString, MAX_SHORTCUT_STRING );
			pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_szString[MAX_SHORTCUT_STRING-1] = '\0';
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnRemoveAppletTaskBar( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nIndex;
	ar >> nIndex;

	if( nIndex >= MAX_SLOT_APPLET )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_dwShortcut == SHORTCUT_CHAT )
		{
			memset( pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_szString, 0, sizeof( pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_szString ) );
		}
		pUser->m_playTaskBar.m_aSlotApplet[nIndex].m_dwShortcut = SHORTCUT_NONE;
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnAddItemTaskBar( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nSlotIndex, nIndex;
	ar >> nSlotIndex >> nIndex;

	if( nSlotIndex >= MAX_SLOT_ITEM_COUNT || nIndex >= MAX_SLOT_ITEM )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#if __VER >= 11 // __CSC_VER11_5
		DWORD dwShortCut;
		ar >> dwShortCut;

		// Chat Shortcut 10°³·Î Á¦ÇÑ
		if(dwShortCut == SHORTCUT_CHAT)
		{
			int nchatshortcut = 0;
			for( int i=0; i<MAX_SLOT_ITEM_COUNT; i++ )
			{
				for( int j=0; j<MAX_SLOT_ITEM; j++ )
				{
					if( pUser->m_playTaskBar.m_aSlotItem[i][j].m_dwShortcut == SHORTCUT_CHAT )
						nchatshortcut++;
				}
			}

			if(nchatshortcut > 9)
			{
				pUser->AddDefinedText( TID_GAME_MAX_SHORTCUT_CHAT );
				return;
			}
		}

		pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwShortcut = dwShortCut;
	 	ar >> pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwId >> pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwType;
#else //__CSC_VER11_5
		ar >> pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwShortcut >> pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwId >> pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwType;
#endif //__CSC_VER11_5
		ar >> pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwIndex >> pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwUserId >> pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwData;
		if( pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwShortcut == SHORTCUT_CHAT )
		{
			ar.ReadString( pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_szString, MAX_SHORTCUT_STRING );
			pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_szString[MAX_SHORTCUT_STRING-1] = '\0';
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnRemoveItemTaskBar( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nSlotIndex, nIndex;
	ar >> nSlotIndex >> nIndex;

	if( nSlotIndex >= MAX_SLOT_ITEM_COUNT || nIndex >= MAX_SLOT_ITEM )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwShortcut == SHORTCUT_CHAT )
		{
			memset( pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_szString, 0, sizeof( pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_szString ) );
		}
		pUser->m_playTaskBar.m_aSlotItem[nSlotIndex][nIndex].m_dwShortcut = SHORTCUT_NONE;
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnPlayerMoved( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsInvalidObj( pUser ) )
		return;

	if( pUser->GetIndex() == 0 )
	{
		WriteError( "PACKETTYPE_PLAYERMOVED" );
		return;
	}

	if( pUser->m_pActMover->IsDie() )
		return;

	D3DXVECTOR3 v, vd;
	float f;
	DWORD dwState, dwStateFlag, dwMotion	= 0;
	int nMotionEx	= 0, nLoop;
	DWORD dwMotionOption;
	__int64 nTickCount;

	ar >> v >> vd >> f;
	ar >> dwState >> dwStateFlag;
	ar >> dwMotion >> nMotionEx;
	ar >> nLoop >> dwMotionOption;
	ar >> nTickCount;

	if( pUser->m_pActMover->IsFly() )	return;		// ºñÇà»óÅÂÀÎµ¥ ÀÏ·Î µé¾î¿Ô´Ù¸é Ãë¼Ò½ÃÅ°ÀÚ.
#ifdef __SPEED_FIX	
	double	dTickClient;
	int	nSpeed;
	ar >> dTickClient;
	ar >> nSpeed;
	if( nSpeed > pUser->GetParam( DST_SPEED, 0))
		pUser->AddSpeed( pUser->GetParam( DST_SPEED, 0 ), pUser->GetChgParam( DST_SPEED ) );

	pUser->CheckSpeed( dTickClient );
#endif
	D3DXVECTOR3 vDistance	= pUser->GetPos() - v;
	if( D3DXVec3LengthSq( &vDistance ) > 1000000.0F )
	{
//		Error( "PACKETTYPE_PLAYERMOVED" );
		return;
	}

#ifdef __PARTY_AFK
	pUser->m_dwPartyLastWalkTick = GetTickCount();
	if( pUser->PartyLeaderIsAfk())
	{
		pUser->m_bPartyLeaderAfk = FALSE;
		g_UserMng.UpdatePartyAfkState(pUser);
	}
#endif //__PARTY_AFK

	int delay	= (int)( (float)g_TickCount.GetOffset( nTickCount ) / 66.6667f );

	if( delay >= MAX_CORR_SIZE_45 ) {
		pUser->ActionForceSet( v, vd, f, dwState, dwStateFlag, dwMotion, nMotionEx, nLoop, dwMotionOption );
	}
	else 	
	{
		if( pUser->m_pActMover->IsStateFlag( OBJSTAF_FLY ) || dwStateFlag & OBJSTAF_FLY ) 
		{
			pUser->ActionForceSet( v, vd, f, dwState, dwStateFlag, dwMotion, nMotionEx, nLoop, dwMotionOption );
		}
		else 
		{
			pUser->m_pActMover->DefaultSet();

			int nRemnant	= (int)( MAX_CORR_SIZE_45 - delay );
			D3DXVECTOR3 d	= v - pUser->GetPos();
			float fLength	= D3DXVec3Length( &d );
			float fSpeed	= ( fLength / (float)nRemnant ) / 4 + 0.020f;
			
			pUser->m_fCrrSpd	= pUser->m_pActMover->IsStateFlag( OBJSTAF_WALK )? fSpeed*4.0f: fSpeed;

			pUser->m_CorrAction.v	= v;
			pUser->m_CorrAction.vd		= vd;
			pUser->m_CorrAction.f	= f;
			pUser->m_CorrAction.dwState	= dwState;
			pUser->m_CorrAction.dwStateFlag	= dwStateFlag;
			pUser->m_CorrAction.dwMotion	= dwMotion;
			pUser->m_CorrAction.nMotionEx	= nMotionEx;
			pUser->m_CorrAction.nLoop	= nLoop;
			pUser->m_CorrAction.dwMotionOption	= dwMotionOption;
			pUser->m_CorrAction.fValid	= TRUE;

			pUser->SetDestPos( v, ( dwState & OBJSTA_MOVE_ALL ) != OBJSTA_BMOVE );
		}
	}

	g_UserMng.AddMoverMoved
		( pUser, v, vd, f, dwState, dwStateFlag, dwMotion,  nMotionEx, nLoop, dwMotionOption, nTickCount );

#ifdef __MESSI_STATE
	if( pUser->m_dwMessiState == 3 )
	{
		pUser->m_dwMessiState = NULL;
		g_UserMng.AddMessiState( pUser );
	}

	pUser->m_dwLastWalkTick[0] = GetTickCount() + MIN( MIN_AUTO_AFK );
#endif

#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPlayerBehavior( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
//	TRACE( "OnPlayerBehavior()\n" );
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsInvalidObj( pUser ) )
		return;

	if( pUser->GetIndex() == 0 )
	{
		WriteError( "PACKETTYPE_PLAYERBEHAVIOR" );
		return;
	}

	if( pUser->m_pActMover->IsDie() )
			return;
	
	if( pUser->m_pActMover->IsState( OBJSTA_ATK_CASTING1 | OBJSTA_ATK_CASTING2 | OBJSTA_ATK_MAGIC1 | OBJSTA_ATK_RANGE1 | OBJSTA_ATK_MELEESKILL | OBJSTA_ATK_RANGESKILL ) )
		return;

	D3DXVECTOR3 v, vd;
	float f;
	DWORD dwState, dwStateFlag, dwMotion	= 0;
	int nMotionEx	= 0, nLoop;
	DWORD dwMotionOption;
	__int64 nTickCount;

	ar >> v >> vd >> f;
	ar >> dwState >> dwStateFlag;
	ar >> dwMotion >> nMotionEx;

	ar >> nLoop >> dwMotionOption;
	ar >> nTickCount;

	if( pUser->m_pActMover->IsFly() )
		return;

	int delay	= (int)( (float)g_TickCount.GetOffset( nTickCount ) / 66.6667f );

#ifdef __PARTY_AFK
	pUser->m_dwPartyLastWalkTick = GetTickCount();
	if( pUser->PartyLeaderIsAfk())
	{
		pUser->m_bPartyLeaderAfk = FALSE;
		g_UserMng.UpdatePartyAfkState(pUser);
	}
#endif //__PARTY_AFK

	if( !pUser->IsEmptyDest() && pUser->m_CorrAction.fValid == FALSE ) 
		pUser->ActionForceSet( v, vd, f, dwState, dwStateFlag, dwMotion, nMotionEx, nLoop, dwMotionOption );
	else 
		pUser->ActionForceSet( v, vd, f, dwState, dwStateFlag, dwMotion, nMotionEx, nLoop, dwMotionOption );

	g_UserMng.AddMoverBehavior( pUser, v, vd, f, dwState, dwStateFlag, dwMotion,  nMotionEx, nLoop, dwMotionOption, nTickCount );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPlayerMoved2( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		if( pUser->GetIndex() == 0 )
		{
			WriteError( "PACKETTYPE_PLAYERMOVED2" );
			return;
		}

		if( pUser->m_pActMover->IsDie() )
			return;

		D3DXVECTOR3 v, vd;
		float f, fAngleX, fAccPower, fTurnAngle;
		DWORD dwState, dwStateFlag, dwMotion	= 0;
		int nMotionEx	= 0, nLoop;
		DWORD dwMotionOption;
		__int64 nTickCount;
		BYTE nFrame;

		ar >> v >> vd >> f >> fAngleX >> fAccPower >> fTurnAngle;
		ar >> dwState >> dwStateFlag;
		ar >> dwMotion >> nMotionEx;

		ar >> nLoop >> dwMotionOption;
		ar >> nTickCount;
		ar >> nFrame;
		int delay	= (int)( (float)g_TickCount.GetOffset( nTickCount ) / 66.6667f );

#ifdef __PARTY_AFK
	pUser->m_dwPartyLastWalkTick = GetTickCount();
	if( pUser->PartyLeaderIsAfk())
	{
		pUser->m_bPartyLeaderAfk = FALSE;
		g_UserMng.UpdatePartyAfkState(pUser);
	}
#endif //__PARTY_AFK

		if( pUser->m_pActMover->IsFly() )
		{
			// 1
			// 2
			// 3
	//		pUser->ActionForceSet2( v, vd, f, fAngleX, fAccPower, fTurnAngle, dwState, dwStateFlag, dwMotion, nMotionEx, nLoop, dwMotionOption );
//			if( false/*nTickCount < 0*/ ) {
			if( delay >= nFrame ) {
				pUser->ActionForceSet2( v, vd, f, fAngleX, fAccPower, fTurnAngle, dwState, dwStateFlag, dwMotion, nMotionEx, nLoop, dwMotionOption );
			}
			else {
				pUser->m_pActMover->DefaultSet();

				pUser->m_CorrAction.v	= v;
				pUser->m_CorrAction.vd		= vd;
				pUser->m_CorrAction.f	= f;
				pUser->m_CorrAction.dwState	= dwState;
				pUser->m_CorrAction.dwStateFlag	= dwStateFlag;
				pUser->m_CorrAction.dwMotion	= dwMotion;
				pUser->m_CorrAction.nMotionEx	= nMotionEx;
				pUser->m_CorrAction.nLoop	= nLoop;
				pUser->m_CorrAction.dwMotionOption	= dwMotionOption;
				pUser->m_CorrAction.fAngleX	= fAngleX;
				pUser->m_CorrAction.fAccPower	= fAccPower;
				pUser->m_CorrAction.fTurnAngle	= fTurnAngle;
				pUser->m_CorrAction.fValid	= TRUE;

				int nRemnant	= (int)nFrame - delay;
				pUser->m_uRemnantCorrFrm	= nRemnant;
				pUser->SetDestPos( v );
			}

			g_UserMng.AddMoverMoved2
				( pUser, v, vd, f, fAngleX, fAccPower, fTurnAngle, dwState, dwStateFlag, dwMotion,  nMotionEx, nLoop, dwMotionOption, nTickCount, nFrame );
		} 
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPlayerBehavior2( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->GetIndex() == 0 )
		{
			WriteError( "PACKETTYPE_PLAYERBEHAVIOR2" );
			return;
		}

		if( pUser->m_pActMover->IsDie() )
			return;

		D3DXVECTOR3 v, vd;
		float f, fAngleX, fAccPower, fTurnAngle;
		DWORD dwState, dwStateFlag, dwMotion;
		int nMotionEx, nLoop;
		DWORD dwMotionOption;
		__int64 nTickCount;

		ar >> v >> vd >> f >> fAngleX >> fAccPower >> fTurnAngle;
		ar >> dwState >> dwStateFlag;
		ar >> dwMotion >> nMotionEx;
		ar >> nLoop >> dwMotionOption;
		ar >> nTickCount;
#ifdef _DEBUG
		if( dwStateFlag & OBJSTAF_ACC )	
		{
			int a = 0;
		}
#endif

#ifdef __PARTY_AFK
	pUser->m_dwPartyLastWalkTick = GetTickCount();
	if( pUser->PartyLeaderIsAfk())
	{
		pUser->m_bPartyLeaderAfk = FALSE;
		g_UserMng.UpdatePartyAfkState(pUser);
	}
#endif //__PARTY_AFK

		if( pUser->m_pActMover->IsFly() == FALSE )	return;	// ºñÇà»óÅÂ°¡ ¾Æ´Ñµ¥ ÀÌ¸®·Î µé¾î¿Ô´Ù¸é Ãë¼Ò.

		// 1
		// 2
		// 3
		pUser->ActionForceSet2( v, vd, f, fAngleX, fAccPower, fTurnAngle, dwState, dwStateFlag, dwMotion, nMotionEx, nLoop, dwMotionOption );
		// 4
		g_UserMng.AddMoverBehavior2
			( pUser, v, vd, f, fAngleX, fAccPower, fTurnAngle, dwState, dwStateFlag, dwMotion,  nMotionEx, nLoop, dwMotionOption, nTickCount );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// Å¬¶ó·ÎºÎÅÍ ¿Ã¶ó¿Â °¢µµ¸¦ ¼¼ÆÃ.
// º¸Åë ºñÇàÁß »ç¿ë.
void CDPSrvr::OnPlayerAngle( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) )
	{
		if( pUser->GetIndex() == 0 )
		{
			WriteError( "PACKETTYPE_PLAYERANGLE" );
			return;
		}

		D3DXVECTOR3 v, vd;
		float f, fAngleX, fAccPower, fTurnAngle;
		__int64 nTickCount;

		ar >> v >> vd >> f >> fAngleX >> fAccPower >> fTurnAngle;
		ar >> nTickCount;

		int delay	= (int)( (float)g_TickCount.GetOffset( nTickCount ) / 66.6667f );

#ifdef __PARTY_AFK
	pUser->m_dwPartyLastWalkTick = GetTickCount();
	if( pUser->PartyLeaderIsAfk())
	{
		pUser->m_bPartyLeaderAfk = FALSE;
		g_UserMng.UpdatePartyAfkState(pUser);
	}
#endif //__PARTY_AFK

		if( pUser->m_pActMover->IsFly() )
		{
			if( delay >= MAX_CORR_SIZE_150 )
			{
				if( pUser->m_CorrAction.fValid &&  !pUser->m_CorrAction.fHalf )
				{
						pUser->ActionForceSet2( v, vd, f, fAngleX, fAccPower, fTurnAngle,
						pUser->m_CorrAction.dwState, pUser->m_CorrAction.dwStateFlag, pUser->m_CorrAction.dwMotion, pUser->m_CorrAction.nMotionEx,
						pUser->m_CorrAction.nLoop, pUser->m_CorrAction.dwMotionOption );
				}
				else
				{
					pUser->HalfForceSet( v, vd, f, fAngleX, fAccPower, fTurnAngle );
				}
			}
			else
			{
				pUser->m_pActMover->DefaultSet();

				pUser->m_CorrAction.v	= v;
				pUser->m_CorrAction.vd		= vd;
				pUser->m_CorrAction.f	= f;
				pUser->m_CorrAction.fAngleX	= fAngleX;
				pUser->m_CorrAction.fAccPower	= fAccPower;
				pUser->m_CorrAction.fTurnAngle	= fTurnAngle;
				pUser->m_CorrAction.fHalf	= !pUser->m_CorrAction.fValid;
				pUser->m_CorrAction.fValid	= TRUE;

				int nRemnant	= MAX_CORR_SIZE_150 - delay;
				pUser->m_uRemnantCorrFrm	= nRemnant;
				pUser->SetDestPos( v );
			}
			g_UserMng.AddMoverAngle( pUser, v, vd, f, fAngleX, fAccPower, fTurnAngle, nTickCount );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPlayerSetDestObj( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		OBJID objid;
		float fRange;
		ar >> objid >> fRange;

		CCtrl* pCtrl;

		pCtrl	= prj.GetCtrl( objid );
		if( IsValidObj( pCtrl ) )
		{
#ifdef __TRAFIC_1222
			if( pUser->GetDestId() == objid )
				return;
#endif	// __TRAFIC_1222
			pUser->m_pActMover->DefaultSet();
			pUser->BehaviorActionForceSet();
			pUser->SetDestObj( objid, fRange );

			g_UserMng.AddMoverSetDestObj( (CMover*)pUser, objid, fRange );
		}

	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


// raider_test ¾ø´Â ¾ÆÀÌÅÛÀ» »ç¿ëÇß´Ù°í ÇÏ¸é?
void CDPSrvr::OnDoUseItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwData;
	OBJID objid;
	int	  nPart;

	ar >> dwData >> objid >> nPart;
	if( nPart >= MAX_HUMAN_PARTS )	
		return;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) == FALSE )
		return;

#ifdef __BUGG_FIXX
/*	
	//Crash packet
	if (  nPart < -1 ) // INTERVALL [ -1-(-2)?] possible? 
	{
			Error( "[CRASH] CDPSrvr::OnDoUseItem : Crash Try -> [Player ID: %07d], [Player Name: %s], [Packet used: %d,%d,%d]",
						pUser->m_idPlayer, pUser->GetName(), dwData, objid, nPart );
		return;
	}
*/
#endif

#ifdef __SECURITY_FIXES // DWORD CANNOT BE SMALLER THAN 0
	if ( dwData < 0 )
		return;
#endif // __SECURITY_FIXES	

	WORD nId = HIWORD( dwData );
	if( nPart > 0 )
	{
		CItemElem* pItemElem	= pUser->m_Inventory.GetAtId( nId );
		if( IsUsableItem( pItemElem ) == FALSE )
			return;
		if( pUser->m_Inventory.IsEquip( nId ) )
		{
			if( pItemElem != pUser->m_Inventory.GetEquip( nPart ) )
				return;
		}
#ifdef __REBIRTH
		if( pItemElem->GetProp()->dwID == II_REBIRTH_REWARD_ITEM && pUser->m_nReb < 1 )
		{
			pUser->AddText("Useless");
			return;
		}
#endif // __REBIRTH	
	}
#ifdef __HACK_1023
	CItemElem* pItemElem	= pUser->m_Inventory.GetAtId( nId );
	if( IsUsableItem( pItemElem ) )
	{
		ItemProp* pItemProp	= pItemElem->GetProp();
		if( pItemProp && pItemProp->dwParts == PARTS_RIDE )
		{
			if( !pUser->m_Inventory.IsEquip( nId ) )
			{
				FLOAT fVal;
				ar >> fVal;
				if( fVal != pItemProp->fFlightSpeed )
				{
					pUser->AddDefinedText( TID_GAME_MODIFY_FLIGHT_SPEED );
					return;
				}
			}
		}
	}
#endif	// __HACK_1023

	pUser->OnDoUseItem( dwData, objid, nPart );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPlayerCorr( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
//	TRACE( "OnPlayerCorr\n" );
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->GetIndex() == 0 )
		{
			WriteError( "PACKETTYPE_PLAYERCORR" );
			return;
		}

		D3DXVECTOR3 v, vd;
		float f;
		DWORD dwState, dwStateFlag, dwMotion;
		int nMotionEx, nLoop;
		DWORD dwMotionOption;
		__int64 nTickCount;

		ar >> v >> vd >> f;
		ar >> dwState >> dwStateFlag;
		ar >> dwMotion >> nMotionEx;
		ar >> nLoop >> dwMotionOption;
		ar >> nTickCount;

		if( pUser->m_pActMover->IsFly() == FALSE )
		{
			D3DXVECTOR3 vDistance	= pUser->GetPos() - v;
			if( D3DXVec3LengthSq( &vDistance ) > 1000000.0F )
			{
//				Error( "PACKETTYPE_PLAYERCORR" );
				return;
			}
			// 1
			// 2
			// 3
			pUser->ClearDest();
			pUser->ClearDestAngle();
			memset( &pUser->m_CorrAction, 0, sizeof(CORR_ACTION) );

			pUser->ActionForceSet( v, vd, f, dwState, dwStateFlag, dwMotion, nMotionEx, nLoop, dwMotionOption );

			// 4
			g_UserMng.AddMoverCorr
				( pUser, v, vd, f, dwState, dwStateFlag, dwMotion,  nMotionEx, nLoop, dwMotionOption, nTickCount );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPlayerCorr2( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
//	TRACE( "OnPlayerCorr2()\n" );
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->GetIndex() == 0 )
		{
			WriteError( "PACKETTYPE_PLAYERCORR2" );
			return;
		}

		D3DXVECTOR3 v, vd;
		float f, fAngleX, fAccPower, fTurnAngle;
		DWORD dwState, dwStateFlag, dwMotion;
		int nMotionEx, nLoop;
		DWORD dwMotionOption;
		__int64 nTickCount;

		ar >> v >> vd >> f >> fAngleX >> fAccPower >> fTurnAngle;
		ar >> dwState >> dwStateFlag;
		ar >> dwMotion >> nMotionEx;

		ar >> nLoop >> dwMotionOption;
		ar >> nTickCount;

		if( pUser->m_pActMover->IsFly() )
		{
			// 1
			// 2
			// 3
			pUser->ClearDest();
			pUser->ClearDestAngle();
			memset( &pUser->m_CorrAction, 0, sizeof(CORR_ACTION) );

			pUser->ActionForceSet2( v, vd, f, fAngleX, fAccPower, fTurnAngle, dwState, dwStateFlag, dwMotion, nMotionEx, nLoop, dwMotionOption );

			// 4
			g_UserMng.AddMoverCorr2
				( pUser, v, vd, f, fAngleX, fAccPower, fTurnAngle, dwState, dwStateFlag, dwMotion,  nMotionEx, nLoop, dwMotionOption, nTickCount );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#ifdef __ONLINEEXP 
void CDPSrvr::OnRequestOnlineExp(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
	//TODO: doexp
}
void CDPSrvr::OnDoOnlineExp(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif	
	//TODO: doexp2
	//¼ì²é½ð±ÒÉ¶µÄ
	int nCount = 0;
	CItemElem itemElem;
//	itemElem	= *pItemElem;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ar >> nCount;
		if (pUser->IsOE())
		{
			pUser->AddText( "Online-Exp is already in use." );
			return;
		}
		if (nCount < 1 || nCount > 99)
		{
			pUser->AddText( "Please choose between 1 and 99 hours." );
			return;
		}
		if (pUser->GetLevel() < g_OnlineExp.GetMinLevel())
		{
			pUser->AddText( "You don't have the right level." );
			return;
		}
		int nNeedGold = g_OnlineExp.GetNeedGold() * nCount;
		if (nNeedGold > pUser->GetGold())
		{
			pUser->AddText( "You don't have enough Penya to use Online-Exp." );
			return;
		}
		if (pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_AMPES_LINK)== TRUE)
        {
         pUser->AddText( "You cannot use Online-Exp while using exp scrolls!" );
           return;
		}
		if (pUser->IsFly())
		{
			pUser->AddText( "You cannot use Online-Exp while flying around Madrigal!" );
			return;
		}
		if (pUser->IsDie())
		{
			return;
		}
		if (pUser->IsRegionAttr(RA_SAFETY) && pUser->IsRegionAttr(RA_TOWN))
		{
			pUser->AddGold(-nNeedGold);
			pUser->m_nOETime = g_OnlineExp.GetTime() * nCount * 1000;
			pUser->m_bOE = TRUE;
			pUser->AddConfirmOnlineExp(TRUE);
		}else{
			pUser->AddText( "Online-Exp -> end" );
			//pUser->AddDiagText(prj.GetText(TID_GAME_CONSIGNMENT_ONLNIEEXP_TOWN));
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnStopOnlineExp(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
	//TODO: doexp3
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
// 		if (!pUser->IsOE())
// 		{
// 			return;
// 		}
		pUser->m_bOE = FALSE;
		pUser->m_nOETime = 0;
		pUser->AddConfirmOnlineExp(FALSE);
	}
}
#endif //__ONLINEEXP //ÔÚÏßÅÝµã

void CDPSrvr::OnOpenShopWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		OBJID objid;
		ar >> objid;
		
		CMover* pVendor	= prj.GetMover( objid );
		if( IsValidObj( pVendor ) && pUser->m_vtInfo.GetOther() == NULL )
		{
			if( pVendor->IsNPC() == FALSE )		// ´ë»óÀÌ NPC°¡ ¾Æ´Ï¸é?
				return;

#if __VER >= 8 // __S8_PK
			if( pUser->IsChaotic() )
			{
				CHAO_PROPENSITY Propensity = prj.GetPropensityPenalty( pUser->GetPKPropensity() );
				if( !Propensity.nShop )
					return;
			}
#endif // __VER >= 8 // __S8_PK

			if( pVendor->IsVendorNPC() == FALSE )
			{
				WriteError( "VENDOR//%s", pVendor->GetName() );
				return;
			}

			if( pUser->m_bBank )
			{
				pUser->AddDefinedText( TID_GAME_TRADELIMITNPC, "" );
				return;
			}

			if( pUser->m_vtInfo.VendorIsVendor() )
				return;

#ifdef __S_SERVER_UNIFY
			if( pUser->m_bAllAction == FALSE )
				return;
#endif // __S_SERVER_UNIFY

			pUser->m_vtInfo.SetOther( pVendor );
			pUser->AddOpenShopWnd( pVendor );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnCloseShopWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		CMover* pMover = pUser->m_vtInfo.GetOther();
		if( IsValidObj( pMover ) && pMover->IsNPC() )
			pUser->m_vtInfo.SetOther( NULL );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnBuyItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
#ifdef __SECURITY_FIXES
	BYTE cTab;
#else // __SECURITY_FIXES
	CHAR cTab;
#endif // __SECURITY_FIXES
	BYTE nId;
	short nNum;
	DWORD dwItemId;

	ar >> cTab >> nId >> nNum >> dwItemId;
	if( cTab >= MAX_VENDOR_INVENTORY_TAB || nNum < 1 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );

#ifdef __BUGG_FIXX	
     //CRASH
	if( cTab > 3 || cTab < 0 || nId < 0 || nId > MAX_VENDOR_INVENTORY+1 || nNum <= 0 || nNum > 9999 || dwItemId <= 0 ) {
		Error( "[CRASH] CDPSrvr::OnBuyItem : Crash Try -> [Player ID: %07d], [Player Name: %s], [Packet used: %d,%d,%d,%d]",
						pUser->m_idPlayer, pUser->GetName(), cTab, nId, nNum, dwItemId );
		return;
	}
#endif

	if( IsValidObj( pUser ) && pUser->m_vtInfo.GetOther() )
	{
		CMover* pVendor = pUser->m_vtInfo.GetOther();
#if __VER >= 11 // __GUILDCOMBATCHIP
		LPCHARACTER lpChar = prj.GetCharacter( pVendor->m_szCharacterKey );
		if( lpChar && lpChar->m_nVenderType != 0 )	// 0 - Æä³Ä »óÀÎ
			return;
#endif // __GUILDCOMBATCHIP

		if( pVendor->IsNPC() == FALSE )		// ÆÇ¸ÅÇÒ ´ë»óÀÌ NPC°¡ ¾Æ´Ï¸é?
			return;

		if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_TRADE, pUser->GetWorld(), pUser->GetPos() ) )
			return;

		CItemElem* pItemElem = pVendor->m_ShopInventory[cTab]->GetAtId( nId );
		if( NULL == pItemElem )
			return;

		if( dwItemId != pItemElem->m_dwItemId )
			return;

		if( nNum > pItemElem->m_nItemNum )
			nNum = pItemElem->m_nItemNum;

#ifdef __OCCUPATION_SHOPITEM
		if( CTax::GetInstance()->IsOccupationShopItem( dwItemId ) && !CTax::GetInstance()->IsOccupationGuildMember( pUser ) )
		{
			pUser->AddDefinedText( TID_GAME_SECRETROOM_STORE_BUY );
			return;
		}
#endif // __OCCUPATION_SHOPITEM
		
		int nCost = (int)pItemElem->GetCost();
		nCost = (int)( prj.m_fShopCost * nCost );
#ifdef __SHOP_COST_RATE
		nCost = (int)( prj.m_EventLua.GetShopBuyFactor() * nCost );
#endif // __SHOP_COST_RATE
		
#if __VER < 8 // __S8_PK
		// Á÷À§¿¡ µû¸¥ »óÁ¡°¡°Ý º¯µ¿
		KarmaProp* pProp = prj.GetKarmaProp( pUser->m_nSlaughter );
		if( pProp )
		{
			if( pProp->nGrade == -6 )
				return;

			if( pProp->fDiscountRate != 0.0f )
			{
				nCost = (int)( nCost * pProp->fDiscountRate );
			}
		}
#endif // __VER < 8 // __S8_PK

#if __VER >= 11 // __MA_VER11_02
		if( pItemElem->m_dwItemId == II_SYS_SYS_SCR_PERIN )
			nCost = PERIN_VALUE;
#endif //__MA_VER11_02
		if( nCost < 1 )
			nCost = 1;
		
		int nPracticable = pUser->GetGold() / nCost;
		if( nNum > nPracticable )
			nNum = (short)nPracticable;

		if( nNum <= 0 )
		{
			pUser->AddDefinedText( TID_GAME_LACKMONEY, "" );
			return;
		}

#if __VER >= 12 // __TAX
		int nTax = 0;
		if( CTax::GetInstance()->IsApplyTaxRate( pUser, pItemElem ) )
			nTax = (int)( nCost * CTax::GetInstance()->GetPurchaseTaxRate( pUser ) );
		nCost += nTax;
		nTax *= nNum;
#endif // __TAX
		int nGold = nCost * nNum;
		if( nGold <= 0 )
			return;

		if( pUser->GetGold() >= nGold )
		{
#ifdef __PERIN_BUY_BUG
			if( pUser->m_dwLastBuyItemTick + 500 > GetTickCount() ) // ¾ÆÀÌÅÛ ±¸ÀÔ½Ãµµ ÈÄ 0.5ÃÊÀÌ³»¿¡ ´Ù½Ã ±¸ÀÔ½ÃµµÇÑ °æ¿ì
			{
				Error( "CDPSrvr::OnBuyItem : __PERIN_BUY_BUG -> [PlayerId:%07d(%s)], [LastTick:%d], [CurTick:%d], [LastTryItem:%d], [Packet:%d,%d,%d,%d]",
						pUser->m_idPlayer, pUser->GetName(), pUser->m_dwLastBuyItemTick, GetTickCount(), pUser->m_dwLastTryBuyItem, cTab, nId, nNum, dwItemId );
				//g_DPSrvr.QueryDestroyPlayer( pUser->m_Snapshot.dpidCache, pUser->m_Snapshot.dpidUser, pUser->m_dwSerial, pUser->m_idPlayer );
				return;
			}
			pUser->m_dwLastTryBuyItem = pItemElem->m_dwItemId;
			pUser->m_dwLastBuyItemTick = GetTickCount();
#endif // __PERIN_BUY_BUG
	
			CItemElem itemElem;
			itemElem	= *pItemElem;
			itemElem.m_nItemNum	      = nNum;
			itemElem.SetSerialNumber();

			if( pUser->CreateItem( &itemElem ) )
			{
				LogItemInfo aLogItem;
				aLogItem.Action = "B";
				aLogItem.SendName = pUser->GetName();
				aLogItem.RecvName = pVendor->GetName();
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetGold();
				aLogItem.Gold2 = pUser->GetGold() - nGold;
				aLogItem.Gold_1 = pVendor->GetGold();

				pItemElem->SetSerialNumber( itemElem.GetSerialNumber() );
				OnLogItem( aLogItem, pItemElem, nNum );		// why do not pass &itemElem as argument?
				pItemElem->SetSerialNumber( 0 );
				pUser->AddGold( -nGold );	
#if __VER >= 12 // __TAX
				if( nTax )
					CTax::GetInstance()->AddTax( CTax::GetInstance()->GetContinent( pUser ), nTax, TAX_PURCHASE );
#endif // __TAX
			}
			else
				pUser->AddDefinedText( TID_GAME_LACKSPACE, "" );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#if __VER >= 11 // __GUILDCOMBATCHIP
// Ä¨À¸·Î ¾ÆÀÌÅÛ ±¸¸Å
void CDPSrvr::OnBuyChipItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
#ifdef __SECURITY_FIXES
	BYTE cTab;
#else // __SECURITY_FIXES
	CHAR cTab;
#endif // __SECURITY_FIXES
	BYTE nId;
	short nNum;
	DWORD dwItemId;

	ar >> cTab >> nId >> nNum >> dwItemId;
	if( cTab >= MAX_VENDOR_INVENTORY_TAB || nNum < 1 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );

#ifdef __BUGG_FIXX	
	//CRASH
	if( cTab > 3 || cTab < 0 || nId < 0 || nNum <= 0 || nNum > 9999 || dwItemId < 0 ) {
		Error( "[CRASH] CDPSrvr::OnBuyItem : Crash Try -> [Player ID: %07d], [Player Name: %s], [Packet used: %d,%d,%d,%d]",
						pUser->m_idPlayer, pUser->GetName(), cTab, nId, nNum, dwItemId );
		return;
	}
#endif

	if( IsValidObj( pUser ) && pUser->m_vtInfo.GetOther() )
	{
		CMover* pVendor = pUser->m_vtInfo.GetOther();
		LPCHARACTER lpChar = prj.GetCharacter( pVendor->m_szCharacterKey );
#ifdef __EXTENDED_CURRENCY		
		if( lpChar && lpChar->m_nVenderType != 1 && lpChar->m_nVenderType != 2 && lpChar->m_nVenderType != 3 && lpChar->m_nVenderType != 4)	// 1 - Ä¨ »óÀÎ
			return;
#else
		if( lpChar && lpChar->m_nVenderType != 1 )	// 2 - Ä¨ »óÀÎ
			return;
#endif //__EXTENDED_CURRENCY
		if( pVendor->IsNPC() == FALSE )		// ÆÇ¸ÅÇÒ ´ë»óÀÌ NPC°¡ ¾Æ´Ï¸é?
			return;

		if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_TRADE, pUser->GetWorld(), pUser->GetPos() ) )
			return;

		CItemElem* pItemElem = pVendor->m_ShopInventory[cTab]->GetAtId( nId );

		if( NULL == pItemElem )
			return;

		if( dwItemId != pItemElem->m_dwItemId )
			return;

		if( CTax::GetInstance()->IsOccupationShopItem( dwItemId ) && !CTax::GetInstance()->IsOccupationGuildMember( pUser ) )
		{
			pUser->AddDefinedText( TID_GAME_SECRETROOM_STORE_BUY );
			return;
		}

		if( nNum > pItemElem->m_nItemNum )
			nNum = pItemElem->m_nItemNum;
#ifdef __EXTENDED_CURRENCY		
		if( lpChar && ( lpChar->m_nVenderType == 1 && pUser->m_Inventory.GetAtItemNum( II_CHP_RED ) < (int)( pItemElem->GetChipCost() * nNum ) ) )
		{
			pUser->AddDefinedText( TID_GAME_LACKCHIP );
			return;
		}
		if( lpChar->m_nVenderType == 2 && pUser->m_Inventory.GetAtItemNum( II_CHIP_FARM ) < (int)( pItemElem->GetChipFarmCost() * nNum ) )
		{
			pUser->AddDefinedText( TID_GAME_LACKCHIP );
			return;
		}
		if( lpChar->m_nVenderType == 3 && pUser->m_Inventory.GetAtItemNum( II_CHIP_LIGHT ) < (int)( pItemElem->GetChipLgCost() * nNum ) )
		{
			pUser->AddDefinedText( TID_GAME_LACKCHIP );
			return;
		}
		if( lpChar->m_nVenderType == 4 && pUser->m_Inventory.GetAtItemNum( II_CHIP_DONATE ) < (int)( pItemElem->GetChipDonateCost() * nNum ) )
		{
			pUser->AddDefinedText( TID_GAME_LACKCHIP );
			return;
		}
#else	// __EXTENDED_CURRENCY
		if( lpChar && lpChar->m_nVenderType == 1 && pUser->m_Inventory.GetAtItemNum( II_CHP_RED ) < (int)( pItemElem->GetChipCost() * nNum ) )
		{
			pUser->AddDefinedText( TID_GAME_LACKCHIP );
			return;
		}
#endif // __EXTENDED_CURRENCY		
		if( lpChar && lpChar->m_nVenderType == 1 )
		{
			if( pUser->m_Inventory.IsFull( pItemElem, pItemElem->GetProp(), nNum ) )
			{
				int nChipNum = pItemElem->GetChipCost() * nNum;
				ItemProp* pChipItemProp = prj.GetItemProp( II_CHP_RED );

				if( nChipNum < (int)( pChipItemProp->dwPackMax ) )
				{
					CItemElem* pTempElem;
					int bEmpty = FALSE;

					for( int i = 0; i < pUser->m_Inventory.GetSize(); i++ )
					{
						pTempElem = pUser->m_Inventory.GetAtId( i );

						if( IsUsableItem(pTempElem) && pChipItemProp->dwID == pTempElem->m_dwItemId )
						{
							if( pTempElem->m_nItemNum <= nChipNum )
								bEmpty = TRUE;

							break;
						}
					}
			
					if( !bEmpty )
					{
						pUser->AddDefinedText( TID_GAME_LACKSPACE, "" );
						return;
					}
				}
			}
		
			DWORD dwChipCost = pItemElem->GetChipCost() * nNum;

			if( dwChipCost > 0x7fff )
			{
				for( ; dwChipCost > 0x7fff; )
				{
					pUser->RemoveItemA( II_CHP_RED, 0x7fff );
					dwChipCost -= 0x7fff;
				}
			}

			pUser->RemoveItemA( II_CHP_RED, (short)dwChipCost );

			CItemElem itemElem;
			itemElem	= *pItemElem;
			itemElem.m_nItemNum = nNum;
			itemElem.SetSerialNumber();

			if( pUser->CreateItem( &itemElem ) )
			{
				// ·Î±× ³²±è
				LogItemInfo aLogItem;
				aLogItem.Action = "B";
				aLogItem.SendName = pUser->GetName();
				CString strTemp;
				strTemp.Format( "%s_C", pVendor->GetName() );
				aLogItem.RecvName = (LPCTSTR)strTemp;
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetItemNum( II_CHP_RED ) + itemElem.GetChipCost() * nNum;
				aLogItem.Gold2 = pUser->GetItemNum( II_CHP_RED );
				aLogItem.Gold_1 = (DWORD)( (-1) * (int)( (itemElem.GetChipCost() * nNum) ) );
				OnLogItem( aLogItem, &itemElem, nNum );
			}	
			else
			{
				LogItemInfo aLogItem;
				aLogItem.Action = "B";
				aLogItem.SendName = pUser->GetName();
				CString strTemp;
				strTemp.Format( "%s_CF", pVendor->GetName() );
				aLogItem.RecvName = (LPCTSTR)strTemp;
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetItemNum( II_CHP_RED ) + itemElem.GetChipCost() * nNum;
				aLogItem.Gold2 = pUser->GetItemNum( II_CHP_RED );
				aLogItem.Gold_1 = (DWORD)( (-1) * (int)( (itemElem.GetChipCost() * nNum) ) );
				OnLogItem( aLogItem, &itemElem, nNum );
			}
		}
#ifdef __EXTENDED_CURRENCY
		if( lpChar && lpChar->m_nVenderType == 2 )
		{
			if( pUser->m_Inventory.IsFull( pItemElem, pItemElem->GetProp(), nNum ) )
			{
				int nChipNum = pItemElem->GetChipFarmCost() * nNum;
				ItemProp* pChipItemProp = prj.GetItemProp( II_CHIP_FARM );

				if( nChipNum < (int)( pChipItemProp->dwPackMax ) )
				{
					CItemElem* pTempElem;
					int bEmpty = FALSE;

					for( int i = 0; i < pUser->m_Inventory.GetSize(); i++ )
					{
						pTempElem = pUser->m_Inventory.GetAtId( i );

						if( IsUsableItem(pTempElem) && pChipItemProp->dwID == pTempElem->m_dwItemId )
						{
							if( pTempElem->m_nItemNum <= nChipNum )
								bEmpty = TRUE;	
							break;
						}
					}
			
					if( !bEmpty )
					{
						pUser->AddDefinedText( TID_GAME_LACKSPACE, "" );
						return;
					}
				}
			}
		
			DWORD dwChipCost = pItemElem->GetChipFarmCost() * nNum;

			if( dwChipCost > 0x7fff )
			{
				for( ; dwChipCost > 0x7fff; )
				{
					pUser->RemoveItemA( II_CHIP_FARM, 0x7fff );
					dwChipCost -= 0x7fff;
				}
			}

			pUser->RemoveItemA( II_CHIP_FARM, (short)dwChipCost );

			CItemElem itemElem;
			itemElem	= *pItemElem;
			itemElem.m_nItemNum = nNum;
			itemElem.SetSerialNumber();

			if( pUser->CreateItem( &itemElem ) )
			{
				// ·Î±× ³²±è
				LogItemInfo aLogItem;
				aLogItem.Action = "B";
				aLogItem.SendName = pUser->GetName();
				CString strTemp;
				strTemp.Format( "%s_C", pVendor->GetName() );
				aLogItem.RecvName = (LPCTSTR)strTemp;
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetItemNum( II_CHIP_FARM ) + itemElem.GetChipFarmCost() * nNum;
				aLogItem.Gold2 = pUser->GetItemNum( II_CHIP_FARM );
				aLogItem.Gold_1 = (DWORD)( (-1) * (int)( (itemElem.GetChipFarmCost() * nNum) ) );
				OnLogItem( aLogItem, &itemElem, nNum );
			}	
			else
			{
				LogItemInfo aLogItem;
				aLogItem.Action = "B";
				aLogItem.SendName = pUser->GetName();
				CString strTemp;
				strTemp.Format( "%s_CF", pVendor->GetName() );
				aLogItem.RecvName = (LPCTSTR)strTemp;
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetItemNum( II_CHIP_FARM ) + itemElem.GetChipFarmCost() * nNum;
				aLogItem.Gold2 = pUser->GetItemNum( II_CHIP_FARM );
				aLogItem.Gold_1 = (DWORD)( (-1) * (int)( (itemElem.GetChipFarmCost() * nNum) ) );
				OnLogItem( aLogItem, &itemElem, nNum );
			}
		}
		
		if( lpChar && lpChar->m_nVenderType == 3 )
		{
			if( pUser->m_Inventory.IsFull( pItemElem, pItemElem->GetProp(), nNum ) )
			{
				int nChipNum = pItemElem->GetChipLgCost() * nNum;
				ItemProp* pChipItemProp = prj.GetItemProp( II_CHIP_LIGHT );

				if( nChipNum < (int)( pChipItemProp->dwPackMax ) )
				{
					CItemElem* pTempElem;
					int bEmpty = FALSE;

					for( int i = 0; i < pUser->m_Inventory.GetSize(); i++ )
					{
						pTempElem = pUser->m_Inventory.GetAtId( i );

						if( IsUsableItem(pTempElem) && pChipItemProp->dwID == pTempElem->m_dwItemId )
						{
							if( pTempElem->m_nItemNum <= nChipNum )
								bEmpty = TRUE;	
							break;
						}
					}
			
					if( !bEmpty )
					{
						pUser->AddDefinedText( TID_GAME_LACKSPACE, "" );
						return;
					}
				}
			}
		
			DWORD dwChipCost = pItemElem->GetChipLgCost() * nNum;

			if( dwChipCost > 0x7fff )
			{
				for( ; dwChipCost > 0x7fff; )
				{
					pUser->RemoveItemA( II_CHIP_LIGHT, 0x7fff );
					dwChipCost -= 0x7fff;
				}
			}

			pUser->RemoveItemA( II_CHIP_LIGHT, (short)dwChipCost );

			CItemElem itemElem;
			itemElem	= *pItemElem;
			itemElem.m_nItemNum = nNum;
			itemElem.SetSerialNumber();

			if( pUser->CreateItem( &itemElem ) )
			{
				// ·Î±× ³²±è
				LogItemInfo aLogItem;
				aLogItem.Action = "B";
				aLogItem.SendName = pUser->GetName();
				CString strTemp;
				strTemp.Format( "%s_C", pVendor->GetName() );
				aLogItem.RecvName = (LPCTSTR)strTemp;
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetItemNum( II_CHIP_LIGHT ) + itemElem.GetChipLgCost() * nNum;
				aLogItem.Gold2 = pUser->GetItemNum( II_CHIP_LIGHT );
				aLogItem.Gold_1 = (DWORD)( (-1) * (int)( (itemElem.GetChipLgCost() * nNum) ) );
				OnLogItem( aLogItem, &itemElem, nNum );
			}	
			else
			{
				LogItemInfo aLogItem;
				aLogItem.Action = "B";
				aLogItem.SendName = pUser->GetName();
				CString strTemp;
				strTemp.Format( "%s_CF", pVendor->GetName() );
				aLogItem.RecvName = (LPCTSTR)strTemp;
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetItemNum( II_CHIP_LIGHT ) + itemElem.GetChipLgCost() * nNum;
				aLogItem.Gold2 = pUser->GetItemNum( II_CHIP_LIGHT );
				aLogItem.Gold_1 = (DWORD)( (-1) * (int)( (itemElem.GetChipLgCost() * nNum) ) );
				OnLogItem( aLogItem, &itemElem, nNum );
			}
		}
		
		if( lpChar && lpChar->m_nVenderType == 4 )
		{
			if( pUser->m_Inventory.IsFull( pItemElem, pItemElem->GetProp(), nNum ) )
			{
				int nChipNum = pItemElem->GetChipDonateCost() * nNum;
				ItemProp* pChipItemProp = prj.GetItemProp( II_CHIP_DONATE );

				if( nChipNum < (int)( pChipItemProp->dwPackMax ) )
				{
					CItemElem* pTempElem;
					int bEmpty = FALSE;

					for( int i = 0; i < pUser->m_Inventory.GetSize(); i++ )
					{
						pTempElem = pUser->m_Inventory.GetAtId( i );

						if( IsUsableItem(pTempElem) && pChipItemProp->dwID == pTempElem->m_dwItemId )
						{
							if( pTempElem->m_nItemNum <= nChipNum )
								bEmpty = TRUE;	
							break;
						}
					}
			
					if( !bEmpty )
					{
						pUser->AddDefinedText( TID_GAME_LACKSPACE, "" );
						return;
					}
				}
			}
		
			DWORD dwChipCost = pItemElem->GetChipDonateCost() * nNum;

			if( dwChipCost > 0x7fff )
			{
				for( ; dwChipCost > 0x7fff; )
				{
					pUser->RemoveItemA( II_CHIP_DONATE, 0x7fff );
					dwChipCost -= 0x7fff;
				}
			}

			pUser->RemoveItemA( II_CHIP_DONATE, (short)dwChipCost );

			CItemElem itemElem;
			itemElem	= *pItemElem;
			itemElem.m_nItemNum = nNum;
			itemElem.SetSerialNumber();

			if( pUser->CreateItem( &itemElem ) )
			{
				// ·Î±× ³²±è
				LogItemInfo aLogItem;
				aLogItem.Action = "B";
				aLogItem.SendName = pUser->GetName();
				CString strTemp;
				strTemp.Format( "%s_C", pVendor->GetName() );
				aLogItem.RecvName = (LPCTSTR)strTemp;
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetItemNum( II_CHIP_DONATE ) + itemElem.GetChipDonateCost() * nNum;
				aLogItem.Gold2 = pUser->GetItemNum( II_CHIP_DONATE );
				aLogItem.Gold_1 = (DWORD)( (-1) * (int)( (itemElem.GetChipDonateCost() * nNum) ) );
				OnLogItem( aLogItem, &itemElem, nNum );
			}	
			else
			{
				LogItemInfo aLogItem;
				aLogItem.Action = "B";
				aLogItem.SendName = pUser->GetName();
				CString strTemp;
				strTemp.Format( "%s_CF", pVendor->GetName() );
				aLogItem.RecvName = (LPCTSTR)strTemp;
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetItemNum( II_CHIP_DONATE ) + itemElem.GetChipDonateCost() * nNum;
				aLogItem.Gold2 = pUser->GetItemNum( II_CHIP_DONATE );
				aLogItem.Gold_1 = (DWORD)( (-1) * (int)( (itemElem.GetChipDonateCost() * nNum) ) );
				OnLogItem( aLogItem, &itemElem, nNum );
			}
		}
#endif // __EXTENDED_CURRENCY
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __GUILDCOMBATCHIP

//NPC¿¡°Ô ÆÄ´Â °æ¿ì
void CDPSrvr::OnSellItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nId;
	short nNum;

	ar >> nId >> nNum;
	if( nNum < 1 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) && IsValidObj( pUser->m_vtInfo.GetOther() ) )
	{
		if( pUser->m_vtInfo.GetOther()->IsNPC() == FALSE )		// ÆÇ¸ÅÇÒ ´ë»óÀÌ NPC°¡ ¾Æ´Ï¸é?
			return;

		if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_TRADE, pUser->GetWorld(), pUser->GetPos() ) )
			return;

		CItemElem* pItemElem = pUser->m_Inventory.GetAtId( nId );		
		if( IsUsableItem( pItemElem ) == FALSE )
			return;

		ItemProp* pProp	= pItemElem->GetProp();
		if( pProp->dwItemKind3 == IK3_EVENTMAIN )
			return;
		
		if( pItemElem->IsQuest() )
			return;

		if( pUser->m_Inventory.IsEquip( nId ) )
		{
			pUser->AddDefinedText( TID_GAME_EQUIPTRADE, "" );
			return;
		}
#if __VER >= 11 // __MA_VER11_05	// ÄÉ¸¯ÅÍ ºÀÀÎ °Å·¡ ±â´É world,database,neuz
		if( pItemElem->m_dwItemId == II_SYS_SYS_SCR_SEALCHARACTER )
			return;
#endif // __MA_VER11_05	// ÄÉ¸¯ÅÍ ºÀÀÎ °Å·¡ ±â´É world,database,neuz
#if __VER >= 11 // __MA_VER11_02				// ¼öÇ¥ °³³ä È­Æä 'Æä¸°' Ãß°¡
		if( pItemElem->m_dwItemId == II_SYS_SYS_SCR_PERIN )
			return;
#endif // __MA_VER11_02				// ¼öÇ¥ °³³ä È­Æä 'Æä¸°' Ãß°¡

		if( nNum > pItemElem->m_nItemNum )
			nNum = pItemElem->m_nItemNum;
		if( nNum < 1 )
			nNum = 1;

#if __VER >= 12 // __TAX
		int nGold = ( pItemElem->GetCost() / 4 );
#ifdef __SHOP_COST_RATE
		nGold = (int)( prj.m_EventLua.GetShopSellFactor() * nGold );
#endif // __SHOP_COST_RATE
		if( nGold == 0 )
			nGold = 1;
		int nTax = 0;
		if( CTax::GetInstance()->IsApplyTaxRate( pUser, pItemElem ) )
			nTax = (int)( nGold * CTax::GetInstance()->GetSalesTaxRate( pUser ) );
		nGold -= nTax;
		nGold *= nNum;
		nTax  *= nNum;
		float fTmpGold = (float)( pUser->GetGold() + nGold );
#else // __TAX
		float fTmpGold = pUser->GetGold() + ( pItemElem->GetCost() / 4 ) * nNum;
#endif // __TAX
		if( fTmpGold >= 2100000000 )
		{
			return;
		}
//		if( pItemElem->m_dwItemId == II_RID_RID_BOR_EVEINSHOVER || pItemElem->m_dwItemId == II_RID_RID_BOR_LADOLF )
//			return;
		if( pProp->dwParts == PARTS_RIDE && pProp->dwItemJob == JOB_VAGRANT )
			return;

		if( pUser->IsUsing( pItemElem ) )
		{
			pUser->AddDefinedText( TID_GAME_CANNOT_DO_USINGITEM );
			return;
		}

		LogItemInfo aLogItem;
		aLogItem.Action = "S";
		aLogItem.SendName = pUser->GetName();
		aLogItem.RecvName = pUser->m_vtInfo.GetOther()->GetName();
		aLogItem.WorldId = pUser->GetWorld()->GetID();
		aLogItem.Gold = pUser->GetGold();
#if __VER >= 12 // __TAX
		aLogItem.Gold2 = pUser->GetGold() + nGold;
#else // __TAX
		aLogItem.Gold2 = pUser->GetGold() + ( pItemElem->GetCost() / 4 ) * nNum;
#endif // __TAX
		OnLogItem( aLogItem, pItemElem, nNum );
		int nCost	= (int)pItemElem->GetCost() / 4;

#if __VER < 8 // __S8_PK
		KarmaProp* pProp = prj.GetKarmaProp( pUser->m_nSlaughter );
		if( pProp )
		{
			if( pProp->nGrade == -6 )
				return;

			if( pProp->fSellPenaltyRate != 0.0f )
			{
				nCost = (int)( nCost * pProp->fSellPenaltyRate );
			}
		}
#endif // __VER < 8 // __S8_PK

		if( nCost < 1 )	
			nCost = 1;

#if __VER >= 12 // __TAX
		if( nGold < 1 )
			nGold = 1;
		
		pUser->AddGold( nGold );
		if( nTax )
			CTax::GetInstance()->AddTax( CTax::GetInstance()->GetContinent( pUser ), nTax, TAX_SALES );
#else // __TAX
		pUser->AddGold( nCost * nNum );
#endif // __TAX
		pUser->RemoveItem( nId, nNum );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// ÆÐ½º¿öµå º¯°æÃ¢À» ¶ç¿ï°ÍÀÎÁö ÆÐ½º¿öµå È®ÀÎÃ¢À» ¶çÀ»°ÍÀÎÁö¸¦ ¾Ë·ÁÁØ´Ù
void CDPSrvr::OnOpenBankWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD	dwId, dwItemId;
	ar >> dwId >> dwItemId;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( dwId == NULL_ID && !CNpcChecker::GetInstance()->IsCloseNpc( MMI_BANKING, pUser->GetWorld(), pUser->GetPos() ) )
			return;
#if __VER >= 8 // __S8_PK
		if( pUser->IsChaotic() )
		{
			CHAO_PROPENSITY Propensity = prj.GetPropensityPenalty( pUser->GetPKPropensity() );
			if( !Propensity.nBank )
				return;
		}
#endif // __VER >= 8 // __S8_PK
		if( 0 == strcmp( pUser->m_szBankPass, "0000") )
		{
			// º¯°æÃ¢À» ¶ç¿ì¶ó°í ÇÔ
			pUser->AddBankWindow( 0, dwId, dwItemId );
		}
		else
		{
			// È®ÀÎÃ¢À» ¶ç¿ì¶ó°í ÇÔ
			pUser->AddBankWindow( 1, dwId, dwItemId );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnOpenGuildBankWnd(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	if( g_eLocal.GetState( ENABLE_GUILD_INVENTORY ) == FALSE )		
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif		
		if( pUser->m_vtInfo.GetOther() )	// °Å·¡ÁßÀÎ ´ë»óÀÌ ÀÖÀ¸¸é?
			return;
		if( pUser->m_vtInfo.VendorIsVendor() )		// ³»°¡ ÆÈ°í ÀÖÀ¸¸é?
			return;
		if( pUser->m_bBank )				// Ã¢°í¸¦ ¿­°í ÀÖÀ¸¸é?
			return;
#ifdef __S_SERVER_UNIFY
		if( pUser->m_bAllAction == FALSE )
			return;
#endif // __S_SERVER_UNIFY

		pUser->AddGuildBankWindow( 0 );
		pUser->m_bGuildBank = TRUE;
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnCloseBankWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );	
	if( IsValidObj( pUser ) )
	{
		pUser->m_bBank = FALSE;
		pUser->m_bInstantBank	= FALSE;
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnDoUseSkillPoint( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	SKILL aJobSkill[ MAX_SKILL_JOB ] = {0, };
	
	for( int i = 0; i < MAX_SKILL_JOB; i++ ) 
		ar >> aJobSkill[i].dwSkill >> aJobSkill[i].dwLevel;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );	
	if( IsValidObj( pUser ) )
	{	// ¹Ù²Ü¼ö ÀÖÀ»Áö?  È®ÀÎ
		int nChangePoint = 0;
		for( i = 0; i < MAX_SKILL_JOB; i++ ) 
		{		
			if( aJobSkill[i].dwSkill == NULL_ID )
				continue;
			ItemProp* pSkillProp    = prj.GetSkillProp( aJobSkill[i].dwSkill );			
			if( pSkillProp == NULL )
				continue;

			if( aJobSkill[i].dwLevel < pUser->m_aJobSkill[i].dwLevel || aJobSkill[i].dwLevel > pSkillProp->dwExpertMax )
			{
				pUser->AddDefinedText(TID_RESKILLPOINT_ERROR);
				return;						
			}
			int nPoint = (aJobSkill[i].dwLevel - pUser->m_aJobSkill[i].dwLevel) * prj.GetSkillPoint( pSkillProp );
			nChangePoint += nPoint;
		}

		if( nChangePoint == 0 ) 
			return;
		if( pUser->m_nSkillPoint < nChangePoint )
		{
			pUser->AddDefinedText(TID_RESKILLPOINT_ERROR);
			return;						
		}
		
		// ½ºÅ³º° ÀçºÐ¹è ÇÏ±â // ½ºÅ³ ·¹º§ ¼ÂÆÃ
		pUser->m_nSkillPoint -= nChangePoint;

		for( i = 0; i < MAX_SKILL_JOB; i++ ) 
		{				
			LPSKILL lpSkill = &(pUser->m_aJobSkill[i]);
			if( lpSkill )
			{
				if( aJobSkill[i].dwSkill == NULL_ID )
					continue;
				ItemProp* pSkillProp    = prj.GetSkillProp( lpSkill->dwSkill );			
				if( pSkillProp == NULL )
					continue;

				int nPoint = (aJobSkill[i].dwLevel - lpSkill->dwLevel) * prj.GetSkillPoint( pSkillProp );
				if( 0 < nPoint ) // ½ºÅ³ ºÎ¿©ÇÑ°Í¸¸ ·Î±×¿¡ ³²±âÀÚ
					g_dpDBClient.SendLogSkillPoint( LOG_SKILLPOINT_USE, nPoint, (CMover*)pUser, &aJobSkill[i] );

				lpSkill->dwLevel = aJobSkill[i].dwLevel;
			}
		}	
		g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_SYS_EXCHAN01, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);
		pUser->AddDoUseSkillPoint( &aJobSkill[0], pUser->m_nSkillPoint );
#ifdef __S_NEW_SKILL_2
		g_dpDBClient.SaveSkill( pUser );
#endif // __S_NEW_SKILL_2
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnCloseGuildBankWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	if( g_eLocal.GetState( ENABLE_GUILD_INVENTORY ) == FALSE )		
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) )
	{
		pUser->m_bGuildBank = FALSE;
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnBankToBank( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nFlag, nPutSlot, nSlot, nId;
	short nItemNum;
	DWORD dwGold;
	ar >> nFlag >> nPutSlot >> nSlot;

	if( nPutSlot >= 3 || nSlot >= 3 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->m_idPlayerBank[nPutSlot] != 0 && pUser->m_idPlayerBank[nSlot] != 0 && pUser->IsCommBank() )
		{
			if( nFlag == 1 )	// Item
			{
				ar >> nId >> nItemNum;
				CItemElem* pItemElem	= pUser->m_Bank[nPutSlot].GetAtId( nId );
				if( pItemElem == NULL )
					return;

				if( nItemNum > pItemElem->m_nItemNum )
					nItemNum	= pItemElem->m_nItemNum;
				if( nItemNum < 1 )
					nItemNum	= 1;

				if( MAX_BANK > pUser->m_Bank[nSlot].GetCount() )
				{
					CItemElem itemElem;
					itemElem	= *pItemElem;
					itemElem.m_nItemNum		= nItemNum;
					pUser->AddPutItemBank( nSlot, &itemElem );
					pUser->m_Bank[nSlot].Add( &itemElem );
					pUser->UpdateItemBank( nPutSlot, nId, UI_NUM, pItemElem->m_nItemNum - nItemNum );		// ÀºÇà¿¡ »©±â¹× Àü¼Û

					LogItemInfo aLogItem;
					aLogItem.Action = "A";
					aLogItem.SendName = pUser->GetName();
					aLogItem.RecvName = "BANK";
					aLogItem.WorldId = pUser->GetWorld()->GetID();
					aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
					aLogItem.Gold_1 = pUser->m_dwGoldBank[pUser->m_nSlot];
					aLogItem.nSlot = nSlot;
					aLogItem.nSlot1 = nPutSlot;
					OnLogItem( aLogItem, &itemElem, itemElem.m_nItemNum );
				}
				else
				{
					// ²ËÂ÷¼­ ³ÖÀ»¼ö °¡ ¾øÀ½. ¸Þ¼¼Áö Ã³¸®
					pUser->AddBankIsFull();
				}
			}
			else		// Gold
			{
				 ar >> dwGold;
				
				 if( dwGold > pUser->m_dwGoldBank[nPutSlot] )
					 dwGold = pUser->m_dwGoldBank[nPutSlot];
				 
				 int nGold = dwGold;
				 if( CanAdd( pUser->m_dwGoldBank[nSlot], nGold ) )
				 {
					 pUser->m_dwGoldBank[nSlot]	+= nGold;
					 pUser->m_dwGoldBank[nPutSlot] -= nGold;
					 
					 pUser->AddPutGoldBank( nSlot, pUser->GetGold(), pUser->m_dwGoldBank[nSlot] );
					 pUser->AddPutGoldBank( nPutSlot, pUser->GetGold(), pUser->m_dwGoldBank[nPutSlot] );

					 LogItemInfo aLogItem;
					 aLogItem.Action = "A";
					 aLogItem.SendName = pUser->GetName();
					 aLogItem.RecvName = "BANK";
					 aLogItem.WorldId = pUser->GetWorld()->GetID();
					 aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
					 //aLogItem.ItemName = "SEED";
					 _stprintf( aLogItem.szItemName, "%d", II_GOLD_SEED1 );
					 aLogItem.itemNumber = nGold;
					 aLogItem.Gold_1 = pUser->m_dwGoldBank[pUser->m_nSlot];
					 aLogItem.nSlot = nSlot;
					 aLogItem.nSlot1 = nPutSlot;
					 OnLogItem( aLogItem );
				 }	
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnPutItemBank( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif

	BYTE nSlot, nId;
	short nItemNum;

	ar >> nSlot >> nId >> nItemNum;
	if( nSlot >= 3 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( !pUser->m_bInstantBank )
		{
			if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_BANKING, pUser->GetWorld(), pUser->GetPos() ) )
				return;
		}

		if( pUser->m_nSlot == nSlot || ( pUser->m_idPlayerBank[nSlot] != 0 && pUser->IsCommBank() ) )
		{
			CItemElem* pItemElem = pUser->m_Inventory.GetAtId( nId );
			if( IsUsableItem( pItemElem ) == FALSE )
				return;

			if( nSlot != pUser->m_nSlot )
			{
				if( pItemElem->IsQuest() )
					return;
			}
				
#if __VER >= 11 // __SYS_IDENTIFY
			if( pItemElem->IsBinds() )
				return;
#else	// __SYS_IDENTIFY
			if( pItemElem->IsFlag( CItemElem::binds ) )
				return;
#endif	// __SYS_IDENTIFY

			ItemProp* pProp	= pItemElem->GetProp();
			if( !pProp )
				return;

			if( pUser->IsUsing( pItemElem ) )
			{
				pUser->AddDefinedText( TID_GAME_CANNOT_DO_USINGITEM );
				return;
			}
			
			if( pProp->dwItemKind3 == IK3_EVENTMAIN ||
				pProp->dwItemKind3 == IK3_LINK ||
				( pProp->dwItemKind3 == IK3_CLOAK && pItemElem->m_idGuild != 0 ) )
				return;

//			if( pItemElem->m_dwItemId == II_RID_RID_BOR_EVEINSHOVER || pItemElem->m_dwItemId == II_RID_RID_BOR_LADOLF )
//				return;
			if( pProp->dwParts == PARTS_RIDE && pProp->dwItemJob == JOB_VAGRANT )
				return;


			if( pUser->m_Inventory.IsEquip( nId ) )
			{
				pUser->AddDefinedText( TID_GAME_EQUIPTRADE, "" );
				return;
			}
			
			if( nItemNum > pItemElem->m_nItemNum )
				nItemNum	= pItemElem->m_nItemNum;
			if( nItemNum < 1 )
				nItemNum	= 1;

//			if( MAX_BANK > pUser->m_Bank[nSlot].GetCount() )
			if( pUser->m_Bank[nSlot].IsFull( pItemElem, pProp, nItemNum ) == FALSE )
			{
				CItemElem itemElem;
				itemElem	= *pItemElem;
				itemElem.m_nItemNum		= nItemNum;
				pUser->AddPutItemBank( nSlot, &itemElem );
				pUser->m_Bank[nSlot].Add( &itemElem );

				LogItemInfo aLogItem;
				aLogItem.Action = "P";
				aLogItem.SendName = pUser->GetName();
				aLogItem.RecvName = "BANK";
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
				aLogItem.Gold_1 = pUser->m_dwGoldBank[pUser->m_nSlot];
				aLogItem.nSlot1 = nSlot;
				OnLogItem( aLogItem, pItemElem, nItemNum );

				pUser->RemoveItem( nId, nItemNum );
#ifdef __SAVE_PLAYER_OUT				
				g_dpDBClient.SavePlayer( pUser, pUser->GetWorld()->GetID(), pUser->GetPos(), pUser->GetLayer() );
#endif //__SAVE_PLAYER_OUT			
			}
			else
			{
				// ²ËÂ÷¼­ ³ÖÀ»¼ö °¡ ¾øÀ½. ¸Þ¼¼Áö Ã³¸®
				pUser->AddBankIsFull();
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
/********************************CHECK GUILDBANK AGAIN*********************************/
void CDPSrvr::OnPutItemGuildBank( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif

	if( g_eLocal.GetState( ENABLE_GUILD_INVENTORY ) == FALSE )		
		return;

	BYTE nId, mode;
	DWORD nItemNum;

	ar >> nId >> nItemNum >> mode;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );	
	if( IsValidObj( pUser ) )
	{
#if __VER >= 15 // __GUILD_HOUSE
		if( !pUser->GetWorld() || !GuildHouseMng->IsGuildHouse( pUser->GetWorld()->GetID() ) )
#endif // __GUILD_HOUSE
			if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_GUILDBANKING, pUser->GetWorld(), pUser->GetPos() ) )
				return;

		if( mode == 0 ) // ±æµåÃ¢°í¿¡´Â Gold¸¦ ³ÖÀ»¼ö ¾ø½À´Ï´Ù.
			return;

		if( nId < 0 || nId > pUser->m_Inventory.GetMax() )
			return;
		
		CItemElem* pItemElem = pUser->m_Inventory.GetAtId( nId );		
		if( IsUsableItem( pItemElem ) == FALSE )
			return;

		if( pItemElem->IsQuest() )
			return;
		
		if( pItemElem->IsBinds() )
			return;

		if( pUser->IsUsing( pItemElem ) )
		{
			pUser->AddDefinedText( TID_GAME_CANNOT_DO_USINGITEM );
			return;
		}

		ItemProp* pProp	= pItemElem->GetProp();
		if( pProp->dwParts == PARTS_RIDE && pProp->dwItemJob == JOB_VAGRANT )
			return;

		if( pUser->m_Inventory.IsEquip( nId ) )
		{
			pUser->AddDefinedText( TID_GAME_EQUIPTRADE, "" );
			return;
		}

		if( pItemElem->IsCharged() )
			return;
	
		if( (short)( nItemNum ) > pItemElem->m_nItemNum )
			nItemNum = pItemElem->m_nItemNum;

#ifdef __SECURITY_FIXES
		if( (short)(nItemNum) < 1 )
			nItemNum = 1;
#else
		if( nItemNum < 1 )
			nItemNum = 1;
#endif
		
		//	GUILD_BANK_STR 'S1','000000','01' 
		//	GUILD BANK ÀüÃ¼ ºÒ·¯¿À±â ex ) GUILD_BANK_STR 'S1',@im_idGuild,@iserverindex GUILD_BANK_STR 'S1','000000','01'  
		//	GUILD BANK ÀúÀåÇÏ±â ex ) GUILD_BANK_STR 'U1',@im_idGuild,@iserverindex,@im_nGoldGuild,@im_apIndex,@im_dwObjIndex,@im_GuildBank GUILD_BANK_STR 'U1','000001','01',0,'$','$','$' 			

		CGuild*	pGuild = pUser->GetGuild();
		if( pGuild )
		{
			CItemElem itemElem;
			itemElem	= *pItemElem;
			itemElem.m_nItemNum	= (short)nItemNum;

			if ( pGuild->m_GuildBank.Add( &itemElem ) )
			{
				LogItemInfo aLogItem;
				aLogItem.Action = "W";
				aLogItem.SendName = pUser->GetName();
				aLogItem.RecvName = "GUILDBANK";
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
				OnLogItem( aLogItem, &itemElem, nItemNum );
				pUser->RemoveItem( (BYTE)( nId ), (short)( nItemNum ) );
				UpdateGuildBank( pGuild, GUILD_PUT_ITEM, 0, pUser->m_idPlayer, &itemElem, 0, (short)( nItemNum ) );
				pUser->AddPutItemGuildBank( &itemElem );
				g_UserMng.AddPutItemElem( pUser, &itemElem );
			}
			else
			{
				pUser->AddDefinedText( TID_GAME_GUILDBANKFULL, "" );		// ±æµåÃ¢°í°¡ ²ËÃ¡½ÃÀ¯~
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGetItemGuildBank( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif

	if( g_eLocal.GetState( ENABLE_GUILD_INVENTORY ) == FALSE )		
		return;

	BYTE nId, mode;
	DWORD dwItemNum;

	ar >> nId >> dwItemNum >> mode;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );	
	if( IsValidObj( pUser ) )
	{
#if __VER >= 15 // __GUILD_HOUSE
		if( !pUser->GetWorld() || !GuildHouseMng->IsGuildHouse( pUser->GetWorld()->GetID() ) )
#endif // __GUILD_HOUSE
			if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_GUILDBANKING, pUser->GetWorld(), pUser->GetPos() ) )
				return;
		
		if (mode == 0) // Gold¸¦ ±æµåÃ¢°í¿¡¼­ »©³¾¶§
		{
			int nGold = (int)dwItemNum;
			if( nGold <= 0 || CanAdd( pUser->GetGold(), nGold ) == FALSE )
				return;

			CGuild*	pGuild = pUser->GetGuild();
			if (pGuild && pGuild->IsGetPenya(pUser->m_idPlayer))
			{
				if( (DWORD)nGold > pGuild->m_nGoldGuild )
					return;

				pUser->AddGold( nGold, FALSE );
				pGuild->m_nGoldGuild -= nGold;
				pUser->AddGetGoldGuildBank( nGold, 0, pUser->m_idPlayer, 0 );	// 0Àº ¾÷µ¥ÀÌÆ® ½ÃÅ² Å¬¶ó¿¡°Ô 
				pGuild->DecrementMemberContribution( pUser->m_idPlayer, nGold, 0 );
				UpdateGuildBank(pGuild, GUILD_GET_PENYA, 1, pUser->m_idPlayer, NULL, nGold );

				LogItemInfo aLogItem;
				aLogItem.Action = "Y";
				aLogItem.SendName = "GUILDBANK";
				aLogItem.RecvName = pUser->GetName();
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetGold() - nGold;
				aLogItem.Gold2 = pUser->GetGold();
				//aLogItem.ItemName = "SEED";
				_stprintf( aLogItem.szItemName, "%d", II_GOLD_SEED1 );
				aLogItem.itemNumber = nGold;
				OnLogItem( aLogItem );

				CGuildMember*	pMember;
				CUser*			pUsertmp;
				map<u_long, CGuildMember*>::iterator i = pGuild->m_mapPMember.begin();
				for( ; i != pGuild->m_mapPMember.end(); ++i )
				{
					pMember		= i->second;
					pUsertmp	= (CUser*)prj.GetUserByID( pMember->m_idPlayer );
					if( IsValidObj( pUsertmp ) && pUsertmp != pUser )
					{
						pUsertmp->AddGetGoldGuildBank( nGold, 2, pUser->m_idPlayer, 0 );	// 2´Â ¾÷µ¥ÀÌÆ® ÇØ¾ßÇÒ Å¬¶óÀÌ°Ô
					}
				}

				g_DPCoreClient.SendGuildMsgControl_Bank_Penya( pUser, nGold, 2, 0 ); 	// 2´Â ¾÷µ¥ÀÌÆ® ÇØ¾ßÇÒ ´Ù¸¥ ¿ùµå¼­¹öÀÇ Å¬¶óÀÌ¾ðÆ®
			}
			//	Core ¼­¹ö¿¡ Àü ¼­¹ö¿¡ ¾÷µ¥ÀÌÆ® µÇ¾ßÇÔÀ» ¾Ë¸°´Ù.
		}
		else if (mode == 1) // ¾ÆÀÌÅÛÀ» ±æµåÃ¢°í¿¡¼­ »©³¾¶§
		{
			CGuild*			pGuild = pUser->GetGuild();
			if (pGuild && pGuild->IsGetItem(pUser->m_idPlayer))
			{
				if( nId < 0 || nId > pGuild->m_GuildBank.GetMax() )
					return;
				
				CItemElem* pItemElem	= pGuild->m_GuildBank.GetAtId( nId );
				
				if( NULL == pItemElem )
					return;

				if( (short)( dwItemNum ) > pItemElem->m_nItemNum )
					dwItemNum = pItemElem->m_nItemNum;

#ifdef __SECURITY_FIXES
				if( (short)(dwItemNum) < 1 )
					dwItemNum	= 1;
#else
				if( dwItemNum < 1 )
					dwItemNum	= 1;
#endif
				
				CItemElem itemElem;
				itemElem	= *pItemElem;
				itemElem.m_nItemNum		= (short)( dwItemNum );
				itemElem.m_dwObjId		= pItemElem->m_dwObjId;

				if( pUser->m_Inventory.Add( &itemElem ) )
				{
					if (pItemElem->m_nItemNum > (int)( dwItemNum ) )
						pItemElem->m_nItemNum	= (short)( pItemElem->m_nItemNum - dwItemNum );
					else 
						pGuild->m_GuildBank.RemoveAtId( nId );
					UpdateGuildBank(pGuild, GUILD_GET_ITEM, 0, pUser->m_idPlayer, &itemElem, 0, (short)( dwItemNum ) );
					LogItemInfo aLogItem;
					aLogItem.Action = "Y";
					aLogItem.SendName = "GUILDBANK";
					aLogItem.RecvName = pUser->GetName();
					aLogItem.WorldId = pUser->GetWorld()->GetID();
					aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
					OnLogItem( aLogItem, &itemElem, dwItemNum );
				
					// Å¬¶óÀÌ¾ðÆ®¿¡°Ô ¾ÆÀÌÅÛÀÌ ÀÎº¥Åä¸®¿¡ Ãß°¡µÊÀ» ¾Ë¸°´Ù.
					pUser->AddGetItemGuildBank( &itemElem );
					// ÀÚ½ÅÀ» Á¦¿ÜÇÑ ¸ðµç Å¬¶óÀÌ¾ðÆ®¿¡°Ô ¾Ë·ÁÁØ´Ù.
					g_UserMng.AddGetItemElem( pUser, &itemElem );
				}
				else
				{
					// ²ËÂ÷¼­ ³ÖÀ»¼ö °¡ ¾øÀ½. ¸Þ¼¼Áö Ã³¸®
					pUser->AddBankIsFull();
				}
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

/***********************************GUILDBANK CHECK AGAIN END************************************/
void CDPSrvr::OnGuildBankMoveItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	if( g_eLocal.GetState( ENABLE_GUILD_INVENTORY ) == FALSE )		
		return;

	BYTE nSrcIndex, nDestIndex;
	
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ar >> nSrcIndex >> nDestIndex;
		
		// ±æµå Ã¢°íÀÇ ¾ÆÀÌÅÛÀ» ½º¿ÒÇÑ´Ù.
		CGuild* pGuild = pUser->GetGuild();
		if ( pGuild )
		{
			pGuild->m_GuildBank.Swap( nSrcIndex, nDestIndex );
			// ¸ðµç Å¬¶óÀÌ¾ðÆ®¿¡°Ô ±æµåÃ¢°í¿¡¼­ ¾ÆÀÌÅÛÀÌ ÀÌµ¿ÇßÀ½À» ¾Ë·ÁÁØ´Ù.
			// ±æµåÃ¢°í¸¦ ¾÷µ¥ÀÌÆ®ÇÑ´Ù.
			UpdateGuildBank(pGuild, 4); // 4¹øÀº ¾ÆÀÌÅÛÀÌ ½º¿ÒµÈ°ÍÀÓ
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::UpdateGuildBank(CGuild* p_GuildBank, int p_Mode, BYTE cbUpdate, u_long idPlayer, CItemElem* pItemElem, DWORD dwPenya, short nItemCount )
{
#ifdef __SYSSECURITY
try{
#endif
	BEFORESENDDUAL( ar, PACKETTYPE_GUILD_BANK_UPDATE, DPID_UNKNOWN, DPID_UNKNOWN );

	if (p_GuildBank)
	{
		ar << p_GuildBank->m_idGuild;
		ar << p_GuildBank->m_nGoldGuild;
		p_GuildBank->m_GuildBank.Serialize(ar);
		ar << cbUpdate;	// ¸â¹öÀÇ °øÇåÆä³Ä¸¦ ¾÷µ«ÇØ¾ßÇÏ´Â°¡? 
		ar << idPlayer;
		ar << p_Mode;
		if( pItemElem == NULL )
		{
			ar << (DWORD)0;
			ar << (int)0;
			ar << (SERIALNUMBER)0;
		}
		else
		{
			ar << pItemElem->m_dwItemId;
			ar << pItemElem->GetAbilityOption();
			ar << pItemElem->GetSerialNumber();
		}		
		ar << nItemCount;
		ar << dwPenya;
		SEND( ar, &g_dpDBClient, DPID_SERVERPLAYER );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnGetItemBank( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nSlot, nId;
	short nItemNum;

	ar >> nSlot >> nId >> nItemNum;
	if( nSlot >= 3 )
		return;
	
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) )
	{
		if( !pUser->m_bInstantBank )
		{
			if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_BANKING, pUser->GetWorld(), pUser->GetPos() ) )
				return;
		}
		if( pUser->m_nSlot == nSlot || ( pUser->m_idPlayerBank[nSlot] != 0 && pUser->IsCommBank() ) )
		{
			CItemElem* pItemElem	= pUser->m_Bank[nSlot].GetAtId( nId );
			if( NULL == pItemElem )
				return;
	
			if( nItemNum > pItemElem->m_nItemNum )
				nItemNum = pItemElem->m_nItemNum;
			if( nItemNum < 1 )
				nItemNum	= 1;
			
			if( MAX_INVENTORY > pUser->m_Inventory.GetCount() )
			{
				CItemElem itemElem;
				itemElem	= *pItemElem;
				itemElem.m_nItemNum		= nItemNum;
				pUser->AddGetItemBank( &itemElem );			// À¯Àú¿¡°Ô Àü¼Û
				pUser->m_Inventory.Add( &itemElem );		// ÀÎº¥¿¡ ³Ö±â

				LogItemInfo aLogItem;
				aLogItem.Action = "G";
				aLogItem.SendName = "BANK";
				aLogItem.RecvName = pUser->GetName();
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
				aLogItem.Gold_1 = pUser->m_dwGoldBank[pUser->m_nSlot];
				aLogItem.nSlot = nSlot;
				OnLogItem( aLogItem, pItemElem, nItemNum );
				pUser->UpdateItemBank( nSlot, nId, UI_NUM, pItemElem->m_nItemNum - nItemNum );		// ÀºÇà¿¡ »©±â¹× Àü¼Û
#ifdef __SAVE_PLAYER_OUT
				g_dpDBClient.SavePlayer( pUser, pUser->GetWorld()->GetID(), pUser->GetPos(), pUser->GetLayer() );
#endif // __SAVE_PLAYER_OUT			
			}
			else
			{
				// ²ËÂ÷¼­ ³ÖÀ»¼ö °¡ ¾øÀ½. ¸Þ¼¼Áö Ã³¸®
				pUser->AddBankIsFull();
			}
		}		
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPutGoldBank( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpbuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	DWORD dwGold;
	BYTE nSlot;
	ar >> nSlot >> dwGold;
	
	int nGold = (int)dwGold; //CHANGE FROM DWORD TO INT
	if( nGold <= 0 )
		return;

	if( nSlot >= 3 )
		return;

	if( IsValidObj( pUser ) )
	{
		if( !pUser->m_bInstantBank )
		{
			if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_BANKING, pUser->GetWorld(), pUser->GetPos() ) )
				return;
		}
		if( pUser->m_nSlot == nSlot || ( pUser->m_idPlayerBank[nSlot] != 0 && pUser->IsCommBank() ) )
		{
			if( nGold > pUser->GetGold() )
				nGold = pUser->GetGold();
			
			// ÀºÇàµ·ÀÌ overflowµÇÁö ¾Ê°Ô ÇÑ´Ù.
			if( CanAdd(pUser->m_dwGoldBank[nSlot], nGold) )
			{
				LogItemInfo aLogItem;
				aLogItem.Action = "P";
				aLogItem.SendName = pUser->GetName();
				aLogItem.RecvName = "BANK";
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetGold();
				aLogItem.Gold2 = pUser->GetGold() - nGold;
				//aLogItem.ItemName = "SEED";
				_stprintf( aLogItem.szItemName, "%d", II_GOLD_SEED1 );
				aLogItem.itemNumber = nGold;
				aLogItem.Gold_1 = pUser->m_dwGoldBank[pUser->m_nSlot];
				aLogItem.nSlot1 = nSlot;
				OnLogItem( aLogItem );
				
				pUser->m_dwGoldBank[nSlot] += nGold;
				pUser->AddGold( -nGold, FALSE );
				
				pUser->AddPutGoldBank( nSlot, pUser->GetGold(), pUser->m_dwGoldBank[nSlot] );
			}
		}		
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGetGoldBank( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpbuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );

	DWORD dwGold;
	BYTE nSlot;
	ar >> nSlot >> dwGold;

	int nGold = (int)dwGold; // CHANGE FROM DWORD TO INT		
	if( nGold <= 0 )
		return;

	if( nSlot >= 3 )
		return;

	if( IsValidObj( pUser ) )
	{
		if( !pUser->m_bInstantBank )
		{
			if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_BANKING, pUser->GetWorld(), pUser->GetPos() ) )
				return;
		}
		if( pUser->m_nSlot == nSlot || ( pUser->m_idPlayerBank[nSlot] != 0 && pUser->IsCommBank() ) )
		{
			if( nGold > (int)( pUser->m_dwGoldBank[nSlot] ) )
				nGold = pUser->m_dwGoldBank[nSlot];

			if( CanAdd(pUser->GetGold(), nGold) )
			{
				LogItemInfo aLogItem;
				aLogItem.Action = "G";
				aLogItem.SendName = "BANK";
				aLogItem.RecvName = pUser->GetName();
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetGold();
				aLogItem.Gold2 = pUser->GetGold() + nGold;
				//aLogItem.ItemName = "SEED";
				_stprintf( aLogItem.szItemName, "%d", II_GOLD_SEED1 );
				aLogItem.itemNumber = nGold;
				aLogItem.Gold_1 = pUser->m_dwGoldBank[pUser->m_nSlot];
				aLogItem.nSlot = nSlot;
				OnLogItem( aLogItem );

				pUser->AddGold( nGold, FALSE );
				pUser->m_dwGoldBank[nSlot] -= nGold;
				pUser->AddPutGoldBank( nSlot, pUser->GetGold(), pUser->m_dwGoldBank[nSlot] );		
			}
		}		
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnMoveBankItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif

#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnChangeBankPass( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	char szLastPass[10] ={0,};
	char szNewPass[10] ={0,};
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ar.ReadString( szLastPass, 10 );
		ar.ReadString( szNewPass, 10 );

		if( strlen( szLastPass ) > 4 || strlen( szNewPass ) > 4 )
		{
			WriteError( "%s %d, %s, %s", __FILE__, __LINE__, szLastPass, szNewPass );
			return;
		}

		DWORD dwId, dwItemId;
		ar >> dwId >> dwItemId;

		// ¿©±â¼­ ºñ¹Ð¹øÈ£ È®ÀÎÀÛ¾÷
		if( 0 == strcmp( szLastPass, pUser->m_szBankPass ) )
		{
			// ÆÐ½º¿öµå°¡ ¹Ù²åÀ¸¹Ç·Î DB¿Í Å¬¶óÀÌ¾ðÆ®¿¡ °Ô ¹Ù…—´Ù°í º¸³»ÁÜ
			strcpy( pUser->m_szBankPass, szNewPass );
			g_dpDBClient.SendChangeBankPass( pUser->GetName(), szNewPass, pUser->m_idPlayer );
			pUser->AddChangeBankPass( 1, dwId, dwItemId );
		}
		else
		{
			// ´Ù½Ã ÀÔ·ÂÇÏ¶ó°í ¾Ë·ÁÁÜ
			// ÆÐ½º¿öµå°¡ Æ²·ÈÀ½
			pUser->AddChangeBankPass( 0, dwId, dwItemId );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnConfirmBank( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	char szPass[10] ={0,};
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->m_vtInfo.GetOther() )
			return;
		if( pUser->m_vtInfo.VendorIsVendor() )
			return;
		if( pUser->m_bGuildBank )
			return;
#ifdef __S_SERVER_UNIFY
		if( pUser->m_bAllAction == FALSE )
			return;
#endif // __S_SERVER_UNIFY

		// ¿©±â¼­ ºñ¹Ð¹øÈ£ È®ÀÎÀÛ¾÷
		ar.ReadString( szPass, 10 );

		DWORD dwId, dwItemId;
		ar >> dwId >> dwItemId;

		if( dwId == NULL_ID && !CNpcChecker::GetInstance()->IsCloseNpc( MMI_BANKING, pUser->GetWorld(), pUser->GetPos() ) )
				return;

		if( 0 == strcmp( szPass, pUser->m_szBankPass ) )
		{
			// ºñ¹Ð¹øÈ£¸¦ È®ÀÎ ÇÏ¿´À¸¹Ç·Î ÀºÇàÀ» ¿­¼ö ÀÕ°Ô ÇØÁÜ
			if( dwId != NULL_ID )
			{
				CItemElem* pItemElem = pUser->m_Inventory.GetAtId( dwId );
				if( IsUsableItem( pItemElem ) == FALSE || pItemElem->m_dwItemId != dwItemId )
				{
					return;
				}
				else
				{
					pUser->m_bInstantBank	= TRUE;
					pUser->RemoveItem( (BYTE)( pItemElem->m_dwObjId ), 1 );
				}
			}
			pUser->m_bBank = TRUE;
			pUser->AddconfirmBankPass( 1, dwId, dwItemId );
		}
		else
		{
			// ´Ù½Ã ÀÔ·ÂÇÏ¶ó°í ¾Ë·ÁÁÜ
			// ÆÐ½º¿öµå°¡ Æ²·ÈÀ½
			pUser->AddconfirmBankPass( 0, dwId, dwItemId );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnSfxHit( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int idSfxHit;
	int nMagicPower;
	DWORD dwSkill;
	OBJID idAttacker;
	int	nDmgCnt;	// ÀÏ¹ÝÀûÀ¸·Ð 0, Áö¼Óµ¥¹ÌÁöÀÇ °æ¿ì Ã¹»§ÀÌÈÄ´Â 1ÀÌ»óÀÌ ³Ñ¾î¿Â´Ù. ÀÌ°æ¿ì´Â µ¥¹ÌÁöÀÇ 10%¸¸ ÁØ´Ù.
	float fDmgAngle, fDmgPower;
	PSfxHit pSfxHit		= NULL;
	CMover* pAttacker	= NULL;

	ar >> idSfxHit >> nMagicPower >> dwSkill >> idAttacker >> nDmgCnt >> fDmgAngle >> fDmgPower;		

	// idAttacker°¡ NULL_ID¸é ¾îÅÂÄ¿¸¦ dpidUser·Î ÇÑ´Ù.
	if( idAttacker == NULL_ID )
		pAttacker = g_UserMng.GetUser( dpidCache, dpidUser );	
	else
		pAttacker = prj.GetMover( idAttacker );

	if( IsValidObj( pAttacker ) == FALSE ) 
		return;

	pSfxHit	= pAttacker->m_sfxHitArray.GetSfxHit( idSfxHit );
	if( pSfxHit == NULL ) 
		return;

	CMover* pTarget	= prj.GetMover( pSfxHit->objid );

	/*
	// Ë¬	// 06-10-23
	if( dwSkill == SI_MAG_FIRE_HOTAIR )	
	{
		if( IsValidObj( pTarget ) && pTarget->IsLive() )
		{
			SFXHIT_INFO si	=
				{ pTarget->GetId(), nMagicPower, dwSkill, nDmgCnt, fDmgAngle, fDmgPower, pSfxHit->dwAtkFlags	};
			AttackBySFX( pAttacker, si );
		}
		return;
	}
	*/

	pAttacker->RemoveSFX( pSfxHit->objid, idSfxHit, ( IsInvalidObj( pTarget ) || pTarget->IsDie() ), dwSkill );
	pAttacker->m_sfxHitArray.RemoveSfxHit( idSfxHit, TRUE );	// ¹«Á¶°Ç Á¦°Å
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// Å¬¶ó·ÎºÎÅÍ ¹ÞÀº idSfx¸¦ ¾î·¹ÀÌ¿¡ Ãß°¡½ÃÄÑµÒ
void CDPSrvr::OnSfxID( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID	idTarget;
	int		idSfxHit;
	DWORD	dwType,	dwSkill;
	int		nMaxDmgCnt;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ar >> idTarget >> idSfxHit >> dwType >> dwSkill >> nMaxDmgCnt;
		pUser->m_sfxHitArray.Add( idSfxHit, idTarget, dwType, dwSkill, nMaxDmgCnt );		
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// °ø°ÝÀÌ ºø³ª°¡¼­ ÀúÀý·Î ¾ø¾îÁ³À»¶§ »èÁ¦ ¸í·É.
void CDPSrvr::OnSfxClear( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID	idMover = NULL_ID;
	int	  idSfxHit;

	ar >> idSfxHit;
	ar >> idMover;

	CMover *pMover;

	if( idMover == NULL_ID )
		pMover = g_UserMng.GetUser( dpidCache, dpidUser );
	else
		pMover = prj.GetMover( idMover );

	if( IsValidObj( pMover ) )
	{
		PSfxHit pSfxHit	= pMover->m_sfxHitArray.GetSfxHit( idSfxHit );
		pMover->m_sfxHitArray.RemoveSfxHit( idSfxHit, TRUE );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnMeleeAttack( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwAtkMsg;
	OBJID objid;
	int nParam2, nParam3;
#ifdef __HACK_1023
	FLOAT fVal;
	ar >> dwAtkMsg >> objid >> nParam2 >> nParam3 >> fVal;
#else	// __HACK_1023
	ar >> dwAtkMsg >> objid >> nParam2 >> nParam3;
#endif	// __HACK_1023

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->GetIndex() == 0 )
		{
			WriteError( "PACKETTYPE_MELEE_ATTACK" );
			return;
		}
#ifdef __HACK_1023
		ItemProp* pHandItemProp	= pUser->GetActiveHandItemProp();
		FLOAT f	= pHandItemProp? pHandItemProp->fAttackSpeed: 0.0F;
		if( f != fVal )
		{
			pUser->AddDefinedText( TID_GAME_MODIFY_ATTACK_SPEED );
			return;
		}
#endif	// __HACK_1023

		CMover* pTargetObj	= prj.GetMover( objid );
		if( IsValidObj( pTargetObj ) )
		{
#ifdef __HOT_EDIT			
			if( !pTargetObj->IsNPC() && !pTargetObj->IsPlayer() )
				return;
#endif // __HOT_EDIT
			int nRet = pUser->SendActMsg( (OBJMSG)dwAtkMsg, objid, nParam2, nParam3 );
			
			if( nRet == 0 && pUser->IsFly() == FALSE )
#ifdef __OPT_MEM_0811
				pUser->m_pActMover->m_qMeleeAtkMsg.AddTail( new ACTMSG( dwAtkMsg, objid, nParam2, nParam3 ) );
#else	// __OPT_MEM_0811
				pUser->m_pActMover->m_qMeleeAtkMsg.AddTail( ACTMSG( dwAtkMsg, objid, nParam2, nParam3 ) );
#endif	// __OPT_MEM_0811
			if( nRet != -2 )	// -2´Â ¸í·É ¿ÏÀü ¹«½Ã.
			{
				g_UserMng.AddMeleeAttack( pUser, dwAtkMsg, objid, nParam2, nParam3 );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnMeleeAttack2( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwAtkMsg;
	OBJID objid;
	int nParam2, nParam3;
	ar >> dwAtkMsg >> objid >> nParam2 >> nParam3;
	
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->GetIndex() == 0 )
		{
			WriteError( "PACKETTYPE_MELEE_ATTACK2" );
			return;
		}

		CMover* pTargetObj	= prj.GetMover( objid );
		if( IsValidObj( pTargetObj ) )
		{			

#ifdef __HOT_EDIT			
			if( !pTargetObj->IsNPC() && !pTargetObj->IsPlayer() )
				return;
#endif // __HOT_EDIT

			int nRet = pUser->SendActMsg( (OBJMSG)dwAtkMsg, objid, nParam2, nParam3 );
			if( nRet == 0 )
#ifdef __OPT_MEM_0811
				pUser->m_pActMover->m_qMeleeAtkMsg.AddTail( new ACTMSG( dwAtkMsg, objid, nParam2, nParam3 ) );
#else	// __OPT_MEM_0811
				pUser->m_pActMover->m_qMeleeAtkMsg.AddTail( ACTMSG( dwAtkMsg, objid, nParam2, nParam3 ) );
#endif	// __OPT_MEM_0811
			
			if( nRet != -2 )	// -2´Â ¸í·É ¿ÏÀü ¹«½Ã.
				g_UserMng.AddMeleeAttack2( pUser, dwAtkMsg, objid, nParam2, nParam3 );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnMagicAttack( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwAtkMsg;
	OBJID objid;
	int nParam2, nParam3, nMagicPower, idSfxHit;
	ar >> dwAtkMsg >> objid >> nParam2 >> nParam3 >> nMagicPower >> idSfxHit;

	nParam2 = 0;		//  m_qMagicAtkMsg¿¡¼­ nParam2°¡ 0ÀÌ¸é range attackÀ¸·Î °£ÁÖµÈ´Ù.

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CMover* pTargetObj	= prj.GetMover( objid );

		if( IsValidObj( pTargetObj ) ) 
		{

#ifdef __HOT_EDIT			
			if( !pTargetObj->IsNPC() && !pTargetObj->IsPlayer() )
				return;
#endif // __HOT_EDIT

			int nRet = pUser->DoAttackMagic( pTargetObj, nMagicPower, idSfxHit );
			
			if( nRet == 0 && pUser->IsFly() == FALSE )
#ifdef __OPT_MEM_0811
				pUser->m_pActMover->m_qMagicAtkMsg.AddTail( new MAGICATKMSG( dwAtkMsg, objid, nParam2, nParam3, nMagicPower, idSfxHit ) );
#else	// __OPT_MEM_0811
				pUser->m_pActMover->m_qMagicAtkMsg.AddTail( (OBJMSG)dwAtkMsg, objid, nParam2, nParam3, nMagicPower, idSfxHit );
#endif	// __OPT_MEM_0811
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRangeAttack( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{	
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwAtkMsg;
	OBJID objid;
	DWORD dwItemID;
	int idSfxHit;

	ar >> dwAtkMsg >> objid >> dwItemID >> idSfxHit;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CMover* pTargetObj	= prj.GetMover( objid );

		if( IsValidObj( pTargetObj ) ) 
		{
#ifdef __HOT_EDIT			
			if( !pTargetObj->IsNPC() && !pTargetObj->IsPlayer() )
				return;
#endif // __HOT_EDIT
			if( pUser->DoAttackRange( pTargetObj, dwItemID, idSfxHit ) == 0 )
#ifdef __OPT_MEM_0811
				pUser->m_pActMover->m_qMagicAtkMsg.AddTail( new MAGICATKMSG( dwAtkMsg, objid, 1, dwItemID, 0, idSfxHit ) );
#else	// __OPT_MEM_0811
				pUser->m_pActMover->m_qMagicAtkMsg.AddTail( (OBJMSG)dwAtkMsg, objid, 1, dwItemID, 0, idSfxHit );
#endif	// __OPT_MEM_0811
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnTeleSkill( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
//	OBJID objid;
	D3DXVECTOR3 vPos;
	ar >> vPos;
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		LPSKILL pSkill	= pUser->GetSkill( SI_MAG_MAG_BLINKPOOL );
		if( pSkill == NULL || pSkill->dwLevel == 0 )
			return;
		// ÇöÀç À§Ä¡ - Å¬¶ô¿öÅ© Áö¿ª x, ´ë»ó À§Ä¡ - Å¬¶ô¿öÅ© Áö¿ª o = ºÒ°¡
//		if( prj.IsGuildQuestRegion( pUser->GetPos() ) == FALSE && prj.IsGuildQuestRegion( vPos ) == TRUE )
		D3DXVECTOR3 v	= pUser->GetPos();
		if( prj.IsGuildQuestRegion( v ) == TRUE || prj.IsGuildQuestRegion( vPos ) )		// Çö ÁÂÇ¥, È¤Àº ´ë»ó ÁÂÇ¥°¡ Å¬¶ô¿öÅ© Áö¿ªÀÌ´Ù.
		{
			CWorld* pWorld	= pUser->GetWorld();
			if( !pWorld )
				return;
			if( fabs( pWorld->GetLandHeight( v ) - v.y ) > 1.0F || fabs( pWorld->GetLandHeight( vPos ) - vPos.y ) > 1.0F )
				return;
		}
		pUser->REPLACE( g_uIdofMulti, pUser->GetWorld()->GetID(), vPos, REPLACE_NORMAL, pUser->GetLayer() );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnSetTarget( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID idTarget;
	BYTE bClear;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ar >> idTarget >> bClear;	// idTargetÀº MOVER¶ó°í °¡Á¤ÇÏÀÚ.

		if( bClear == 2 )		// 2 : Å¸°ÙÀâÀº³ðÀ» ±â¾ï.
			pUser->m_idSetTarget = idTarget;
		if( bClear < 2 )		// 0 / 1 : Å¸°ÙÀâÀº³ð¿¡°Ô ³ª¸¦ ±â·Ï / Å¸°ÙÀâÀº³ð¿¡°Ô¼­ ³ª¸¦ Áö¿ò.
		{
			CMover *pTarget = prj.GetMover( idTarget );		// Å¸°ÙÀÇ Æ÷ÀÎÅÍ
			if( IsValidObj( pTarget ) )
			{
#ifdef __HOT_EDIT				
				if( !pTarget->IsNPC() && !pTarget->IsPlayer() )
				{
					pUser->m_idSetTarget = NULL_ID;
					return;
				}
#endif // __HOT_EDIT
				if( bClear )	// Å¸°ÙÀÌ ÇØÁ¦‰ç´Ù.
				{
					if( pTarget->m_idTargeter == pUser->GetId() )	// ÀÚ±â°¡ Àâ¾Ò´ø Å¸°Ù¸¸ ÀÚ±â°¡ Ç®¼öÀÖ´Ù.
					{
						pTarget->m_idTargeter = NULL_ID;
#if __VER >= 10 // __LEGEND
						DWORD	dwTmpTick = GetTickCount();
						int	nTmpSkillID = pUser->m_pActMover->GetCastingSKillID();
						if( pUser->m_pActMover->GetCastingEndTick() > dwTmpTick && ( nTmpSkillID == SI_KNT_HERO_DRAWING || nTmpSkillID == SI_RIG_HERO_RETURN ) )
						{
							pUser->m_pActMover->SetCastingEndTick(0);
							pUser->m_pActMover->ClearState();				// »óÅÂ Å¬¸®¾îÇÏ°í ´Ù½Ã ¸ÂÃã.
						}
#endif  //#if __VER >= 10 // __LEGEND
					}
				}
				else
				{
					if( pTarget->m_idTargeter == NULL_ID )			// Å¸°ÙÀâÀº »ç¶÷ÀÌ ¾øÀ»¶§¸¸ Å¸°ÔÅÍ¸¦ ¹ÚÀ» ¼ö ÀÖ´Ù. 0819
						pTarget->m_idTargeter = pUser->GetId();		// pUser°¡ Å¸°ÙÀ» Àâ¾Ò´Ù.
				}
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnSnapshot( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE c;
	WORD	wHdr;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ar >> c;
		while( c-- )
		{
			ar >> wHdr;
			switch( wHdr )
			{
				case SNAPSHOTTYPE_DESTPOS:	OnPlayerDestPos( ar, pUser );	break;
				default:
					{
						// handler not found
						ASSERT( 0 );
						break;
					}
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnPlayerDestPos( CAr & ar, CUser* pUser )
{
#ifdef __SYSSECURITY
try{
#endif
	D3DXVECTOR3 vPos;
	BYTE fForward;
	ar >> vPos >> fForward;

	D3DXVECTOR3 vDistance	= pUser->GetPos() - vPos;
	if( D3DXVec3LengthSq( &vDistance ) > 1000000.0F )
	{
//		Error( "SNAPSHOTTYPE_DESTPOS" );
		return;
	}

#ifdef __IAOBJ0622
	CShip* pIAObj	= NULL;
	OBJID objidIAObj;
	ar >> objidIAObj;

	if( objidIAObj != NULL_ID )
	{
		pIAObj	= (CShip*)prj.GetCtrl( objidIAObj );
		if( IsValidObj( pIAObj ) == FALSE )
		{
			Error( "CShip object not found" );
			return;
		}
	}
#endif	// __IAOBJ0622

	bool bForward = (fForward != 0);

#ifdef __PARTY_AFK
	pUser->m_dwPartyLastWalkTick = GetTickCount();
	if( pUser->PartyLeaderIsAfk())
	{
		pUser->m_bPartyLeaderAfk = FALSE;
		g_UserMng.UpdatePartyAfkState(pUser);
	}
#endif //__PARTY_AFK

	pUser->m_pActMover->DefaultSet();
	pUser->BehaviorActionForceSet();	// ¸í·ÉÀÌ Çàµ¿ ¸í·ÉÀÌ¸é °­Á¦ µ¿±âÇÏ°í, ¹«ºù ¸í·ÉÀÌ¸é ¹«½ÃÇÑ´Ù.

#ifdef __IAOBJ0622
	if( pIAObj )
		pUser->SetDestPos( pIAObj, vPos );
	else
		pUser->SetDestPos( vPos, bForward );
#else	// __IAOBJ0622
	pUser->SetDestPos( vPos, bForward );
#endif	// __IAOBJ0622

#ifdef __IAOBJ0622
	g_UserMng.AddSetDestPos( pUser, vPos, bForward, objidIAObj );
#else	// __IAOBJ0622
	g_UserMng.AddSetDestPos( pUser, vPos, bForward );
#endif	// __IAOBJ0622
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
/*
void CDPSrvr::OnPlayerDestAngle( CAr & ar, CUser* pUser )
{
	float fDestAngle;
	BYTE fLeft;
	ar >> fDestAngle >> fLeft;

	pUser->SetDestAngle( fDestAngle, (bool)(fLeft != 0) );
	g_UserMng.AddSetDestAngle( pUser, fDestAngle, fLeft );
}
*/
void CDPSrvr::OnModifyMode( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		DWORD dwMode;
		BYTE f;
		u_long idFrom;

		ar >> dwMode >> f >> idFrom;

#ifdef __HACK_0516
		DPID dpid;
		ar >> dpid;
		if( pUser->m_Snapshot.dpidUser != dpid )
		{
			Error( "[%s] try to hack : PACKETTYPE_MODIFYMODE", pUser->GetName() );
			return;
		}
		
		if( !pUser->IsAuthHigher(AUTH_GAMEMASTER) )
        {
            Error( "[%s] try to hack with dpid : PACKETTYPE_MODIFYMODE", pUser->GetName() );
            return;
        }
#endif	// __HACK_0516
#ifdef __SECURITY_FIXES
		if( !pUser->IsAuthHigher(AUTH_GAMEMASTER) )
		{
			return;
		}
#endif // __SECURITY_FIXES
		if( f )
			pUser->m_dwMode		|= dwMode;
		else
			pUser->m_dwMode		&= ~dwMode;

		g_UserMng.AddModifyMode( pUser );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// ¿î¿µÀÚÀÇ ¼ÒÈ¯ ¸í·É¾î 
void CDPSrvr::OnSummonPlayer( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
#ifdef __SECURITY_FIXES
	return;
#else // __SECURITY_FIXES
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		u_long idOperator;
		DWORD dwWorldID;
		D3DXVECTOR3 vPos;
		u_long uIdofMulti;

		ar >> idOperator;
		ar >> dwWorldID;
		ar >> vPos;
		ar >> uIdofMulti;

#ifdef __HACK_0516
		DPID dpid;
		ar >> dpid;
		if( pUser->m_Snapshot.dpidUser != dpid )
		{
			Error( "[%s] try to hack : PACKETTYPE_SUMMONPLAYER", pUser->GetName() );
			return;
		}
#endif	// __HACK_0516
		if( !pUser->IsAuthHigher(AUTH_GAMEMASTER) )
		{
#ifdef __ANTIHACK_EXTENDED
			pUser->AddText( "[RGuard] Hack detected." );
			CString strPacket;
			strPacket.Format( "[RGuard] User: %s -> Type: OnSummonPlayer", pUser->GetName());
			RGuardLog( strPacket, "..\\RGuard\\Logs\\_blocked.txt" );
#endif
			return;
		}
#ifdef __LAYER_1015
		int nLayer;
		ar >> nLayer;
#endif	// __LAYER_1015
		if( !pUser->GetWorld() )
		{
			WriteError( "PACKETTYPE_SUMMONPLAYER//1" );
			return;
		}

		pUser->REPLACE( uIdofMulti, dwWorldID, vPos, REPLACE_FORCE, nLayer );
	}
#endif // __SECURITY_FIXES
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnTeleportPlayer( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
#ifdef __SECURITY_FIXES
	return;
#else // __SECURITY_FIXES
	u_long idOperator;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	
	CWorld* pWorld;
	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) )
	{
		ar >> idOperator;
#ifdef __HACK_0516
		DPID dpid;
		ar >> dpid;
		if( pUser->m_Snapshot.dpidUser != dpid )
		{
			Error( "[%s] try to hack : PACKETTYPE_TELEPORTPLAYER", pUser->GetName() );
			return;
		}
		if( !pUser->IsAuthHigher(AUTH_GAMEMASTER) )
        {
            Error( "[%s] try to hack with dpid : PACKETTYPE_MODIFYMODE", pUser->GetName() );
            return;
        }
#endif	// __HACK_0516
#ifdef __SECURITY_FIXES
		if( !pUser->IsAuthHigher(AUTH_GAMEMASTER) )
		{
#ifdef __ANTIHACK_EXTENDED
			pUser->AddText( "[RGuard] Hack detected." );
			CString strPacket;
			strPacket.Format( "[RGuard] User: %s -> Type: OnSummonPlayer", pUser->GetName());
			RGuardLog( strPacket, "..\\RGuard\\Logs\\_blocked.txt" );
#endif		
			return;
		}
#endif // __SECURITY_FIXES
#ifdef __LAYER_1015
		g_DPCoreClient.SendSummonPlayer( pUser->m_idPlayer, pWorld->GetID(), pUser->GetPos(), idOperator, pUser->GetLayer() );
#else	// __LAYER_1015
		g_DPCoreClient.SendSummonPlayer( pUser->m_idPlayer, pWorld->GetID(), pUser->GetPos(), idOperator );
#endif	// __LAYER_1015
	}
#endif // __SECURITY_FIXES
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
/***********************************CHANGE FACE CHECK AGAIN*****************************************/
void CDPSrvr::OnChangeFace( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long objId;
	DWORD dwFaceNum;
	//int cost; // cost is const, client shouldnt decide cost

#ifdef __NEWYEARDAY_EVENT_COUPON
	BOOL bUseCoupon;
	ar >> objId >> dwFaceNum /*>> cost*/ >> bUseCoupon;
#else //__NEWYEARDAY_EVENT_COUPON
	ar >> objId >> dwFaceNum /*>> cost*/;
#endif //__NEWYEARDAY_EVENT_COUPON
#ifdef __SECURITY_FIXES
	if( dwFaceNum >= MAX_HEAD ) // no gold remove when face invalid
		return;
#endif
	
	//cost = CHANGE_FACE_COST;
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{	
#ifdef __NEWYEARDAY_EVENT_COUPON
		if(!bUseCoupon)
		{
			if( pUser->GetGold() < CHANGE_FACE_COST )
			{
				pUser->AddDefinedText( TID_GAME_LACKMONEY, "" );
				return;
			}
			pUser->AddGold( -( CHANGE_FACE_COST ) );
		}
		else
		{
			CItemElem* pItemElem = NULL;
			pItemElem = pUser->m_Inventory.GetAtItemId( II_SYS_SYS_SCR_FACEOFFFREE );
			if( IsUsableItem( pItemElem ) == FALSE )
			{
				pUser->AddDefinedText( TID_GAME_WARNNING_COUPON, "" );
				return;
			}
			pUser->UpdateItem( (BYTE)( pItemElem->m_dwObjId ), UI_NUM, pItemElem->m_nItemNum - 1 );
		}
		pUser->SetHead(dwFaceNum);
#else //__NEWYEARDAY_EVENT_COUPON
		if( pUser->GetGold() < CHANGE_FACE_COST )
		{
			pUser->AddDefinedText( TID_GAME_LACKMONEY, "" );
			return;
		}
		pUser->SetHead(dwFaceNum);
		pUser->AddGold( -( CHANGE_FACE_COST ) );
#endif //__NEWYEARDAY_EVENT_COUPON
		g_UserMng.AddChangeFace( objId, dwFaceNum );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
/*****************************************FACE CHANGE CHECK AGAIN END*************************************/
void CDPSrvr::OnExpUp( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{	
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		if( (DWORD)AUTH_GAMEMASTER <= pUser->m_dwAuthorization )
		{
			EXPINTEGER nExp;
			ar >> nExp;

			if( pUser->AddExperience( nExp, TRUE, TRUE, TRUE ) )
				pUser->LevelUpSetting();
			else
				pUser->ExpUpSetting();

			pUser->AddSetExperience( pUser->GetExp1(), (WORD)pUser->m_nLevel, pUser->m_nSkillPoint, pUser->m_nSkillLevel );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void	CDPSrvr::OnChangeJob( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
// Ë¬: hacked
/*
	int nJob;
	BOOL bGamma = TRUE;
	ar >> nJob;
	ar >> bGamma;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( TRUE == IsValidObj( ( CObj* )pUser ) )
	{
		if( bGamma )
		{			
			if( pUser->IsBaseJob() )	// 1Â÷ ÀüÁ÷
			{
				if( pUser->GetLevel() != MAX_JOB_LEVEL )
				{
					pUser->AddDefinedText( TID_GAME_CHGJOBLEVEL15 ); // "·¹º§ 15°¡ µÇ¾ß ÀüÁ÷ÇÒ¼ö ÀÖ½À´Ï´Ù"
					return;
				}			
				
				if( pUser->AddChangeJob( nJob ) )
				{
					( (CUser*)pUser )->AddSetChangeJob( nJob );
					g_UserMng.AddNearSetChangeJob( (CMover*)pUser, nJob, &pUser->m_aJobSkill[MAX_JOB_SKILL] );
					g_dpDBClient.SendLogLevelUp( (CUser*)pUser, 4 );
#if __VER >= 11 // __SYS_PLAYER_DATA
					g_dpDBClient.SendUpdatePlayerData( pUser );
#else	// __SYS_PLAYER_DATA
					g_DPCoreClient.SendPartyMemberJob( (CUser*)pUser );
					g_DPCoreClient.SendFriendChangeJob( (CUser*)pUser );
					if( pUser->m_idGuild != 0 )
						g_DPCoreClient.SendGuildChangeJobLevel( (CUser*)pUser );
#endif	// __SYS_PLAYER_DATA

					return;
				}
				
			}
			else
			if( pUser->IsExpert() )
			{
				if( pUser->GetLevel() < MAX_JOB_LEVEL + MAX_EXP_LEVEL )
				{
					pUser->AddDefinedText( TID_LIMIT_CHANGEJOBLEVEL, "" );	// 60·¹º§ÀÌ µÇ¾ß ÀüÁ÷À» ÇÒ¼ö ÀÖ½À´Ï´Ù
					return;
				}
				
				if( pUser->AddChangeJob( nJob ) )
				{
					( (CUser*)pUser )->AddSetChangeJob( nJob );
					g_UserMng.AddNearSetChangeJob( (CMover*)pUser, nJob, &pUser->m_aJobSkill[MAX_JOB_SKILL] );
					g_dpDBClient.SendLogLevelUp( (CUser*)pUser, 4 );
#if __VER >= 11 // __SYS_PLAYER_DATA
					g_dpDBClient.SendUpdatePlayerData( pUser );
#else	// __SYS_PLAYER_DATA
					g_DPCoreClient.SendPartyMemberJob( (CUser*)pUser );
					g_DPCoreClient.SendFriendChangeJob( (CUser*)pUser );
					if( pUser->m_idGuild != 0 )
						g_DPCoreClient.SendGuildChangeJobLevel( (CUser*)pUser );
#endif	// __SYS_PLAYER_DATA
					return;
				}
			}
		}
		else
		{
			CItemElem* pItemElem = pUser->m_Inventory.GetAtItemId( II_SYS_SYS_SCR_CHACLA );
			if( IsUsableItem( pItemElem ) == FALSE || pUser->IsBaseJob() || pUser->GetJob() == nJob ) 
			{	// ÀÎº¥Åä¸®¿¡ ¾ÆÀÌÅÛÀÌ ¾ø°Å³ª ¹æ¶ûÀÚ°Å³ª °°Àº Á÷¾÷À» ¹Ù±¸·Á¸é ¸®ÅÏ
				return;
			}

			if( pUser->IsExpert() )
			{
				if( JOB_VAGRANT == nJob || MAX_EXPERT <= nJob)	// Expert °è¿­ÀÌ ¾Æ´Ï¸é ¸®ÅÏ
					return;
			}
			else
			{
				if( nJob < MAX_EXPERT || MAX_PROFESSIONAL <= nJob )	// Pro °è¿­ÀÌ ¾Æ´Ï¸é ¸®ÅÏ
					return;
			}

			for( DWORD dwParts = 0; dwParts < MAX_HUMAN_PARTS; dwParts++ )
			{
				if( dwParts == PARTS_HEAD || dwParts == PARTS_HAIR || dwParts == PARTS_RIDE )
					continue;
				CItemElem* pArmor	= pUser->m_Inventory.GetEquip( dwParts );
				if( pArmor )
					return;
			}

			pUser->InitLevel( nJob, pUser->GetLevel(), FALSE );
			ItemProp* pItemProp = pItemElem->GetProp();
			if( pItemProp && pItemProp->dwSfxObj3 != -1 )
				g_UserMng.AddCreateSfxObj((CMover *)pUser, pItemElem->GetProp()->dwSfxObj3, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);
			pUser->AddDefinedText( TID_GAME_CHANGECLASS, "%s", prj.m_aJob[pUser->GetJob()].szName );
			
			// »ó¿ëÈ­ ¾ÆÀÌÅÛ »ç¿ë ·Î±× »ðÀÔ
			g_dpDBClient.SendLogSMItemUse( "1", pUser, pItemElem, pItemProp );
			pUser->RemoveItem( (BYTE)pItemElem->m_dwObjId, 1 );
		}
	}
*/
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void	CDPSrvr::OnLogItem( LogItemInfo & info, CItemElem* pItemElem, int nItemCount )
{
#ifdef __SYSSECURITY
try{
#endif
	if( pItemElem != NULL )
	{
		info.ItemNo = pItemElem->GetSerialNumber();
		//info.ItemName = pItemElem->GetProp()->szName;
		_stprintf( info.szItemName, "%d", pItemElem->GetProp()->dwID );
		info.itemNumber = nItemCount;
		info.nItemResist = pItemElem->m_bItemResist;
		info.nResistAbilityOption = pItemElem->m_nResistAbilityOption;
		info.nAbilityOption = pItemElem->GetAbilityOption();
		info.Negudo = pItemElem->m_nHitPoint;
		info.MaxNegudo	= pItemElem->m_nRepair;
		info.m_bCharged = pItemElem->m_bCharged;
		info.m_dwKeepTime = pItemElem->m_dwKeepTime;
#if __VER >= 12 // __EXT_PIERCING
		info.nPiercedSize = pItemElem->GetPiercingSize();
		for( int i=0; i<pItemElem->GetPiercingSize(); i++ )
			info.adwItemId[i] = pItemElem->GetPiercingItem( i );
		info.nUMPiercedSize = pItemElem->GetUltimatePiercingSize();
		for( i=0; i<pItemElem->GetUltimatePiercingSize(); i++ )
			info.adwUMItemId[i] = pItemElem->GetUltimatePiercingItem( i );
#else // __EXT_PIERCING
		info.nPiercedSize = pItemElem->GetPiercingSize();
		info.adwItemId0 = pItemElem->GetPiercingItem( 0 );
		info.adwItemId1 = pItemElem->GetPiercingItem( 1 );
		info.adwItemId2 = pItemElem->GetPiercingItem( 2 );
		info.adwItemId3 = pItemElem->GetPiercingItem( 3 );
#if __VER >= 9 // __ULTIMATE
		info.adwItemId4 = pItemElem->GetPiercingItem( 4 );
#endif // __ULTIMATE
#endif // __EXT_PIERCING
#if __VER >= 11 // __SYS_IDENTIFY
		info.m_iRandomOptItemId = pItemElem->GetRandomOptItemId();
#else	// __SYS_IDENTIFY
		info.m_nRandomOptItemId = pItemElem->GetRandomOptItemId();
#endif	// __SYS_IDENTIFY
#if __VER >= 9 // __PET_0410
		if( pItemElem->m_pPet )
		{
			CPet* pPet = pItemElem->m_pPet;

			info.nPetKind = pPet->GetKind();
			info.nPetLevel = pPet->GetLevel();
			info.dwPetExp = pPet->GetExp();
			info.wPetEnergy = pPet->GetEnergy();
			info.wPetLife = pPet->GetLife();
			info.nPetAL_D = pPet->GetAvailLevel( PL_D );
			info.nPetAL_C = pPet->GetAvailLevel( PL_C );
			info.nPetAL_B = pPet->GetAvailLevel( PL_B );
			info.nPetAL_A = pPet->GetAvailLevel( PL_A );
			info.nPetAL_S = pPet->GetAvailLevel( PL_S );
		}
		// mirchang_100514 TransformVisPet_Log
#if __VER >= 15 // __PETVIS
		else if( pItemElem->IsTransformVisPet() == TRUE )
		{
			info.nPetKind = (BYTE)100;
		}
#endif // __PETVIS
		// mirchang_100514 TransformVisPet_Log
#endif // __PET_0410
	}

	BEFORESENDDUAL( ar, PACKETTYPE_LOG_ALLITEM, DPID_UNKNOWN, DPID_UNKNOWN );
	ar.WriteString( info.Action );
	ar.WriteString( info.SendName );
	ar.WriteString( info.RecvName );
	ar << info.WorldId;
	ar << info.Gold;
	ar << info.Gold2;
	ar << info.ItemNo; // ¾ÆÀÌÅÛ °íÀ¯¹øÈ£
	ar << info.Negudo; // ³»±¸µµ 
	ar << info.MaxNegudo; // ³»±¸µµ 
	if( _tcslen( info.szItemName ) == 0 )
	{
		_stprintf( info.szItemName, "%d", -1 );
	}
	ar.WriteString( info.szItemName );
	ar << info.itemNumber;
	ar << info.nAbilityOption;
	ar << info.Gold_1;
	ar << info.nSlot;
	ar << info.nSlot1;
	ar << info.nItemResist;
	ar << info.nResistAbilityOption;
	ar << info.m_bCharged;
	ar << info.m_dwKeepTime;
#if __VER >= 12 // __EXT_PIERCING
	ar << info.nPiercedSize;
	for( int i=0; i<info.nPiercedSize; i++ )
		ar << info.adwItemId[i];
	ar << info.nUMPiercedSize;
	for( i=0; i<info.nUMPiercedSize; i++ )
		ar << info.adwUMItemId[i];
#else // __EXT_PIERCING
	ar << info.nPiercedSize;
	ar << info.adwItemId0;
	ar << info.adwItemId1;
	ar << info.adwItemId2;
	ar << info.adwItemId3;
#if __VER >= 9 // __ULTIMATE
	ar << info.adwItemId4;
#endif // __ULTIMATE
#endif // __EXT_PIERCING
#if __VER >= 11 // __SYS_IDENTIFY
	ar << info.m_iRandomOptItemId;
#else	// __SYS_IDENTIFY
	ar << info.m_nRandomOptItemId;
#endif	// __SYS_IDENTIFY
#if __VER >= 9 // __PET_0410
	ar << info.nPetKind;
	ar << info.nPetLevel;
	ar << info.dwPetExp;
	ar << info.wPetEnergy;
	ar << info.wPetLife;
	ar << info.nPetAL_D;
	ar << info.nPetAL_C;
	ar << info.nPetAL_B;
	ar << info.nPetAL_A;
	ar << info.nPetAL_S;
#endif // __PET_0410
	
	SEND( ar, &g_dpDBClient, DPID_SERVERPLAYER );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnMotion( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->GetIndex() == 0 )
		{
			WriteError( "PACKETTYPE_MOTION" );
			return;
		}

		DWORD dwMsg;
		ar >> dwMsg;

		if( pUser->SendActMsg( (OBJMSG)dwMsg ) == 1 )
		{
//#ifdef __JEFF_VER_8
//			if( dwMsg != OBJMSG_STANDUP )
//#endif	// __JEFF_VER_8
			{
				pUser->ClearDest();
				pUser->ClearDestAngle();
				memset( &pUser->m_CorrAction, 0, sizeof(CORR_ACTION) );
			}
			g_UserMng.AddMotion( pUser, dwMsg );
		}
		else
			pUser->AddMotionError();
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRepairItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		BYTE c, nId;
		ar >> c;

		if( c == 0 || c > MAX_REPAIRINGITEM )
			return;

		CItemElem* apItemRepair[MAX_REPAIRINGITEM];
		int		anRepair[MAX_REPAIRINGITEM];
		memset( anRepair, 0, sizeof(int) * MAX_REPAIRINGITEM );

		CItemElem* pItemElem;
		int nCost	= 0;
		for( int i = 0; i < c; i++ )
		{
			apItemRepair[i]		= NULL;
			ar >> nId;
			pItemElem	= pUser->m_Inventory.GetAtId( nId );
			if( pItemElem )
			{
				ItemProp* pItemProp	= pItemElem->GetProp();
				if( pItemProp && pItemProp->dwItemKind2 >= IK2_WEAPON_HAND && pItemProp->dwItemKind2 <= IK2_ARMORETC && 
					pItemElem->m_nHitPoint < (int)( pItemProp->dwEndurance ) && pItemElem->m_nRepair < pItemProp->nMaxRepair )
				{
					int nRepair	= 100 - ( ( pItemElem->m_nHitPoint * 100 ) / pItemProp->dwEndurance );
					if( nRepair == 0 )
						continue;
					nCost	+= nRepair * ( pItemProp->dwCost / 1000 + 1 );
					apItemRepair[i]		= pItemElem;
					anRepair[i]		= nRepair;
				}
			}
		}

		if( pUser->GetGold() < nCost )
			return;

		for( i = 0; i < c; i++ )
		{
			if( apItemRepair[i] )
			{
				pUser->UpdateItem( (BYTE)apItemRepair[i]->m_dwObjId, UI_HP, apItemRepair[i]->GetProp()->dwEndurance );
				pUser->UpdateItem( (BYTE)apItemRepair[i]->m_dwObjId, UI_RN, apItemRepair[i]->m_nRepairNumber + anRepair[i] );
			}
		}
#if __VER < 11 // __REMOVE_ENDURANCE
		pUser->AddGold( -nCost );
#endif // __REMOVE_ENDURANCE
		pUser->AddDefinedText( TID_GAME_REPAIRITEM );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnSetHair( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nHair, nR, nG, nB;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NEWYEARDAY_EVENT_COUPON
		BOOL bUseCoupon;
		ar >> nHair >> nR >> nG >> nB >> bUseCoupon;
#else //__NEWYEARDAY_EVENT_COUPON
		ar >> nHair >> nR >> nG >> nB;// >> nCost;
#endif //__NEWYEARDAY_EVENT_COUPON

		int nCost;
	
		nCost	= CMover::GetHairCost( (CMover*)pUser, nR, nG, nB, nHair );

#ifdef __NEWYEARDAY_EVENT_COUPON
		if( pUser->GetGold() < nCost  && !bUseCoupon)
#else //__NEWYEARDAY_EVENT_COUPON
		if( pUser->GetGold() < nCost )
#endif //__NEWYEARDAY_EVENT_COUPON
		{
			pUser->AddDefinedText( TID_GAME_LACKMONEY, "" );
			return;
		}

		pUser->SetHair( nHair );
		float r, g, b;
		r	= (float)nR / 255.0f;
		g	= (float)nG / 255.0f;
		b	= (float)nB / 255.0f;

#ifdef __NEWYEARDAY_EVENT_COUPON
		if(!bUseCoupon)
			pUser->AddGold( -( nCost ) );
		else
		{
			CItemElem* pItemElem = NULL;
			pItemElem = pUser->m_Inventory.GetAtItemId( II_SYS_SYS_SCR_HAIRCHANGE );
			if( IsUsableItem( pItemElem ) == FALSE )
			{
				pUser->AddDefinedText( TID_GAME_WARNNING_COUPON, "" );
				return;
			}
			pUser->UpdateItem( (BYTE)( pItemElem->m_dwObjId ), UI_NUM, pItemElem->m_nItemNum - 1 );
		}
#else //__NEWYEARDAY_EVENT_COUPON
		pUser->AddGold( -( nCost ) );
#endif //__NEWYEARDAY_EVENT_COUPON

		pUser->SetHairColor( r, g, b );
		g_UserMng.AddSetHair( pUser, nHair, nR, nG, nB );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnBlock( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nGu;
	
	/*CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );

	if(!IsValidObj( pUser ) )
		return;*/

	u_long uidPlayerTo, uidPlayerFrom;
	char szNameTo[MAX_NAME] = {0,};
	char szNameFrom[MAX_NAME] = {0,};
	ar >> nGu;
	ar.ReadString( szNameTo, MAX_NAME );
	ar.ReadString( szNameFrom, MAX_NAME );

#if __VER >= 11 // __SYS_PLAYER_DATA
	uidPlayerTo	 = CPlayerDataCenter::GetInstance()->GetPlayerId( szNameTo );
	uidPlayerFrom	= CPlayerDataCenter::GetInstance()->GetPlayerId( szNameFrom );
#else	// __SYS_PLAYER_DATA
	uidPlayerTo = prj.GetPlayerID( szNameTo );
	uidPlayerFrom = prj.GetPlayerID( szNameFrom );
#endif	// __SYS_PLAYER_DATA

	if( uidPlayerTo > 0 && uidPlayerFrom > 0 )
		g_DPCoreClient.SendBlock( nGu, uidPlayerTo, szNameTo, uidPlayerFrom );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#if __VER >= 12 // __J12_0
DWORD WhatEleCard( DWORD dwItemType )
{	// ¼Ó¼º Á¦·Ã ¿ë Ä«µåÀÇ Á¾·ù°¡ 
#ifdef __SYSSECURITY
try{
#endif
	// ¼Ó¼º ´ç ÇÏ³ª·Î ÅëÇÕµÊ
	switch( dwItemType )
	{
		case SAI79::FIRE:
			return II_GEN_MAT_ELE_FLAME;
		case SAI79::WATER:
			return II_GEN_MAT_ELE_RIVER;
		case SAI79::ELECTRICITY:
			return II_GEN_MAT_ELE_GENERATOR;
		case SAI79::EARTH:
			return II_GEN_MAT_ELE_DESERT;
		case SAI79::WIND:
			return II_GEN_MAT_ELE_CYCLON;
		default:
			return 0;
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#else	// __J12_0
DWORD WhatEleCard( DWORD dwLV, DWORD dwItemType )
{
#ifdef __SYSSECURITY
try{
#endif
	switch( dwItemType )
	{
		case SAI79::FIRE:
			return ( dwLV <= 4 ) ? II_GEN_MAT_ELE_TOUCH: II_GEN_MAT_ELE_FLAME;
		case SAI79::WATER:
			return ( dwLV <= 4 ) ? II_GEN_MAT_ELE_LAKE: II_GEN_MAT_ELE_RIVER;
		case SAI79::ELECTRICITY:
			return ( dwLV <= 4 ) ? II_GEN_MAT_ELE_VOLTAGE: II_GEN_MAT_ELE_GENERATOR;
		case SAI79::EARTH:
			return ( dwLV <= 4 ) ? II_GEN_MAT_ELE_STONE: II_GEN_MAT_ELE_DESERT;
		case SAI79::WIND:
			return ( dwLV <= 4 ) ? II_GEN_MAT_ELE_GALE: II_GEN_MAT_ELE_CYCLON;
		default:
			return 0;
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __J12_0

void CDPSrvr::OnPiercingSize( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwId1, dwId2, dwId3;
	
	ar >> dwId1;
	ar >> dwId2;
	ar >> dwId3;
	
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
#if __VER >= 12 // __EXT_PIERCING
	if( IsValidObj( pUser ) )
		CItemUpgrade::GetInstance()->OnPiercingSize( pUser, dwId1, dwId2, dwId3 );
#else // __EXT_PIERCING
	if( IsValidObj( pUser ) )
	{
		CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwId1 );
		CItemElem* pItemElem1	= pUser->m_Inventory.GetAtId( dwId2 );
		CItemElem* pItemElem2	= pUser->m_Inventory.GetAtId( dwId3 );

		if( IsUsableItem( pItemElem0 ) == FALSE || IsUsableItem( pItemElem1 ) == FALSE )
			return;

		// Ë¬
		if( pUser->m_vtInfo.GetOther() )	// °Å·¡ÁßÀÎ ´ë»óÀÌ ÀÖÀ¸¸é?
			return;
		if( pUser->m_vtInfo.VendorIsVendor() )		// ³»°¡ ÆÈ°í ÀÖÀ¸¸é?
			return;

		int nError = 1;
		if( IsPiercingSize( pUser, pItemElem0, pItemElem1, pItemElem2, nError ) == FALSE )
		{
			if( nError != 1 )
				pUser->AddDefinedText( nError );
			return;
		}

		LogItemInfo aLogItem;
		aLogItem.SendName = pUser->GetName();
		aLogItem.RecvName = "PIERCING";
		aLogItem.WorldId = pUser->GetWorld()->GetID();
		
		int nCost = pItemElem0->GetProp()->dwItemRare * ( 200  + ( pItemElem0->GetPiercingSize()+1) * 200 );

		if( 0 < nCost )
		{
			if( pUser->GetGold() < nCost )
			{
				pUser->AddDefinedText( TID_GAME_LACKMONEY , "" );
				return;
			}
				
			pUser->AddGold( -( nCost ) );

			aLogItem.Gold = pUser->GetGold() + nCost;
			aLogItem.Gold2 = pUser->GetGold();
			aLogItem.Action = "!";
			//aLogItem.ItemName = "SEED";
			_stprintf( aLogItem.szItemName, "%d", II_GOLD_SEED1 );
			aLogItem.itemNumber = nCost;
			OnLogItem( aLogItem );
		}
		else
		{
			return;
		}
		aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();


		int nPersent = 0;
		int n8DicePersent[4] = { 80, 50, 20, 5 };
#if __VER >= 8 //__Y_NEW_ENCHANT
		if( pItemElem1->GetProp()->dwID == II_GEN_MAT_MOONSTONE
			|| pItemElem1->GetProp()->dwID == II_GEN_MAT_MOONSTONE_1 )
			nPersent = n8DicePersent[pItemElem0->GetPiercingSize()];
#else //__Y_NEW_ENCHANT
		int n10DicePersent[4] = { 85, 55, 25, 10 };
		if( pItemElem1->GetProp()->dwID == II_GEN_MAT_DIE_EIGHT )
			nPersent = n8DicePersent[pItemElem0->GetPiercingSize()];
		else if( pItemElem1->GetProp()->dwID == II_GEN_MAT_DIE_TEN )
			nPersent = n10DicePersent[pItemElem0->GetPiercingSize()];
#endif //__Y_NEW_ENCHANT

		if( xRandom( 100 ) > nPersent )
		{	// ½ÇÆÐ
			aLogItem.Action = "!";
			OnLogItem( aLogItem, pItemElem0, pItemElem0->m_nItemNum );
			pUser->AddPlaySound( SND_INF_UPGRADEFAIL );
			g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_FAIL, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);
			pUser->AddDefinedText( TID_MMI_PIERCINGFAIL , "" );

			if( pItemElem2 == NULL )								// »ó¿ëÈ­ ¾ÆÀÌÅÛÀ» »ç¿ëÇÏÁö ¾Ê¾Ò´Ù¸é 
				pUser->RemoveItem( dwId1, (short)1 );	// ÇÇ¾î½Ì ´ë»ó ¾ÆÀÌÅÛÀº »èÁ¦µÈ´Ù.
		}
		else
		{	// ¼º°ø			
			pUser->AddPlaySound( SND_INF_UPGRADESUCCESS );			
			g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_SUCCESS, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);			
			pUser->UpdateItem( (BYTE)pItemElem0->m_dwObjId, UI_PIERCING_SIZE, pItemElem0->GetPiercingSize() + 1 );
			pUser->AddDefinedText( TID_MMI_PIERCINGSUCCESS , "" );

			aLogItem.Action = "#";
			OnLogItem( aLogItem, pItemElem0, pItemElem0->m_nItemNum );
		}
		aLogItem.Action = "!";
		OnLogItem( aLogItem, pItemElem1, pItemElem1->m_nItemNum );
		
		// ´ÙÀÌ½º¿Í À¯·á¾ÆÀÌÅÛ »èÁ¦ÇÑ´Ù.
		pUser->RemoveItem( dwId2, (short)1 );
		
		if( dwId3 != NULL_ID )
		{
			aLogItem.Action = "!";
			if( IsUsableItem( pItemElem2 ) )
			{
				OnLogItem( aLogItem, pItemElem2, pItemElem2->m_nItemNum );
				g_dpDBClient.SendLogSMItemUse( "2", pUser, pItemElem2, pItemElem2->GetProp() );
				pUser->RemoveItem( dwId3, (short)1 );
			}
			else
			{
				OnLogItem( aLogItem, NULL, 0 );
			}
		}
	}
#endif // __EXT_PIERCING
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnItemTransy( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objidTarget, objidTransy;
	ar >> objidTarget;
	ar >> objidTransy;
#ifdef __SYS_ITEMTRANSY
	DWORD dwChangeId;
	BOOL bCash;
	ar >> dwChangeId;
	ar >> bCash;
#endif // __SYS_ITEMTRANSY
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __SYS_ITEMTRANSY
		CItemUpgrade::GetInstance()->OnItemTransy( pUser, objidTarget, objidTransy, dwChangeId, bCash );
#else // __SYS_ITEMTRANSY
		CItemElem* pItemElemTarget = pUser->m_Inventory.GetAtId( objidTarget );
		CItemElem* pItemElemTransy = pUser->m_Inventory.GetAtId( objidTransy );

		// »ç¿ëÁßÀÎ ¾ÆÀÌÅÛÀÎÁö °Ë»ç
		if( IsUsableItem( pItemElemTarget ) == FALSE || IsUsableItem( pItemElemTransy ) == FALSE )
			return;

		// ÀåÂøµÇ¾î ÀÖ´Â ¾ÆÀÌÅÛÀÌ¸é ¸®ÅÏ( ¿À¶óÀÌ~~~ ¤»¤» )
		if( pUser->m_Inventory.IsEquip( objidTarget ) || pUser->m_Inventory.IsEquip( objidTransy ) )
		{
			pUser->AddDefinedText( TID_GAME_EQUIPPUT , "" );
			return;
		}
		
		// Àç·á°¡ Æ®·£Áö(ITM)ÀÎÁö °Ë»ç
		if( !(pItemElemTransy->GetProp()->dwID == II_CHR_SYS_SCR_ITEMTRANSY_A || pItemElemTransy->GetProp()->dwID == II_CHR_SYS_SCR_ITEMTRANSY_B) )
			return;
		
		// ·¹º§ °Ë»ç
		if( pItemElemTransy->GetProp()->dwID == II_CHR_SYS_SCR_ITEMTRANSY_A )
		{
			if( 61 <= pItemElemTarget->GetProp()->dwLimitLevel1 )
				return;
		}
		else
		{
			if( pItemElemTarget->GetProp()->dwLimitLevel1 < 61 )
				return;
		}

		// ¼ºº°ÀÌ ÀÖ´Â ¾ÆÀÌÅÛ ÀÎÁö °Ë»ç
		ItemProp* pItemPropChange = NULL;
		ItemProp* pItemProp = pItemElemTarget->GetProp();
		
		pItemPropChange = pUser->GetTransyItem( pItemProp );

		if( pItemPropChange == NULL )
			return;

		// ¾ÆÀÌÅÛ Æ®·£Áö ¼º°ø
		pUser->AddPlaySound( SND_INF_UPGRADESUCCESS );			
		g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_SUCCESS, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);			

		// ±âÁ¸ ¾ÆÀÌÅÛÀÇ Elem Á¤º¸¸¦ ÀúÀå ÇÏ°í ÀÕÀ½...
		CItemElem ItemElemSend;
		ItemElemSend = *pItemElemTarget;
		ItemElemSend.m_dwItemId = pItemPropChange->dwID;
		ItemElemSend.m_nHitPoint	= pItemPropChange->dwEndurance;		// ³»±¸·Â 100%

		g_dpDBClient.SendLogSMItemUse( "1", pUser, pItemElemTransy, pItemElemTransy->GetProp() );
		g_dpDBClient.SendLogSMItemUse( "1", pUser, pItemElemTarget, pItemElemTarget->GetProp(), "RemoveItem" );	
		g_dpDBClient.SendLogSMItemUse( "1", pUser, &ItemElemSend, ItemElemSend.GetProp(), "CreateItem" );	
		pUser->AddDefinedText( TID_GAME_ITEM_TRANSY_SUCCESS, "\"%s\" \"%s\"", pItemElemTarget->GetProp()->szName, ItemElemSend.GetProp()->szName );

		// ±âÁ¸ ¾ÆÀÌÅÛ Àç·á »èÁ¦
		pUser->RemoveItem( objidTarget, (short)1 );
		pUser->RemoveItem( objidTransy, (short)1 );		

		// »õ·Î¿î ¾ÆÀÌÅÛ Áö±Þ
		pUser->CreateItem( &ItemElemSend );
#endif // __SYS_ITEMTRANSY
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnExpBoxInfo( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uIdPlayer;
	OBJID objid;
	
	ar >> uIdPlayer >> objid;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CCtrl* pCtrl;

		pCtrl	= prj.GetCtrl( objid );
		if( IsValidObj( pCtrl ) )
			pUser->AddExpBoxInfo( objid,  ((CCommonCtrl*)pCtrl)->m_CtrlElem.m_dwSet, ((CCommonCtrl*)pCtrl)->m_dwDelete - timeGetTime(), ((CCommonCtrl*)pCtrl)->m_idExpPlayer );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPiercing( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwId1, dwId2;
	
	ar >> dwId1;
	ar >> dwId2;
	
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
#if __VER >= 12 // __EXT_PIERCING
	if( IsValidObj( pUser ) )
		CItemUpgrade::GetInstance()->OnPiercing( pUser, dwId1, dwId2 );
#else // __EXT_PIERCING
	if( IsValidObj( pUser ) )
	{
		// ÀÎº¥Åä¸®¿¡ ÀÖ´ÂÁö ÀåÂøµÇ¾î ÀÖ´ÂÁö È®ÀÎÀ» ÇØ¾ß ÇÔ
		CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwId1 );
		CItemElem* pItemElem1	= pUser->m_Inventory.GetAtId( dwId2 );
		if( IsUsableItem( pItemElem0 ) == FALSE || IsUsableItem( pItemElem1 ) == FALSE )
			return;

		// ÀåÂøµÇ¾î ÀÖ´Â ¾ÆÀÌÅÛÀº ÇÇ¾î½Ì ¸øÇÔ
		if( pUser->m_Inventory.IsEquip( dwId1 ) )
		{
			pUser->AddDefinedText( TID_GAME_EQUIPPUT , "" );
			return;
		}			

		// Ä«µå°¡ IK3_SOCKETCARD°¡ ¾Æ´Ï¸é ÇÇ¾î½Ì ¸øÇÔ
		if( pItemElem1->GetProp()->dwItemKind3 != IK3_SOCKETCARD )
		{
			pUser->AddDefinedText( TID_UPGRADE_ERROR_WRONGUPLEVEL , "" );			
			return;					
		}

		// Ä«µå°¡ µé¾î°¥ ¾ÆÀÌÅÛÀÌ ½´Æ®( IK3_SUIT ) ÀÎÁö °Ë»ç
		if( pItemElem0->GetProp()->dwItemKind3 != IK3_SUIT )
		{
			pUser->AddDefinedText(  TID_PIERCING_POSSIBLE_ITEM, "" );
			return;
		}
		
		// ÃÑ ÇÇ¾î½ÌµÈ¼ö¿Í ÀüÃ¼ ¼ö¸¦ ºñ±³ÇÑ´Ù.
		int nSize = pItemElem0->GetPiercingSize();
		
		int nCount = 0;
		for( int j = 0; j < nSize; j++ )
		{
			if( pItemElem0->GetPiercingItem( j ) != 0 )
				nCount++;
		}
		
		// ºó°÷ÀÌ ¾øÀ¸¸é Áß´Ü
		if( nCount == nSize )
		{
			pUser->AddDefinedText( TID_PIERCING_ERROR_NOPIERCING, "" );
			return;
		}

		// Ë¬
		if( pUser->m_vtInfo.GetOther() )	// °Å·¡ÁßÀÎ ´ë»óÀÌ ÀÖÀ¸¸é?
			return;
		if( pUser->m_vtInfo.VendorIsVendor() )		// ³»°¡ ÆÈ°í ÀÖÀ¸¸é?
			return;
		
		LogItemInfo aLogItem;
		aLogItem.SendName = pUser->GetName();
		aLogItem.RecvName = "PIERCING";
		aLogItem.WorldId = pUser->GetWorld()->GetID();
		aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
		
		if( pUser->Pierce( pItemElem0, pItemElem1->m_dwItemId ) )
		{
			aLogItem.Action = "$";
			OnLogItem( aLogItem, pItemElem0, pItemElem0->m_nItemNum );
			aLogItem.Action = "!";
			OnLogItem( aLogItem, pItemElem1, pItemElem1->m_nItemNum );

			// ¾ÆÀÌÅÛ ¹Ú±â ¼º°ø~
			pUser->AddPlaySound( SND_INF_UPGRADESUCCESS );			
			g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_SUCCESS, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);			
			// Àç·á ¾ÆÀÌÅÛ »èÁ¦
			pUser->RemoveItem( dwId2, (short)1 );		
		}
	}
#endif // __EXT_PIERCING
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#if __VER >= 11 // __PIERCING_REMOVE
// ÇÇ¾î½Ì ¿É¼Ç Á¦°Å(Ä«µå Á¦°Å)
void CDPSrvr::OnPiercingRemove( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objId;
	ar >> objId;
	
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;
	
#if __VER >= 12 // __EXT_PIERCING
	CItemUpgrade::GetInstance()->OnPiercingRemove( pUser, objId );
#else // __EXT_PIERCING
	CItemElem* pItemSuit = pUser->m_Inventory.GetAtId( objId );
	if( !IsUsableItem( pItemSuit ) || pItemSuit->GetProp()->dwItemKind3 != IK3_SUIT )
		return;

	if( pUser->m_Inventory.IsEquip( objId ) )
		return;

	// ÇÇ¾î½Ì ¿É¼ÇÀÌ ¾ø´Â °æ¿ì
	if( pItemSuit->GetPiercingSize() == 0 || pItemSuit->GetPiercingItem( 0 ) == 0 )
	{
		pUser->AddDefinedText( TID_GAME_REMOVE_PIERCING_ERROR );
		return;
	}

	int nPayPenya = 1000000; // ÁöºÒÇÒ Æä³Ä
	if( pUser->GetGold() < nPayPenya )	// Æä³Ä°¡ ºÎÁ·ÇÏ´Ù.
	{
		pUser->AddDefinedText( TID_GAME_LACKMONEY );
		return;
	}

	for( int i=pItemSuit->GetPiercingSize()-1; i>=0; i-- )
	{
		if( pItemSuit->GetPiercingItem( i ) != 0 )
		{
			pUser->AddGold( -nPayPenya );	// Æä³Ä ÁöºÒ
			pUser->AddDefinedText( TID_GAME_REMOVE_PIERCING_SUCCESS );
			pUser->UpdateItem( pItemSuit->m_dwObjId, UI_PIERCING, MAKELONG( i, 0 ) );
			
			LogItemInfo aLogItem;
			aLogItem.Action = "$";
			aLogItem.SendName = pUser->GetName();
			aLogItem.RecvName = "PIERCING_REMOVE";
			aLogItem.WorldId = pUser->GetWorld()->GetID();
			aLogItem.Gold = pUser->GetGold() + nPayPenya;
			aLogItem.Gold2 = pUser->GetGold();
			aLogItem.Gold_1 = -nPayPenya;
			OnLogItem( aLogItem, pItemSuit, 1 );
			break;
		}
	}
#endif // __EXT_PIERCING
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __PIERCING_REMOVE

void CDPSrvr::OnCreateSfxObj( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwSfxId;
	u_long uIdPlayer;
	BOOL bFlag;
	ar >> dwSfxId >> uIdPlayer >> bFlag;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( uIdPlayer == NULL_ID )
		{
			g_UserMng.AddCreateSfxObj((CMover *)pUser, dwSfxId, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z, bFlag);
		}
		else
		{
			CUser* pUsertmp	= (CUser*)prj.GetUserByID( uIdPlayer );
			if( IsValidObj( pUsertmp ) )
				g_UserMng.AddCreateSfxObj((CMover *)pUsertmp, dwSfxId, pUsertmp->GetPos().x, pUsertmp->GetPos().y, pUsertmp->GetPos().z, bFlag);
		}		
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// 1000 ´ÜÀ§ÀÇ ÆÛ¼¾Æ®¸¦ ³Ñ±ä´Ù.
// dwID - Á¦·Ã ¾ÆÀÌÅÛ ¾ÆÀÌµð, n - Á¦·Ã ´Ü°è 
int GetEnchantPercent( DWORD dwID, int n )
{
//#ifdef __SYSSECURITY
//try{
//#endif
#if __VER >= 8 //__Y_NEW_ENCHANT	
	static int nPersent1[10] = { 1000, 1000, 700, 500, 400, 300, 200, 100, 50, 20 };
#else //__Y_NEW_ENCHANT
	static int nPersent1[10] = {  900,  850, 800, 600, 450, 300, 200, 100, 50, 20 };
#endif //__Y_NEW_ENCHANT
	static int nPersent2[10] = { 1000, 1000, 900, 750, 550, 400, 250, 150, 80, 40 };

	float fFactor = 1.0f;
	if( ::GetLanguage() != LANG_KOR && n >= 3 )	// Á¦·Ã 4ºÎÅÍ 10% È®·ü °¨¼Ò 
		fFactor = 0.9f;

	if( dwID == II_GEN_MAT_DIE_TWELVE )
		return	( (int)( nPersent2[n] * fFactor ) );
	else
		return	( (int)( nPersent1[n] * fFactor ) );
//#ifdef __SYSSECURITY
//}
//catch(...)
//{
//	Error("Error on Line %d in %s",__LINE__,__FILE__);
//}
//return 0;
//#endif
}

#if __VER >= 11 // __SYS_IDENTIFY
void CDPSrvr::OnRemoveItemLevelDown( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwId;
	ar >> dwId;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CItemElem* pItemElem	= (CItemElem*)pUser->GetItemId( dwId );
		if( !IsUsableItem( pItemElem ) )
			return;
		if( pItemElem->GetLevelDown() == 0 )
		{
			pUser->AddDefinedText( TID_GAME_INVALID_TARGET_ITEM );
			return;
		}
		PutItemLog( pUser, "v", "OnRemoveItemLevelDown", pItemElem );
		pItemElem->SetLevelDown();
		pUser->UpdateItemEx( (BYTE)( pItemElem->m_dwObjId ), UI_RANDOMOPTITEMID, pItemElem->GetRandomOptItemId() );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnDoUseItemTarget( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwMaterial, dwTarget;
	ar >> dwMaterial >> dwTarget;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CItemElem* pMaterial	= (CItemElem*)pUser->GetItemId( dwMaterial );
		CItemElem* pTarget	= (CItemElem*)pUser->GetItemId( dwTarget );
		if( !IsUsableItem( pMaterial ) || !IsUsableItem( pTarget ) )
			return;
		if( pUser->m_Inventory.IsEquip( dwTarget ) )
		{
			pUser->AddDefinedText( TID_GAME_EQUIPPUT );
			return;
		}
		BOOL	b	= FALSE;

#ifdef __MODEL_CHANGE
		if(pMaterial->m_dwItemId == 23492)
		{
			if( pTarget->m_dwnewID != NULL)
			{
						pTarget->m_dwnewID = NULL;
						((CMover*)pUser)->UpdateItem((BYTE)pTarget->m_dwObjId, UI_MODEL, pTarget->m_dwnewID);
						pUser->AddText("Das Model wurde Erfolgreich gelöscht!");
						b = TRUE;
			}
			else
			{
				pUser->AddText("Your Weapon has no Model!");
				return;
			}
		}
#endif

		switch( pMaterial->m_dwItemId ) 
		{
#ifdef __NEWSCROLLS
			case II_SYS_SYS_SCR_ELEMUPGRADE://setzt element auf +20
				{
				b	= DoUseItemTarget_ElemMax( pUser, pMaterial, pTarget);
				break;
				}
			case II_SYS_SYS_SCR_UPGRADESOCKEL://schaltet alle sockel frei
				{
				b	= DoUseItemTarget_SockelMax( pUser, pMaterial, pTarget );
				break;
				}
			case II_SYS_SYS_SCR_UPGRADE10://setzt auf +10
				{
				b	= DoUseItemTarget_ExtMax( pUser, pMaterial, pTarget );
				break;
				}
			case II_SYS_SYS_SCR_UNBINDSCROLL://entfernt seelenbindung
				{
					if( !pTarget || !pTarget->IsFlag( CItemElem::binds ) )
					{
						pUser->AddText("This item has no soul bond");
						b = FALSE;
					}
					else
					{
							pTarget->ResetFlag( CItemElem::binds );
							pUser->UpdateItem( (BYTE)( pTarget->m_dwObjId ), UI_FLAG, MAKELONG( pTarget->m_dwObjIndex, pTarget->m_byFlag ) );

							b	= TRUE;
					}
					break;
				}
#endif
			case II_SYS_SYS_QUE_PETRESURRECTION02_S:
			case II_SYS_SYS_QUE_PETRESURRECTION02_A:
			case II_SYS_SYS_QUE_PETRESURRECTION02_B:
				{
					CPet* pPet	= pTarget->m_pPet;
					if( !pPet || !pTarget->IsFlag( CItemElem::expired ) )
					{
						pUser->AddDefinedText( TID_GAME_PETRESURRECTION_WRONG_TARGET_01 );
					}
					else
					{
						BYTE nLevel		= pPet->GetLevel();
						if( ( nLevel == PL_B && pMaterial->m_dwItemId != II_SYS_SYS_QUE_PETRESURRECTION02_B )
							|| ( nLevel == PL_A && pMaterial->m_dwItemId != II_SYS_SYS_QUE_PETRESURRECTION02_A )
							|| ( nLevel == PL_S && pMaterial->m_dwItemId != II_SYS_SYS_QUE_PETRESURRECTION02_S )
							|| ( nLevel < PL_B )
							)
						{
							pUser->AddDefinedText( TID_GAME_PETRESURRECTION_WRONG_TARGET_02 );
						}
						else
						{
							PutItemLog( pUser, "r", "::PetResurrection", pTarget );

							pTarget->ResetFlag( CItemElem::expired );
							pUser->UpdateItem( (BYTE)( pTarget->m_dwObjId ), UI_FLAG, MAKELONG( pTarget->m_dwObjIndex, pTarget->m_byFlag ) );
							pPet->SetLife( 0 );
							pPet->SetEnergy( pPet->GetMaxEnergy() / 2 );
							pUser->AddPetState( pTarget->m_dwObjId, pPet->GetLife(), pPet->GetEnergy(), pPet->GetExp() );
							pUser->AddDefinedText( TID_GAME_PETRESURRECTION_SUCCESS );
							b	= TRUE;
						}
					}
					break;
				}
			case II_SYS_SYS_SCR_AWAKECANCEL:
			case II_SYS_SYS_SCR_AWAKECANCEL02:
				b	= DoUseItemTarget_InitializeRandomOption( pUser, pTarget, CRandomOptionProperty::eAwakening,
					TID_GAME_AWAKECANCEL_INFO, TID_GAME_AWAKECANCEL,
					"r", "::AwakeCancel" );
				break;
			case II_SYS_SYS_SCR_AWAKE:
#ifdef __NEW_ITEM_VARUNA
				if( pTarget->GetProp()->IsBaruna() )
				{
					b	= DoUseItemTarget_GenRandomOption( pUser, pTarget, CRandomOptionProperty::eAwakening, 
						0, TID_MMI_ERRORSENCHANT_BARUNA, TID_GAME_AWAKE_OR_BLESSEDNESS01,
						"r", "::Awake" );
				}else
#endif // __NEW_ITEM_VARUNA
				{
					b	= DoUseItemTarget_GenRandomOption( pUser, pTarget, CRandomOptionProperty::eAwakening, 
						0, TID_GAME_INVALID_TARGET_ITEM, TID_GAME_AWAKE_OR_BLESSEDNESS01,
						"r", "::Awake" );
				}
				break;
			case II_SYS_SYS_SCR_BLESSEDNESS:
			case II_SYS_SYS_SCR_BLESSEDNESS02:
				b	= DoUseItemTarget_GenRandomOption( pUser, pTarget, CRandomOptionProperty::eBlessing, 
					0, TID_GAME_USE_BLESSEDNESS_INFO, TID_GAME_BLESSEDNESS_INVALID_ITEM,
					"r", "::Blessedness" );
				break;
#if __VER >= 12 // __PET_0519
			case II_SYS_SYS_SCR_EATPETAWAKE:	// ¸ÔÆê °¢¼º
				b	= DoUseItemTarget_GenRandomOption( pUser, pTarget, CRandomOptionProperty::eEatPet,
					TID_GAME_PETAWAKE_S00, TID_GAME_PETAWAKE_E00, TID_GAME_PETAWAKE_E00,
					"r", "EATPETAWAKE" );
				break;
			case II_SYS_SYS_SCR_PETAWAKE:	// ½Ã½ºÅÛ Æê °¢¼º
				b	= DoUseItemTarget_GenRandomOption( pUser, pTarget, CRandomOptionProperty::eSystemPet, 
					TID_GAME_PETAWAKE_S00, TID_GAME_PETAWAKE_E00, TID_GAME_PETAWAKE_E00,
					"r", "PETAWAKE" );
				break;
			case II_SYS_SYS_SCR_PETAWAKECANCEL:		// ½Ã½ºÅÛ Æê °¢¼º Ãë¼Ò
				b	= DoUseItemTarget_InitializeRandomOption( pUser, pTarget, CRandomOptionProperty::eSystemPet,
					TID_GAME_PETAWAKECANCEL_S00, TID_GAME_PETAWAKECANCEL_E00,
					"r", "PETAWAKECANCEL" );
				break;
#endif	// __PET_0519
			case II_SYS_SYS_SCR_LEVELDOWN01:
			case II_SYS_SYS_SCR_LEVELDOWN02:
				b	= DoUseItemTarget_ItemLevelDown( pUser, pMaterial, pTarget );
				break;
#ifdef __SCROLL_OF_UNBIND
			case II_CHR_SYS_SCR_UNBIND: 
                b = UnbindScroll(pUser, pMaterial, pTarget); 
				break; 
#endif // __SCROLL_OF_UNBIND

#ifdef __OLD_NEW_GLOW_V2
			case II_SYS_SCR_CHANGE_GLOW_WEAPON:
				{
					if( pTarget )
					{
						if( pTarget->GetProp()->dwItemKind3 == IK3_CROSSBOW )
						{
							pUser->AddText("Du kannst die Scroll auf keinen Crossbow anwenden.");
							return;
						}
						if( pTarget->m_nNewGlow == 1 )
							pUser->UpdateItem( (BYTE) pTarget->m_dwObjId, 40, 0 );
						else
							pUser->UpdateItem( (BYTE) pTarget->m_dwObjId, 40, TRUE );

						b = TRUE;
					}
				}
				break;
#endif
				 
			default:
				break;
		}
		if( b )
		{
			pUser->AddPlaySound( SND_INF_UPGRADESUCCESS );
			if( pUser->IsMode( TRANSPARENT_MODE ) == 0 )
				g_UserMng.AddCreateSfxObj( pUser, XI_INT_SUCCESS, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z );

			PutItemLog( pUser, "u", "OnDoUseItemTarget", pMaterial );

			pUser->UpdateItem( (BYTE)( pMaterial->m_dwObjId ), UI_NUM, pMaterial->m_nItemNum - 1 );	
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __SYS_IDENTIFY

#if __VER >= 14 // __SMELT_SAFETY
void CDPSrvr::OnSmeltSafety( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID dwItemId, dwItemMaterialId, dwItemProtScrId, dwItemSmeltScrId;

	//	pItemSmeltScrId - ÀÏ¹ÝÁ¦·Ã½ÃÀÇ Á¦·ÃµÎ·ç¸¶¸®(»ç¿ë¾ÈÇÒ½Ã¿£ Client¿¡¼­ NULL_ID¸¦ ÀÔ·Â)
	ar >> dwItemId >> dwItemMaterialId >> dwItemProtScrId >> dwItemSmeltScrId;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) )
	{
#ifdef __QUIZ
		if( pUser->GetWorld() && pUser->GetWorld()->GetID() == WI_WORLD_QUIZ )
		{
			pUser->AddSmeltSafety( 0 );
			return;
		}
#endif // __QUIZ
		// Ë¬
		if( pUser->m_vtInfo.GetOther() || pUser->m_vtInfo.VendorIsVendor() )	// °Å·¡ÁßÀÎ ´ë»óÀÌ ÀÖÀ¸¸é?
		{
			pUser->AddSmeltSafety( 0 );
			return;
		}

		// ÀÎº¥Åä¸®¿¡ ÀÖ´ÂÁö ÀåÂøµÇ¾î ÀÖ´ÂÁö È®ÀÎÀ» ÇØ¾ß ÇÔ
		CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwItemId );
		CItemElem* pItemElem1	= pUser->m_Inventory.GetAtId( dwItemMaterialId );
		CItemElem* pItemElem2	= pUser->m_Inventory.GetAtId( dwItemProtScrId );
		CItemElem* pItemElem3	= NULL;
		if( dwItemSmeltScrId != NULL_ID )
		{
			pItemElem3	= pUser->m_Inventory.GetAtId( dwItemSmeltScrId );
			if( !IsUsableItem( pItemElem3 ) )
				return;
		}

		if( IsUsableItem( pItemElem0 ) == FALSE || IsUsableItem( pItemElem1 ) == FALSE || IsUsableItem( pItemElem2 ) == FALSE )
		{
			pUser->AddSmeltSafety( 0 );
			return;
		}

		// ÀåÂøµÇ¾î ÀÖ´Â ¾ÆÀÌÅÛÀº Á¦·Ã ¸øÇÔ
		if( pUser->m_Inventory.IsEquip( dwItemId ) )
		{
			pUser->AddSmeltSafety( 0 );
			return;
		}

		if( pItemElem0->m_nResistSMItemId != 0 ) // »ó¿ëÈ­ ¾ÆÀÌÅÛ Àû¿ëÁßÀÌ¸é ºÒ°¡´É
		{
			pUser->AddSmeltSafety( 0 );
			return;
		}
		
		BYTE nResult = CItemUpgrade::GetInstance()->OnSmeltSafety( pUser, pItemElem0, pItemElem1, pItemElem2, pItemElem3 );

		pUser->AddSmeltSafety( nResult );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __SMELT_SAFETY

void CDPSrvr::OnEnchant( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwItemId, dwItemMaterialId;
	
	ar >> dwItemId;
	ar >> dwItemMaterialId;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __QUIZ
		if( pUser->GetWorld() && pUser->GetWorld()->GetID() == WI_WORLD_QUIZ )
			return;
#endif // __QUIZ
		// Ë¬
		if( pUser->m_vtInfo.GetOther() )	// °Å·¡ÁßÀÎ ´ë»óÀÌ ÀÖÀ¸¸é?
			return;
		if( pUser->m_vtInfo.VendorIsVendor() )		// ³»°¡ ÆÈ°í ÀÖÀ¸¸é?
			return;
#if __VER >= 11 // __SYS_COLLECTING
#if __VER < 14 // __SMELT_SAFETY
		if( pUser->PreRefine( dwItemId, dwItemMaterialId ) )
			return;
#endif // __SMELT_SAFETY
#endif	// __SYS_COLLECTING


		// ÀÎº¥Åä¸®¿¡ ÀÖ´ÂÁö ÀåÂøµÇ¾î ÀÖ´ÂÁö È®ÀÎÀ» ÇØ¾ß ÇÔ
		CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwItemId );
		CItemElem* pItemElem1	= pUser->m_Inventory.GetAtId( dwItemMaterialId );		

		if( IsUsableItem( pItemElem0 ) == FALSE || IsUsableItem( pItemElem1 ) == FALSE )
			return;

		if( pItemElem0->m_nResistSMItemId != 0 ) // »ó¿ëÈ­ ¾ÆÀÌÅÛ Àû¿ëÁßÀÌ¸é ºÒ°¡´É
		{
			pUser->AddDefinedText( TID_GAME_NOTUPGRADE , "" );
			return;
		}

#if __VER < 11 // __SYS_COLLECTING
		if( pUser->m_Inventory.IsEquip( dwItemId ) )
		{
			pUser->AddDefinedText( TID_GAME_EQUIPPUT , "" );
			return;
		}
#endif	// __SYS_COLLECTING

#if __VER < 14 // __SMELT_SAFETY
	#if __VER >= 8 //__Y_NEW_ENCHANT
			if( pItemElem1->GetProp()->dwItemKind3 != IK3_ELECARD && pItemElem1->GetProp()->dwItemKind3 != IK3_ENCHANT 
/*
#if __VER >= 19
				&& pItemElem1->GetProp()->dwItemKind3 != IK3_SMELT_ULTIMATE_MATERIAL
				&& pItemElem1->GetProp()->dwItemKind3 != IK3_SMELT_GENERAL_MATERIAL
#endif						
*/
				)
	#else //__Y_NEW_ENCHANT
		if( pItemElem1->GetProp()->dwItemKind3 != IK3_ELECARD && pItemElem1->GetProp()->dwItemKind3 != IK3_DICE )
	#endif //__Y_NEW_ENCHANT
		{
			pUser->AddDefinedText( TID_UPGRADE_ERROR_WRONGUPLEVEL , "" );			
			return;					
		}
#endif // __SMELT_SAFETY
#if __VER >= 13 // __EXT_ENCHANT
	CItemUpgrade::GetInstance()->OnEnchant( pUser, pItemElem0, pItemElem1 );
#else // __EXT_ENCHANT
		int nLevDown = 3;		
		int*  pAbilityOption = NULL;
			
		// ¼Ó¼ºÁ¦·ÃÀº ½´Æ®¿Í, ¹«±â¿¡¸¸ Àû¿ë
		if( pItemElem1->GetProp()->dwItemKind3 == IK3_ELECARD )
		{
			pAbilityOption = &(pItemElem0->m_nResistAbilityOption);

			if( pAbilityOption == NULL )
				return;

			// 2°¡Áö ¼Ó¼ºÀº Á¦·ÃÇÒ¼ö ¾øÀ½
			if( pItemElem0->m_bItemResist != SAI79::NO_PROP )
			{
				if( pItemElem0->m_bItemResist != pItemElem1->GetProp()->eItemType )
				{
					pUser->AddDefinedText( TID_UPGRADE_ERROR_TWOELEMENT , "" );								
					return;
				}
			}

			if( !CItemElem::IsEleRefineryAble(pItemElem0->GetProp()) )
			{
				pUser->AddDefinedText( TID_GAME_NOTEQUALITEM , "" );			
				return;								
			}

#if __VER >= 12 // __J12_0
			// ¼Ó¼º ´ç ÇÏ³ªÀÇ ¼Ó¼º Á¦·Ã Ä«µå¸¦ »ç¿ëÇÏµµ·Ï ¼öÁ¤
			DWORD dwReqCard	= WhatEleCard( pItemElem1->GetProp()->eItemType );
#else	// __J12_0
			DWORD dwReqCard = WhatEleCard( *pAbilityOption, pItemElem1->GetProp()->eItemType );
#endif	// __J12_0

			if( pItemElem1->GetProp()->dwID != dwReqCard )
			{
				pUser->AddDefinedText( TID_UPGRADE_ERROR_WRONGUPLEVEL , "" );			
				return;					
			}
		}
		else
		// ÀÏ¹ÝÁ¦·ÃÀº ¹æ¾î±¸, ¹«±â
	#if __VER >= 8 //__Y_NEW_ENCHANT
			if( pItemElem1->GetProp()->dwItemKind3 == IK3_ENCHANT 
/*	
	#if __VER >= 19
			|| pItemElem1->GetProp()->dwItemKind3 == IK3_SMELT_ULTIMATE_MATERIAL
			|| pItemElem1->GetProp()->dwItemKind3 == IK3_SMELT_GENERAL_MATERIAL
	#endif	
*/  
			  )
	#else //__Y_NEW_ENCHANT
		if( pItemElem1->GetProp()->dwItemKind3 == IK3_DICE )
	#endif //__Y_NEW_ENCHANT
		{
#if __VER >= 9 // __ULTIMATE
			if( pItemElem0->GetProp()->dwReferStat1 == WEAPON_ULTIMATE )
			{
				pUser->AddDefinedText( TID_GAME_NOTEQUALITEM , "" );
				return;
			}
			
			if( pItemElem1->GetProp()->dwID != II_GEN_MAT_ORICHALCUM01
				&& pItemElem1->GetProp()->dwID != II_GEN_MAT_ORICHALCUM01_1 )
			{
				pUser->AddDefinedText( TID_GAME_NOTEQUALITEM , "" );
				return;
			}
#endif // __ULTIMATE
			pAbilityOption = pItemElem0->GetAbilityOptionPtr();

			if( pAbilityOption == NULL )
				return;

			if( !CItemElem::IsDiceRefineryAble(pItemElem0->GetProp()) )
			{
				pUser->AddDefinedText( TID_GAME_NOTEQUALITEM , "" );			
				return;								
			}

		#if __VER < 8 //__Y_NEW_ENCHANT
			if( pItemElem1->GetProp()->dwID != II_GEN_MAT_DIE_TWELVE )
			{
				if( *pAbilityOption <= 4 )
				{
					if( pItemElem1->GetProp()->dwID != II_GEN_MAT_DIE_FOUR )
					{
						pUser->AddDefinedText( TID_UPGRADE_ERROR_WRONGUPLEVEL , "" );			
						return;					
					}
				}
				else
				{
					if( pItemElem1->GetProp()->dwID != II_GEN_MAT_DIE_SIX )
					{
						pUser->AddDefinedText( TID_UPGRADE_ERROR_WRONGUPLEVEL , "" );			
						return;					
					}
				}
			}
		#endif //__Y_NEW_ENCHANT
		}	
		
		if( *pAbilityOption >= 10 )
		{
			pUser->AddDefinedText( TID_UPGRADE_MAXOVER , "" );			
			return;
		}
		// 1000´ÜÀ§ÀÇ ¼º°ø ÆÛ¼¾Æ® 
		int nPercent = ::GetEnchantPercent( pItemElem1->GetProp()->dwID, *pAbilityOption );

		LogItemInfo aLogItem;
		aLogItem.SendName = pUser->GetName();
		aLogItem.RecvName = "UPGRADEITEM";
		aLogItem.WorldId = pUser->GetWorld()->GetID();
		aLogItem.Gold = pUser->GetGold();
		aLogItem.Gold2 = pUser->GetGold();


		BOOL bSmelprot	= FALSE;
		if( pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_SMELPROT ) )
		{
			bSmelprot	= TRUE;
			pUser->RemoveBuff( BUFF_ITEM, II_SYS_SYS_SCR_SMELPROT );

			ItemProp* pItemProp = prj.GetItemProp( II_SYS_SYS_SCR_SMELPROT );
			if( pItemProp )
				g_dpDBClient.SendLogSMItemUse( "2", pUser, NULL, pItemProp );
		}
		if( pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_SMELTING ) )
		{
			if( *pAbilityOption < 7 )
			{
				nPercent	+= 100;
				pUser->RemoveBuff( BUFF_ITEM, II_SYS_SYS_SCR_SMELTING );

				ItemProp* pItemProp = prj.GetItemProp( II_SYS_SYS_SCR_SMELTING );
				if( pItemProp )
					g_dpDBClient.SendLogSMItemUse( "2", pUser, NULL, pItemProp );
			}
		}
#ifdef __SM_ITEM_2ND_EX
		BOOL bSmelprot2	= FALSE;
		if( !bSmelprot && pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_SMELPROT2 ) )
		{
			bSmelprot2	= TRUE;
			pUser->RemoveBuff( BUFF_ITEM, II_SYS_SYS_SCR_SMELPROT2 );
		}
#endif	// __SM_ITEM_2ND_EX

		if( pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_SUPERSMELTING ) )
		{
			if( *pAbilityOption < 7 )
			{
				nPercent	+= 1000;
				pUser->RemoveBuff( BUFF_ITEM, II_SYS_SYS_SCR_SUPERSMELTING );
				
				ItemProp* pItemProp = prj.GetItemProp( II_SYS_SYS_SCR_SUPERSMELTING );
				if( pItemProp )
					g_dpDBClient.SendLogSMItemUse( "2", pUser, NULL, pItemProp );
			}				
		}

		// ÇØ´ç ¾ÆÀÌÅÛÀÇ ¼Ó¼º, ÀÏ¹Ý ·¹º§À» ¾ò¾î È®À²À» ²¨³½´Ù.
		if( xRandom( 1000 ) > nPercent )
		{
			// ½ÇÆÐ ¸Þ¼¼Áö Ãâ·Â
			pUser->AddDefinedText( TID_UPGRADE_FAIL, "" );
			pUser->AddPlaySound( SND_INF_UPGRADEFAIL );

			if((pUser->IsMode( TRANSPARENT_MODE ) ) == 0)
				g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_FAIL, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);

			// ½ÇÆÐÇÏ¸é nLevDownÀÌ»óÀÌ¸é ¾ÆÀÌÅÛ »èÁ¦
			if( *pAbilityOption >= nLevDown )
			{
				if( !bSmelprot )
				{	// »ç¿ë¾ÈÇÏ¸é µé¾î¿È.. ´ë»ó ¾ÆÀÌÅÛ »èÁ¦ ½ÇÆÐ ·Î±×
				#ifdef __SM_ITEM_2ND_EX
					if( bSmelprot2  )
					{
						if( pItemElem1->GetProp()->dwItemKind3 == IK3_ELECARD )
						{
							pUser->UpdateItem( (BYTE)pItemElem0->m_dwObjId, UI_RAO, pItemElem0->m_nResistAbilityOption - 1 );
							aLogItem.Action = "8";
						}
						else 
					#if __VER >= 8 //__Y_NEW_ENCHANT
						if( pItemElem1->GetProp()->dwItemKind3 == IK3_ENCHANT 
/*
#if __VER >= 19
						|| pItemElem1->GetProp()->dwItemKind3 == IK3_SMELT_ULTIMATE_MATERIAL
						|| pItemElem1->GetProp()->dwItemKind3 == IK3_SMELT_GENERAL_MATERIAL
#endif				
*/
						)
					#else //__Y_NEW_ENCHANT
						if( pItemElem1->GetProp()->dwItemKind3 == IK3_DICE )
					#endif //__Y_NEW_ENCHANT
						{
							pUser->UpdateItem( (BYTE)pItemElem0->m_dwObjId, UI_AO,  pItemElem0->GetAbilityOption() - 1 );
							aLogItem.Action = "9";
						}
						OnLogItem( aLogItem, pItemElem0, pItemElem0->m_nItemNum );
					}
					else
				#endif	// __SM_ITEM_2ND_EX
					{
						aLogItem.Action = "L";
						OnLogItem( aLogItem, pItemElem0, pItemElem0->m_nItemNum );
						pUser->RemoveItem( dwItemId, (short)1 );
					}
				}
			}
			else
			{	// »ç¿ëÀ» ÇÏ¸é ½ÇÆÐ ·Î±×
				if( pItemElem1->GetProp()->dwItemKind3 == IK3_ELECARD )
				{
					aLogItem.Action = "J";
					OnLogItem( aLogItem, pItemElem0, pItemElem0->m_nItemNum );
				}
				else 
			#if __VER >= 8 //__Y_NEW_ENCHANT
				if( pItemElem1->GetProp()->dwItemKind3 == IK3_ENCHANT
/*
#if __VER >= 19
				|| pItemElem1->GetProp()->dwItemKind3 == IK3_SMELT_ULTIMATE_MATERIAL
				|| pItemElem1->GetProp()->dwItemKind3 == IK3_SMELT_GENERAL_MATERIAL
#endif						
*/
			 )
			#else //__Y_NEW_ENCHANT
				if( pItemElem1->GetProp()->dwItemKind3 == IK3_DICE )
			#endif //__Y_NEW_ENCHANT
				{
					aLogItem.Action = "F";
					OnLogItem( aLogItem, pItemElem0, pItemElem0->m_nItemNum );
				}		
			}
		}
		else
		{
			// ¼º°ø
			pUser->AddDefinedText( TID_UPGRADE_SUCCEEFUL, "" );
			pUser->AddPlaySound( SND_INF_UPGRADESUCCESS );
			
			if((pUser->IsMode( TRANSPARENT_MODE ) ) == 0)
				g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_SUCCESS, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);
			
			if( pItemElem1->GetProp()->dwItemKind3 == IK3_ELECARD )
			{
				pUser->UpdateItem( (BYTE)pItemElem0->m_dwObjId, UI_IR,  pItemElem1->GetProp()->eItemType );
				pUser->UpdateItem( (BYTE)pItemElem0->m_dwObjId, UI_RAO,  pItemElem0->m_nResistAbilityOption+1 );
				aLogItem.Action = "O";
				OnLogItem( aLogItem, pItemElem0, pItemElem0->m_nItemNum );
			}
			else 
		#if __VER >= 8 //__Y_NEW_ENCHANT
			if( pItemElem1->GetProp()->dwItemKind3 == IK3_ENCHANT // // ÁÖ»çÀ§
/*
#if __VER >= 19
				|| pItemElem1->GetProp()->dwItemKind3 == IK3_SMELT_ULTIMATE_MATERIAL
				|| pItemElem1->GetProp()->dwItemKind3 == IK3_SMELT_GENERAL_MATERIAL
#endif						
*/
				) 

		#else //__Y_NEW_ENCHANT
			if( pItemElem1->GetProp()->dwItemKind3 == IK3_DICE ) // // ÁÖ»çÀ§
		#endif //__Y_NEW_ENCHANT
			{
				pUser->UpdateItem( (BYTE)pItemElem0->m_dwObjId, UI_AO,  pItemElem0->GetAbilityOption()+1 );
				aLogItem.Action = "H";
				OnLogItem( aLogItem, pItemElem0, pItemElem0->m_nItemNum );
			}
		}

		aLogItem.Action = "N";
		OnLogItem( aLogItem, pItemElem1, pItemElem1->m_nItemNum );
		// Á¦·Ã¾ÆÅÛ »èÁ¦ - ¼º°øÀÌ´ø, ½ÇÆÐ´ø...
		pUser->RemoveItem( dwItemMaterialId, (short)1 );
#endif // __EXT_ENCHANT
	}	
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#if __VER >= 10 // __REMOVE_ATTRIBUTE
void CDPSrvr::OnRemoveAttribute( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	int nPayPenya = 100000; //¼Ó¼ºÁ¦·Ã Á¦°Å½Ã ÇÊ¿äÇÑ Æä³Ä

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	OBJID objItemId;
	ar >> objItemId;

	CItemElem* pItemElem = pUser->m_Inventory.GetAtId( objItemId );

	if( IsUsableItem( pItemElem ) == FALSE )
	{
		pUser->AddRemoveAttribute( FALSE );
		return;
	}
	// ¹«±â³ª ¹æ¾î±¸¸¸ °¡´É
	if( !CItemElem::IsEleRefineryAble(pItemElem->GetProp()) )
	{
		pUser->AddRemoveAttribute( FALSE );
		pUser->AddDefinedText( TID_GAME_NOTEQUALITEM , "" );
		return;
	}
	if( pItemElem->m_nResistSMItemId != 0 ) // »ó¿ëÈ­ ¾ÆÀÌÅÛ Àû¿ëÁßÀÌ¸é ºÒ°¡´É
	{
		pUser->AddRemoveAttribute( FALSE );
		pUser->AddDefinedText( TID_GAME_NOTUPGRADE , "" );
		return;
	}
	// ÀåÂøµÇ¾î ÀÖ´ÂÁö È®ÀÎÀ» ÇØ¾ß ÇÔ.
	if( pUser->m_Inventory.IsEquip( objItemId ) )
	{
		pUser->AddRemoveAttribute( FALSE );
		pUser->AddDefinedText( TID_GAME_EQUIPPUT , "" );
		return;
	}
	// 10¸¸ Æä³Ä ÀÌ»óÀ» ¼ÒÁöÇØ¾ß¸¸ ¼Ó¼º Á¦°Å °¡´É.
	if( pUser->GetGold() < nPayPenya )
	{
		pUser->AddRemoveAttribute( FALSE );
		pUser->AddDefinedText( TID_GAME_LACKMONEY , "" );
		return;
	}
	
	// ÇöÀç ¹«±â¿¡ ¼Ó¼ºÀÌ Àû¿ëµÇ¾î ÀÖ¾î¾ß °¡´É.
	if( (pItemElem->m_bItemResist != SAI79::NO_PROP) && (pItemElem->m_nResistAbilityOption > 0) )
	{
		pUser->AddGold( -nPayPenya );
		pUser->AddPlaySound( SND_INF_UPGRADESUCCESS );
		if((pUser->IsMode( TRANSPARENT_MODE ) ) == 0)
			g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_SUCCESS, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);
	
		pUser->UpdateItem( (BYTE)pItemElem->m_dwObjId, UI_IR,  SAI79::NO_PROP );
		pUser->UpdateItem( (BYTE)pItemElem->m_dwObjId, UI_RAO,  0 );
		pUser->AddRemoveAttribute( TRUE );
		
		// ¼Ó¼ºÁ¦·Ã Á¦°Å ¼º°ø ·Î±×
		LogItemInfo aLogItem;
		aLogItem.SendName = pUser->GetName();
		aLogItem.RecvName = "REMOVE_ATTRIBUTE";
		aLogItem.WorldId = pUser->GetWorld()->GetID();
		aLogItem.Gold = pUser->GetGold() + nPayPenya;
		aLogItem.Gold2 = pUser->GetGold();
		aLogItem.Gold_1 = -nPayPenya;
		aLogItem.Action = "O";
		OnLogItem( aLogItem, pItemElem, 1 );
	}
	else
		pUser->AddRemoveAttribute( FALSE );
	
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __REMOVE_ATTRIBUTE

#if __VER >= 13 // __EXT_ENCHANT
void CDPSrvr::OnChangeAttribute( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpbuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	OBJID objTargetItem, objMaterialItem;
	int nAttribute;

	ar >> objTargetItem >> objMaterialItem;
	ar >> nAttribute;

	CItemUpgrade::GetInstance()->ChangeAttribute( pUser, objTargetItem, objMaterialItem, static_cast<SAI79::ePropType>(nAttribute) );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __EXT_ENCHANT

void CDPSrvr::OnRandomScroll( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpbuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwId1, dwId2;
	
	ar >> dwId1;
	ar >> dwId2;
	
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		// ÀÎº¥Åä¸®¿¡ ÀÖ´ÂÁö ÀåÂøµÇ¾î ÀÖ´ÂÁö È®ÀÎÀ» ÇØ¾ß ÇÔ
		CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwId1 );
		CItemElem* pItemElem1	= pUser->m_Inventory.GetAtId( dwId2 );
		if( IsUsableItem( pItemElem0 ) == FALSE || IsUsableItem( pItemElem1 ) == FALSE )
		{
			return;
		}

		if( pUser->m_Inventory.IsEquip( dwId1 ) )
		{
			pUser->AddDefinedText( TID_GAME_EQUIPPUT , "" );
			return;
		}			

		if( pItemElem1->GetProp()->dwItemKind3 != IK3_RANDOM_SCROLL )
		{
			return;					
		}

		if( !(pItemElem0->GetProp()->dwItemKind1 == IK1_WEAPON || pItemElem0->GetProp()->dwItemKind2 == IK2_ARMOR || pItemElem0->GetProp()->dwItemKind2 == IK2_ARMORETC ) )
		{
			pUser->AddDefinedText(  TID_GAME_RANDOMSCROLL_ERROR, "" );
			return;
		}

		int nSTR[4] = { 1,  9, 21, 37 };
		int nDEX[4] = { 2, 10, 22, 38 };
		int nINT[4] = { 3, 11, 23, 39 };
		int nSTA[4] = { 4, 12, 24, 40 };

		int nValue = 0;
		int nRandom = xRandom( 100 );
		if( nRandom < 64 )
			nValue = 1;
		else if( nRandom < 94 )
			nValue = 2;
		else if( nRandom < 99 )
			nValue = 3;
		else if( nRandom < 100 )
			nValue = 4;

		if( 0 < nValue )
		{
			int nKind = 0;
			int nToolKind = 0;
			if( pItemElem1->GetProp()->dwID == II_SYS_SYS_SCR_RANDOMSTR )
			{
				nKind = nSTR[nValue-1];
				nToolKind = DST_STR;
			}
			else if( pItemElem1->GetProp()->dwID == II_SYS_SYS_SCR_RANDOMDEX )
			{
				nKind = nDEX[nValue-1];
				nToolKind = DST_DEX;
			}
			else if( pItemElem1->GetProp()->dwID == II_SYS_SYS_SCR_RANDOMINT )
			{
				nKind = nINT[nValue-1];
				nToolKind = DST_INT;
			}
			else if( pItemElem1->GetProp()->dwID == II_SYS_SYS_SCR_RANDOMSTA )
			{
				nKind = nSTA[nValue-1];
				nToolKind = DST_STA;
			}

			pUser->UpdateItem( (BYTE)pItemElem0->m_dwObjId, UI_RANDOMOPTITEMID, nKind );

			LogItemInfo aLogItem;
			aLogItem.SendName = pUser->GetName();
			aLogItem.RecvName = "RANDOMSCROLL";
			aLogItem.WorldId = pUser->GetWorld()->GetID();
			aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
			aLogItem.Action = "(";
			OnLogItem( aLogItem, pItemElem0, pItemElem0->m_nItemNum );
			aLogItem.Action = ")";
			OnLogItem( aLogItem, pItemElem1, pItemElem1->m_nItemNum );

			pUser->RemoveItem( (BYTE)( dwId2 ), (short)1 );		

			// ¾ÆÀÌÅÛ ¹Ú±â ¼º°ø~
			pUser->AddPlaySound( SND_INF_UPGRADESUCCESS );			
			g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_SUCCESS, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);			

			DWORD dwStringNum = 0;
			switch( nToolKind )
			{
			case DST_STR:
				dwStringNum = TID_TOOLTIP_STR;
				break;
			case DST_DEX:
				dwStringNum = TID_TOOLTIP_DEX;
				break;
			case DST_STA:
				dwStringNum = TID_TOOLTIP_STA;
				break;
			default: //case DST_INT:
				dwStringNum = TID_TOOLTIP_INT;
				break;
			}
			CString strMessage;
			strMessage.Format( prj.GetText( TID_GAME_RANDOMSCROLL_SUCCESS ), pItemElem0->GetProp()->szName, prj.GetText( dwStringNum ), nValue );
			pUser->AddText( strMessage );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
	
void CDPSrvr::OnUpgradeBase( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif

#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif

}


void CDPSrvr::OnCommercialElem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwItemId0, dwItemId1;
	ar >> dwItemId0 >> dwItemId1;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		// ÀÎº¥Åä¸®¿¡ ÀÖ´ÂÁö ÀåÂøµÇ¾î ÀÖ´ÂÁö È®ÀÎÀ» ÇØ¾ß ÇÔ
		// ÀÎº¥Åä¸®¿¡ ÀÖ´ÂÁö °Ë»ç
		CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwItemId0 );
		CItemElem* pItemElem1	= pUser->m_Inventory.GetAtId( dwItemId1 );

		if( IsUsableItem( pItemElem0 ) == FALSE || 
			IsUsableItem( pItemElem1 ) == FALSE || 
			pItemElem0->GetProp()->nLog >=2 || 
			pItemElem1->GetProp()->nLog >=2 )
		{
			return;
		}

		if( pUser->m_Inventory.IsEquip( dwItemId0 ) || pUser->m_Inventory.IsEquip( dwItemId1 ) )
		{
			pUser->AddDefinedText( TID_GAME_EQUIPPUT , "" );
			return;
		}

		// ¹æ¾î±¸(½´Æ®¸¸), ¹«±â·ù°¡ ¾Æ´Ï¸é Á¦·ÃºÒ°¡´É
		if( !( ( pItemElem0->GetProp()->dwItemKind2 == IK2_WEAPON_MAGIC ||
			pItemElem0->GetProp()->dwItemKind2 == IK2_WEAPON_DIRECT ) ||
			( ( pItemElem0->GetProp()->dwItemKind2 == IK2_ARMOR || pItemElem0->GetProp()->dwItemKind2 == IK2_ARMORETC ) 
			&& pItemElem0->GetProp()->dwItemKind3 == IK3_SUIT )
			) )		
		{
			return;			
		}

		if( pItemElem0->m_nResistSMItemId != 0 ) // ÀÌ¹ÌÀû¿ëÇÑ ¾ÆÀÌÅÛÀÌ¸é ºÒ°¡´É
		{
			return;	
		}

		BOOL bResistDelete = FALSE;

		if( pItemElem1->GetProp()->dwItemKind2 == IK2_SYSTEM )
		{
			// ¼Ó¼º °ø°Ý·Â Ãß°¡
			if( pItemElem1->m_dwItemId == II_CHR_SYS_SCR_FIREASTONE ||
				pItemElem1->m_dwItemId == II_CHR_SYS_SCR_WATEILSTONE ||
				pItemElem1->m_dwItemId == II_CHR_SYS_SCR_WINDYOSTONE ||
				pItemElem1->m_dwItemId == II_CHR_SYS_SCR_LIGHTINESTONE ||
				pItemElem1->m_dwItemId == II_CHR_SYS_SCR_EARTHYSTONE ) 
				
			{
				if( pItemElem0->GetProp()->dwItemKind2 == IK2_ARMOR ||
					pItemElem0->GetProp()->dwItemKind2 == IK2_ARMORETC )
				{
					return;	
				}
			}
			else // ¼Ó¼º ¹æ¾î·Â Ãß°¡
			if(	pItemElem1->m_dwItemId == II_CHR_SYS_SCR_DEFIREASTONE ||
				pItemElem1->m_dwItemId == II_CHR_SYS_SCR_DEWATEILSTONE ||
				pItemElem1->m_dwItemId == II_CHR_SYS_SCR_DEWINDYOSTONE ||
				pItemElem1->m_dwItemId == II_CHR_SYS_SCR_DELIGHTINESTONE ||
				pItemElem1->m_dwItemId == II_CHR_SYS_SCR_DEEARTHYSTONE )
			{
				if( pItemElem0->GetProp()->dwItemKind2 == IK2_WEAPON_MAGIC ||
					pItemElem0->GetProp()->dwItemKind2 == IK2_WEAPON_DIRECT )
				{
					return;	
				}
			}
			else // ¼Ó¼º Á¦°Å
			if( pItemElem1->m_dwItemId == II_CHR_SYS_SCR_TINEINEDSTONE )
			{
				if( pItemElem0->m_bItemResist == SAI79::NO_PROP )
				{
					return;	
				}
				pItemElem0->m_bItemResist = SAI79::NO_PROP;
				pItemElem0->m_nResistAbilityOption = 0;
				bResistDelete = TRUE;
			}
			else
			{
				return;	
			}
		}
		else 
		{
			return;	
		}

		// ¼º°ø
		
		if( bResistDelete )
		{
			pUser->AddCommercialElem( pItemElem0->m_dwObjId, 9999 );
		}
		else
		{
			pItemElem0->m_nResistSMItemId = pItemElem1->m_dwItemId;
		}
		
		// ·Î±×
		g_dpDBClient.SendLogSMItemUse( "5", pUser, pItemElem1, pItemElem1->GetProp() );
		LogItemInfo aLogItem;
		aLogItem.Action = "5";
		aLogItem.SendName = pUser->GetName();
		aLogItem.RecvName = pUser->GetName();
		aLogItem.WorldId = pUser->GetWorld()->GetID();
		aLogItem.Gold = pUser->GetGold();
		aLogItem.Gold2 = pUser->GetGold();
		aLogItem.ItemNo = pItemElem0->GetSerialNumber();
		//aLogItem.ItemName = pItemElem0->GetProp()->szName;
		_stprintf( aLogItem.szItemName, "%d", pItemElem0->GetProp()->dwID );
		aLogItem.itemNumber = pItemElem0->m_nItemNum;
		aLogItem.nAbilityOption = pItemElem0->GetAbilityOption();
		aLogItem.nItemResist = pItemElem0->m_bItemResist;
		aLogItem.nResistAbilityOption = pItemElem0->m_nResistAbilityOption;
		aLogItem.Negudo = int((float)pItemElem0->m_nHitPoint * 100 / (float)pItemElem0->GetProp()->dwEndurance );
		OnLogItem( aLogItem );

		pUser->RemoveItem( (BYTE)dwItemId1, (short)1 );
		
		g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_SYS_EXPAN01, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);
		pUser->AddCommercialElem( pItemElem0->m_dwObjId, pItemElem0->m_nResistSMItemId );
		
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRequestGuildRank( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CTime		tm			= CTime::GetCurrentTime();
	CTimeSpan	tm_update	= tm - CGuildRank::Instance()->m_UpdateTime;

	DWORD	ver;
	
	//	¹öÁ¯ Á¤º¸¸¦ ¹Þ´Â´Ù.
	ar >> ver;

	// °»½ÅµÈÁö ÇÏ·ç°¡ Áö³µ´ÂÁö Ã¼Å©
	if ( tm_update.GetHours() >= 24 )
	{
		// TRANS ¼­¹ö¿¡°Ô ´Ù½Ã ·©Å© Á¤º¸¸¦ °»½ÅÇÒ °ÍÀ» ¿äÃ»ÇÑ´Ù.
		g_dpDBClient.UpdateGuildRanking();
	}
	else
	{
		// ·©Å© Á¤º¸ ¹öÁ¯ÀÌ ´Ù¸¦ °æ¿ì¿£ ·©Å© Á¤º¸¸¦ º¸³»°Ô µÈ´Ù.
		if ( CGuildRank::Instance()->m_Version != ver )
		{
			// ·©Å· Á¤º¸¸¦ º¸³½´Ù.
			CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
			if( IsValidObj( pUser ) )
			{
				pUser->SendGuildRank();
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnBuyingInfo( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	
#ifndef __SECURITY_FIXES
	BUYING_INFO2 bi2;
	ar.Read( (void*)&bi2, sizeof(BUYING_INFO2) );

	CWorld* pWorld;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );

	SERIALNUMBER iSerialNumber	= 0;
	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) )
	{
		bi2.dwRetVal	= 0;
		CItemElem itemElem;
		itemElem.m_dwItemId		= bi2.dwItemId;
		itemElem.m_nItemNum		= (short)bi2.dwItemNum;
		itemElem.m_bCharged		= TRUE;
		BYTE nId;
		bi2.dwRetVal	= pUser->CreateItem( &itemElem, &nId );
#ifdef __LAYER_1015
		g_dpDBClient.SavePlayer( pUser, pWorld->GetID(), pUser->GetPos(), pUser->GetLayer() );
#else	// __LAYER_1015
		g_dpDBClient.SavePlayer( pUser, pWorld->GetID(), pUser->GetPos() );
#endif	// __LAYER_1015
		if( bi2.dwRetVal )
		{
			CItemElem* pItemElem	= pUser->m_Inventory.GetAtId( nId );
			if( pItemElem )
			{
				iSerialNumber	= pItemElem->GetSerialNumber();
				pItemElem->m_bCharged	= TRUE;
				if( bi2.dwSenderId > 0 )
				{
					// %sÀ» %s´ÔÀ¸·ÎºÎÅÍ ¼±¹° ¹Þ¾Ò½À´Ï´Ù.
				}
			}
		}
	}
	g_dpDBClient.SendBuyingInfo( &bi2, iSerialNumber );
//	FILEOUT( "buyinginfo.txt", "dwServerIndex = %d\tdwPlayerId = %d\tdwItemId = %d\tdwItemNum = %d\n", 
	//	bi2.dwServerIndex, bi2.dwPlayerId, bi2.dwItemId, bi2.dwItemNum );
	static char lpOutputString[260]	= { 0, };
	sprintf( lpOutputString, "dwServerIndex = %d\tdwPlayerId = %d\tdwItemId = %d\tdwItemNum = %d",
		bi2.dwServerIndex, bi2.dwPlayerId, bi2.dwItemId, bi2.dwItemNum );		
	OutputDebugString( lpOutputString );

#endif // __SECURITY_FIXES

#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnEnterChattingRoom( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long uidChattingRoom;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		BOOL bChatting = FALSE;
		if( pUser->m_idChatting == 0 )
		{
			ar >> uidChattingRoom;

			CChatting* pChatting = g_ChattingMng.GetChttingRoom( uidChattingRoom );
			if( pChatting )
			{
				if( pChatting->AddChattingMember( pUser->m_idPlayer ) )
				{
					CUser*			pUsertmp;
					pUser->m_idChatting = uidChattingRoom;

					for( int i = 0 ; i < pChatting->GetChattingMember() - 1 ; ++i )
					{
						pUsertmp	= (CUser*)prj.GetUserByID( pChatting->m_idMember[i] );
						if( IsValidObj( pUsertmp ) )
							pUsertmp->AddEnterChatting( pUser );
					}

					pUser->AddNewChatting( pChatting );
				}
				else
				{
					bChatting	= TRUE;
				}
			}

		}
		else
		{
			bChatting	= TRUE;
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnChatting( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	static	TCHAR	sChat[1024];
	ar.ReadString( sChat, 1024 );

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __JEFF_9_20
#if __VER >= 12 // __LORD
		int nText	= pUser->GetMuteText();
		if(  nText )
		{
			pUser->AddDefinedText( nText );
			return;
		}
#else	// __LORD
		if( pUser->IsMute() )
			return;
#endif	// __LORD
#endif	// __JEFF_9_20

		if( !( pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_FONTEDIT)))
			ParsingEffect( sChat, strlen(sChat) );

		RemoveCRLF( sChat );

		CChatting* pChatting = g_ChattingMng.GetChttingRoom( pUser->m_idChatting );
		if( pChatting )
		{
			int nFind = pChatting->FindChattingMember( pUser->m_idPlayer );
			if( nFind != -1 )
			{
				CUser* pUsertmp;
				for( int i = 0 ; i < pChatting->GetChattingMember() ; ++i )
				{
					pUsertmp	= (CUser*)prj.GetUserByID( pChatting->m_idMember[i] );
					if( IsValidObj( pUsertmp ) )
						pUsertmp->AddChatting( pUser->m_idPlayer, sChat );
				}
			}
			else
			{
				// Ã¤ÆÃ¸â¹ö°¡ ¾Æ´Ô
				pUser->m_idChatting = 0;
				pUser->AddDeleteChatting();
			}
		}
		else
		{
			// Ã¤ÆÃ¹æÀÌ ¾øÀ½.
			pUser->m_idChatting = 0;
			pUser->AddDeleteChatting();
		}

	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnOpenChattingRoom( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{

		CChatting* pChatting	= g_ChattingMng.GetChttingRoom( pUser->m_idChatting );
		if( pChatting )
		{
			pChatting->m_bState		= TRUE;
			CUser* pUsertmp;
			for( int i = 0 ; i < pChatting->GetChattingMember() ; ++i )
			{
				pUsertmp	= (CUser*)prj.GetUserByID( pChatting->m_idMember[i] );
				if( IsValidObj( pUsertmp ) && pUser->m_idPlayer != pUsertmp->m_idPlayer )
					pUsertmp->AddChttingRoomState( pChatting->m_bState );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnCloseChattingRoom( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{

		CChatting* pChatting = g_ChattingMng.GetChttingRoom( pUser->m_idChatting );
		if( pChatting )
		{
			pChatting->m_bState = FALSE;
			CUser*			pUsertmp;
			
			for( int i = 0 ; i < pChatting->GetChattingMember() ; ++i )
			{
				pUsertmp	= (CUser*)prj.GetUserByID( pChatting->m_idMember[i] );
				if( IsValidObj( pUsertmp ) && pUser->m_idPlayer != pUsertmp->m_idPlayer )
				{
					pUsertmp->AddChttingRoomState( pChatting->m_bState );
				}						
			}
		}

	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnCommonPlace( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
//		BYTE nType;
//		ar >> nType;
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::QueryDestroyPlayer( DPID dpidCache, DPID dpidSocket, DWORD dwSerial, u_long idPlayer )
{
#ifdef __SYSSECURITY
try{
#endif
	BEFORESENDSOLE( ar, PACKETTYPE_QUERY_DESTROY_PLAYER, dpidSocket );
	ar << dwSerial;
	ar << idPlayer;
	SEND( ar, this, dpidCache );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnSetNaviPoint( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	NaviPoint nv;
	OBJID objidTarget;
	ar >> nv.Pos >> objidTarget;

	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( objidTarget == NULL_ID )
		{
			CParty* pParty	= g_PartyMng.GetParty( pUser->m_idparty );
			if( pParty )
			{
				for( int i = 0 ; i < pParty->GetSizeofMember() ; ++i )
				{
					CUser* pUsertmp = (CUser *)prj.GetUserByID( pParty->GetPlayerId( i ) );
					if( IsValidObj( pUsertmp ) )
					{
						pUsertmp->AddSetNaviPoint( nv, pUser->GetId(), pUser->GetName( TRUE ) );
					}
				}
			}
		}
		else
		{
			CUser* pUsertmp	= prj.GetUser( objidTarget );
			if( IsValidObj( pUsertmp ) )
			{
				pUser->AddSetNaviPoint( nv, pUser->GetId(), pUser->GetName( TRUE ) );
				pUsertmp->AddSetNaviPoint( nv, pUser->GetId(), pUser->GetName( TRUE ) );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGameMasterWhisper( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CHAR	sPlayerFrom[MAX_PLAYER], lpString[260], szChat[1024];
	ar.ReadString( sPlayerFrom, MAX_PLAYER );
	ar.ReadString( lpString, 260 );

	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{	
		sprintf( szChat, "%s -> %s", sPlayerFrom, lpString );
		g_dpDBClient.SendLogGamemaChat( pUser, szChat );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
/*
#ifdef __S0114_RELOADPRO
void CDPSrvr::SendReloadProject( DPID dpidCache, DPID dpidUser )
{
//	BEFORESENDSOLE( ar1, PACKETTYPE_RELOAD_PROJECT, dpidUser );
//	SEND( ar1, &g_DPSrvr, dpidCache );
}
#endif // __S0114_RELOADPRO
*/
// Çö»ó±Ý °É±â ÆÐÅ¶ 
void CDPSrvr::OnNWWantedGold( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int		nGold;
	char	szMsg[WANTED_MSG_MAX + 1];

	ar >> nGold;
	ar.ReadString( szMsg, WANTED_MSG_MAX + 1 );

	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	if( pUser->m_idMurderer == 0 )		// ³ª¸¦ Á×ÀÎÀÚ°¡ ¾ø¾úÀ¸¸é Çö»ó±ÝÀ» °É ¼ö ¾ø´Ù.
		return;

	if( szMsg[0] == '\0' )
		return;
	
	if( strlen(szMsg) > WANTED_MSG_MAX )
		return;

	if( nGold < MIN_INPUT_REWARD || nGold > MAX_INPUT_REWARD )			// Çö»ó±ÝÀº ÃÖ¼Ò 1000ÆÐ³Ä¿¡¼­ ÃÖ´ë 2¾ï ÆÐ³Ä±îÁö °É ¼ö ÀÖ´Ù. 
		return;

	int nTax = MulDiv( nGold, 10, 100 );					// °Ç Çö»ó±ÝÀÇ 10%´Â ¼ö¼ö·á·Î Áö±ÞµÈ´Ù. 

	if( pUser->GetGold() >= (nGold + nTax) ) 
		pUser->AddGold( -(nGold + nTax) );
	else
		return;

#if __VER >= 11 // __SYS_PLAYER_DATA
	const char* lpszPlayer	= CPlayerDataCenter::GetInstance()->GetPlayerString( pUser->m_idMurderer );
#else	// __SYS_PLAYER_DATA
	LPCSTR lpszPlayer = prj.GetPlayerString( pUser->m_idMurderer );
#endif	// __SYS_PLAYER_DATA
	if( lpszPlayer == NULL )
		lpszPlayer = "";
	g_DPCoreClient.SendWCWantedGold( lpszPlayer, pUser->m_idMurderer, nGold, szMsg );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


// Çö»ó±Ý ¸®½ºÆ® ¿äÃ» ÆÐÅ¶
void CDPSrvr::OnNWWantedList( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	{
		BEFORESENDSOLE( out, PACKETTYPE_WN_WANTED_LIST, pUser->m_Snapshot.dpidUser );

		CWantedListSnapshot& wantedListSnapshot = CWantedListSnapshot::GetInstance();
		wantedListSnapshot.Write( out );

		SEND( out, this, dpidCache );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnNWWantedName( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	LPCSTR lpszPlayer = "";
	if( pUser->m_idMurderer )		
	{
#if __VER >= 11 // __SYS_PLAYER_DATA
		lpszPlayer	= CPlayerDataCenter::GetInstance()->GetPlayerString( pUser->m_idMurderer );
#else	// __SYS_PLAYER_DATA
		lpszPlayer = prj.GetPlayerString( pUser->m_idMurderer );
#endif	// __SYS_PLAYER_DATA
		if( lpszPlayer == NULL )
			lpszPlayer	= "";
	}
	
	{
		BEFORESENDSOLE( ar, PACKETTYPE_WN_WANTED_NAME, pUser->m_Snapshot.dpidUser );
		ar.WriteString( lpszPlayer );
		SEND( ar, this, dpidCache );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


// Çö»ó¹ü ÀÚ¼¼ÇÑÁ¤º¸ ¿äÃ» ÆÐÅ¶ 
void CDPSrvr::OnNWWantedInfo( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	char szPlayer[64];
	ar.ReadString( szPlayer, 64 );

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	CWantedListSnapshot& wantedListSnapshot = CWantedListSnapshot::GetInstance();
	int nIndex = wantedListSnapshot.GetPlayerIndex( szPlayer );
	if( nIndex < 0 )
		return;

	{
		int nGold = REQ_WANTED_GOLD;
		if( pUser->GetGold() >= nGold ) 
		{
			D3DXVECTOR3 vPos( 0.0f, 0.0f, 0.0f );		// Çö»ó¹üÀÇ À§Ä¡ 
			BYTE		byOnline = 0;					// 1 ÀÌ¸é online
			DWORD		dwWorldID = 0;
			LPCTSTR		lpszWorld = "";

#if __VER >= 11 // __SYS_PLAYER_DATA
			u_long idPlayer		= CPlayerDataCenter::GetInstance()->GetPlayerId( szPlayer );
#else	// __SYS_PLAYER_DATA
			u_long idPlayer = prj.GetPlayerID( szPlayer );
#endif	// __SYS_PLAYER_DATA
			CUser* pTarget	= g_UserMng.GetUserByPlayerID( idPlayer );	
			if( IsValidObj(pTarget) && pTarget->GetWorld() )
			{
				vPos      = pTarget->GetPos();
				byOnline  = 1;
				dwWorldID = pTarget->GetWorld()->GetID();
				lpszWorld = pTarget->GetWorld()->m_szWorldName;

				pUser->AddGold( -nGold );
			}

			pUser->AddWantedInfo( vPos, byOnline, dwWorldID, lpszWorld );
		} 
		else
		{
			pUser->AddDefinedText( TID_GAME_LACKMONEY, "" );	// ÀÎº¥¿¡ µ·ÀÌºÎÁ·
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnReqLeave( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	if( pUser->m_dwLeavePenatyTime == 0 )	// Æä³ÎÆ¼ Å¸ÀÓÀ» ¼¼ÆÃÇÑ ÀûÀÌ ¾ø´Â°¡?
		pUser->m_dwLeavePenatyTime = ::timeGetTime() + TIMEWAIT_CLOSE * 1000;	//  ¼¼ÆÃ 
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnStateMode( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwStateMode;
	BYTE nFlag;
	ar >> dwStateMode;
	ar >> nFlag;


	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj(pUser) )
	{	
		if( pUser->IsStateMode( dwStateMode ) )
		{
			if( nFlag == STATEMODE_BASEMOTION_CANCEL )
			{
				pUser->SetStateNotMode( STATE_BASEMOTION_MODE, STATEMODE_BASEMOTION_CANCEL );
				pUser->m_nReadyTime = 0;
				pUser->m_dwUseItemId = 0;
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// ºÎÈ°Ãë¼Ò
void CDPSrvr::OnResurrectionCancel( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj(pUser) && pUser->m_Resurrection_Data.bUseing )
	{	
		pUser->m_Resurrection_Data.bUseing = FALSE;
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// »ç¿ëÀÚ°¡ OKÇÏ¸é ºÎÈ°À» ¾²°Ô ÇÑ´Ù
void CDPSrvr::OnResurrectionOK( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );

	// ¼­¹ö¿¡¼­ ºÎÈ°¸ðµåÀÎ°¡??
	if( IsValidObj(pUser) && pUser->m_Resurrection_Data.bUseing )
	{	
		if( pUser->IsDie() == FALSE )
		{
			pUser->m_Resurrection_Data.bUseing = FALSE;
			return;
		}
		// ¾à°£ÀÇ ¿¡³ÊÁö¸¦ Ã¤¿öÁÖÀÚ
		if( pUser->GetType() == OT_MOVER )	// Å¸°ÙÀÌ ¹«¹öÀÏ¶§¸¸.
		{		
			RESURRECTION_DATA* pData = &(((CMover *)pUser)->m_Resurrection_Data);
			CUser* pSrc	= (CUser*)prj.GetUserByID( pData->dwPlayerID );

			if( IsValidObj(pSrc) )
			{
				// ºÎÈ° SFXÈ¿°ú
				g_UserMng.AddCreateSfxObj( pUser, XI_SKILL_ASS_HEAL_RESURRECTION01 );
				
				// ºÎÈ°ÇÏ±â
				g_UserMng.AddHdr( pUser, SNAPSHOTTYPE_RESURRECTION );
				pUser->m_pActMover->SendActMsg( OBJMSG_RESURRECTION );
				pUser->m_Resurrection_Data.bUseing = FALSE;
				
				pUser->ApplyParam( (CMover *)pSrc, pData->pSkillProp, pData->pAddSkillProp, TRUE , 0 );
				
				if( pData->pAddSkillProp->dwDestParam2 == DST_RECOVERY_EXP )
					pUser->SubDieDecExp(TRUE, pData->pAddSkillProp->nAdjParamVal2 );	// ºÎÈ°ÀÌ µÇ¸é¼­ °âÄ¡°¡ Á¶±Ý ±ðÀÓ.			
			}	
			else
				pUser->m_Resurrection_Data.bUseing = FALSE;

		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnChangeMode( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nFlag;
	DWORD dwMode;
	ar >> dwMode;
	ar >> nFlag;
	
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj(pUser) )
	{	
		switch( nFlag )
		{
		case 0:	// ÀÚµ¿ PK ON
			pUser->SetMode( FREEPK_MODE );
			break;
		case 1:	// ÀÚµ¿ PK OFF
			pUser->SetNotMode( FREEPK_MODE );
			break;
		case 2:	// ÀÚµ¿ PVP ON
			pUser->SetMode( PVPCONFIRM_MODE );
			break;
		case 3:	// ÀÚµ¿ PVP OFF
			pUser->SetNotMode( PVPCONFIRM_MODE );
			break;
		}
		g_UserMng.AddModifyMode( pUser );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQuerySetPlayerName( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
// II_SYS_SYS_SCR_CHANAM
	DWORD dwData;
	char lpszPlayer[MAX_PLAYER]	= { 0, };

	ar >> dwData;
	ar.ReadString( lpszPlayer, MAX_PLAYER );

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __QUIZ
		if( pUser->GetWorld() && pUser->GetWorld()->GetID() == WI_WORLD_QUIZ )
			return;
#endif // __QUIZ
#ifdef __RULE_0615
		if( prj.IsInvalidName( lpszPlayer ) || prj.IsAllowedLetter( lpszPlayer ) == FALSE )
			pUser->AddDiagText( prj.GetText( TID_DIAG_0020 ) ); 
		prj.Formalize( lpszPlayer );
#endif	// __RULE_0615

#ifdef __S_SERVER_UNIFY
		if( pUser->m_bAllAction )
#endif // __S_SERVER_UNIFY
		{
			WORD wId	= LOWORD( dwData );
			WORD wMode	= HIWORD( dwData );
			if( (short)wId >= 0 )
			{
				CItemElem* pItemElem = (CItemElem*)pUser->GetItemId( wId );
				if( IsUsableItem( pItemElem ) && pItemElem->m_dwItemId == II_SYS_SYS_SCR_CHANAM && pItemElem->m_bQuery == FALSE )
				{
					pItemElem->m_bQuery	= TRUE;
					g_dpDBClient.SendQuerySetPlayerName( pUser->m_idPlayer, lpszPlayer, dwData );
				}
			}
		}
#ifdef __S_SERVER_UNIFY
		else
		{
			g_dpDBClient.SendQuerySetPlayerName( pUser->m_idPlayer, lpszPlayer, dwData );
		}
#endif // __S_SERVER_UNIFY
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQuerySetGuildName( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nId;
	char lpszGuild[MAX_G_NAME]	= { 0, };

	ar >> nId;
	ar.ReadString( lpszGuild, MAX_G_NAME );

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __RULE_0615
		if( prj.IsInvalidName( lpszGuild ) || prj.IsAllowedLetter( lpszGuild ) == FALSE )
			pUser->AddDiagText( prj.GetText( TID_DIAG_0020 ) ); 
#endif	// __RULE_0615

#ifdef __S_SERVER_UNIFY
		if( pUser->m_bAllAction )
#endif // __S_SERVER_UNIFY
		{
			CItemElem* pItemElem = (CItemElem*)pUser->GetItemId( nId );
			if( IsUsableItem( pItemElem ) && pItemElem->m_bQuery == FALSE )
			{
				pItemElem->m_bQuery	= TRUE;
				g_DPCoreClient.SendQuerySetGuildName( pUser->m_idPlayer, pUser->m_idGuild, lpszGuild, nId );
			}
		}
#ifdef __S_SERVER_UNIFY
		else
		{
			g_DPCoreClient.SendQuerySetGuildName( pUser->m_idPlayer, pUser->m_idGuild, lpszGuild, nId );
		}
#endif // __S_SERVER_UNIFY
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::PutCreateItemLog( CUser* pUser, CItemElem* pItemElem, const char* szAction, const char* recv )
{
#ifdef __SYSSECURITY
try{
#endif
	LogItemInfo logitem;
	logitem.Action		= szAction;
	logitem.SendName = pUser->GetName();
	logitem.RecvName = recv;
	logitem.WorldId = pUser->GetWorld()->GetID();
	logitem.Gold = pUser->GetGold();
	logitem.Gold2 = 0;
	logitem.ItemNo = pItemElem->GetSerialNumber();
	//logitem.ItemName = pItemElem->GetProp()->szName;
	_stprintf( logitem.szItemName, "%d", pItemElem->GetProp()->dwID );
	logitem.itemNumber = pItemElem->m_nItemNum;
	logitem.nAbilityOption = 0;
	logitem.Gold_1 = 0;
	logitem.nItemResist = pItemElem->m_bItemResist;
	logitem.nResistAbilityOption = pItemElem->m_nResistAbilityOption;
	logitem.Negudo		= 100;
	OnLogItem( logitem );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// Å¬¶ó·ÎºÎÅÍ Å»Ãâ¿äÃ»ÀÌ µé¾î¿È
void CDPSrvr::OnDoEscape( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ItemProp* pItemProp = prj.GetItemProp( II_CHR_SYS_SCR_ESCAPEBLINKWING );
		if( pItemProp )
		{
			if( !pUser->IsSMMode( SM_ESCAPE ) )
				pUser->DoUseItemVirtual( II_CHR_SYS_SCR_ESCAPEBLINKWING, FALSE );
			else
				pUser->AddDefinedText( TID_GAME_STILLNOTUSE );		
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnCheering( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objid;
	ar >> objid;

	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->GetId() == objid )
			return;

		CMover* pTarget		= prj.GetMover( objid );
		if( IsValidObj( pTarget ) && pTarget->GetType() == OT_MOVER && pTarget->IsPlayer() )
		{
			DWORD dwTickCount	= GetTickCount();
			if( pUser->m_nCheerPoint <= 0 )
			{
				pUser->AddDefinedText( TID_CHEER_NO1, "%d", (pUser->m_dwTickCheer - dwTickCount) / 60000 );
				return;
			}

			if( pUser->m_nCheerPoint == MAX_CHEERPOINT )
				pUser->SetCheerParam( pUser->m_nCheerPoint - 1, dwTickCount, TICK_CHEERPOINT );
			else
				pUser->SetCheerParam( pUser->m_nCheerPoint - 1, dwTickCount, pUser->m_dwTickCheer - dwTickCount );

			FLOAT fAngle = GetDegree(pTarget->GetPos(), pUser->GetPos());
			pUser->SetAngle(fAngle);

			if( pTarget->GetSex() == pUser->GetSex() )
			{
				((CUser*)pTarget)->AddDefinedText( TID_CHEER_MESSAGE3, "%s", pUser->GetName() );
				pUser->SendActMsg( OBJMSG_MOTION, MTI_CHEERSAME, ANILOOP_1PLAY );
			}
			else
			{
				((CUser*)pTarget)->AddDefinedText( TID_CHEER_MESSAGE4, "%s", pUser->GetName() );
				pUser->SendActMsg( OBJMSG_MOTION, MTI_CHEEROTHER, ANILOOP_1PLAY );
			}

			g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_CHEERSENDEFFECT );
			g_UserMng.AddCreateSfxObj(pTarget, XI_CHEERRECEIVEEFFECT );


			CMover* pSrc = (CMover*)pUser ;
			g_UserMng.AddMoverBehavior( pSrc, pSrc->GetPos(), pSrc->m_pActMover->m_vDelta,
				pSrc->GetAngle(), pSrc->m_pActMover->GetState(), pSrc->m_pActMover->GetStateFlag(), 
				pSrc->m_dwMotion, pSrc->m_pActMover->m_nMotionEx, pSrc->m_pModel->m_nLoop, pSrc->m_dwMotionOption, g_TickCount.GetTickCount(), TRUE );

			ItemProp *pItemProp = prj.GetItemProp( II_CHEERUP ); // ÀÀ¿ø ¾ÆÀÌÅÛ
			if( pItemProp )
				pTarget->DoApplySkill( pTarget, pItemProp, NULL );
		}
		else
		{
			pUser->AddDefinedText( TID_CHEER_NO2, "" );	
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryEquip( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objid;
	ar >> objid;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CUser* pUsertmp		= prj.GetUser( objid );
		if( IsValidObj( pUsertmp ) )
		{
			
			if( pUsertmp->IsMode( EQUIP_DENIAL_MODE ) && pUser->IsAuthHigher( AUTH_GAMEMASTER ) == FALSE )
			{
				pUser->AddDefinedText( TID_DIAG_0088 );
				return;
			}
			pUser->AddQueryEquip( pUsertmp );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryEquipSetting( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BOOL bAllow;
	ar >> bAllow;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( bAllow )
			pUser->SetNotMode( EQUIP_DENIAL_MODE );
		else
			pUser->SetMode( EQUIP_DENIAL_MODE );
		g_UserMng.AddModifyMode( pUser );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#if __VER >= 12 // __UPDATE_OPT
void CDPSrvr::OnOptionEnableRenderMask( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		BOOL bEnable;
		ar >> bEnable;
		if( bEnable )
			pUser->SetNotMode( MODE_OPTION_DONT_RENDER_MASK );
		else
			pUser->SetMode( MODE_OPTION_DONT_RENDER_MASK );
		g_UserMng.AddModifyMode( pUser );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __UPDATE_OPT

void CDPSrvr::OnReturnScroll( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nSelect;
	ar >> nSelect;
	if( nSelect < -1 || nSelect > 2 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == FALSE )
		return;

	if( nSelect >= 0 )
	{
		static char* szPos[] = { "flaris",	"saintmorning",	"darkon" };
		pUser->m_lpszVillage = szPos[nSelect];
		pUser->AddReturnScroll();	//ÀÀ´äÀ» º¸³»¸é '±ÍÈ¯ÀÇ µÎ·ç¸¶¸®'¾ÆÀÌÅÛÀ» »ç¿ëÇÑ´Ù.	
	}
	else
	{
		// ÀúÀåµÈ À§Ä¡·Î µ¹¾Æ°¡±â 
		if( pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_RETURN ) )
			pUser->DoUseItemVirtual( II_SYS_SYS_SCR_RETURN, TRUE );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnEndSkillQueue( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
		pUser->m_playTaskBar.OnEndSkillQueue( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryPostMail( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	char lpszReceiver[MAX_PLAYER]	= { 0, };
	char lpszTitle[MAX_MAILTITLE]	= { 0, };
	char lpszText[MAX_MAILTEXT]		= { 0, };
	BYTE nItem;
	short nItemNum;
	int nGold;

	ar >> nItem >> nItemNum;
	ar.ReadString( lpszReceiver, MAX_PLAYER );
	
	ar >> nGold;
	ar.ReadString( lpszTitle, MAX_MAILTITLE );
	ar.ReadString( lpszText, MAX_MAILTEXT );

	DWORD nPostGold = 100;

	if( ::GetLanguage() != LANG_KOR )
		nPostGold = 500;
					
	if( nItem < 0 || nGold < 0 || ( nGold + nPostGold ) <= 0 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif		
		//raiders.2006.11.27
		if( pUser->m_vtInfo.GetOther() )	// °Å·¡ÁßÀÎ ´ë»óÀÌ ÀÖÀ¸¸é?
			return;
		if( pUser->m_vtInfo.VendorIsVendor() )		// ³»°¡ ÆÈ°í ÀÖÀ¸¸é?
			return;
		if( pUser->m_bBank )				// Ã¢°í¸¦ ¿­°í ÀÖÀ¸¸é?
			return;
#ifdef __S_SERVER_UNIFY
		if( pUser->m_bAllAction == FALSE )
			return;
#endif // __S_SERVER_UNIFY
		//--
#if __VER >= 11 // __SYS_PLAYER_DATA
		u_long idReceiver	= CPlayerDataCenter::GetInstance()->GetPlayerId( lpszReceiver );
#else	// __SYS_PLAYER_DATA
		u_long idReceiver	= prj.GetPlayerID( lpszReceiver );
#endif	// __SYS_PLAYER_DATA
		if( idReceiver > 0 )
		{
#if __VER >= 11 // __SYS_PLAYER_DATA
			if( CPlayerDataCenter::GetInstance()->GetPlayerId( (char*)pUser->GetName() ) == idReceiver )
#else	// __SYS_PLAYER_DATA
			if( prj.GetPlayerID( pUser->GetName() ) == idReceiver )
#endif	// __SYS_PLAYER_DATA
			{
				pUser->AddDiagText(prj.GetText(TID_GAME_MSGSELFSENDERROR));
				return;
			}

			if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_POST, pUser->GetWorld(), pUser->GetPos() ) )
			{
				return;
			}
			CMailBox* pMailBox	= CPost::GetInstance()->GetMailBox( idReceiver );
			if( pMailBox && pMailBox->size() >= MAX_MAIL )
			{
				pUser->AddDefinedText( TID_GAME_MAILBOX_FULL, "%s", lpszReceiver );
				return;
			}

			CItemElem* pItemElem	= pUser->m_Inventory.GetAtId( nItem );
			if( pItemElem )
			{
				if( IsUsableItem( pItemElem ) == FALSE )
				{
					pUser->AddDiagText( prj.GetText( TID_GAME_CANNOT_POST ) );
					return;
				}
				if( pUser->m_Inventory.IsEquip( pItemElem->m_dwObjId ) )
				{
					pUser->AddDiagText( prj.GetText( TID_GAME_CANNOT_POST ) );
					return;
				}
				if( pItemElem->IsQuest() )
				{
					pUser->AddDiagText( prj.GetText( TID_GAME_CANNOT_POST ) );
					return;
				}
				if( pItemElem->IsBinds() )
				{
					pUser->AddDiagText( prj.GetText( TID_GAME_CANNOT_POST ) );
					return;
				}
				if( pUser->IsUsing( pItemElem ) )
				{
					pUser->AddDiagText( prj.GetText( TID_GAME_CANNOT_DO_USINGITEM ) );
					return;
				}
				ItemProp* pProp	= pItemElem->GetProp();
				if( pProp->dwItemKind3 == IK3_CLOAK && pItemElem->m_idGuild != 0 )
				{
					pUser->AddDiagText( prj.GetText( TID_GAME_CANNOT_POST ) );
					return;
				}

//				if( pItemElem->m_dwItemId == II_RID_RID_BOR_EVEINSHOVER || pItemElem->m_dwItemId == II_RID_RID_BOR_LADOLF )
//				{
//					pUser->AddDiagText( prj.GetText( TID_GAME_CANNOT_POST ) );
//					return;
//				}
				if( pProp->dwParts == PARTS_RIDE && pProp->dwItemJob == JOB_VAGRANT )
				{
					pUser->AddDiagText( prj.GetText( TID_GAME_CANNOT_POST ) );
					return;
				}

				if( nItemNum <= 0 )			// hacking
					return;
				if( pItemElem->m_nItemNum < nItemNum )
					nItemNum	= pItemElem->m_nItemNum;
				if( pItemElem->IsCharged() )
				{
					pUser->AddDiagText( prj.GetText( TID_GAME_CANNOT_POST ) );
					return;
				}
			}
/*********************************CHECK POST MAIL SEND AGAIN*****************************************/
#ifdef __SECURITY_FIXES
			if( (UINT)pUser->GetGold() < (UINT)( ( nPostGold + nGold ) ) )
			{
				pUser->AddDiagText( prj.GetText( TID_GAME_LACKMONEY ) );
				return;
			}

			pUser->AddGold( (int)( (UINT)( nPostGold + nGold ) * (-1) ), TRUE );	// »ç¿ë·á Áö±Þ
#else // __SECURITY_FIXES
			if( pUser->GetGold() < (int)( ( nPostGold + nGold ) ) || nGold > 2000000000) //overflow.
			{
				pUser->AddDiagText( prj.GetText( TID_GAME_LACKMONEY ) );
				return;
			}

			pUser->AddGold( (int)( (int)( nPostGold + nGold ) * (-1) ), TRUE );	// »ç¿ë·á Áö±Þ
#endif // __SECURITY_FIXES			
			CItemElem	itemElem;
			if( pItemElem )
			{
				itemElem	= *pItemElem;
				itemElem.m_nItemNum		= nItemNum;
				pUser->RemoveItem( (BYTE)pItemElem->m_dwObjId, nItemNum );
				CWorld* pWorld	= pUser->GetWorld();
				if( pWorld )
#ifdef __LAYER_1015
					g_dpDBClient.SavePlayer( pUser, pWorld->GetID(), pUser->GetPos(), pUser->GetLayer() );
#else	// __LAYER_1015
					g_dpDBClient.SavePlayer( pUser, pWorld->GetID(), pUser->GetPos() );
#endif	// __LAYER_1015
			}

// 			//	BEGINTEST
// 			Error( "OnQueryPostMail  Receiver[%d] Sender[%d]", idReceiver, pUser->m_idPlayer );

			g_dpDBClient.SendQueryPostMail( idReceiver, pUser->m_idPlayer, itemElem, nGold, lpszTitle, lpszText );
		}
		else
		{
			// input name is wrong
			pUser->AddDiagText(prj.GetText(TID_MAIL_UNKNOW));
		}
	}
	else
	{
// 		//	BEGINTEST
// 		Error( "OnQueryPostMail  pUser == NULL [%d]", dpidUser );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryRemoveMail( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long nMail;
	ar >> nMail;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif		
		CMailBox* pMailBox = CPost::GetInstance()->GetMailBox( pUser->m_idPlayer );
		if( pMailBox != NULL )
		{
			CMail* pMail = pMailBox->GetMail( nMail );
			if( pMail != NULL )
			{
				g_dpDBClient.SendQueryRemoveMail( pUser->m_idPlayer, nMail );
			}
			else
			{
				Error( "CDPSrvr::OnQueryRemoveMail - Invalid nMail. idReceiver : %07d, nMail :[%d]", pUser->m_idPlayer, nMail );
			}
		}
		else
		{
			Error( "CDPSrvr::OnQueryRemoveMail - Invalid pMailBox. idReceiver : %07d, nMail :[%d]", pUser->m_idPlayer, nMail );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryGetMailItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long nMail;
	ar >> nMail;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif	
		
		
		CMailBox* pMailBox	= CPost::GetInstance()->GetMailBox( pUser->m_idPlayer );
		if( pMailBox )
		{
			CMail* pMail = pMailBox->GetMail(nMail);
			if( pMail && pMail->m_pItemElem )
			{
				if( pUser->m_Inventory.GetEmptyCount() < 1 )
				{
					pUser->AddDiagText(  prj.GetText( TID_GAME_LACKSPACE ) );
					return;
				}
				// ±âº» º¸°üÀÏ¼ö Áö³µ´ÂÁö¸¦ °Ë»çÇÏ¿© º¸°ü·á ºÎ°úÇÑ´Ù.
				int nDay = 0;
				DWORD dwTime = 0;
				pMail->GetMailInfo( &nDay, &dwTime );

				// ±âº» º¸°üÀÏ¼ö°¡ Áö³µ´Ù!!!
				if( (MAX_KEEP_MAX_DAY*24) - dwTime > (MAX_KEEP_BASIC_DAY*24) )
				{
					FLOAT fCustody = 0.0f;
					FLOAT fPay = 0.0f;
					fCustody = (FLOAT)( (FLOAT)( MAX_KEEP_MAX_DAY - MAX_KEEP_BASIC_DAY - nDay ) / (FLOAT)( MAX_KEEP_MAX_DAY - MAX_KEEP_BASIC_DAY ) );
					fPay = pMail->m_pItemElem->GetCost() * fCustody;
					if( fPay < 0.0f )
						fPay = 0.0f;

					if( (int)fPay > pUser->GetGold() )
					{
						pUser->AddDiagText( prj.GetText( TID_GAME_LACKMONEY ) );
						return;
					}
					pUser->AddGold( -((int)fPay) );
				}
			}
		}
		g_dpDBClient.SendQueryGetMailItem( pUser->m_idPlayer, nMail );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryGetMailGold( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long nMail;
	ar >> nMail;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif	
		CMailBox* pMailBox = CPost::GetInstance()->GetMailBox( pUser->m_idPlayer );
		if( pMailBox != NULL )
		{
			CMail* pMail = pMailBox->GetMail( nMail );
			if( pMail != NULL )
			{
				g_dpDBClient.SendQueryGetMailGold( pUser->m_idPlayer, nMail );
			}
			else
			{
				Error( "CDPSrvr::OnQueryGetMailGold - Invalid nMail. idReceiver : %07d, nMail :[%d]", pUser->m_idPlayer, nMail );
			}
		}
		else
		{
			Error( "CDPSrvr::OnQueryGetMailGold - Invalid pMailBox. idReceiver : %07d, nMail :[%d]", pUser->m_idPlayer, nMail );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryReadMail( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	u_long nMail;
	ar >> nMail;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif		
		CMailBox* pMailBox = CPost::GetInstance()->GetMailBox( pUser->m_idPlayer );
		if( pMailBox != NULL )
		{
			CMail* pMail = pMailBox->GetMail( nMail );
			if( pMail != NULL )
			{
				g_dpDBClient.SendQueryReadMail( pUser->m_idPlayer, nMail );
			}
			else
			{
				Error( "CDPSrvr::OnQueryReadMail - Invalid nMail. idReceiver : %07d, nMail :[%d]", pUser->m_idPlayer, nMail );
			}
		}
		else
		{
			Error( "CDPSrvr::OnQueryReadMail - Invalid pMailBox. idReceiver : %07d, nMail :[%d]", pUser->m_idPlayer, nMail );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryMailBox( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
// 	//	BEGINTEST
// 	Error( "OnQueryMailBox [%d]", dpidUser );

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );

	int	nClientReqCount	= 1;

	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif		
		if( pUser->CheckClientReq()== false )
		{
			nClientReqCount	= 1;
		}
		else
		{
			nClientReqCount	= pUser->GetCountClientReq();
		}

		CMailBox* pMailBox	= CPost::GetInstance()->GetMailBox( pUser->m_idPlayer );
		if( pMailBox )
		{
			switch( pMailBox->m_nStatus )
			{
				case CMailBox::data:	// µ¥ÀÌÅÍ°¡ µé¾îÀÖ´Â ¸ÞÀÏ ¹Ú½º¸é ¹Ù·Î »ç¿ëÀÚ Àü¼Û
					{
						if( nClientReqCount <= 1 )
						{
							pUser->AddMailBox( pMailBox );
						}
						else
						{
							g_dpDBClient.SendQueryMailBoxCount( pUser->m_idPlayer, pUser->GetCountClientReq() );
						}

// 						//	BEGINTEST
// 						Error( "OnQueryMailBox CMailBox::data [%d]", dpidUser );
					}
					break;
				case CMailBox::nodata:	// µ¥ÀÌÅÍ°¡ ¾ø´Â ¸ÞÀÏ ¹Ú½º¸é Æ®·£½º ¼­¹ö¿¡ Á¤º¸ ¿äÃ», »óÅÂ´Â ÀÐ´Â Áß
					{
						if( nClientReqCount >= 2 )
						{
							g_dpDBClient.SendQueryMailBoxCount( pUser->m_idPlayer, pUser->GetCountClientReq() );
						}
						else
						{
							g_dpDBClient.SendQueryMailBox( pUser->m_idPlayer );
						}

						pMailBox->m_nStatus		= CMailBox::read;
					}
					break;
				case CMailBox::read:	// µ¥ÀÌÅÍ¸¦ ¿äÃ»ÇÏ°í ´ë±âÇÏ´Â »óÅÂ¸é ¹«½Ã
					{
						if( nClientReqCount >= 2 )
						{
							g_dpDBClient.SendQueryMailBoxCount( pUser->m_idPlayer, pUser->GetCountClientReq() );
						}
// 						//	BEGINTEST
// 						Error( "OnQueryMailBox CMailBox::read [%d]", dpidUser );
					}
					break;
				default:
					{
// 						//	BEGINTEST
// 						Error( "OnQueryMailBox default [%d]", dpidUser );
					}
					break;
			}
		}
		else // ¿ùµå¼­¹ö¿¡ À¯ÀúÀÇ ¸ÞÀÏ¹Ú½º°¡ ¾ø´Ù. Æ®·£½º¿¡ ¿äÃ»
		{
			if( pUser->GetCheckTransMailBox() == FALSE )
			{
				g_dpDBClient.SendQueryMailBoxReq( pUser->m_idPlayer );
			}
			else
			{
				pUser->SendCheckMailBoxReq( FALSE );
			}
		}
	}
	else
	{
		Error( "CDPSrvr::OnQueryMailBox - Invalid User : %d", dpidUser );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGCApp( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE nState;
	ar >> nState;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
//		if(g_eLocal.GetState(EVE_NO_TRADE))
//		{
//		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR))
//		{		
//			pUser->AddText("Unauthorized Action.");
//			return;
//		}
//		}
#endif	
		CGuild *pGuild = pUser->GetGuild();

		// ±æµå°¡ ¾ø°Å³ª ±æµåÀåÀÌ ¾Æ´Ï¸é ½ÅÃ» ºÒ°¡
		if( pGuild == NULL || pGuild->IsMaster( pUser->m_idPlayer ) == FALSE )
		{
			pUser->AddDiagText( prj.GetText( TID_GAME_GUILDCOMBAT_NOT_GUILD_LEADER ) );
			return;
		}

		if( nState == GC_IN_WINDOW )
		{
			CGuild* pGuild	= g_GuildMng.GetGuild( pUser->m_idGuild );
			if( pGuild && pGuild->IsMaster( pUser->m_idPlayer ) )
			{
#if __VER >= 11 // __GUILD_COMBAT_1TO1
				// 1:1±æµå´ëÀü¿¡ ÀÔÂûÇÑ ±æµå´Â ÀÔÂû ºÒ°¡´ÉÇÏ´Ù.
				int nIndex = g_GuildCombat1to1Mng.GetTenderGuildIndexByUser( pUser );
				if( nIndex != NULL_ID )
				{
					pUser->AddDefinedText( TID_GAME_GUILDCOMBAT1TO1_ISGC1TO1TENDER );
					return;
				}
#endif // __GUILD_COMBAT_1TO1		
				pUser->AddGCWindow( g_GuildCombatMng.GetPrizePenya( 2 ), g_GuildCombatMng.GetRequstPenya( pUser->m_idGuild ), g_GuildCombatMng.m_nJoinPanya );
			}
		}
		else if( nState == GC_IN_APP )
		{
			DWORD dwPenya;
			ar >> dwPenya;
			g_GuildCombatMng.GuildCombatRequest( pUser, dwPenya );	// 
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnGCCancel( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
		g_GuildCombatMng.GuildCombatCancel( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnGCRequestStatus( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
		pUser->AddGCRequestStatus( g_GuildCombatMng.GetPrizePenya( 2 ), g_GuildCombatMng.vecRequestRanking );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnGCSelectPlayer( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BOOL bWindow;
	ar >> bWindow;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		// Ä³¸¯ÅÍ¸¦ ¼±ÅÃÇÒ¼ö ÀÖ´Â ½Ã°£ÀÎÁö °Ë»ç
		if( g_GuildCombatMng.m_nGCState != CGuildCombat::NOTENTER_COUNT_STATE ) 
		{
 			pUser->AddText( prj.GetText(TID_GAME_GUILDCOMBAT_CANNOT_MAKEUP) ); //Áö±ÝÀº ¸í´ÜÀÛ¼ºÀ» ÇÒ ¼ö ¾ø½À´Ï´Ù.		
			return;
		}

		// Ä³¸¯ÅÍ¸¦ ¼±ÅÃÇÒ¼ö ÀÖ´Â ±æµå ÀÎÁö °Ë»ç
		if( g_GuildCombatMng.IsRequestWarGuild( pUser->m_idGuild, FALSE ) == FALSE )
		{
			pUser->AddText( prj.GetText(TID_GAME_GUILDCOMBAT_CANNOT_MAKEUP_FAIL) );	//±æµå´ëÀü ÀÔÂûÀ» ÇÏÁö ¾Ê¾Ò°Å³ª ÃÖÁ¾ ¼±¹ß ±æµå¼øÀ§¿¡ µéÁö ¸øÇß½À´Ï´Ù.		
			return;
		}

		CGuild* pGuild	= g_GuildMng.GetGuild( pUser->m_idGuild );
		// Ä³¸¯ÅÍ¸¦ ¼±ÅÃÇÒ¼ö ÀÕ´Â°ÍÀº ¸¶½ºÅÍ¿Í Å·ÇÉ±ÞÀÌ´Ù.
		BOOL bMK = FALSE;
		if( pGuild )
		{
			CGuildMember* pGuildMember = pGuild->GetMember( pUser->m_idPlayer );
			if( pGuildMember )
			{
				if( pGuildMember->m_nMemberLv == GUD_KINGPIN || pGuildMember->m_nMemberLv == GUD_MASTER )
					bMK = TRUE;
			}
		}
		
		
		if( pGuild && bMK )
		{
			if( bWindow == FALSE )
			{
				// À©µµ¿ì ¸Þ¼¼Áö°¡ ¾Æ´Ï¹Ç·Î Settting
				int nSize;
				u_long uidPlayer, uidDefender;
				vector< u_long > vecSelectPlayer;
				BOOL bMasterOrKinpin = FALSE;
				BOOL bDefender = FALSE;
				BOOL bLevel = FALSE;
				BOOL bLogOut = FALSE;
				BOOL bGuildMember = FALSE;
				BOOL bMastertoDefender = FALSE;
				vecSelectPlayer.clear();
				ar >> uidDefender;
				ar >> nSize;
				if( nSize > g_GuildCombatMng.m_nMaxJoinMember )
					return;

				for( int i = 0 ; i < nSize ; ++i )
				{
					ar >> uidPlayer;
					vecSelectPlayer.push_back( uidPlayer );
					CUser* pUsertmp = g_UserMng.GetUserByPlayerID( uidPlayer );
					if( IsValidObj( pUsertmp ) )
					{
						CGuildMember* pGuildMember = pGuild->GetMember( uidPlayer );
						// ±æµåÀÇ ¸É¹ö
						if( pGuildMember )
						{
							// ¸¶½ºÅÍ°¡ ¸®½ºÆ®¿¡ ÀÖ´ÂÁö?
							if( pGuild->IsMaster( pUsertmp->m_idPlayer ) )
								bMasterOrKinpin = TRUE;
							// Å·ÇÉÀÌ ¸®½ºÆ®¿¡ ÀÖ´ÂÁö?
							if( pGuildMember->m_nMemberLv == GUD_KINGPIN )
								bMasterOrKinpin = TRUE;
							// µðÆæ´õ°¡ ¸®½ºÆ®¿¡ ÀÖ´ÂÁö?
							if( pUsertmp->m_idPlayer == uidDefender )
								bDefender = TRUE;
						}
					}
				}
				// ¸¶½ºÅÍ´Â µðÆæ´õ°¡ µÉ¼ö ¾øÀ½.
				if( 1 < nSize && pGuild->IsMaster( uidDefender ) )
					bMastertoDefender = TRUE;

				if( bMasterOrKinpin && bMastertoDefender == FALSE 
#ifndef _DEBUG
					&& bDefender
#endif // _DEBUG
					)
				{
					g_GuildCombatMng.SelectPlayerClear( pUser->m_idGuild );
					for( int veci = 0 ; veci < (int)( vecSelectPlayer.size() ) ; ++veci )
					{
						// ÃÖ´ë ÀÎ¿ø¼ö ÀÌ»óÀº ¾Èµé¾î°¡Áü.
						if( veci >= g_GuildCombatMng.m_nMaxJoinMember )
							break;

						u_long uidSelectPlayer = vecSelectPlayer[veci];
						CUser* pUsertmp = g_UserMng.GetUserByPlayerID( uidSelectPlayer );
						{
							if( IsValidObj( pUsertmp ) )
							{
								CGuildMember* pGuildMember = pGuild->GetMember( uidPlayer );
								// ±æµåÀÇ ¸É¹ö
								if( pGuildMember )
								{
									// ·¹º§ÀÌ 30ÀÌ»ó¸¸ Âü¿©°¡´É
							#ifdef __GW_EXTENDED
									if( 30 <= pUsertmp->GetLevel() && (pUsertmp->GetLevel() <= g_WorldMng.xLifeMaxLevel || g_WorldMng.xLifeMaxLevel == 0 ) )
							#else
									if( 30 <= pUsertmp->GetLevel() )
							#endif // __GW_EXTENDED 
									{
										g_GuildCombatMng.AddSelectPlayer( pUser->m_idGuild, uidSelectPlayer );
									}
								}
							}
						}						
					}
					g_GuildCombatMng.SetDefender( pUser->m_idGuild, uidDefender );			

					//WriteLog( "GuildCombat SelectPlayer GuildID=%d", pUser->m_idGuild );
				}
			}

			vector<CGuildCombat::__JOINPLAYER> vecSelectList;
			g_GuildCombatMng.GetSelectPlayer( pUser->m_idGuild, vecSelectList );
			pUser->AddGCSelectPlayerWindow( vecSelectList, g_GuildCombatMng.GetDefender(pUser->m_idGuild), bWindow, g_GuildCombatMng.IsRequestWarGuild(pUser->m_idGuild, FALSE) );
			if( bWindow == FALSE )
			{
				g_UserMng.AddGCGuildStatus( pUser->m_idGuild );
				g_UserMng.AddGCWarPlayerlist( pUser->m_idGuild );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnGCSelectMap( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nMap;
	ar >> nMap;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
		g_GuildCombatMng.SetSelectMap( pUser, nMap );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnGCJoin( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
//		if(g_eLocal.GetState(EVE_NO_TRADE))
//		{
//		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR))
//		{		
//			pUser->AddText("Unauthorized Action.");
//			return;
//		}
//		}
#endif		
		if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_GUILDWAR_JOIN, pUser->GetWorld(), pUser->GetPos() ) )
			return;
		g_GuildCombatMng.GuildCombatEnter( pUser );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnGCGetPenyaGuild( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CGuild *pGuild = pUser->GetGuild();		
		if( pGuild && pGuild->IsMaster( pUser->m_idPlayer ) )
		{
			// ½ÅÃ»±Ý¾× ¹× º¸»óÀÌ ÀÖ´Â°¡?
			__int64 nGetPenya = 0;
			BOOL bFind = FALSE;
			CGuildCombat::__GCRESULTVALUEGUILD ResultValueGuild;
			for( int veci = 0 ; veci < (int)( g_GuildCombatMng.m_GCResultValueGuild.size() ) ; ++veci )
			{
				ResultValueGuild = g_GuildCombatMng.m_GCResultValueGuild[veci];
				if( pGuild->m_idGuild == ResultValueGuild.uidGuild )
				{
					bFind = TRUE;
					nGetPenya = ResultValueGuild.nReturnCombatFee + ResultValueGuild.nReward;
					break;
				}
			}

			if( bFind )
			{
				__int64 nTotal = (__int64)pUser->GetGold() + nGetPenya;
				if( nGetPenya > INT_MAX || nTotal > INT_MAX )
					pUser->AddGCGetPenyaGuild( 3, nGetPenya );
				else
					g_dpDBClient.SendGCGetPenyaGuild( pUser->m_idPlayer, ResultValueGuild.nCombatID, ResultValueGuild.uidGuild );
			}
			else
			{
				pUser->AddGCGetPenyaGuild( 2, nGetPenya );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGCGetPenyaPlayer( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		// º¸»óÀÌ ÀÖ´Â°¡?
		__int64 nGetPenya = 0;
		BOOL bFind = FALSE;
		CGuildCombat::__GCRESULTVALUEPLAYER ResultValuePlayer;
		for( int veci = 0 ; veci < (int)( g_GuildCombatMng.m_GCResultValuePlayer.size() ) ; ++veci )
		{
			ResultValuePlayer = g_GuildCombatMng.m_GCResultValuePlayer[veci];
			if( pUser->m_idPlayer == ResultValuePlayer.uidPlayer )
			{
				bFind = TRUE;
				nGetPenya = ResultValuePlayer.nReward;
				break;
			}
		}

		if( bFind )
		{
			__int64 nTotal = (__int64)pUser->GetGold() + nGetPenya;
			if( nGetPenya > INT_MAX || nTotal > INT_MAX )
				pUser->AddGCGetPenyaPlayer( 2, nGetPenya );
			else
				g_dpDBClient.SendGCGetPenyaPlayer( pUser->m_idPlayer, ResultValuePlayer.nCombatID, ResultValuePlayer.uidGuild );
		}
		else
		{
			pUser->AddGCGetPenyaPlayer( 1, nGetPenya );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#if __VER < 8 // #ifndef __GUILDCOMBAT_85
void CDPSrvr::OnGCGetItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CGuild *pGuild = pUser->GetGuild();		
		if( pGuild && pGuild->IsMember( pUser->m_idPlayer ) )
		{
			if( pGuild->GetGuildId() != g_GuildCombatMng.m_uWinGuildId )
				return;

			if( g_GuildCombatMng.m_nItemPenya > pUser->GetGold() )
			{
				pUser->AddText( prj.GetText(TID_GAME_LACKMONEY) ); //Æä³Ä(µ·)°¡ ºÎÁ·ÇÕ´Ï´Ù.
				return;
			}

			if( g_GuildCombatMng.m_nGCState != CGuildCombat::WAR_CLOSE_STATE && g_GuildCombatMng.m_nGCState != CGuildCombat::WAR_TELEPORT_STATE )
			{
				pUser->AddText( prj.GetText(TID_GAME_GUILDCOMBAT_NOT_GETITEM) ); // ±æµå´ëÀü Áß¿¡´Â »ç¿ëÇÒ¼ö ¾ø½À´Ï´Ù.
				return;
			}

			// ´ëÀü »óÇ° Áö±Þ
			CItemElem itemElem;
			
			if( g_GuildCombatMng.m_nWinGuildCount == 1 )
				itemElem.m_dwItemId	= II_ARM_S_CLO_CLO_DRAGON1;		// ¿ë¸ÁÅä »ý¼º
			else if( g_GuildCombatMng.m_nWinGuildCount == 2 )
				itemElem.m_dwItemId	= II_ARM_S_CLO_CLO_DRAGON2;		// ¿ë¸ÁÅä »ý¼º
			else if( g_GuildCombatMng.m_nWinGuildCount == 3 )
				itemElem.m_dwItemId	= II_ARM_S_CLO_CLO_DRAGON3;		// ¿ë¸ÁÅä »ý¼º
			else if( g_GuildCombatMng.m_nWinGuildCount >= 4 )
				itemElem.m_dwItemId	= II_ARM_S_CLO_CLO_DRAGON4;		// ¿ë¸ÁÅä »ý¼º
			itemElem.m_nItemNum		= 1;
			itemElem.m_idGuild	= pGuild->m_idGuild;
			itemElem.SetSerialNumber();
			ItemProp* pItemProp		= itemElem.GetProp();
			if( pItemProp )
				itemElem.m_nHitPoint	= pItemProp->dwEndurance;
			else
				itemElem.m_nHitPoint	= 0;

			CTime tNextCombat = g_GuildCombatMng.GetNextGuildCobmatTime();
			itemElem.m_dwKeepTime = tNextCombat.GetTime();
			
			if( pUser->CreateItem( &itemElem ) )
			{
				LogItemInfo aLogItem;
				aLogItem.Action = "9";
				aLogItem.SendName = pUser->GetName();
				aLogItem.RecvName = "GUILDCOMBAT";
				aLogItem.WorldId = pUser->GetWorld()->GetID();
				aLogItem.Gold = pUser->GetGold();
				aLogItem.Gold2 = pUser->GetGold() - g_GuildCombatMng.m_nItemPenya;
				OnLogItem( aLogItem, &itemElem, 1 );		// why do not pass &itemElem as argument?
				pUser->AddGold( -g_GuildCombatMng.m_nItemPenya );	
			}
			else
			{
				pUser->AddDefinedText( TID_GAME_LACKSPACE, "" );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __VER < 8
void CDPSrvr::OnGCTele( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		PRegionElem pRgnElem = g_WorldMng.GetRevivalPos( WI_WORLD_MADRIGAL, "flaris" );
		if( pRgnElem )
			((CMover*)pUser)->REPLACE( g_uIdofMulti, WI_WORLD_MADRIGAL, D3DXVECTOR3( 6983.0f, 0.0f, 3330.0f ), REPLACE_NORMAL, nDefaultLayer );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnGCPlayerPoint( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
		pUser->AddGCPlayerPoint();
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnSummonFriend( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwData;
	char lpszPlayer[MAX_PLAYER]	= { 0, };
	
	ar >> dwData;
	ar.ReadString( lpszPlayer, MAX_PLAYER );

	if( strlen(lpszPlayer) >= MAX_NAME )
		return;
	
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
//		if(g_eLocal.GetState(EVE_NO_TRADE))
//		{
//		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR))
//		{		
//			pUser->AddText("Unauthorized Action.");
//			return;
//		}
//		}
#endif		
		int nState = pUser->GetSummonState();
		if( nState != 0 )
		{
			DWORD dwMsgId = 0;
			if( nState == 1 )	// °Å·¡Áß
				dwMsgId = TID_GAME_TRADE_NOTUSE;
			else if( nState == 2 ) // Á×À½
				dwMsgId = TID_GAME_DIE_NOTUSE;
			else if( nState == 3 ) // °³ÀÎ»óÁ¡ Áß
				dwMsgId = TID_GAME_VENDOR_NOTUSE;
			else if( nState == 4 ) // ÀüÅõÁß
				dwMsgId = TID_GAME_ATTACK_NOTUSE;
			else if( nState == 5 ) // ºñÇàÁß
				dwMsgId = TID_GAME_FLY_NOTUSE;
#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
			else if( nState == 6 ) // µà¾óÁß
				dwMsgId = TID_GAME_ATTACK_NOTUSE;
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma

			pUser->AddDefinedText( TID_GAME_STATE_NOTUSE, "\"%s\"", prj.GetText( dwMsgId ) );
			return;
		}

		WORD wId	= LOWORD( dwData );
		WORD wMode	= HIWORD( dwData );
		CItemElem* pItemElem = (CItemElem*)pUser->GetItemId( wId );
		if( IsUsableItem( pItemElem ) )
		{
			if( pItemElem->m_dwItemId != II_SYS_SYS_SCR_FRIENDSUMMON_A && pItemElem->m_dwItemId != II_SYS_SYS_SCR_FRIENDSUMMON_B )
				return;
			if( pItemElem->m_bQuery )
				return;

#if __VER >= 11 // __SYS_PLAYER_DATA
			CUser* pUsertmp = g_UserMng.GetUserByPlayerID( CPlayerDataCenter::GetInstance()->GetPlayerId( lpszPlayer ) );
#else	// __SYS_PLAYER_DATA
			CUser* pUsertmp = g_UserMng.GetUserByPlayerID( prj.GetPlayerID( lpszPlayer ) );
#endif	// __SYS_PLAYER_DATA
			if( IsValidObj( (CObj*)pUsertmp ) )
			{
				nState = pUsertmp->GetSummonState();
				if( nState != 0 )
				{
					DWORD dwMsgId = 0;
					if( nState == 1 )	// °Å·¡Áß
						dwMsgId = TID_GAME_TRADE_NOTUSE1;
					else if( nState == 2 ) // Á×À½
						dwMsgId = TID_GAME_DIE_NOTUSE1;
					else if( nState == 3 ) // °³ÀÎ»óÁ¡ Áß
						dwMsgId = TID_GAME_VENDOR_NOTUSE1;
					else if( nState == 4 ) // ÀüÅõÁß
						dwMsgId = TID_GAME_ATTACK_NOTUSE1;
					else if( nState == 5 ) // ºñÇàÁß
						dwMsgId = TID_GAME_FLY_NOTUSE1;
#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
					else if( nState == 6 ) // µà¾óÁß
						dwMsgId = TID_GAME_ATTACK_NOTUSE1;
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma
					
					pUser->AddDefinedText( TID_GAME_STATE_NOTUSE, "\"%s\"", prj.GetText( dwMsgId ) );
				}
				else if( pUser->m_idPlayer == pUsertmp->m_idPlayer )
				{
					pUser->AddDefinedText( TID_GAME_SUMMON_FRIEND_MY_NOUSE );
				}
				else if( prj.IsGuildQuestRegion( pUser->GetPos() ) )
				{
					pUser->AddDefinedText( TID_GAME_STATE_NOTUSE, "\"%s\"", prj.GetText( TID_GAME_EVENT_WORLD_NOTUSE ) );
				}
				else if( prj.IsGuildQuestRegion( pUsertmp->GetPos() ) )
				{
					pUser->AddDefinedText( TID_GAME_STATE_NOTUSE, "\"%s\"", prj.GetText( TID_GAME_EVENT_WORLD_NOTUSE1 ) );
				}
				else if( pUser->GetWorld()->GetID() != pUsertmp->GetWorld()->GetID()
#if __VER >= 14 // __INSTANCE_DUNGEON
						|| pUser->GetLayer() != pUsertmp->GetLayer()
#endif // __INSTANCE_DUNGEON
					)
				{
					CString strtmp;
					strtmp.Format( prj.GetText( TID_GAME_WORLD_NOTUSE ), pUser->GetWorld()->m_szWorldName, pUsertmp->GetWorld()->m_szWorldName );
					pUser->AddDefinedText( TID_GAME_STATE_NOTUSE, "\"%s\"", strtmp );
				}
#if __VER >= 13 // __RAINBOW_RACE
				else if( CRainbowRaceMng::GetInstance()->IsEntry( pUser->m_idPlayer )
						|| CRainbowRaceMng::GetInstance()->IsEntry( pUsertmp->m_idPlayer ) )
				{
					pUser->AddDefinedText( TID_GAME_RAINBOWRACE_NOTELEPORT );
					return;
				}
#endif // __RAINBOW_RACE
#ifdef __QUIZ
				else if( pUser->GetWorld()->GetID() == WI_WORLD_QUIZ 
						|| pUsertmp->GetWorld()->GetID() == WI_WORLD_QUIZ )
					pUser->AddDefinedText( TID_GAME_QUIZ_DO_NOT_USE );
						
#endif // __QUIZ
				else
				{
#ifdef __RT_1025
					if( pUsertmp->m_RTMessenger.IsBlock( pUser->m_idPlayer ) )
#else	//__RT_1025
					LPFRIEND pFriend	= pUsertmp->m_Messenger.GetFriend( pUser->m_idPlayer );
					if( pFriend && pFriend->dwState == FRS_BLOCK )
#endif	// __RT_1025
					{
						pUser->AddDefinedText( TID_ERROR_SUMMONFRIEND_NOUSER, "\"%s\"", lpszPlayer );
						return;
					}
					pItemElem->m_bQuery		= TRUE;
					pUsertmp->AddSummonFriendConfirm( pUser->GetId(), dwData, pUser->GetName(), pUser->GetWorld()->m_szWorldName );
					pUser->AddDefinedText( TID_GAME_SUMMONFRIEND_CONFIRM, "\"%s\"", lpszPlayer );
				}
			}
			else
			{
				pUser->AddDefinedText( TID_ERROR_SUMMONFRIEND_NOUSER, "\"%s\"", lpszPlayer );
			}
		}	
		else
		{
			ItemProp* pItemProp = prj.GetItemProp( II_SYS_SYS_SCR_FRIENDSUMMON_A );
			if( pItemProp )
				pUser->AddDefinedText( TID_ERROR_SUMMONFRIEND_NOITEM, "\"%s\" \"%s\"", pItemProp->szName, lpszPlayer );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnSummonFriendConfirm( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objid;
	DWORD dwData;

	ar >> objid >> dwData;
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CUser* pUsertmp = prj.GetUser( objid );
		if( IsValidObj( (CObj*)pUsertmp ) )
		{
			int nState = pUser->GetSummonState();
			if( nState != 0 )
			{
				DWORD dwMsgId = 0;
				if( nState == 1 )	// °Å·¡Áß
					dwMsgId = TID_GAME_TRADE_NOTUSE;
				else if( nState == 2 ) // Á×À½
					dwMsgId = TID_GAME_DIE_NOTUSE;
				else if( nState == 3 ) // °³ÀÎ»óÁ¡ Áß
					dwMsgId = TID_GAME_VENDOR_NOTUSE;
				else if( nState == 4 ) // ÀüÅõÁß
					dwMsgId = TID_GAME_ATTACK_NOTUSE;
				else if( nState == 5 ) // ºñÇàÁß
					dwMsgId = TID_GAME_FLY_NOTUSE;
#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
				else if( nState == 6 ) // µà¾óÁß
					dwMsgId = TID_GAME_ATTACK_NOTUSE;
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma
				
				pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK, "\"%s\"", prj.GetText( dwMsgId ) );
				pUsertmp->AddDefinedText( TID_GAME_STATE_NOTSUMMON, "\"%s\"", prj.GetText( dwMsgId + 1 ) );
				return;
			}

			nState = pUsertmp->GetSummonState();
			if( nState != 0 )
			{
				DWORD dwMsgId = 0;
				if( nState == 1 )	// °Å·¡Áß
					dwMsgId = TID_GAME_TRADE_NOTUSE1;
				else if( nState == 2 ) // Á×À½
					dwMsgId = TID_GAME_DIE_NOTUSE1;
				else if( nState == 3 ) // °³ÀÎ»óÁ¡ Áß
					dwMsgId = TID_GAME_VENDOR_NOTUSE1;
				else if( nState == 4 ) // ÀüÅõÁß
					dwMsgId = TID_GAME_ATTACK_NOTUSE1;
				else if( nState == 5 ) // ºñÇàÁß
					dwMsgId = TID_GAME_FLY_NOTUSE1;
#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
				else if( nState == 6 ) // µà¾óÁß
					dwMsgId = TID_GAME_ATTACK_NOTUSE1;
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma
				
				pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK , "\"%s\"", prj.GetText( dwMsgId ) );
				pUsertmp->AddDefinedText( TID_GAME_STATE_NOTSUMMON , "\"%s\"", prj.GetText( dwMsgId - 1 ) );
				return;
			}

			WORD wId	= LOWORD( dwData );
			WORD wMode	= HIWORD( dwData );
			CItemElem* pItemElem = (CItemElem*)pUsertmp->GetItemId( wId );
			if( IsUsableItem( pItemElem ) )
			{
				if( ( pItemElem->m_dwItemId != II_SYS_SYS_SCR_FRIENDSUMMON_A && pItemElem->m_dwItemId != II_SYS_SYS_SCR_FRIENDSUMMON_B ) || pItemElem->m_bQuery == FALSE )
					return;

				if( prj.IsGuildQuestRegion( pUser->GetPos() ) )
				{
					pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK , "\"%s\"", prj.GetText( TID_GAME_EVENT_WORLD_NOTUSE ) );
					pUsertmp->AddDefinedText( TID_GAME_STATE_NOTSUMMON , "\"%s\"", prj.GetText( TID_GAME_EVENT_WORLD_NOTUSE1 ) );
				}
				else if( prj.IsGuildQuestRegion( pUsertmp->GetPos() ) )
				{
					pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK , "\"%s\"", prj.GetText( TID_GAME_EVENT_WORLD_NOTUSE1 ) );
					pUsertmp->AddDefinedText( TID_GAME_STATE_NOTSUMMON , "\"%s\"", prj.GetText( TID_GAME_EVENT_WORLD_NOTUSE ) );
				}
				else if( pUser->GetWorld()->GetID() != pUsertmp->GetWorld()->GetID()
#if __VER >= 14 // __INSTANCE_DUNGEON
						|| pUser->GetLayer() != pUsertmp->GetLayer()
#endif // __INSTANCE_DUNGEON
					)
				{
					CString strtmp;
					strtmp.Format( prj.GetText( TID_GAME_WORLD_NOTUSE ), pUser->GetWorld()->m_szWorldName, pUsertmp->GetWorld()->m_szWorldName );
					pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK, "\"%s\"", strtmp );
					strtmp.Format( prj.GetText( TID_GAME_WORLD_NOTUSE ), pUsertmp->GetWorld()->m_szWorldName, pUser->GetWorld()->m_szWorldName );
					pUsertmp->AddDefinedText( TID_GAME_STATE_NOTSUMMON, "\"%s\"", strtmp );
				}
#ifdef __QUIZ
				else if( pUser->GetWorld()->GetID() == WI_WORLD_QUIZ 
						|| pUsertmp->GetWorld()->GetID() == WI_WORLD_QUIZ )
					pUser->AddDefinedText( TID_GAME_QUIZ_DO_NOT_USE );
#endif // __QUIZ
				else 
				{
					g_dpDBClient.SendLogSMItemUse( "1", pUsertmp, pItemElem, pItemElem->GetProp(), pUser->GetName() );

					pUser->REPLACE( g_uIdofMulti, pUsertmp->GetWorld()->GetID(), pUsertmp->GetPos(), REPLACE_NORMAL, pUsertmp->GetLayer() );

					pItemElem->m_bQuery		= FALSE;
					pUsertmp->RemoveItem( (BYTE)( wId ), (short)1 );
					pUser->AddDefinedText( TID_GAME_SUMMON_SUCCESS1, "\"%s\"", pUsertmp->GetName() );
					pUsertmp->AddDefinedText( TID_GAME_SUMMON_SUCCESS, "\"%s\"", pUser->GetName() );
				}
			}
			else
			{
				ItemProp* pItemProp = prj.GetItemProp( II_SYS_SYS_SCR_FRIENDSUMMON_A );
				if( pItemProp )
					pUsertmp->AddDefinedText( TID_ERROR_SUMMONFRIEND_NOITEM, "\"%s\" \"%s\"", pItemProp->szName, pUser->GetName() );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnSummonFriendCancel( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objid;
	DWORD dwData;
	ar >> objid >> dwData;
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CUser* pUsertmp = prj.GetUser( objid );
		if( IsValidObj( (CObj*)pUsertmp ) )
		{
			WORD wId	= LOWORD( dwData );
			CItemElem* pItemElem = (CItemElem*)pUsertmp->GetItemId( wId );
			if( IsUsableItem( pItemElem ) && ( pItemElem->m_dwItemId == II_SYS_SYS_SCR_FRIENDSUMMON_A || pItemElem->m_dwItemId == II_SYS_SYS_SCR_FRIENDSUMMON_B ) )
				pItemElem->m_bQuery		= FALSE;
			pUsertmp->AddDefinedText( TID_GAME_SUMMON_FRIEND_CANCEL, "\"%s\"", pUser->GetName() );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnSummonParty( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwData;
	
	ar >> dwData;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif	
		int nState = pUser->GetSummonState();
		if( nState != 0 )
		{
			DWORD dwMsgId = 0;
			if( nState == 1 )	// °Å·¡Áß
				dwMsgId = TID_GAME_TRADE_NOTUSE;
			else if( nState == 2 ) // Á×À½
				dwMsgId = TID_GAME_DIE_NOTUSE;
			else if( nState == 3 ) // °³ÀÎ»óÁ¡ Áß
				dwMsgId = TID_GAME_VENDOR_NOTUSE;
			else if( nState == 4 ) // ÀüÅõÁß
				dwMsgId = TID_GAME_ATTACK_NOTUSE;
			else if( nState == 5 ) // ºñÇàÁß
				dwMsgId = TID_GAME_FLY_NOTUSE;
#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
			else if( nState == 6 ) // µà¾óÁß
				dwMsgId = TID_GAME_ATTACK_NOTUSE;
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma
			
			pUser->AddDefinedText( TID_GAME_STATE_NOTUSE, "\"%s\"", prj.GetText( dwMsgId ) );
			return;
		}

		if( prj.IsGuildQuestRegion( pUser->GetPos() ) )
		{
			pUser->AddDefinedText( TID_GAME_STATE_NOTUSE, "\"%s\"", prj.GetText( TID_GAME_EVENT_WORLD_NOTUSE ) );
			return;
		}
#if __VER >= 13 // __RAINBOW_RACE
		if( CRainbowRaceMng::GetInstance()->IsEntry( pUser->m_idPlayer ) )
		{
			pUser->AddDefinedText( TID_GAME_RAINBOWRACE_NOTELEPORT );
			return;
		}
#endif // __RAINBOW_RACE

		
		WORD wId	= LOWORD( dwData );
		WORD wMode	= HIWORD( dwData );
		CItemElem* pItemElem = (CItemElem*)pUser->GetItemId( wId );
		if( IsUsableItem( pItemElem ) )
		{
			CParty* pParty;
			pParty = g_PartyMng.GetParty( pUser->GetPartyId() );
			if( pParty && pParty->IsLeader( pUser->m_idPlayer ) )
			{
				if( !pUser->HasBuff( BUFF_ITEM, (WORD)( pItemElem->GetProp()->dwID ) ) )
				{
					pParty->m_dwWorldId = pUser->GetWorld()->GetID();

					g_dpDBClient.SendLogSMItemUse( "1", pUser, pItemElem, pItemElem->GetProp(), pParty->m_sParty );
					
					ItemProp* pItemProptmp = prj.GetItemProp( II_SYS_SYS_SCR_PARTYSUMMON );
					for( int i = 1 ; i < pParty->m_nSizeofMember ; i++ )
					{
						CUser* pUsertmp		= g_UserMng.GetUserByPlayerID( pParty->GetPlayerId( i ) );
						if( IsValidObj( (CObj*)pUsertmp ) )
						{
//								if( pUser->GetWorld()->GetID() == pUsertmp->GetWorld()->GetID() && !prj.IsGuildQuestRegion( pUsertmp->GetPos() ) )
							{
								pUser->DoApplySkill( (CCtrl*)pUsertmp, pItemElem->GetProp(), NULL );
								pUsertmp->AddSummonPartyConfirm( pUser->GetId(), dwData, pUser->GetWorld()->m_szWorldName );
								if( pItemProptmp )
									g_UserMng.AddCreateSfxObj((CMover *)pUsertmp, pItemProptmp->dwSfxObj3 );
								pUser->AddDefinedText( TID_GAME_SUMMONFRIEND_CONFIRM, "\"%s\"", pUsertmp->GetName() );
							}
//								else
//								{
//									pUser->AddDefinedText( TID_ERROR_SUMMONFRIEND_NOTWORLD );
//								}
						}
						else
						{
#if __VER >= 11 // __SYS_PLAYER_DATA
							pUser->AddDefinedText( TID_ERROR_SUMMONFRIEND_NOUSER, "\"%s\"", CPlayerDataCenter::GetInstance()->GetPlayerString( pParty->GetPlayerId( i ) ) );
#else	// __SYS_PLAYER_DATA
							pUser->AddDefinedText( TID_ERROR_SUMMONFRIEND_NOUSER, "\"%s\"", prj.GetPlayerString( pParty->GetPlayerId( i ) ) );
#endif	// __SYS_PLAYER_DATA
						}
					}
					pUser->DoApplySkill( (CCtrl*)pUser, pItemElem->GetProp(), NULL );
					pUser->RemoveItem( (BYTE)( wId ), (short)1 );

					if( pItemProptmp )
						g_UserMng.AddCreateSfxObj((CMover *)pUser, pItemProptmp->dwSfxObj3 );
				}
				else
				{
					pUser->AddDefinedText( TID_GAME_LIMITED_USE );
				}
			}
		}	
		else
		{
			ItemProp* pItemProp = prj.GetItemProp( II_SYS_SYS_SCR_PARTYSUMMON );
			if( pItemProp )
				pUser->AddDefinedText( TID_ERROR_SUMMONPARTY_NOITEM, "\"%s\"", pItemProp->szName );
		}
	}	
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnSummonPartyConfirm( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objid;
	DWORD dwData;
	ar >> objid;
	ar >> dwData;
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CParty* pParty;
		pParty = g_PartyMng.GetParty( pUser->GetPartyId() );
		if( pParty )
		{
			CMover* pLeader = prj.GetUser( objid );
			if( IsValidObj( pLeader ) && pParty->IsLeader( pLeader->m_idPlayer ) && pLeader->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_PARTYSUMMON ) )
			{
				if( pUser == pLeader )
					return;
				int nState = pUser->GetSummonState();
				if( nState != 0 && nState != 5 )
				{
					DWORD dwMsgId = 0;
					if( nState == 1 )	// °Å·¡Áß
						dwMsgId = TID_GAME_TRADE_NOTUSE;
					else if( nState == 2 ) // Á×À½
						dwMsgId = TID_GAME_DIE_NOTUSE;
					else if( nState == 3 ) // °³ÀÎ»óÁ¡ Áß
						dwMsgId = TID_GAME_VENDOR_NOTUSE;
					else if( nState == 4 ) // ÀüÅõÁß
						dwMsgId = TID_GAME_ATTACK_NOTUSE;
#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
					else if( nState == 6 ) // µà¾óÁß
						dwMsgId = TID_GAME_ATTACK_NOTUSE;
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma
					
					pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK , "\"%s\"", prj.GetText( dwMsgId ) );
					return;
				}
				
				nState = pLeader->GetSummonState();
				if( nState != 0 )
				{
					DWORD dwMsgId = 0;
					if( nState == 1 )	// °Å·¡Áß
						dwMsgId = TID_GAME_TRADE_NOTUSE1;
					else if( nState == 2 ) // Á×À½
						dwMsgId = TID_GAME_DIE_NOTUSE1;
					else if( nState == 3 ) // °³ÀÎ»óÁ¡ Áß
						dwMsgId = TID_GAME_VENDOR_NOTUSE1;
					else if( nState == 4 ) // ÀüÅõÁß
						dwMsgId = TID_GAME_ATTACK_NOTUSE1;
					else if( nState == 5 ) // ºñÇàÁß
						dwMsgId = TID_GAME_FLY_NOTUSE1;
#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
					else if( nState == 6 ) // µà¾óÁß
						dwMsgId = TID_GAME_ATTACK_NOTUSE1;
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma
					
					pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK , "\"%s\"", prj.GetText( dwMsgId ) );
					return;
				}
				
				if( prj.IsGuildQuestRegion( pLeader->GetPos() ) )
				{
					pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK, "\"%s\"", prj.GetText( TID_GAME_EVENT_WORLD_NOTUSE1) );
				}
				else if( prj.IsGuildQuestRegion( pUser->GetPos() ) )
				{
					pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK, "\"%s\"", prj.GetText( TID_GAME_EVENT_WORLD_NOTUSE ) );
				}
				else if( pUser->GetWorld()->GetID() != pParty->m_dwWorldId )
				{
					CWorld* pWorld = g_WorldMng.GetWorld( pParty->m_dwWorldId );
					if( pWorld )
					{
						CString strtmp;
						strtmp.Format( prj.GetText( TID_GAME_WORLD_NOTUSE ), pUser->GetWorld()->m_szWorldName, pWorld->m_szWorldName );
						pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK, "\"%s\"", strtmp );
					}
				}
				else if( pParty->m_dwWorldId != pLeader->GetWorld()->GetID() )
				{
					CWorld* pWorld = g_WorldMng.GetWorld( pParty->m_dwWorldId );
					if( pWorld )
					{
						CString strtmp;
						strtmp.Format( prj.GetText( TID_GAME_WORLDLEADER_NOTUSE ) );
						pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK, "\"%s\"", strtmp );
					}
				}
#if __VER >= 14 // __INSTANCE_DUNGEON
				else if( pLeader->GetLayer() != pUser->GetLayer() )
				{
					CString strtmp;
					strtmp.Format( prj.GetText( TID_GAME_WORLD_NOTUSE ) );
					pUser->AddDefinedText( TID_GAME_STATE_NOTSUMMONOK, "\"%s\"", strtmp );
				}
#endif // __INSTANCE_DUNGEON
#if __VER >= 13 // __RAINBOW_RACE
				else if( CRainbowRaceMng::GetInstance()->IsEntry( pUser->m_idPlayer ) )
				{
					pUser->AddDefinedText( TID_GAME_RAINBOWRACE_NOTELEPORT );
				}
#endif // __RAINBOW_RACE
#ifdef __QUIZ
				else if( pLeader->GetWorld()->GetID() == WI_WORLD_QUIZ 
					|| pUser->GetWorld()->GetID() == WI_WORLD_QUIZ )
					pUser->AddDefinedText( TID_GAME_QUIZ_DO_NOT_USE );
#endif // __QUIZ
				else
				{
					pUser->RemoveBuff( BUFF_ITEM, II_SYS_SYS_SCR_PARTYSUMMON );
					pUser->REPLACE( g_uIdofMulti, pLeader->GetWorld()->GetID(), pLeader->GetPos(), REPLACE_FORCE, pLeader->GetLayer() );
					pUser->AddDefinedText( TID_GAME_SUMMON_SUCCESS1, "\"%s\"", pLeader->GetName() );
					((CUser*)pLeader)->AddDefinedText( TID_GAME_SUMMON_SUCCESS, "\"%s\"", pUser->GetName() );					
					ItemProp* pItemProptmp = prj.GetItemProp( II_SYS_SYS_SCR_PARTYSUMMON );
					if( pItemProptmp )
						g_UserMng.AddCreateSfxObj((CMover *)pUser, pItemProptmp->dwSfxObj3 );
				}
			}
			else
			{
				pUser->AddDefinedText( TID_ERROR_SUMMONPARTY_NOTTIME );
			}
		}
		else
		{
			pUser->AddDefinedText( TID_GAME_NOPARTY );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRemoveInvenItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif

	DWORD	dwId;
	int		nNum;
	ar >> dwId;
	ar >> nNum;

	if( (short)nNum <= 0 ) // CHANGE INT TO SHORT NUM
		return;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == FALSE )
		return;
	
	CItemElem* pItemElem = pUser->m_Inventory.GetAtId( dwId );
	if( IsUsableItem( pItemElem ) == FALSE )
		return;

	if( pUser->m_Inventory.IsEquip( dwId ) )
		return;
	
	if( pUser->IsUsing( pItemElem ) )
	{
		pUser->AddDefinedText( TID_GAME_CANNOT_DO_USINGITEM );
		return;
	}
	
	if( pItemElem->m_nItemNum < (short)nNum ) // SAME HERE!
		return ;

	if( pItemElem->IsUndestructable() )
		return;

	CString strNum;
	strNum.Format("%d", nNum );
	pUser->AddDefinedText( TID_GAME_SUCCESS_REMOVE_ITEM, "\"%s\" \"%s\"", pItemElem->GetProp()->szName, strNum );

	LogItemInfo aLogItem;
	aLogItem.Action = "*";
	aLogItem.SendName = pUser->GetName();
	aLogItem.RecvName = "GARBAGE";
	aLogItem.WorldId = pUser->GetWorld()->GetID();
	aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
	OnLogItem( aLogItem, pItemElem, nNum );

	pUser->RemoveItem( (BYTE)( dwId ), (short)nNum );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#if __VER >= 12 // __ITEMCREATEMON_S0602
void CDPSrvr::OnCreateMonster( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwItemIdRec;
	D3DXVECTOR3 vPos;
	ar >> dwItemIdRec;
	ar >> vPos;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == FALSE )
		return;
	
	DWORD dwId = HIWORD( dwItemIdRec );
	
	if( pUser->IsUsableState( dwId ) == FALSE )
		return;
	
#if __VER >= 12 // __NEW_ITEMCREATEMON_SERVER
	CCreateMonster::GetInstance()->CreateMonster( pUser, dwId, vPos );

#else // __NEW_ITEMCREATEMON_SERVER
	CItemElem* pItemElem = pUser->m_Inventory.GetAtId( dwId );
	if( IsUsableItem( pItemElem ) )
	{
		CWorld* pWorld	= pUser->GetWorld();
		MoverProp* pMoverProp	= NULL;

		DWORD dwMonsterId = g_CreateMonster.GetCreateMonster( pItemElem->GetProp()->dwID );
		if( dwMonsterId )
			pMoverProp	= prj.GetMoverProp( dwMonsterId );
				
		if( pWorld && pMoverProp && pMoverProp->dwID != 0 )
		{
			D3DXVECTOR3 vDist2 = pUser->GetPos() - vPos;
			float fDist = D3DXVec3Length( &vDist2 );			// µÎÁÂÇ¥°£ÀÇ °Å¸®
			if( 15.f < fDist )
				return;

			int nAttr = pWorld->GetHeightAttribute( vPos.x, vPos.z );		// ÀÌµ¿ÇÒ À§Ä¡ÀÇ ¼Ó¼º ÀÐÀ½.
			if( nAttr == HATTR_NOWALK || nAttr == HATTR_NOMOVE )		// ¸ø ¿òÁ÷ÀÌ´Â °÷ÀÌ¸é Pass
				return;
			if( pUser->IsRegionAttr( RA_SAFETY ) )		// ¾ÈÀüÁö¿ªÀÌ¸é Pass
				return;
			if( pWorld->GetID() == WI_WORLD_GUILDWAR )
				return;
#ifdef __PLAYER_WAR
			if( pWorld->GetID() == WI_WORLD_RHYOS )
				return;
#endif
#ifdef __PVP_MATCH
			if( pUser->GetMatchId() != NULL_ID )
				return;
#endif

//			g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_CHR_CURSOR2, vPos.x, vPos.y, vPos.z);
			for( DWORD dw = 0; dw < 1; dw++ )
			{
				CObj* pObj	= CreateObj( D3DDEVICE, OT_MOVER, pMoverProp->dwID );
				if( NULL == pObj )	return;	// ASSERT( pObj );
				pObj->SetPos( vPos );
				pObj->InitMotion( MTI_STAND );
				pObj->UpdateLocalMatrix();
			
				((CMover*)pObj)->m_bActiveAttack = 0;
				pWorld->AddObj( pObj, TRUE );
			}
			pUser->AddDefinedText( TID_GAME_CREATEMON_S, "\"%s\"", pMoverProp->szName );
			pUser->RemoveItem( dwId, (short)1 );
		}
	}
	else
	{
		// ¾ÆÀÌÅÛÀÌ ¾ø¾î¼­ »ç¿ëÇÒ¼ö ¾øÀ½.
	}
	#endif // __NEW_ITEMCREATEMON_SERVER
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __ITEMCREATEMON_S0602

void CDPSrvr::OnFoucusObj( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objid;
	ar >> objid;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
		pUser->AddFocusObj(objid);
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnTrade( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objidTrader;
	ar >> objidTrader;

	CWorld* pWorld;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) && pUser->m_vtInfo.GetOther() == NULL )
	{
		CMover* pTrader		= prj.GetMover( objidTrader );
		if( IsValidObj( pTrader ) && pTrader->GetWorld() && pTrader->m_vtInfo.GetOther() == NULL )
		{
			if( pTrader->IsPlayer() )	// pc
			{

#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
				if( 0 < pUser->m_nDuel ||  0 < pTrader->m_nDuel )
				{
					return;
				}
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma


				//°³ÀÎ»óÁ¡ Áß¿¡´Â °Å·¡ ºÒ°¡ 
				if( pUser->m_vtInfo.VendorIsVendor() || pUser->m_vtInfo.IsVendorOpen() ||
                    pTrader->m_vtInfo.VendorIsVendor() || pTrader->m_vtInfo.IsVendorOpen() )
				{
					return;	//
				}
#ifdef __S_SERVER_UNIFY
				if( pUser->m_bAllAction == FALSE || ((CUser*)pTrader)->m_bAllAction == FALSE )
					return;
#endif // __S_SERVER_UNIFY

				if( pUser->m_bBank || pTrader->m_bBank )
				{
					pUser->AddDefinedText( TID_GAME_TRADELIMITPC, "" );
					return;	//
				}

				if( pUser->m_bGuildBank || pTrader->m_bGuildBank )
				{
					pUser->AddDefinedText( TID_GAME_TRADELIMITPC, "" );
					return;	//
				}

#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
			if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
			{		
				pUser->AddText("Unauthorized Action.");
				return;
			}
			if(!(CUser*)pTrader->IsAuthorization(AUTH_GENERAL) && !(CUser*)pTrader->IsAuthorization(AUTH_ADMINISTRATOR) && !(CUser*)pTrader->IsAuthorization(AUTH_DEVELOPER))
			{		
				((CUser*)pTrader)->AddText("Unauthorized Action.");
				return;
			}
		}
#endif

				pUser->m_vtInfo.SetOther( pTrader );
				pTrader->m_vtInfo.SetOther( pUser );

				pUser->AddTrade( (CUser*)pTrader, pUser->m_idPlayer );
				( (CUser*)pTrader )->AddTrade( pUser, pUser->m_idPlayer );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnConfirmTrade( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objidTrader;
	ar >> objidTrader;

	CWorld* pWorld;
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) && pUser->m_vtInfo.GetOther() == NULL )
	{
		// ´ëÀüÀå¿¡¼­´Â °Å·¡¸¦ ÇÒ¼ö ¾ø½À´Ï´Ù.
		if( pWorld && pWorld->GetID() == WI_WORLD_GUILDWAR )
		{			
			pUser->AddText( prj.GetText(TID_GAME_GUILDCOMBAT_CANNOT_TRADE) ); //±æµå´ëÀüÀå ¿¡¼­´Â °Å·¡¿¡ °üÇÑ ¸ðµç°ÍµéÀ» ÀÌ¿ë ÇÒ ¼ö ¾ø½À´Ï´Ù.
			return;
		}
#ifdef __PVP_MATCH
		if( pUser->GetMatchId() != NULL_ID )
		{
			pUser->AddDefinedText(TID_GAME_PVPMATCH_TRADE);
			return;
		}
#endif
#if __VER >= 11 // __GUILD_COMBAT_1TO1
		if( g_GuildCombat1to1Mng.IsPossibleUser( pUser ) )
		{
			pUser->AddText( prj.GetText(TID_GAME_GUILDCOMBAT_CANNOT_TRADE) ); //±æµå´ëÀüÀå ¿¡¼­´Â °Å·¡¿¡ °üÇÑ ¸ðµç°ÍµéÀ» ÀÌ¿ë ÇÒ ¼ö ¾ø½À´Ï´Ù.
			return;
		}
#endif // __GUILD_COMBAT_1TO1

		CMover* pTrader		= prj.GetMover( objidTrader );
		if( IsValidObj( pTrader ) && pTrader->GetWorld() && pTrader->m_vtInfo.GetOther() == NULL )
		{
			if( pTrader->IsPlayer() == FALSE )
				return;

#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
			if( 0 < pUser->m_nDuel ||  0 < pTrader->m_nDuel )
			{
				return;
			}
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma

#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
			if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
			{		
				pUser->AddText("Unauthorized Action.");
				return;
			}
			if(!(CUser*)pTrader->IsAuthorization(AUTH_GENERAL) && !(CUser*)pTrader->IsAuthorization(AUTH_ADMINISTRATOR) && !(CUser*)pTrader->IsAuthorization(AUTH_DEVELOPER))
			{		
				((CUser*)pTrader)->AddText("Unauthorized Action.");
				return;
			}
		}
#endif

			if( pTrader->IsAttackMode() )
				pUser->AddDefinedText( TID_GAME_BATTLE_NOTTRADE, "" );
			else
				((CUser*)pTrader)->AddComfirmTrade( pUser->GetId() );
		}

		pUser->RemoveInvisible();		// °Å·¡¸¦ ÇÏ¸é Åõ¸íÀº Ç®¸°´Ù.
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnConfirmTradeCancel( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objidTrader;
	ar >> objidTrader;

	CMover* pTrader		= prj.GetMover( objidTrader );
	if( IsValidObj( pTrader ) && pTrader->GetWorld() && pTrader->m_vtInfo.GetOther() == NULL )
		( (CUser*)pTrader )->AddComfirmTradeCancel( objidTrader );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnTradePut( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE i, nItemType, nId;
	short nItemNum;

	ar >> i >> nItemType >> nId >> nItemNum;
	if( i >= MAX_TRADE || nItemNum < 1 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	CMover* pTrader	= ( pUser ? pUser->m_vtInfo.GetOther() : NULL );
	CWorld* pWorld;

	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) && 
		IsValidObj( pTrader ) && pTrader->GetWorld() == pWorld && pTrader->m_vtInfo.GetOther() == pUser )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
			if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
			{		
				pUser->AddText("Unauthorized Action.");
				return;
			}
			if(!(CUser*)pTrader->IsAuthorization(AUTH_GENERAL) && !(CUser*)pTrader->IsAuthorization(AUTH_ADMINISTRATOR) && !(CUser*)pTrader->IsAuthorization(AUTH_DEVELOPER))
			{		
				((CUser*)pTrader)->AddText("Unauthorized Action.");
				return;
			}
		}
#endif

#if __VER >= 9 // JYJ
		CItemElem* pItem	= (CItemElem*)pUser->GetItemId( nId );
		if( pItem && pItem->IsFlag( CItemElem::expired ) )
			return;
#endif // __VER >= 9 // JYJ

		if( pUser->m_vtInfo.TradeGetState() == TRADE_STEP_ITEM && pTrader->m_vtInfo.TradeGetState() == TRADE_STEP_ITEM )
		{
			short nItemNumResult	= nItemNum;
			DWORD dwText	= pUser->m_vtInfo.TradeSetItem2( nId, i, nItemNumResult );
			if( dwText == 0 )
			{
				pUser->AddTradePut( pUser->GetId(), i, nItemType, nId, nItemNumResult );
				( (CUser*)pTrader )->AddTradePut( pUser->GetId(), i, nItemType, nId, nItemNumResult );
			}
			else
			{
				pUser->AddDefinedText( dwText );
			}
		}
		else
		{
			pUser->AddTradePutError();
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnTradePull( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE i;
	ar >> i;

	if( i >= MAX_TRADE )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	CMover* pTrader	= ( pUser ? pUser->m_vtInfo.GetOther() : NULL );
	CWorld* pWorld;

	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) && 
		IsValidObj( pTrader ) && pTrader->GetWorld() == pWorld && pTrader->m_vtInfo.GetOther() == pUser )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
			if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
			{		
				pUser->AddText("Unauthorized Action.");
				return;
			}
			if(!(CUser*)pTrader->IsAuthorization(AUTH_GENERAL) && !(CUser*)pTrader->IsAuthorization(AUTH_ADMINISTRATOR) && !(CUser*)pTrader->IsAuthorization(AUTH_DEVELOPER))
			{		
				((CUser*)pTrader)->AddText("Unauthorized Action.");
				return;
			}
		}
#endif
		if( pUser->m_vtInfo.TradeGetState() == TRADE_STEP_ITEM && pTrader->m_vtInfo.TradeGetState() == TRADE_STEP_ITEM )
		{
			if( pUser->m_vtInfo.TradeClearItem( i ) )
			{
				pUser->AddTradePull( pUser->GetId(), i );
				( (CUser*)pUser->m_vtInfo.GetOther() )->AddTradePull( pUser->GetId(), i );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnTradePutGold( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwGold;
	ar >> dwGold;
	
	int nGold = dwGold;
	if( nGold <= 0 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	CMover* pTrader	= ( pUser ? pUser->m_vtInfo.GetOther() : NULL );
	CWorld* pWorld;

	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) && 
		IsValidObj( pTrader ) && pTrader->GetWorld() == pWorld && pTrader->m_vtInfo.GetOther() == pUser )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
			if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
			{		
				pUser->AddText("Unauthorized Action.");
				return;
			}
			if(!(CUser*)pTrader->IsAuthorization(AUTH_GENERAL) && !(CUser*)pTrader->IsAuthorization(AUTH_ADMINISTRATOR) && !(CUser*)pTrader->IsAuthorization(AUTH_DEVELOPER))
			{		
				((CUser*)pTrader)->AddText("Unauthorized Action.");
				return;
			}
		}
#endif		
		if( pUser->m_vtInfo.TradeGetState() == TRADE_STEP_ITEM && pTrader->m_vtInfo.TradeGetState() == TRADE_STEP_ITEM )
		{
			if( nGold > pUser->GetGold() )
				nGold = pUser->GetGold();
			
			pUser->m_vtInfo.TradeSetGold( nGold );
			pUser->AddGold( -nGold, FALSE );	// raiders.2006.11.28  ÀÎº¥µ· = ÀÎº¥µ· - °Å·¡Ã¢ µ· 

			pUser->AddTradePutGold( pUser->GetId(), nGold );
			( (CUser*)pTrader )->AddTradePutGold( pUser->GetId(), nGold );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
//raiders.2006.11.28
/*
void CDPSrvr::OnTradeClearGold( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	CMover* pTrader	= ( pUser ? pUser->m_vtInfo.GetOther() : NULL );
	CWorld* pWorld;

	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) && 
		IsValidObj( pTrader ) && pTrader->GetWorld() == pWorld && pTrader->m_vtInfo.GetOther() == pUser )
	{
		if( pUser->m_vtInfo.TradeGetState() == TRADE_STEP_ITEM && pTrader->m_vtInfo.TradeGetState() == TRADE_STEP_ITEM )
		{
			pUser->m_vtInfo.TradeSetGold( 0 );

			pUser->AddTradeClearGold( pUser->GetId() );
			( (CUser*)pTrader )->AddTradeClearGold( pUser->GetId() );
		}
	}
}
*/
void CDPSrvr::OnTradeCancel( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nMode;
	ar >> nMode;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	CMover* pTrader	= ( pUser ? pUser->m_vtInfo.GetOther() : NULL );
	CWorld* pWorld;

	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) &&
		IsValidObj( pTrader ) && pTrader->GetWorld() == pWorld && pTrader->m_vtInfo.GetOther() == pUser )
	{
		pUser->m_vtInfo.TradeClear();
		pTrader->m_vtInfo.TradeClear();

		pUser->AddTradeCancel( pUser->GetId(), pUser->m_idPlayer, nMode );
		( (CUser*)pTrader )->AddTradeCancel( pUser->GetId(), pUser->m_idPlayer, nMode );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


// pPlayer´Â Áö±Ý ok¸¦ ´©¸¥ »ç¿ëÀÚÀÌ°í pTrdaer´Â ¸ÕÀú ok¸¦ ´©¸¥ »ç¿ëÀÚÀÌ´Ù.	
void CDPSrvr::OnTradelastConfrim( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	CMover* pTrader	= ( pUser ? pUser->m_vtInfo.GetOther() : NULL );	
	CWorld* pWorld;

	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) && 
		IsValidObj( pTrader ) && pTrader->GetWorld() == pWorld && pTrader->m_vtInfo.GetOther() == pUser )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
			if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
			{		
				pUser->AddText("Unauthorized Action.");
				return;
			}
			if(!(CUser*)pTrader->IsAuthorization(AUTH_GENERAL) && !(CUser*)pTrader->IsAuthorization(AUTH_ADMINISTRATOR) && !(CUser*)pTrader->IsAuthorization(AUTH_DEVELOPER))
			{		
				((CUser*)pTrader)->AddText("Unauthorized Action.");
				return;
			}
		}
#endif
		if( pUser->m_vtInfo.TradeGetState() != TRADE_STEP_OK )
			return;

		switch( pTrader->m_vtInfo.TradeGetState() )
		{
		case TRADE_STEP_OK:
			pUser->m_vtInfo.TradeSetState( TRADE_STEP_CONFIRM );	

			pUser->AddTradelastConfirmOk( pUser->GetId() );					// ok¸¦ ´­·¶À½À» Ç¥½ÃÇÏ°Ô ÇÑ´Ù.
			( (CUser*)pTrader )->AddTradelastConfirmOk( pUser->GetId() );	// ok¸¦ ´­·¶À½À» Ç¥½ÃÇÏ°Ô ÇÑ´Ù.
			break;

		case TRADE_STEP_CONFIRM:
			{
				BEFORESENDDUAL( out, PACKETTYPE_LOG_ALLITEM, DPID_UNKNOWN, DPID_UNKNOWN );		// log¿ë ar
				TRADE_CONFIRM_TYPE type = pUser->m_vtInfo.TradeLastConfirm( out );
				switch( type )
				{
				case TRADE_CONFIRM_ERROR:	
					pUser->AddTradeCancel( NULL_ID, pUser->m_idPlayer );	
					( (CUser*)pTrader )->AddTradeCancel( NULL_ID, pUser->m_idPlayer );
					break;
				case TRADE_CONFIRM_OK:
					SEND( out, &g_dpDBClient, DPID_SERVERPLAYER );

					pUser->AddTradeConsent();	
					( (CUser*)pTrader )->AddTradeConsent();
#ifdef __SAVE_PLAYER_OUT
					g_dpDBClient.SavePlayer( (CUser*)pTrader, ((CUser*)pTrader)->GetWorld()->GetID(), ((CUser*)pTrader)->GetPos(), ((CUser*)pTrader)->GetLayer() );
					g_dpDBClient.SavePlayer( pUser, pUser->GetWorld()->GetID(), pUser->GetPos(), pUser->GetLayer() );
#endif	// __SAVE_PLAYER_OUT
					break;
				}					
			}
			break;	
		} 
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

// »ç¿ëÀÚ°¡ ok ¹öÆ°À» ´­·¶À» ¶§
void CDPSrvr::OnTradeOk( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	CMover* pTrader	= ( pUser ? pUser->m_vtInfo.GetOther() : NULL );
	CWorld* pWorld;

	if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) && 
		IsValidObj( pTrader ) && pTrader->GetWorld() == pWorld && pTrader->m_vtInfo.GetOther() == pUser )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
			if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
			{		
				pUser->AddText("Unauthorized Action.");
				return;
			}
			if(!(CUser*)pTrader->IsAuthorization(AUTH_GENERAL) && !(CUser*)pTrader->IsAuthorization(AUTH_ADMINISTRATOR) && !(CUser*)pTrader->IsAuthorization(AUTH_DEVELOPER))
			{		
				((CUser*)pTrader)->AddText("Unauthorized Action.");
				return;
			}
		}
#endif		
		if( pUser->m_vtInfo.TradeGetState() == TRADE_STEP_ITEM )
		{
			pUser->m_vtInfo.TradeSetState( TRADE_STEP_OK ); 

			if( pTrader->m_vtInfo.TradeGetState() == TRADE_STEP_OK )	// »ó´ë°¡ ¸ÕÀú ok¸¦ ´­·¯¼­ ±³È¯ÀÌ ¼º¸³µÇ´Â °æ¿ì
			{
				( (CUser*)pUser )->AddTradelastConfirm();
				( (CUser*)pTrader )->AddTradelastConfirm();
			}
			else	// ³»°¡ ¸ÕÀú ok ¹öÆ°À» ´©¸¥ °æ¿ì
			{
				pUser->AddTradeOk( pUser->GetId() );				// Å¬¶ó¿¡ Àü¼ÛÇØ ok¸¦ ´­·¶À½À» Ç¥½ÃÇÏ°Ô ÇÑ´Ù.
				( (CUser*)pTrader )->AddTradeOk( pUser->GetId() );	// Å¬¶ó¿¡ Àü¼ÛÇØ ok¸¦ ´­·¶À½À» Ç¥½ÃÇÏ°Ô ÇÑ´Ù.
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPVendorOpen( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	if( uBufSize > 55 )	// 4 + 4 + 48 - 1		= 55
		return;

	char szPVendor[MAX_VENDORNAME];	// °³ÀÎ »óÁ¡ ÀÌ¸§( 48 )
	ar.ReadString( szPVendor, MAX_VENDORNAME );	

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif
/*		
#ifdef __Y_BEAUTY_SHOP_CHARGE
		if( ::GetLanguage() == LANG_TWN )
		{
			if( !(pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_VENDOR ) ) )
			{
				return;
			}
		}
#endif //__Y_BEAUTY_SHOP_CHARGE
*/

#ifdef __RULE_0615
		if( prj.IsInvalidName( szPVendor ) || prj.IsAllowedLetter( szPVendor, TRUE ) == FALSE )
			pUser->AddDiagText( prj.GetText( TID_DIAG_0020 ) ); 
#endif	// __RULE_0615

		if( !( pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_FONTEDIT ) ) )
			ParsingEffect(szPVendor, strlen(szPVendor) );

#ifdef __ONLYCONTTRADE
if(g_eLocal.GetState(EVE_CONTTRADE))
{
int helperlein=0;
for(int i=0;i<(int)conts.size();i++)
{
if( CContinent::GetInstance()->GetArea( pUser ) == conts[i] ||
CContinent::GetInstance()->GetContinent( pUser ) == conts[i]
|| conts[i] == CONT_ALL )
helperlein++;
}
if(helperlein != 0)
{
pUser->AddText("You aren't allowed to open a Shop!") ;
return;
}
}
#endif//__ONLYCONTTRADE
		
		// ´ëÀüÀå¿¡¼­´Â °³ÀÎ»óÁ¡À» ¿­¼ö ¾ø½À´Ï´Ù.
		CWorld* pWorld = pUser->GetWorld();
		if( pWorld && pWorld->GetID() == WI_WORLD_GUILDWAR )
		{			
			pUser->AddText( prj.GetText(TID_GAME_GUILDCOMBAT_CANNOT_TRADE) ); //±æµå´ëÀüÀå ¿¡¼­´Â °Å·¡¿¡ °üÇÑ ¸ðµç°ÍµéÀ» ÀÌ¿ë ÇÒ ¼ö ¾ø½À´Ï´Ù.
			return;
		}

#ifdef __PVP_MATCH
		if( pUser->GetMatchId() != NULL_ID )
		{
			pUser->AddDefinedText(TID_GAME_PVPMATCH_TRADE);
			return;
		}
#endif

#if __VER >= 11 // __GUILD_COMBAT_1TO1
		if( g_GuildCombat1to1Mng.IsPossibleUser( pUser ) )
		{
			pUser->AddText( prj.GetText(TID_GAME_GUILDCOMBAT_CANNOT_TRADE) ); //±æµå´ëÀüÀå ¿¡¼­´Â °Å·¡¿¡ °üÇÑ ¸ðµç°ÍµéÀ» ÀÌ¿ë ÇÒ ¼ö ¾ø½À´Ï´Ù.
			return;
		}
#endif // __GUILD_COMBAT_1TO1
#if __VER >= 13 // __HOUSING
		if( pUser->GetWorld() && pUser->GetWorld()->GetID() == WI_WORLD_MINIROOM )
			return;
#endif // __HOUSING
		if( pUser->m_vtInfo.GetOther() )	// °Å·¡Áß ÀÌ¸é °³ÀÎ»óÁ¡ ºÒ°¡ 
			return;
#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
		if( 0 < pUser->m_nDuel )
		{
			return;
		}
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma

		if( pUser->IsAttackMode() )
			return;

		pUser->m_vtInfo.SetTitle( szPVendor );

		if( pUser->m_pActMover->IsFly() )
			return;

#if __VER >= 8 // __S8_PK
		if( pUser->IsChaotic() )
		{
			CHAO_PROPENSITY Propensity = prj.GetPropensityPenalty( pUser->GetPKPropensity() );
			if( !Propensity.nVendor )
			{
				pUser->AddDefinedText( TID_GAME_CHAOTIC_NOT_VENDOR );
				return;
			}
		}
#endif // __VER >= 8 // __S8_PK

#ifdef __S_SERVER_UNIFY
		if( pUser->m_bAllAction == FALSE )
			return;
#endif // __S_SERVER_UNIFY

		if( pUser->m_vtInfo.IsVendorOpen() )
		{
			if( pUser->m_vtInfo.VendorIsVendor() )	
			{
				g_ChattingMng.NewChattingRoom( pUser->m_idPlayer );
				CChatting * pChatting	= g_ChattingMng.GetChttingRoom( pUser->m_idPlayer );
				
				g_UserMng.AddPVendorOpen( pUser );
				if( pChatting )
				{
					pChatting->m_bState		= TRUE;
					if( pChatting->AddChattingMember( pUser->m_idPlayer ) )
						pUser->m_idChatting		= pUser->m_idPlayer;
					pUser->AddNewChatting( pChatting );
				}
#if __VER >= 13 // __HONORABLE_TITLE			// ´ÞÀÎ
				pUser->m_dwHonorCheckTime = GetTickCount();
#endif	// __HONORABLE_TITLE			// ´ÞÀÎ
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPVendorClose( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objidVendor;
	ar >> objidVendor;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ClosePVendor( pUser, objidVendor );
	}	
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

BOOL CDPSrvr::ClosePVendor( CUser* pUser, OBJID objidVendor )
{
#ifdef __SYSSECURITY
try{
#endif
	if( pUser->GetId() == objidVendor )
	{
		if( pUser->m_vtInfo.IsVendorOpen() == FALSE && 
			pUser->m_vtInfo.VendorIsVendor() == FALSE )
		{
			return FALSE;
		}
		
		CMover* pTrader	= pUser->m_vtInfo.GetOther();   //raiders.2006.11.27

		pUser->m_vtInfo.VendorClose();
		
		//raiders.2006.11.27
		pUser->m_vtInfo.TradeClear();
		if( pTrader )
			pTrader->m_vtInfo.TradeClear();
		//--

		g_UserMng.AddPVendorClose( pUser );

		CChatting* pChatting = g_ChattingMng.GetChttingRoom( pUser->m_idChatting );
		if( pChatting )
		{
			for( int i = 0 ; i < pChatting->GetChattingMember() ; ++i )
			{
				CUser* pUserBuf = (CUser*)prj.GetUserByID( pChatting->m_idMember[i] );
				if( IsValidObj( pUserBuf ) )
				{
					// Ã¤ÆÃ¹æÀÌ ¾ø¾îÁü
					pUserBuf->AddDeleteChatting();
					pUserBuf->m_idChatting	= 0;
				}
			}
		}
		g_ChattingMng.DeleteChattingRoom( pUser->m_idPlayer );
		pUser->m_idChatting		= 0;
	}
	else
	{
		if( IsValidObj( pUser->m_vtInfo.GetOther() ) )
		{
			pUser->m_vtInfo.SetOther( NULL );
			pUser->AddPVendorClose( objidVendor );

			CChatting* pChatting	= g_ChattingMng.GetChttingRoom( pUser->m_idChatting );
			if( pChatting )
			{
				for( int i = 0 ; i < pChatting->GetChattingMember() ; ++i )
				{
					CUser* pUserBuf = (CUser*)prj.GetUserByID( pChatting->m_idMember[i] );
					if( IsValidObj( pUserBuf ) )		// Ã¤ÆÃ¿¡¼­ ³ª°¨
					{							
						pUserBuf->AddRemoveChatting( pUser->m_idPlayer );
					}
				}
				pChatting->RemoveChattingMember( pUser->m_idPlayer );
				pUser->m_idChatting		= 0;
			}
		}
	}

#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
	return TRUE;
}

void CDPSrvr::OnBuyPVendorItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objidVendor;
	BYTE nItem;
	DWORD dwItemId;
	short nNum;

	ar >> objidVendor >> nItem >> dwItemId >> nNum;
	if( nItem >= MAX_VENDITEM || nNum <= 0 )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == FALSE )
		return;

	CUser* pPVendor	= prj.GetUser( objidVendor );
	if( IsValidObj( pPVendor ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		if(!pPVendor->IsAuthorization(AUTH_GENERAL) && !pPVendor->IsAuthorization(AUTH_ADMINISTRATOR) && !pPVendor->IsAuthorization(AUTH_DEVELOPER))
		{		
			pPVendor->AddText("Unauthorized Action.");
			return;
		}
		}
#endif		
		VENDOR_SELL_RESULT result;
		BOOL bOK = pPVendor->m_vtInfo.VendorSellItem( pUser, nItem, dwItemId, nNum, result );
		if( bOK )
		{
#if __VER < 11 // __MOD_VENDOR
			g_UserMng.AddPVendorItemNum( pPVendor, nItem, result.nRemain );
#endif	// __MOD_VENDOR

			LogItemInfo info;

			info.Action = "Z";
			info.SendName = pUser->GetName();
			info.RecvName = pPVendor->GetName();
			info.WorldId = pUser->GetWorld()->GetID();
			info.Gold = pUser->GetGold() + ( result.item.m_nCost * nNum );
			info.Gold2 = pUser->GetGold();
			info.Gold_1 = pPVendor->GetGold();
			OnLogItem( info, &result.item, nNum );

			info.Action = "X";
			info.SendName = pPVendor->GetName();
			info.RecvName = pUser->GetName();
			info.WorldId = pPVendor->GetWorld()->GetID();
			info.Gold = pPVendor->GetGold() - ( result.item.m_nCost * nNum );
			info.Gold2 = pPVendor->GetGold();
			info.Gold_1 = pUser->GetGold();
			OnLogItem( info, &result.item, nNum );
		}
		else
		{
			if( result.nErrorCode )
				pUser->AddDefinedText( result.nErrorCode, "" );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryPVendorItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objidVendor;
	ar >> objidVendor;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif		
		if( pUser->m_vtInfo.GetOther() )
			return;
		if( pUser->m_pActMover->IsFly() )
			return;

		CUser* pPVendor	= prj.GetUser( objidVendor );
		if( IsValidObj( pPVendor ) )
		{
			BOOL bChatting = TRUE;
			CChatting* pChatting = g_ChattingMng.GetChttingRoom( pPVendor->m_idChatting );
			if( pChatting )
				bChatting = pChatting->m_bState;

			if( pPVendor->m_vtInfo.IsVendorOpen() )
			{
				pUser->m_vtInfo.SetOther( pPVendor );
				pUser->AddPVendorItem( pPVendor, bChatting );
			}
		}

	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnUnregisterPVendorItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE i;
	ar >> i;
	if( i >= MAX_VENDITEM )
		return;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif		
		if( pUser->m_vtInfo.GetOther() )
			return;
		if( pUser->m_vtInfo.IsVendorOpen() )
			return;

		if( pUser->m_vtInfo.VendorClearItem( i ) )
			pUser->AddUnregisterPVendorItem( i );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRegisterPVendorItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	BYTE iIndex, nType, nId;
	short nNum;
	int nCost;
#ifdef __CHIP_PLAYERSHOP
	int nBuyMode;
#endif // __CHIP_PLAYERSHOP
	ar >> iIndex >> nType >> nId >> nNum >> nCost;
#ifdef __CHIP_PLAYERSHOP
	ar >> nBuyMode;
#endif
#if __VER >= 8 //__S8_VENDOR_REVISION
	if( iIndex >= MAX_VENDOR_REVISION )
		return;
#else //__S8_VENDOR_REVISION
	if( iIndex >= MAX_VENDITEM )
		return;
#endif //__S8_VENDOR_REVISION
	if( nCost < 1 )	
		nCost = 1;

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
		if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
		{		
			pUser->AddText("Unauthorized Action.");
			return;
		}
		}
#endif		
		if( pUser->m_vtInfo.GetOther() )
			return;
		if( pUser->m_vtInfo.IsVendorOpen() )
			return;

		if( pUser->IsRegionAttr( RA_FIGHT ) )
		{
			pUser->AddDefinedText( TID_GAME_FAIL_TO_OPEN_SHOP );
			return;
		}

#if __VER >= 13 // __HOUSING
		if( pUser->GetWorld() && pUser->GetWorld()->GetID() == WI_WORLD_MINIROOM )
			return;
#endif // __HOUSING

#if __VER >= 9	// __JEFF_9
		if( CNpcChecker::GetInstance()->IsCloseNpc( pUser->GetWorld(), pUser->GetPos() ) )
		{
			// NPC±ÙÃ³ °³ÀÎ »óÁ¡ ºÒ°¡(3m) - ½Ãµµ ½Ã È®ÀÎÃ¢ÀÌ »ý¼º µÇµµ·Ï Ã³¸®
			pUser->AddDiagText( prj.GetText( TID_GAME_NPC_RADIUS ) );
//			pUser->AddDefinedText( TID_GAME_NPC_RADIUS );
			return;
		}
#endif	// __JEFF_9

#ifdef __QUIZ
		if( pUser->GetWorld() && pUser->GetWorld()->GetID() == WI_WORLD_QUIZ )
		{
			pUser->AddDefinedText( TID_GAME_FAIL_TO_OPEN_SHOP );
			return;
		}
#endif // __QUIZ

		CItemElem* pItemElem = (CItemElem *)pUser->GetItemId( nId );
		if( IsUsableItem( pItemElem ) )		
		{
			if( pItemElem->IsQuest() )
				return;

			if( pItemElem->IsBinds() )
				return;
			if( pUser->IsUsing( pItemElem ) )
			{
				pUser->AddDefinedText( TID_GAME_CANNOT_DO_USINGITEM );
				return;
			}
			
			ItemProp* pProp	= pItemElem->GetProp();
			if( pProp->dwItemKind3 == IK3_CLOAK  && pItemElem->m_idGuild != 0 )
				return;

//			if( pItemElem->m_dwItemId == II_RID_RID_BOR_EVEINSHOVER || pItemElem->m_dwItemId == II_RID_RID_BOR_LADOLF )
//				return;
			if( pProp->dwParts == PARTS_RIDE && pProp->dwItemJob == JOB_VAGRANT )
				return;

			if( pUser->m_Inventory.IsEquip( pItemElem->m_dwObjId ) )
				return;

#if __VER >= 9 // JYJ
			if( pItemElem->IsFlag( CItemElem::expired ) )
				return;
			/*
			if(pProp->dwItemKind3 == IK3_EGG && pItemElem->m_pPet) //»ç¸ÁÇÑ ÆêÀº °Å·¡ ºÒ°¡
			{
				if(pItemElem->m_pPet->GetLife() <= 0)
					return;
			}
			*/
#endif // __VER >= 9 // JYJ

#ifdef __CHIP_PLAYERSHOP
			if( nBuyMode != 1 )
			{
#ifdef __EXTENDED_CURRENCY				
				if( pUser->m_Inventory.GetEmptyCount() < 6 )
#else				
				if( pUser->m_Inventory.GetEmptyCount() < 3 )
#endif // __EXTENDED_CURRENCY
				{
					pUser->AddText( "You need more space in the Inventory for register an Item in your shop." );
					return;
				}
				int nPrice = nCost* nNum;
				CItemElem* pSellItem;
				for( int i=0; i<MAX_VENDITEM; i++ )
				{
					pSellItem = (CItemElem*)pUser->m_vtInfo.GetItem( i );
					if( pSellItem )
						nPrice += ( pSellItem->m_nCost * pSellItem->GetExtra() );
				}
				if( pUser->m_Inventory.GetEmptyCount() < ( nPrice / 9999 ) )
				{
					pUser->AddText( "You need more space in the Inventory for register an Item in your shop." );
					return;
				}
			}
#endif // __CHIP_PLAYERSHOP			

			if( nNum > pItemElem->m_nItemNum )
				nNum = pItemElem->m_nItemNum;
			if( nNum < 1 )	
				nNum = 1;

			ItemProp* pItemProp	= pItemElem->GetProp();

#if __VER < 8     //8Â÷°ÔÀÓ³»¾ÆÀÌÅÛÆÇ¸Å°¡°ÝÁ¦ÇÑÇ®±â
			if( (DWORD)nCost > (pItemProp->dwCost * 1000) )
				return;
#endif	//  __VER < 8  

#ifdef __CHIP_PLAYERSHOP
#ifdef __EXTENDED_CURRENCY			
			if( nBuyMode > 6 || nBuyMode < 1 )
				return;
#else
			if( nBuyMode > 3 || nBuyMode < 1 )
				return;
#endif // __EXTENDED_CURRENCY
			if( nBuyMode == 2 && pItemProp->dwID == II_SYS_SYS_SCR_PERIN )
			{
				pUser->AddText("You cannot register perins as currency while using it as an item!");
				return;
			}
			else
			if( nBuyMode == 3 && pItemProp->dwID == II_CHP_RED )
			{
				pUser->AddText("You cannot register chips as currency while using it as an item!");
				return;
			}
#ifdef __EXTENDED_CURRENCY
			else
			if( nBuyMode == 4 && pItemProp->dwID == II_CHIP_FARM )
			{
				pUser->AddText("You cannot register farm chips as currency while using it as an item!");
				return;
			}
			else
			if( nBuyMode == 5 && pItemProp->dwID == II_CHIP_LIGHT )
			{
				pUser->AddText("You cannot register light chips as currency while using it as an item!");
				return;
			}
			else
			if( nBuyMode == 6 && pItemProp->dwID == II_CHIP_DONATE )
			{
				pUser->AddText("You cannot register donate chips as currency while using it as an item!");
				return;
			}
#endif // __EXTENDED_CURRENCY
			pUser->m_vtInfo.VendorSetItem( nId, iIndex, nNum, nCost, nBuyMode );
			pUser->AddRegisterPVendorItem( iIndex, 0, nId, nNum, nCost, nBuyMode );
#else // __CHIP_PLAYERSHOP
			pUser->m_vtInfo.VendorSetItem( nId, iIndex, nNum, nCost );
			pUser->AddRegisterPVendorItem( iIndex, 0, nId, nNum, nCost );
#endif // __CHIP_PLAYERSHOP
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#if __VER >= 8 //__CSC_VER8_5
void CDPSrvr::OnCreateAngel( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nOrichalcum, nMoonstone;
	ItemCountSet itemset[20];
	float greenAngelRate, whiteAngelRate, blueAngelRate, redAngelRate;
	FLOAT fRate[4];
	static DWORD adwItemId[4]	= { II_SYS_SYS_QUE_ANGEL_RED, II_SYS_SYS_QUE_ANGEL_BLUE, II_SYS_SYS_QUE_ANGEL_GREEN,  II_SYS_SYS_QUE_ANGEL_WHITE };

	BOOL isSummonWhite = FALSE;
	BOOL isSummonSuccess = FALSE;
	TCHAR sendstr[1024];
	TCHAR tempchr[10];
	CHAR temp[2];
//	TCHAR createAngel[12];
	int j, k, itemcount;
	CItemElem* pItemElem;

	ar.ReadString( sendstr, 1024 );
	CString infostr = sendstr;
	
	int strlen = infostr.GetLength();
	j = 0;
	k = 0;
	itemcount = 0;
	memset(tempchr, 0, sizeof(TCHAR)*10);
	
	for(int i=0; i<strlen; i++)
	{
		temp[0] = infostr.GetAt(i);
		temp[1] = NULL;
		if(strcmp(temp, "D") == 0)
		{
			CString tempstr;
			tempstr.Format("%s", tempchr);
			
			temp[0] = infostr.GetAt(i+1);
			temp[1] = NULL;
			if(strcmp(temp, "D") == 0)
			{
				if(k <= 20)
				{
					itemset[k].extracount = atoi(tempstr);
					memset(tempchr, 0, sizeof(TCHAR)*10);
					k++;
					i++;
					itemcount++;
					j = 0;
				}
				else
					return; //k°ªÀº MAXÀÎ 20À» ³ÑÀ» ¼ö ¾ø´Ù.
			}
			else
			{
				itemset[k].itemid = atoi(tempstr);
				memset(tempchr, 0, sizeof(TCHAR)*10);
				j = 0;
			}
		}
		else
		{
			tempchr[j] = temp[0];
			j++;
		}
	}
	
	nOrichalcum = 0;
	nMoonstone = 0;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;
	
	for(i=0; i<itemcount; i++)
	{
		pItemElem = (CItemElem*)pUser->GetItemId( itemset[i].itemid );
		if(pItemElem != NULL)
		{
			switch(pItemElem->GetProp()->dwID) 
			{
				case II_GEN_MAT_ORICHALCUM01:
				case II_GEN_MAT_ORICHALCUM01_1:
					nOrichalcum += itemset[i].extracount;
					break;
				case II_GEN_MAT_MOONSTONE:
				case II_GEN_MAT_MOONSTONE_1:
					nMoonstone += itemset[i].extracount;
					break;
			};
		}
		else
			return;
	}

	// R/B/G/W
	greenAngelRate = (nOrichalcum * 1.0f) + (nMoonstone * 1.0f);
	whiteAngelRate = greenAngelRate / 10.0f;
	blueAngelRate = greenAngelRate * 2.0f;
	redAngelRate = 100.0f - ( whiteAngelRate + greenAngelRate + blueAngelRate );
	
	fRate[0]	= redAngelRate;
	fRate[1]	= fRate[0] + blueAngelRate;
	fRate[2]	= fRate[1] + greenAngelRate;
	fRate[3]	= fRate[2] + whiteAngelRate;

	float rand = xRandom(1000) / 10.0f;
	DWORD dwItemId	= 0;
	for( i = 0; i < 4; i++ )
	{
		if( rand <= fRate[i] )
		{
			dwItemId = adwItemId[i];
			break;
		}
	}	

	if( dwItemId > 0 )
	{
		if( IsValidObj(pUser) )
		{
			for(i=0; i<itemcount; i++)
			{
				pItemElem = (CItemElem*)pUser->GetItemId( itemset[i].itemid );
				if( !IsUsableItem( pItemElem ) ) //¼ÒºñµÉ ¾ÆÀÌÅÛÀÇ À¯È¿¼º °Ë»ç. ½ÇÆÐ ½Ã RETURN
					return;
			}

			if( pUser->m_Inventory.GetEmptyCount() < 1 )
			{
				pUser->AddDiagText(  prj.GetText( TID_GAME_LACKSPACE ) );
				return;
			}

			LogItemInfo aLogItem;
			aLogItem.Action = "&";
			aLogItem.SendName = pUser->GetName();
			aLogItem.RecvName = "ANGEL_MATERIAL";
			aLogItem.WorldId = pUser->GetWorld()->GetID();
			aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
			for(i=0; i<itemcount; i++)
			{
				pItemElem = (CItemElem*)pUser->GetItemId( itemset[i].itemid );
				if( pItemElem->GetExtra() > 0 )
					pItemElem->SetExtra(0);
//#ifdef __ANGEL_LOG				
				OnLogItem( aLogItem, pItemElem, itemset[i].extracount );	
//#endif // __ANGEL_LOG
				pUser->RemoveItem( (BYTE)( pItemElem->m_dwObjId ), itemset[i].extracount );	
			}

		}
		CItemElem itemElem;
		itemElem.m_dwItemId	= dwItemId;
		itemElem.m_nItemNum	= 1;
		if( pUser->CreateItem( &itemElem ) )
		{
//#ifdef __ANGEL_LOG
			LogItemInfo aLogItem;
			aLogItem.Action = "&";
			aLogItem.SendName = pUser->GetName();
			aLogItem.RecvName = "ANGEL_CREATE";
			aLogItem.WorldId = pUser->GetWorld()->GetID();
			aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
			OnLogItem( aLogItem, &itemElem, 1 );
//#endif // __ANGEL_LOG
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnAngleBuff( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	// ¿¤Á©À» ¾ø¾Ö°í ¾ÆÀÌÅÛÈ­ ÀÎº¥ ÀÚ¸®°¡ ¾ø´Ù¸é ¸Þ¼¼Áö Ã³¸®
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) )
	{
		if( pUser->HasBuffByIk3( IK3_ANGEL_BUFF ) == FALSE )
			return;

#ifdef __BUFF_1107
		IBuff* pBuff	= pUser->m_buffs.GetBuffByIk3( IK3_ANGEL_BUFF );
		if( !pBuff )
			return;
		ItemProp* pItemProp	= pBuff->GetProp();
#else	// __BUFF_1107
		LPSKILLINFLUENCE lpSkillIn = pUser->m_SkillState.GetItemBuf( IK3_ANGEL_BUFF );
		if( lpSkillIn == NULL )
			return;
		ItemProp* pItemProp = prj.GetItemProp( lpSkillIn->wID );
#endif	// __BUFF_1107
		if( pItemProp == NULL )
			return;

		int nAngel = (int)( (float)pItemProp->nAdjParamVal1 );
		if( nAngel <= 0 || 100 < nAngel  )
			nAngel = 100;

		EXPINTEGER nMaxAngelExp = prj.m_aExpCharacter[pUser->m_nAngelLevel].nExp1 / 100 * nAngel;
		if( pUser->m_nAngelExp < nMaxAngelExp )
			return;

		CItemElem itemElem;
		switch( pItemProp->dwID )
		{
		case II_SYS_SYS_QUE_ANGEL_RED:
			itemElem.m_dwItemId	= II_SYS_SYS_QUE_ANGEL_RED100;						
			break;
		case II_SYS_SYS_QUE_ANGEL_BLUE:
			itemElem.m_dwItemId	= II_SYS_SYS_QUE_ANGEL_BLUE100;
			break;
		case II_SYS_SYS_QUE_ANGEL_GREEN:
			itemElem.m_dwItemId	= II_SYS_SYS_QUE_ANGEL_GREEN100;
			break;
		default:
			itemElem.m_dwItemId	= II_SYS_SYS_QUE_ANGEL_WHITE100;
			break;
		}

		itemElem.m_nItemNum		= 1;
		if( pUser->CreateItem( &itemElem ) )
		{
			pUser->RemoveIk3Buffs( IK3_ANGEL_BUFF );

			LogItemInfo aLogItem;
			aLogItem.Action = "&";
			aLogItem.SendName = pUser->GetName();
			aLogItem.RecvName = "ANGEL_CREATE_COMPLETED";
			aLogItem.WorldId = pUser->GetWorld()->GetID();
			aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
			OnLogItem( aLogItem, &itemElem, 1 );

			char szMessage[512] = {0,};
			sprintf( szMessage, prj.GetText( TID_EVE_REAPITEM ), itemElem.GetProp()->szName );
			pUser->AddText( szMessage );			
		}
		else
			pUser->AddDefinedText( TID_GAME_NOT_INVEN_ANGEL, "" );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif //__CSC_VER8_5

#ifdef __EVE_MINIGAME
void CDPSrvr::OnKawibawiboStart( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	pUser->m_nKawibawiboState = prj.m_MiniGame.Result_Kawibawibo( pUser );
	if( pUser->m_nKawibawiboState == CMiniGame::KAWIBAWIBO_WIN )
	{
		CMiniGame::__KAWIBAWIBO Kawibawibo = prj.m_MiniGame.FindKawibawibo( pUser->m_nKawibawiboWin );
		CMiniGame::__KAWIBAWIBO KawibawiboNext = prj.m_MiniGame.FindKawibawibo( pUser->m_nKawibawiboWin + 1 );
		pUser->AddKawibawiboResult( pUser->m_nKawibawiboState, pUser->m_nKawibawiboWin, Kawibawibo.dwItemId, Kawibawibo.nItemCount, KawibawiboNext.dwItemId, KawibawiboNext.nItemCount );
	}
	else
		pUser->AddKawibawiboResult( pUser->m_nKawibawiboState, pUser->m_nKawibawiboWin );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnKawibawiboGetItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;
	
	prj.m_MiniGame.ResultItem_Kawibawibo( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnReassembleStart( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;
	
	OBJID objItemId[9];
	
	for( int i=0; i<9; ++i )
		ar >> objItemId[i];
		
	BOOL nResult = prj.m_MiniGame.Result_Reassemble( pUser, objItemId, 9 );
	if( nResult == TRUE )
		prj.m_MiniGame.ResultItem_Reassemble( pUser );
		
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif	
}

void CDPSrvr::OnReassembleOpenWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	prj.m_MiniGame.OpenWnd_Reassemble( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnAlphabetOpenWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	prj.m_MiniGame.OpenWnd_Alphabet( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnAlphabetStart( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;
	
	int nQuestionID = 0;
	OBJID objItemId[5];

	ar >> nQuestionID;
	for( int i=0; i<5; ++i )
		ar >> objItemId[i];

	int nResult = prj.m_MiniGame.Result_Alphabet( pUser, objItemId, 5, nQuestionID );
	if( nResult != CMiniGame::ALPHABET_FAILED && nResult != CMiniGame::ALPHABET_NOTENOUGH_MONEY )
		prj.m_MiniGame.ResultItem_Alphabet( pUser, nResult );
	else
		pUser->AddAlphabetResult( nResult );
//	else
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnFiveSystemOpenWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;
	
	prj.m_MiniGame.OpenWnd_FiveSystem( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnFiveSystemBet( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	int nBetNum;
	int nBetPenya;
	
	ar >> nBetNum;
	ar >> nBetPenya;

	int nResult = prj.m_MiniGame.Bet_FiveSystem( pUser, nBetNum, nBetPenya );
	if( nResult == CMiniGame::FIVESYSTEM_NOTENOUGH )
	{
		pUser->AddFiveSystemResult( nResult );
	}
	else if( nResult == CMiniGame::FIVESYSTEM_OVERMAX )
	{
		pUser->AddFiveSystemResult( nResult );
	}
	else if( nResult == CMiniGame::FIVESYSTEM_FAILED )
	{
		pUser->AddFiveSystemResult( nResult );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnFiveSystemStart( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	int nResult = prj.m_MiniGame.Result_FiveSystem( pUser );

	if( !( prj.m_MiniGame.ResultPenya_FiveSystem( pUser, nResult ) ) )
		pUser->AddFiveSystemResult( CMiniGame::FIVESYSTEM_FAILED );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}	

void CDPSrvr::OnFiveSystemDestroyWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;
	
	prj.m_MiniGame.DestroyWnd_FiveSystem( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __EVE_MINIGAME

#if __VER >= 9 // __ULTIMATE
void CDPSrvr::OnUltimateMakeItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	OBJID objItemId[MAX_JEWEL];
//	for( int i=0; i<MAX_JEWEL; i++ )
//		ar >> objItemId[i];
	ar.Read( objItemId, sizeof(OBJID) * MAX_JEWEL );

	int nResult = prj.m_UltimateWeapon.MakeItem( pUser, objItemId );
	pUser->AddUltimateMakeItem( nResult );

#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnUltimateMakeGem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;
	
	OBJID objItemId;
	ar >> objItemId;

	int nNum;
	int nResult = prj.m_UltimateWeapon.MakeGem( pUser, objItemId, nNum );
	pUser->AddUltimateMakeGem( nResult, nNum );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnUltimateTransWeapon( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	OBJID objItemWeapon;
	OBJID objItemGem1;
	OBJID objItemGem2;

	ar >> objItemWeapon;
	ar >> objItemGem1;
	ar >> objItemGem2;

	int nResult = prj.m_UltimateWeapon.TransWeapon( pUser, objItemWeapon, objItemGem1, objItemGem2 );
	pUser->AddUltimateWeapon( ULTIMATE_TRANSWEAPON, nResult );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnUltimateSetGem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	OBJID objItemWeapon;
	OBJID objItemGem;

	ar >> objItemWeapon;
	ar >> objItemGem;

	int nResult = prj.m_UltimateWeapon.SetGem( pUser, objItemWeapon, objItemGem );
	pUser->AddUltimateWeapon( ULTIMATE_SETGEM, nResult );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnUltimateRemoveGem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;
	
	OBJID objItemWeapon;
	OBJID objItemGem;
	
	ar >> objItemWeapon;
	ar >> objItemGem;
	
	int nResult = prj.m_UltimateWeapon.RemoveGem( pUser, objItemWeapon, objItemGem );

	if(nResult == CUltimateWeapon::ULTIMATE_SUCCESS)
	{
		//¼º°ø ¸Þ¼¼Áö Ãâ·Â
		pUser->AddDefinedText( TID_GAME_REMOVEGEM_SUCCESS, "" );
		pUser->AddPlaySound( SND_INF_UPGRADESUCCESS );		
		if((pUser->IsMode( TRANSPARENT_MODE ) ) == 0)
			g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_SUCCESS, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);		
	}
	else if(nResult == CUltimateWeapon::ULTIMATE_FAILED)
	{
		// ½ÇÆÐ ¸Þ¼¼Áö Ãâ·Â
		pUser->AddDefinedText( TID_GAME_REMOVEGEM_FAILED, "" );
		pUser->AddPlaySound( SND_INF_UPGRADEFAIL );
		if((pUser->IsMode( TRANSPARENT_MODE ) ) == 0)
			g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_FAIL, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);				
	}
	pUser->AddUltimateWeapon( ULTIMATE_REMOVEGEM, nResult );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnUltimateEnchantWeapon( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	OBJID objItemWeapon;
	OBJID objItemGem;
	
	ar >> objItemWeapon;
	ar >> objItemGem;

	int nResult = prj.m_UltimateWeapon.EnchantWeapon( pUser, objItemWeapon, objItemGem );

	if(nResult == CUltimateWeapon::ULTIMATE_SUCCESS)
	{
		//¼º°ø ¸Þ¼¼Áö Ãâ·Â
		pUser->AddDefinedText( TID_UPGRADE_SUCCEEFUL, "" );
		pUser->AddPlaySound( SND_INF_UPGRADESUCCESS );		
		if((pUser->IsMode( TRANSPARENT_MODE ) ) == 0)
			g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_SUCCESS, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);		
	}
	else if(nResult == CUltimateWeapon::ULTIMATE_FAILED)
	{
		// ½ÇÆÐ ¸Þ¼¼Áö Ãâ·Â
		pUser->AddDefinedText( TID_UPGRADE_FAIL, "" );
		pUser->AddPlaySound( SND_INF_UPGRADEFAIL );
		if((pUser->IsMode( TRANSPARENT_MODE ) ) == 0)
			g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_INT_FAIL, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);				
	}
	pUser->AddUltimateWeapon( ULTIMATE_ENCHANTWEAPON, nResult );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __ULTIMATE

#ifdef __TRADESYS
void CDPSrvr::OnExchange( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == FALSE )
		return;

	int nMMIid;
	int nListNum;

	ar >> nMMIid;
	ar >> nListNum;
	
#ifdef __EXCHANGE_NPC_FIX
	if( !CNpcChecker::GetInstance()->IsCloseNpc( nMMIid, pUser->GetWorld(), pUser->GetPos() ) )
	{
		pUser->AddDefinedText( TID_EXCHANGE_BUGG_DETECTED );
		Error( "ExchangeScript() : Exchange without NPC detected - [User: %s, %07d] | MMI: [%d]", pUser->GetName(), pUser->m_idPlayer, nMMIid); 
		g_DPSrvr.QueryDestroyPlayer( pUser->m_Snapshot.dpidCache, pUser->m_Snapshot.dpidUser, pUser->m_dwSerial, pUser->m_idPlayer );
		return;
	}
#endif // __EXCHANGE_NPC_FIX

	if( nListNum < 0 )
	return;

	int	nResult = prj.m_Exchange.ResultExchange( pUser, nMMIid, nListNum );

	pUser->AddExchangeResult( EXCHANGE_RESULT, nResult );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __TRADESYS

void CDPSrvr::InviteParty( u_long uLeaderid, u_long uMemberid, BOOL bTroup )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUserByPlayerID( uMemberid );
	CUser* pLeaderUser = g_UserMng.GetUserByPlayerID( uLeaderid );
	
	if( IsValidObj( pLeaderUser ) && IsValidObj( pUser ) )
	{
		// ´ëÀüÀå¿¡¼­´Â ÆÄÆ¼¸¦ ÇÒ¼ö ¾ø½À´Ï´Ù.
/*
		if ( pUser->m_nJob == JOB_VAGRANT || pUser->m_nJob == JOB_ASSIST || pUser->m_nJob == JOB_RINGMASTER || pUser->m_nJob == JOB_RINGMASTER_MASTER || pUser->m_nJob == JOB_RINGMASTER_HERO || pUser->m_nJob == JOB_FLORIST_HERO )
		{
			pLeaderUser->AddText("A Vagrant or a Assist->Ringmaster can't join any party");
			return;
		}
		
		if ( pLeaderUser->m_nJob == JOB_VAGRANT || pLeaderUser->m_nJob == JOB_ASSIST || pLeaderUser->m_nJob == JOB_RINGMASTER || pLeaderUser->m_nJob == JOB_RINGMASTER_MASTER || pLeaderUser->m_nJob == JOB_RINGMASTER_HERO || pLeaderUser->m_nJob == JOB_FLORIST_HERO )
		{	
			pLeaderUser->AddText("A Vagrant or a Assist->Ringmaster can't join any party");
			return;
		}
*/			
		CWorld* pWorld = pUser->GetWorld();
		if( ( pWorld && pWorld->GetID() == WI_WORLD_GUILDWAR ) || pLeaderUser->GetWorld() && pLeaderUser->GetWorld()->GetID() == WI_WORLD_GUILDWAR )
		{			
			pLeaderUser->AddText( prj.GetText(TID_GAME_GUILDCOMBAT_CANNOT_PARTY) );// "¼öÁ¤ÇØ¾ßÇÔ : ±æµå´ëÀüÀå¿¡´Â ÆÄÆ¼¸¦ ÇÒ¼ö ¾ø½À´Ï´Ù" );
			return;
		}

#ifdef __PVP_MATCH
		if( pUser->GetMatchId() != NULL_ID || pLeaderUser->GetMatchId() != NULL_ID )
		{
			pLeaderUser->AddDefinedText(TID_GAME_PVPMATCH_PARTY);
			return;
		}
#endif

#if __VER >= 11 // __GUILD_COMBAT_1TO1
		if( g_GuildCombat1to1Mng.IsPossibleUser( pUser ) )
		{
			pLeaderUser->AddText( prj.GetText(TID_GAME_GUILDCOMBAT_CANNOT_PARTY) );// "¼öÁ¤ÇØ¾ßÇÔ : ±æµå´ëÀüÀå¿¡´Â ÆÄÆ¼¸¦ ÇÒ¼ö ¾ø½À´Ï´Ù" );
			return;
		}
#endif // __GUILD_COMBAT_1TO1

#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
		if( 0 < pUser->m_nDuel ||  0 < pLeaderUser->m_nDuel )
		{
			return;
		}
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma
		
		if( pLeaderUser->m_nDuel == 2 )
		{			
			pLeaderUser->AddDefinedText( TID_GAME_PPVP_ADDPARTY, "" );		// ±Ø´Ü µà¾óÁß¿£ ÃÊÃ» ¸øÇÔ´Ù.
		} 
		else
		{
			if( 0 < (CMover*)pUser->GetPartyId() )	// ÀÌ¹Ì ÆÄÆ¼°¡ ÀÖÀ»¶§
			{
				pLeaderUser->AddPartyRequestCancel( uLeaderid, uMemberid, 1 );
			}
			else
			{
				if( pUser->IsAttackMode() )
					pLeaderUser->AddDefinedText( TID_GAME_BATTLE_NOTPARTY, "" );
				else
					pUser->AddPartyRequest( pLeaderUser, pUser, bTroup );
			}
		}
	}
	else
	{
		if( IsValidObj( pLeaderUser ) )
			pLeaderUser->AddPartyRequestCancel( uLeaderid, uMemberid, 4 );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::InviteCompany( CUser* pUser, OBJID objid )
{
#ifdef __SYSSECURITY
try{
#endif
#if __VER >= 12 // __SECRET_ROOM
	if( !IsInviteAbleGuild( pUser ) )
	{
		return;
	}
#endif // __SECRET_ROOM
	
	if( IsValidObj( pUser ) )
	{
		CUser* pUsertmp	= prj.GetUser( objid );
		if( IsValidObj( pUsertmp ) )
		{
#ifdef __NO_TRADE
		if(g_eLocal.GetState(EVE_NO_TRADE))
		{
			if(!pUser->IsAuthorization(AUTH_GENERAL) && !pUser->IsAuthorization(AUTH_ADMINISTRATOR) && !pUser->IsAuthorization(AUTH_DEVELOPER))
			{		
				pUser->AddText("Unauthorized Action.");
				return;
			}
		}
#endif			
			CGuild* pGuild	= g_GuildMng.GetGuild( pUser->m_idGuild );
			if( pGuild )
			{
				CGuildMember* pMember	= pGuild->GetMember( pUser->m_idPlayer );
				if( !pMember )
				{
					// is not member
					return;
				}
				if( !pGuild->IsCmdCap( pMember->m_nMemberLv, PF_INVITATION ) )
				{
					// have no power
					pUser->AddDefinedText( TID_GAME_GUILDINVAITNOTWARR );
					return;
				}
				CGuild* pGuildtmp	= g_GuildMng.GetGuild( pUsertmp->m_idGuild );
				if( pGuildtmp && pGuildtmp->IsMember( pUsertmp->m_idPlayer ) )
				{
					// is already guild member
					pUser->AddDefinedText( TID_GAME_COMACCEPTHAVECOM, "%s", pUsertmp->GetName( TRUE ) );
				}
				else
				{
#if __VER >= 8 // 8Â÷ µà¾ó 061226 ma
					if( 0 < pUsertmp->m_nDuel )
					{
						return;
					}
#endif // __VER >= 8 // 8Â÷ µà¾ó 061226 ma

					if( !pGuild->GetWar() )
					{
						if( pUsertmp->IsAttackMode() )
						{
							pUser->AddDefinedText( TID_GAME_BATTLE_NOTGUILD, "" );
						} 
						else
						{
							
							pUsertmp->m_idGuild	= 0;
							pUsertmp->AddGuildInvite( pGuild->m_idGuild, pUser->m_idPlayer );
							pUser->AddDefinedText( TID_GAME_COMACCEPTKINGPIN, "%s", pUsertmp->GetName( TRUE ) );
						}
					}
					else
					{
						pUser->AddDefinedText( TID_GAME_GUILDWARNOMEMBER );
					}
				}
			}
		}
	}	
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#if __VER >= 12 // __SECRET_ROOM
BOOL CDPSrvr::IsInviteAbleGuild( CUser* pUser )
{
#ifdef __SYSSECURITY
try{
#endif
	CGuild* pGuild = pUser->GetGuild();
	if( !pGuild )
		return FALSE;

	// ±æµå´ëÀü
	if( g_GuildCombatMng.m_nState != CGuildCombat::CLOSE_STATE )
	{
		if( g_GuildCombatMng.FindGuildCombatMember( pUser->m_idGuild ) &&
			g_GuildCombatMng.FindGuildCombatMember( pUser->m_idGuild )->bRequest )
		{
			pUser->AddDefinedText( TID_GAME_GUILDCOMBAT_NOT_INVITATION_GUILD );
			return FALSE;
		}
	}

	// 1:1 ±æµå´ëÀü
	if( g_GuildCombat1to1Mng.m_nState != CGuildCombat1to1Mng::GC1TO1_CLOSE )
	{
		if( g_GuildCombat1to1Mng.GetTenderGuildIndexByUser( pUser ) != NULL_ID )
		{
			pUser->AddDefinedText( TID_GAME_GUILDCOMBAT1TO1_NOT_INVITATION_GUILD );
			return FALSE;
		}
	}

	// ºñ¹ÐÀÇ ¹æ
	if( CSecretRoomMng::GetInstance()->m_nState != SRMNG_CLOSE )
	{
		map<BYTE, CSecretRoomContinent*>::iterator it = CSecretRoomMng::GetInstance()->m_mapSecretRoomContinent.begin();
		for( ; it!=CSecretRoomMng::GetInstance()->m_mapSecretRoomContinent.end(); it++ )
		{
			CSecretRoomContinent* pSRCont = it->second;
			if( pSRCont && ( pSRCont->GetTenderGuild( pGuild->GetGuildId() ) != NULL_ID ) )
			{
				pUser->AddDefinedText( TID_GAME_SECRETROOM_NOT_INVITATION_GUILD );
				return FALSE;
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
	return TRUE;
}
#endif // __SECRET_ROOM

#if __VER < 12 // __EXT_PIERCING
BOOL CDPSrvr::IsPiercingSize( CUser* pUser, CItemElem* pItemElem0, CItemElem* pItemElem1, CItemElem* pItemElem2, int& nError )
{
#ifdef __SYSSECURITY
try{
#endif
	if( IsUsableItem( pItemElem0 ) == FALSE || IsUsableItem( pItemElem1 ) == FALSE )
		return FALSE;
	
	if( pUser->m_Inventory.IsEquip( pItemElem0->m_dwObjId ) )
	{
		nError = TID_GAME_EQUIPPUT;
		return FALSE;
	}	
	
	//////////////// Ã¹¹øÂ° ¾ÆÀÌÅÛ //////////////// 
	if( pItemElem0->GetProp()->dwItemKind3 != IK3_SUIT )
	{
		nError = TID_PIERCING_POSSIBLE_ITEM;
		return FALSE;
	}
		
	// ÇÇ¾î½Ì »çÀÌÁî °Ë»ç Áö±ÝÀº 4°³°¡ ÃÖ°í	
	if( pItemElem0->GetPiercingSize() >= MAX_PIERCING_SUIT )
	{
		nError = TID_PIERCING_POSSIBLE;
		return FALSE;
	}
	//////////////// µÎ¹øÂ° ¾ÆÀÌÅÛ //////////////// 
	// ´ÙÀÌ½ºÀÎÁö °Ë»ç
	   if( pItemElem1->GetProp()->dwItemKind3 != IK3_PIERDICE 
/*
#if __VER >= 19
		&& pItemElem1->GetProp()->dwItemKind3 != IK3_SMELT_ACCESSORY_MATERIAL				
#endif				
*/
		)
	{
		nError = TID_UPGRADE_ERROR_WRONGUPLEVEL;			
		return FALSE;					
	}
	
#if __VER >= 8 //__Y_NEW_ENCHANT
	if( pItemElem1->GetProp()->dwID != II_GEN_MAT_MOONSTONE 
		&& pItemElem1->GetProp()->dwID != II_GEN_MAT_MOONSTONE_1 )
#else //__Y_NEW_ENCHANT
	if( pItemElem1->GetProp()->dwID != II_GEN_MAT_DIE_EIGHT && pItemElem1->GetProp()->dwID != II_GEN_MAT_DIE_TEN )
#endif //__Y_NEW_ENCHANT
	{
		nError = TID_SBEVE_NOTUSEITEM;			// ÇÇ¾î½Ì¿¡ ÇÊ¿äÇÑ ÁÖ»çÀ§°¡ ¾Æ´Ï¸é ºÒ°¡´É
		return FALSE;
	}
	//////////////// ¼¼¹øÂ° ¾ÆÀÌÅÛ //////////////// 
	if( IsUsableItem( pItemElem2 ) && pItemElem2->m_dwItemId != II_SYS_SYS_SCR_PIEPROT )
	{
		nError = TID_SBEVE_NOTUSEITEM;			// »ó¿ë¾ÆÀÌÅÛÀÌ ¾Æ´Ï¸é ºÒ°¡´É
		return FALSE;
	}
	
	return TRUE;
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
	//return TRUE; // ADDED RETURN TRUE->SUCCESS
}
#endif // __EXT_PIERCING

CCommonCtrl* CreateExpBox( CUser* pUser )
{
//#ifdef __SYSSECURITY
//try{
//#endif
//#if __VER >= 9 // __S_9_ADD
//	return NULL;
//#endif // __S_9_ADD
	CWorld* pWorld = pUser->GetWorld();

	if( pWorld == NULL  )
		return NULL;

	///////////////////////////////////////////////////////////////////////
	// °æÇèÄ¡°¡ ±ðÀÌÁö ¾ÊÀ¸¸é µå¶øÀ» ¾ÈÇÔ!!!
	CMover* pMover = (CMover*)pUser;
	
	float fRate = 0.1f, fDecExp = 0.0f;
	BOOL  bPxpClear = FALSE, bLvDown = FALSE;
	int   nLevel	= pMover->GetLevel();	
	pMover->GetDieDecExp( nLevel, fRate, fDecExp, bPxpClear, bLvDown );
	if( fDecExp )
	{
#if __VER >= 8 // __S8_PK
		pMover->GetDieDecExpRate( fDecExp, 0, FALSE );
#else // __VER >= 8 // __S8_PK
		pMover->GetDieDecExpRate( fDecExp, 0, pMover->m_nSlaughter );
#endif // __VER >= 8 // __S8_PK
	}

	// Ãàº¹ÀÇ µÎ·ç¸¶¸® »ç¿ë½Ã¿¡´Â °æÇèÄ¡ »óÀÚ ¸¸µéÁö ¾Ê´Â´Ù...

	if( pMover->IsSMMode( SM_REVIVAL ) )
		fDecExp = 0.0f;

	if( pMover->GetExp1() == 0 )
		fDecExp = 0.0f;	

	if( pMover->m_bLastPK || pMover->m_bGuildCombat || pMover->m_bLastDuelParty )		// ¹«Á¶°Ç °æÇèÄ¡ ¾È±ï´Â´Ù...
		fDecExp = 0.0f;			
		
	if( fDecExp == 0.0f )
		return NULL;
	
	CCommonCtrl* pCtrl	= (CCommonCtrl*)CreateObj( D3DDEVICE, OT_CTRL, 46 );
	
	if( !pCtrl )
		return NULL;
	///////////////////////////////////////////////////////////////////////

	pCtrl->m_CtrlElem.m_dwSet    = UA_PLAYER_ID;
	pCtrl->m_idExpPlayer = pUser->m_idPlayer;
	
	EXPINTEGER	nDecExp = (EXPINTEGER)(prj.m_aExpCharacter[pUser->m_nLevel+1].nExp1 * fDecExp );	// ÇöÀç·¹º§ÀÇ ÃÖ´ë°æÇèÄ¡ * ÆÛ¼¾Æ®

	if( nDecExp > pMover->GetExp1() )
		nDecExp = pMover->GetExp1();
	
	pCtrl->m_nExpBox     = (EXPINTEGER)(nDecExp * 0.3f);
	pCtrl->m_dwDelete    = timeGetTime() + MIN( 30 );
	
	pCtrl->SetPos( pUser->GetPos() );
	
	pUser->AddDefinedText(TID_GAME_EXPBOX_INFO_MSG, "" );
	pUser->AddChatText(   TID_GAME_EXPBOX_INFO_MSG, "");
	return pCtrl;
//#ifdef __SYSSECURITY
//}
//catch(...)
//{
//	Error("Error on Line %d in %s",__LINE__,__FILE__);
//}
//return NULL;
//#endif
}

#if __VER >= 9	// __PET_0410
void CDPSrvr::OnPetRelease( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( !pUser->HasActivatedSystemPet() )
		{
			pUser->AddDefinedText( TID_GAME_PET_NOT_FOUND );
		}
		else
		{
			CItemElem* pItemElem	= pUser->GetPetItem();
			if( pItemElem && pItemElem->m_pPet )
				pUser->PetRelease();
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnUsePetFeed( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CPet* pPet	= pUser->GetPet();
		if( pPet == NULL )
		{
			pUser->AddDefinedText( TID_GAME_PET_NOT_FOUND );
			return;
		}
		DWORD dwFeedId;		// ¸ÔÀÌ ½Äº°ÀÚ
		short nNum;
		ar >> dwFeedId;
#if __VER < 12 // __PET_0519
		ar >> nNum;		// ¸ÔÀÌ °³¼ö¸¦ ¼­¹ö¿¡¼­ ±¸ÇÏµµ·Ï ¼öÁ¤
#endif	// __PET_0519
		CItemElem* pFeed	= static_cast<CItemElem*>( pUser->GetItemId( dwFeedId ) );
		if( IsUsableItem( pFeed ) == FALSE )
			return;
		if( !pFeed->IsFeed() )
			return;

#if __VER >= 12 // __PET_0519
		nNum	= pFeed->m_nItemNum;
#else	// __PET_0519
		if( nNum <= 0 )
			nNum	= 1;
		if( nNum > pFeed->m_nItemNum )
			nNum	= pFeed->m_nItemNum;
		if( nNum > 1000 )	// 0723
			nNum	= 1000;
#endif	// __PET_0519

		int nMaxNum	= 0;
		if( pPet->GetLevel() == PL_EGG )
		{
			nMaxNum	= MAX_PET_EGG_EXP - pPet->GetExp();
		}
		else
		{
			nMaxNum	= pPet->GetMaxEnergy() - pPet->GetEnergy();
			nMaxNum	/= 2;	// ¸ÔÀÌ 1´ç ±â·Â 2È¸º¹	// 0723
		}

		if( nNum > nMaxNum )
			nNum	= nMaxNum;
		if( nNum == 0 )
			return;

		if( pPet->GetLevel() == PL_EGG )
		{
			pPet->SetExp( pPet->GetExp() + nNum );
			pUser->AddPetSetExp( pPet->GetExp() );
		}
		else
		{
			pPet->SetEnergy( pPet->GetEnergy() + nNum * 2 );	// ¸ÔÀÌ 1´ç ±â·Â 2È¸º¹	// 0723
			g_UserMng.AddPetFeed( pUser, pPet->GetEnergy() );
		}
		pUser->UpdateItem( (BYTE)( pFeed->m_dwObjId ), UI_NUM, pFeed->m_nItemNum - nNum );
#if __VER >= 12 // __PET_0519
		pUser->AddDefinedText( TID_GAME_PETFEED_S01, "%d", nNum );
#endif	// __PET_0519

		// log
		CItemElem* pPetItem	= pUser->GetPetItem();
		g_dpDBClient.CalluspPetLog( pUser->m_idPlayer, pPetItem->GetSerialNumber(), nNum, PETLOGTYPE_FEED, pPet );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnMakePetFeed( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		DWORD dwMaterialId, dwToolId;
		short nNum;

		ar >> dwMaterialId >> dwToolId >> nNum;

		BOOL bTool	= FALSE;
		CItemElem* pTool	= NULL;
		if( dwToolId != NULL_ID )
		{
			pTool	= (CItemElem*)pUser->GetItemId( dwToolId );
			if( IsUsableItem( pTool ) )
			{
				if( pTool->m_dwItemId == II_SYS_SYS_FEED_MAKER )
					bTool	= TRUE;
			}
			if( !bTool )	// error
				return;
		}

		// Æê Å×ÀÌ¸Ó¿¡ ÀÇÇÑ ¸ÔÀÌ Á¦Á¶ ½Ã, Æê Å×ÀÌ¸Ó¿Í ÀÎÁ¢ÇØ ÀÖÁö ¾ÊÀ¸¸é ¹«½Ã
		if( bTool == FALSE && CNpcChecker::GetInstance()->IsCloseNpc( MMI_PET_FOODMILL, pUser->GetWorld(), pUser->GetPos() ) == FALSE )
			return;

		CItemElem* pMaterial	= (CItemElem*)pUser->GetItemId( dwMaterialId );
		if( IsUsableItem( pMaterial ) == FALSE )
		{
			// error
			return;
		}
		ItemProp* pProp	= pMaterial->GetProp();
		if( pProp == NULL )
		{
			// error
			return;
		}

		if( pMaterial->IsCharged() )
		{
			pUser->AddDefinedText( TID_GAME_PET_FEED_CHARGED );
			return;
		}

		if( pProp->dwItemKind3 != IK3_GEM )
		{
			pUser->AddDefinedText( TID_GAME_PET_IS_NOT_FEED );
			return;
		}

		if( nNum <= 0 )
			nNum	= 1;
		if( nNum > pMaterial->m_nItemNum )
			nNum	= pMaterial->m_nItemNum;

		if( pUser->m_Inventory.IsEquip( dwMaterialId ) )
		{
			pUser->AddDefinedText( TID_GAME_PET_FEED_EQUIPED );
			return;
		}

		CItemElem itemElem;
		itemElem.m_dwItemId		= II_SYS_SYS_FEED_01;
		int nTotalFeed	= 0;
		int nPackMax	= itemElem.GetProp()->dwPackMax;
		for( int i = 0; i < nNum; i++ )
		{
			int nFeed	= CPetProperty::GetInstance()->GetFeedEnergy( pProp->dwCost, (int)bTool );
			if( nTotalFeed + nFeed > nPackMax )
			{
				nNum	= i;
				break;
			}
			nTotalFeed	+= nFeed;
		}
		itemElem.m_nItemNum		= nTotalFeed;
		itemElem.m_nHitPoint	= -1;

		int nResult = pUser->CreateItem( &itemElem );
		if( nResult )
		{
			//¸ÔÀÌ ¸¸µé±â ·Î±× : pMaterialÀÌ ¾ø¾îÁú ¸ÔÀÌ Àç·á, itemElem.m_nItemNumÀÌ »õ·Î »ý¼ºµÈ ¸ÔÀÌ ·®
			LogItemInfo aLogItem;
			aLogItem.Action = "~";
			aLogItem.SendName = pUser->GetName();
			aLogItem.RecvName = "PET_FOOD_MATERIAL_REMOVE";
			aLogItem.WorldId = pUser->GetWorld()->GetID();
			aLogItem.Gold = aLogItem.Gold2 = pUser->GetGold();
			OnLogItem( aLogItem, pMaterial, nNum );

			aLogItem.RecvName = "PET_FOOD_CREATE";
			OnLogItem( aLogItem, &itemElem, itemElem.m_nItemNum );

			pUser->UpdateItem( (BYTE)( pMaterial->m_dwObjId ), UI_NUM, pMaterial->m_nItemNum - nNum );
			if( bTool )
				pUser->UpdateItem( (BYTE)( pTool->m_dwObjId ), UI_NUM, pTool->m_nItemNum - 1 );
		}
		pUser->AddPetFoodMill(nResult, itemElem.m_nItemNum);
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPetTamerMistake( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwId;
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ar >> dwId;
		CItemElem* pItemElem	= (CItemElem*)pUser->GetItemId( dwId );
		if( pItemElem && pItemElem->m_dwItemId == II_SYS_SYS_SCR_PET_TAMER_MISTAKE ) // m_dwItemId
		{
			CPet* pPet	= pUser->GetPet();
			if( pPet )
			{
				if( pPet->GetLevel() >= PL_C && pPet->GetLevel() <= PL_S )
				{
					// ÇöÀç ·¹º§¿¡¼­ ¾òÀº ´É·ÂÄ¡°¡ Ãë¼ÒµÇ¸ç,
					// Àü ´Ü°è ·¹º§, °æÇèÄ¡ 100%·Î µ¹¾Æ°£´Ù.
					pPet->SetAvailLevel( pPet->GetLevel(), 0 );		// ´É·ÂÄ¡ Ãë¼Ò
					pPet->SetLevel( pPet->GetLevel() - 1 );
					pPet->SetExp( MAX_PET_EXP );
					// ±âÁ¸ ¹öÇÁ Á¦°Å
					if( pUser->HasPet() )
						pUser->RemovePet();
					pUser->AddPet( pPet, PF_PET_LEVEL_DOWN );	// í»
					g_UserMng.AddPetLevelup( pUser, MAKELONG( (WORD)pPet->GetIndex(), (WORD)pPet->GetLevel() ) );	// öâ
					pUser->UpdateItem( (BYTE)( pItemElem->m_dwObjId ), UI_NUM, pItemElem->m_nItemNum - 1 );

					// log
					CItemElem* pPetItem		= pUser->GetPetItem();
					g_dpDBClient.CalluspPetLog( pUser->m_idPlayer, pPetItem->GetSerialNumber(), 0, PETLOGTYPE_MISTAKE, pPet );
				}
				else
				{
					pUser->AddDefinedText( TID_GAME_PET_BETWEEN_C_TO_S );
				}
			}
			else
			{
				pUser->AddDefinedText( TID_GAME_PET_NOT_FOUND );
			}
		}
		else
		{
			// error
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnPetTamerMiracle( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwId;
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ar >> dwId;
		CItemElem* pItemElem	= (CItemElem*)pUser->GetItemId( dwId );
		if( pItemElem && pItemElem->m_dwItemId == II_SYS_SYS_SCR_PET_TAMER_MIRACLE )
		{
			CPet* pPet	= pUser->GetPet();
			if( pPet )
			{
				if( pPet->GetLevel() >= PL_B && pPet->GetLevel() <= PL_S )
				{
					// ÇöÀç ·¹º§°ú ±× Àü ·¹º§¿¡¼­ ¾òÀº ´É·ÂÄ¡°¡ Ãë¼ÒµÇ¸ç,
					// ´Ù½Ã ·£´ýÇÏ°Ô ¾ò°Ô µÈ´Ù.
					pPet->SetAvailLevel( pPet->GetLevel() - 1, 0 );		// ´É·ÂÄ¡ Ãë¼Ò
					pPet->SetAvailLevel( pPet->GetLevel(), 0 );		// ´É·ÂÄ¡ Ãë¼Ò
					// ÀÓÀÇ ´É·ÂÄ¡ »ó½Â
					BYTE nAvailLevel	= CPetProperty::GetInstance()->GetLevelupAvailLevel( pPet->GetLevel() - 1 );
					pPet->SetAvailLevel( pPet->GetLevel() - 1, nAvailLevel );
					nAvailLevel	= CPetProperty::GetInstance()->GetLevelupAvailLevel( pPet->GetLevel() );
					pPet->SetAvailLevel( pPet->GetLevel(), nAvailLevel );

					if( pUser->HasPet() )
						pUser->RemovePet();
					pUser->AddPet( pPet, PF_PET_GET_AVAIL );	// í»	// PF_PET_GET_AVAIL 
					g_UserMng.AddPetLevelup( pUser, MAKELONG( (WORD)pPet->GetIndex(), (WORD)pPet->GetLevel() ) );	// öâ
					pUser->UpdateItem( (BYTE)( pItemElem->m_dwObjId ), UI_NUM, pItemElem->m_nItemNum - 1 );

					// log
					CItemElem* pPetItem		= pUser->GetPetItem();
					g_dpDBClient.CalluspPetLog( pUser->m_idPlayer, pPetItem->GetSerialNumber(), 0, PETLOGTYPE_MIRACLE, pPet );
				}
				else
				{
					pUser->AddDefinedText( TID_GAME_PET_BETWEEN_B_TO_S );
				}
			}
			else
			{
				pUser->AddDefinedText( TID_GAME_PET_NOT_FOUND );
			}
		}
		else
		{
			// error
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnFeedPocketInactive( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_PET_FEED_POCKET ) )
			pUser->RemoveBuff( BUFF_ITEM, II_SYS_SYS_SCR_PET_FEED_POCKET );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __PET_0410

#if __VER >= 9 // __CSC_VER9_2
void CDPSrvr::OnModifyStatus( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nStrCount, nStaCount, nDexCount, nIntCount;
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	ar >> nStrCount >> nStaCount >> nDexCount >> nIntCount;
	
	if((nStrCount < 0 || nStaCount < 0 || nDexCount < 0 || nIntCount < 0) ||
		(nStrCount + nStaCount + nDexCount + nIntCount <= 0)) //¾ç¼ö °Ë»ç ¹× ÇÕÀÌ 0ÀÌÇÏÀÏ °æ¿ì Áß´Ü.
		return;
	
	// HACK FIX
	if( nStrCount > pUser->m_nRemainGP || nStaCount > pUser->m_nRemainGP || nDexCount > pUser->m_nRemainGP || nIntCount > pUser->m_nRemainGP )
		return;
	// HACK FIX END

	if( pUser->m_nRemainGP >= (nStrCount + nStaCount + nDexCount + nIntCount) )
	{
		pUser->m_nStr += nStrCount;
		pUser->m_nSta += nStaCount;
		pUser->m_nDex += nDexCount;
		pUser->m_nInt += nIntCount;
		pUser->m_nRemainGP = pUser->m_nRemainGP - (nStrCount + nStaCount + nDexCount + nIntCount);
		pUser->AddSetState( pUser->m_nStr, pUser->m_nSta, pUser->m_nDex, pUser->m_nInt, pUser->m_nRemainGP );
#if __VER >= 13 // __HONORABLE_TITLE			// ´ÞÀÎ
		pUser->CheckHonorStat();
		pUser->AddHonorListAck();//09.02.12
		g_UserMng.AddHonorTitleChange( pUser, pUser->m_nHonor);
#endif	// __HONORABLE_TITLE			// ´ÞÀÎ
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}	
#endif //__CSC_VER9_2

#if __VER >= 10 // __LEGEND	//	9Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans
void CDPSrvr::OnLegendSkillStart( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;
	
	OBJID objItemId[5];
	
	for( int i=0; i<5; ++i )
		ar >> objItemId[i];

	if(!pUser->IsHero() && !pUser->IsLegendHero())
        return;

	for( i = 0; i < MAX_SKILL_JOB; i++ ) 
	{				
		LPSKILL lpSkill = &(pUser->m_aJobSkill[i]);
		if( lpSkill && lpSkill->dwSkill != NULL_ID )
		{
			ItemProp* pSkillProp    = prj.GetSkillProp( lpSkill->dwSkill );			
			if( pSkillProp == NULL )
				continue;
			if( pSkillProp->dwItemKind1 != JTYPE_HERO)
				continue;
			if( lpSkill->dwLevel > 4 )
			{
				pUser->AddLegendSkillResult(-1);
				return;
			}
		}
	}	

	CItemElem* pItemElem[5];
	// ÀÏÄ¡ÇÏ´ÂÁö °Ë»ç (ÀÎº¥Åä¸®¿¡¼­ °Ë»ç)
	for( i=0; i<5; i++ )
	{
		pItemElem[i]	= (CItemElem*)pUser->m_Inventory.GetAtId( objItemId[i] );
		if( IsUsableItem( pItemElem[i] ) == FALSE )
			return ;
	}

	if( pItemElem[0]->m_dwItemId != II_GEN_MAT_DIAMOND ||
		pItemElem[1]->m_dwItemId != II_GEN_MAT_EMERALD ||
		pItemElem[2]->m_dwItemId != II_GEN_MAT_SAPPHIRE ||
		pItemElem[3]->m_dwItemId != II_GEN_MAT_RUBY ||
		pItemElem[4]->m_dwItemId != II_GEN_MAT_TOPAZ )
		return;

	// ¸ðµÎ ÀÏÄ¡ÇÏ¸é º¸¼® ¾ÆÀÌÅÛ »èÁ¦
	for( i=0; i<5 ; i++ )
	{
		LogItemInfo aLogItem;
		aLogItem.Action = "+";
		aLogItem.SendName = pUser->GetName();
		aLogItem.RecvName = "LEGENDSKILL_USE";
		aLogItem.WorldId = pUser->GetWorld()->GetID();
		OnLogItem( aLogItem, pItemElem[i], 1 );
		pUser->RemoveItem( (BYTE)( objItemId[i] ), (short)1 );
	}

	
	if( xRandom(1000) > 766 )
	{
		for( i = 0; i < MAX_SKILL_JOB; i++ ) 
		{				
			LPSKILL lpSkill = &(pUser->m_aJobSkill[i]);
			if( lpSkill && lpSkill->dwSkill != NULL_ID )
			{
				ItemProp* pSkillProp    = prj.GetSkillProp( lpSkill->dwSkill );			
				if( pSkillProp == NULL )
					continue;
				if( pSkillProp->dwItemKind1 != JTYPE_HERO)
					continue;
				lpSkill->dwLevel++;

				g_dpDBClient.SendLogSkillPoint( LOG_SKILLPOINT_USE, 1, (CMover*)pUser, &(pUser->m_aJobSkill[i]) );
			}
		}	
		g_UserMng.AddCreateSfxObj((CMover *)pUser, XI_SYS_EXCHAN01, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z);
		pUser->AddDoUseSkillPoint( &(pUser->m_aJobSkill[0]), pUser->m_nSkillPoint );
#ifdef __S_NEW_SKILL_2
		g_dpDBClient.SaveSkill( pUser );
#endif // __S_NEW_SKILL_2
		pUser->AddLegendSkillResult(TRUE);	
	}
	else
	{
		pUser->AddLegendSkillResult(FALSE);
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	//__LEGEND	//	9Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans

#if __VER >= 11 // __GUILD_COMBAT_1TO1
void CDPSrvr::OnGC1to1TenderOpenWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	g_GuildCombat1to1Mng.SendTenderGuildOpenWnd( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGC1to1TenderView( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	g_GuildCombat1to1Mng.SendTenderGuildView( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGC1to1Tender( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;
	
	int nPenya;
	ar >> nPenya;

	g_GuildCombat1to1Mng.SetTenderGuild( pUser, nPenya );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGC1to1CancelTender( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	g_GuildCombat1to1Mng.SetCancelTenderGuild( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGC1to1FailedTender( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	g_GuildCombat1to1Mng.SetFailedTenderGuild( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnGC1to1MemberLineUpOpenWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	g_GuildCombat1to1Mng.SendMemberLineUpOpenWnd( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGC1to1MemberLineUp( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	vector<u_long> vecMemberId;
	u_long nTemp;
	int nSize;

	ar >> nSize;

	if( nSize > g_GuildCombat1to1Mng.m_nMaxJoinPlayer || nSize < 0 )
		return;

	for( int i=0; i<nSize; i++ )
	{
		ar >> nTemp;
		vecMemberId.push_back( nTemp );
	}
	
	g_GuildCombat1to1Mng.SetMemberLineUp( pUser, vecMemberId );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGC1to1TeleportToNPC( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	g_GuildCombat1to1Mng.SetTeleportToNPC( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGC1to1TeleportToStage( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	g_GuildCombat1to1Mng.SetTeleportToStage( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __GUILD_COMBAT_1TO1

#if __VER >= 11 // __SYS_COLLECTING
void CDPSrvr::OnQueryStartCollecting( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		if( pUser->IsDisguise() )
			return;
		pUser->StartCollecting();
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnQueryStopCollecting( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
		pUser->StopCollecting();
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __SYS_COLLECTING

	
#if __VER >= 11 // __MA_VER11_04	// ±æµå Ã¢°í ·Î±× ±â´É world,database,neuz
void CDPSrvr::OnQueryGuildBankLogList( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	bool bMK = FALSE;
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		BYTE byListType;
		ar >> byListType;
		CGuild *pGuild = pUser->GetGuild();

		if( pGuild )
		{
			CGuildMember* pGuildMember = pGuild->GetMember( pUser->m_idPlayer );
			if( pGuildMember )
			{
				if( pGuildMember->m_nMemberLv == GUD_KINGPIN || pGuildMember->m_nMemberLv == GUD_MASTER )
					g_dpDBClient.SendQueryGetGuildBankLogList( pUser->m_idPlayer, pGuild->m_idGuild,byListType );
			}
		}
		// ±æµå°¡ ¾ø°Å³ª ±æµåÀåÀÌ ¾Æ´Ï¸é ½ÅÃ» ºÒ°¡
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif //__MA_VER11_04	// ±æµå Ã¢°í ·Î±× ±â´É world,database,neuz
#if __VER >= 13 // __HONORABLE_TITLE			// ´ÞÀÎ
void CDPSrvr::OnHonorListReq( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		pUser->AddHonorListAck();
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnHonorChangeReq( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		int nChange;
		ar >> nChange;
		if( nChange > -1 && nChange < MAX_HONOR_TITLE )
		{
			int nNeed =  CTitleManager::Instance()->GetNeedCount( nChange,-1);
			if( nNeed < 0)
				return;
			if( pUser->GetHonorTitle(nChange) >= nNeed )
			{
				pUser->m_nHonor = nChange;
				g_UserMng.AddHonorTitleChange( pUser, nChange );
			}
		}
		else if(nChange == -1)
		{
			pUser->m_nHonor = nChange;
			g_UserMng.AddHonorTitleChange( pUser, nChange );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __HONORABLE_TITLE			// ´ÞÀÎ

#if __VER >= 11 // __MA_VER11_05	// ÄÉ¸¯ÅÍ ºÀÀÎ °Å·¡ ±â´É world,database,neuz
void CDPSrvr::OnSealCharReq( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		CGuild *pGuild = pUser->GetGuild();
		if( pGuild != NULL )
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANGUILD );
			return;
		}
		if( pUser->IsChaotic() )
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANEQUIP );
			return;
		}
		int nSize	= 0;
		for( int i=0; i< pUser->m_Inventory.GetMax(); ++i )
		{
			CItemElem* pItemElem = pUser->m_Inventory.GetAtId( i );
			if( IsUsableItem( pItemElem ) == FALSE )
				continue;
			if( pItemElem->m_nItemNum > 0 )
				nSize++;
		}
		
		if( nSize > 1 )
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANINVEN );
			return;
		}
		else
		{
			CItemElem* pItemElem = NULL;
			pItemElem = pUser->m_Inventory.GetAtItemId( II_SYS_SYS_SCR_SEAL );
			if( IsUsableItem( pItemElem ) == FALSE )
			{
				pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANINVEN );
				return;
			}
			else if(pItemElem->m_nItemNum > 1)
			{
				pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANINVEN );
				return;
			}
		}

		if( pUser->GetGold() > 0 )
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANEQUIP );
			return;
		}
		int nBankSize	= 0;
		for( i=0; i< pUser->m_Bank[pUser->m_nSlot].GetMax(); ++i )
		{
			CItemElem* pItemElem = pUser->m_Bank[pUser->m_nSlot].GetAtId( i );
			if( IsUsableItem( pItemElem ) == FALSE )
				continue;
			if( pItemElem->m_nItemNum > 0 )
				nBankSize++;
		}
#if __VER >= 11 // __SYS_POCKET
		if( !pUser->m_Pocket.IsAllClean() )
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANBANK );
			return;
		}
#endif		
		if( nBankSize > 0 || pUser->m_dwGoldBank[pUser->m_nSlot] > 0)
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANBANK );
			return;
		}
		g_dpDBClient.SendQueryGetSealChar( pUser->m_idPlayer,pUser->m_playAccount.lpszAccount);
//		pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CHARSEND );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnSealCharConmReq( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	OBJID objidSend;
	ar >> objidSend;

	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		CGuild *pGuild = pUser->GetGuild();
		if( pGuild != NULL )
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANGUILD );
			return;
		}
		int nSize	= 0;
		for( int i=0; i< pUser->m_Inventory.GetMax(); ++i )
		{
			CItemElem* pItemElem = pUser->m_Inventory.GetAtId( i );
			if( IsUsableItem( pItemElem ) == FALSE )
				continue;
			if( pItemElem->m_nItemNum > 0 )
				nSize++;
		}

		CItemElem* pItemElemTrue = NULL;
		CItemElem* pItemElemtmp = NULL;
		
		if( nSize > 1 )
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANINVEN );
			return;
		}
		else
		{
			pItemElemTrue = pUser->m_Inventory.GetAtItemId( II_SYS_SYS_SCR_SEAL );
			if( IsUsableItem( pItemElemTrue ) == FALSE )
			{
				pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANINVEN );
				return;
			}
			else if(pItemElemTrue->m_nItemNum > 1)
			{
				pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANINVEN );
				return;
			}
			pItemElemtmp = pItemElemTrue;
		}

		if( pUser->GetGold() > 0 )
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANEQUIP );
			return;
		}
		int nBankSize	= 0;
		for( i=0; i< pUser->m_Bank[pUser->m_nSlot].GetMax(); ++i )
		{
			CItemElem* pItemElem = pUser->m_Bank[pUser->m_nSlot].GetAtId( i );
			if( IsUsableItem( pItemElem ) == FALSE )
				continue;
			if( pItemElem->m_nItemNum > 0 )
				nBankSize++;
		}
#if __VER >= 11 // __SYS_POCKET
		if( !pUser->m_Pocket.IsAllClean() )
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANBANK );
			return;
		}
#endif
		if( nBankSize > 0 || pUser->m_dwGoldBank[pUser->m_nSlot] > 0)
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CLEANBANK );
			return;
		}
	
#if __VER >= 11 // __SYS_PLAYER_DATA
		const char* lpszPlayer	= CPlayerDataCenter::GetInstance()->GetPlayerString( objidSend );
#else	// __SYS_PLAYER_DATA
		LPCSTR lpszPlayer = prj.GetPlayerString( objidSend );
#endif	// __SYS_PLAYER_DATA

		if( lpszPlayer == NULL )
		{
			pUser->AddDefinedText( TID_GAME_SEALCHAR_NO_CHARSEND );
			return;
		}


		CItemElem itemElemSend;
		itemElemSend.m_dwItemId = II_SYS_SYS_SCR_SEALCHARACTER;
		itemElemSend.m_nItemNum	= 1;
		itemElemSend.SetSerialNumber();

//		lstrcpy( itemElemSend.m_szItemText, pUser->GetName() );
		memcpy( itemElemSend.m_szItemText, pUser->GetName(),sizeof(itemElemSend.m_szItemText) );

		itemElemSend.m_nRepairNumber	= pUser->GetLevel();//nlevel
		itemElemSend.m_nHitPoint	= pUser->m_idPlayer;//m_idPlayer
		itemElemSend.m_nRepair	= pUser->GetJob();//njob

		itemElemSend.m_nResistAbilityOption	= pUser->GetRemainGP();//nPOINT

		itemElemSend.SetPiercingSize( 4 );
		itemElemSend.SetPiercingItem( 0, pUser->GetSta() );		//nSTA
		itemElemSend.SetPiercingItem( 1, pUser->GetStr() );		//nSTR
		itemElemSend.SetPiercingItem( 2, pUser->GetDex() );		//nDEX
		itemElemSend.SetPiercingItem( 3, pUser->GetInt() );		//nINT
		
		LogItemInfo aLogItem;
		aLogItem.RecvName = "SEALCHAR";
		g_dpDBClient.SendQueryPostMail( objidSend, 0, itemElemSend, 0, itemElemSend.GetProp()->szName, 	(char*)GETTEXT( TID_MMI_SEALCHARITEM ) );

		aLogItem.Action = "+";
		aLogItem.SendName = pUser->GetName();
		aLogItem.WorldId = pUser->GetWorld()->GetID();
		OnLogItem( aLogItem, &itemElemSend, 1 );


		ItemProp* pItemProp  = pItemElemtmp->GetProp();
		g_dpDBClient.SendLogSMItemUse( "1", pUser, pItemElemtmp, pItemProp );		
//		pItemElemtmp->UseItem();
		OBJID       dwTmpObjId = pItemElemtmp->m_dwObjId;
		pUser->RemoveItem( (BYTE)( dwTmpObjId ), (short)1 );

		pUser->ClearAllSMMode();
		pUser->RemoveAllBuff();

		g_dpDBClient.SendQueryGetSealCharConm( pUser->m_idPlayer);

//		pUser->UpdateItem( pItemElemtmp->m_dwObjId, UI_NUM, pItemElemtmp->m_nItemNum );
//		g_UserMng.DestroyPlayer( pUser );
//		g_UserMng.RemoveUser( pUser->m_dwSerial );
//		g_DPCoreClient.SendKillPlayer( pUser->m_idPlayer, pUser->m_idPlayer );
		QueryDestroyPlayer( pUser->m_Snapshot.dpidCache, pUser->m_Snapshot.dpidUser, pUser->m_dwSerial, pUser->m_idPlayer ); // pUser->m_Snapshot.dpidUser¿¡´Â ¼ÒÄÏ¹øÈ£°¡ µé¾î°¡ ÀÖ´Ù.
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnSealCharGetReq( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwData;
	DWORD dwId;

	ar >> dwData ;

	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		dwId = HIWORD( dwData );

		if( pUser->IsUsableState( dwId ) == FALSE )
			return;

		CItemElem* pItemElem = pUser->m_Inventory.GetAtId( dwId );
		if( IsUsableItem( pItemElem ) )
		{
			if(pItemElem->m_dwItemId != II_SYS_SYS_SCR_SEALCHARACTER )
				return;
			g_dpDBClient.SendQueryGetSealCharGet( pUser->m_idPlayer,pUser->m_playAccount.lpszAccount,dwId);
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#endif // __MA_VER11_05	// ÄÉ¸¯ÅÍ ºÀÀÎ °Å·¡ ±â´É world,database,neuz

#if __VER >= 11 // __SYS_POCKET
void	CDPSrvr::OnMoveItemOnPocket( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		int nPocket1, nItem, nPocket2;
		short nNum;
		ar >> nPocket1 >> nItem >> nNum >> nPocket2;

		if( nPocket1 == nPocket2 )
			return;

#ifdef __BUGG_FIXX
		//DUPE CODE
		if( nNum <= 0 ) {
			Error( "[DUPE] CDPSrvr::OnMoveItemOnPocket : Dupe Try -> [Player ID: %07d], [Player Name: %s], [Packet used: %d,%d,%d,%d]",
						pUser->m_idPlayer, pUser->GetName(), nPocket1, nItem, nNum, nPocket2 );
			return;
		}

		//CRASH
		if( nItem < 0 || nPocket2 > MAX_POCKET || nPocket2 < -1 || nPocket1 < -1 || nPocket1 > 52 ) {
			Error( "[CRASH] CDPSrvr::OnMoveItemOnPocket : Crash Try -> [Player ID: %07d], [Player Name: %s], [Packet used: %d,%d,%d,%d]",
						pUser->m_idPlayer, pUser->GetName(), nPocket1, nItem, nNum, nPocket2 );
			return;
		}
#endif
		// mirchang 091214 - Âø¿ëÁßÀÎ ¾ÆÀÌÅÛÀÎÁö Ã¼Å©
		if( nPocket1 == -1 )	// ¿øº»ÀÌ ÀÎº¥Åä¸®ÀÎÁö °Ë»ç!
		{
			if( pUser->m_Inventory.IsEquip( nItem ) )
				return;
		}

		CItemElem* pItem	= pUser->GetItemId2( nPocket1, nItem );	// ¿©±â¼­ ÈÞ´ë°¡¹æ ¸¸·á°Ë»ç °°ÀÌÇÔ.
		if( IsUsableItem( pItem ) )
		{
			if( nPocket1 < 0 && pUser->IsUsing( pItem ) )
				return;
			if( nNum > pItem->m_nItemNum )
				return;

#ifdef __SECURITY_FIXES
			if( nNum < 1 )
				return;
#endif // __SECURITY_FIXES

			CItemElem item;
			item	= *pItem;
			item.m_nItemNum		= nNum;
			if( pUser->CreateItem2( &item, nPocket2 ) )
			{
				pUser->RemoveItem2( nItem, nNum, nPocket1 );
				// log
				LogItemInfo	log;
				log.Action	= "m";
				log.SendName	= pUser->GetName();
				log.RecvName	= "OnMoveItemOnPocket";
				log.WorldId		= pUser->GetWorld()->GetID();
				log.Gold	= nPocket1;
				log.Gold2	= nPocket2;
				OnLogItem( log, &item, nNum );
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void	CDPSrvr::OnAvailPocket( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		int nPocket, nItem;
		ar >> nPocket >> nItem;
		if( nPocket <= 0 || nPocket >= MAX_POCKET )
			return;
		CItemElem* pItemElem	= pUser->m_Inventory.GetAtId( nItem );
		if( IsUsableItem( pItemElem ) )
		{
			ItemProp* pItemProp		= pItemElem->GetProp();
			if( pItemProp->dwItemKind3 == IK3_POCKET )
			{
				if( !pUser->m_Pocket.IsAvailable( nPocket ) )
				{
					pUser->m_Pocket.SetAttribute( CPocketController::avail, nPocket, pItemProp->dwSkillTime );
					// log
					LogItemInfo	log;
					log.Action	= "u";
					log.SendName	= pUser->GetName();
					log.RecvName	= "OnAvailPocket";
					log.WorldId		= pUser->GetWorld()->GetID();
					log.Gold	= pUser->GetGold();
					log.Gold2	= pUser->GetGold();
					log.Gold_1	= nPocket;
					OnLogItem( log, pItemElem, 1 );
					pUser->UpdateItem( (BYTE)( pItemElem->m_dwObjId ), UI_NUM, pItemElem->m_nItemNum - 1 );
#ifdef __INTERNALSERVER
					pUser->AddPocketView();
#endif	// __INTERNALSERVER
				}
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __SYS_POCKET

#if __VER >= 11 // __SYS_IDENTIFY
void	CDPSrvr::OnBlessednessCancel( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_BLESSING_CANCEL, pUser->GetWorld(), pUser->GetPos() ) )
			return;

		int nItem;
		ar >> nItem;
		CItemElem* pItem	= (CItemElem*)pUser->GetItemId( nItem );
		if( IsUsableItem( pItem ) )
		{
			if	( pUser->m_Inventory.IsEquip( nItem ) )
				{
					pUser->AddText("Don't wear any CS while doing this.");
					return;   
				}

			if( g_xRandomOptionProperty->GetRandomOptionKind( pItem ) == CRandomOptionProperty::eBlessing
				&& g_xRandomOptionProperty->GetRandomOptionSize( pItem->GetRandomOptItemId() ) > 0 )
			{
				g_xRandomOptionProperty->InitializeRandomOption( pItem->GetRandomOptItemIdPtr() );
				pUser->UpdateItemEx( (BYTE)( pItem->m_dwObjId ), UI_RANDOMOPTITEMID, pItem->GetRandomOptItemId() );
				pUser->AddDiagText( prj.GetText( TID_GAME_BLESSEDNESS_CANCEL_INFO ) );
				// log
				LogItemInfo	log;
				log.Action	= "r";
				log.SendName	= pUser->GetName();
				log.RecvName	= "OnBlessednessCancel";
				log.WorldId		= pUser->GetWorld()->GetID();
				log.Gold	= pUser->GetGold();
				log.Gold2	= pUser->GetGold();
				OnLogItem( log, pItem, 1 );
			}
			else
			{
				pUser->AddDefinedText( TID_GAME_BLESSEDNESS_CANCEL );	
			}
		}		
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void	CDPSrvr::OnAwakening( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_ITEM_AWAKENING, pUser->GetWorld(), pUser->GetPos() ) )
			return;

		const int	nCost	= 100000;
		if( pUser->GetGold() < nCost )
		{
			pUser->AddDefinedText( TID_GAME_LACKMONEY, "" );
			return;
		}
		int	nItem;
		ar >> nItem;
		CItemElem* pItem	= pUser->m_Inventory.GetAtId( nItem );
		if( IsUsableItem( pItem ) )
		{
			int nRandomOptionKind	= g_xRandomOptionProperty->GetRandomOptionKind( pItem );

			if( nRandomOptionKind != CRandomOptionProperty::eAwakening )
			{
				pUser->AddDefinedText( TID_GAME_INVALID_TARGET_ITEM );
				return;
			}
			if( g_xRandomOptionProperty->GetRandomOptionSize( pItem->GetRandomOptItemId() ) > 0 )
			{
				pUser->AddDefinedText( TID_GAME_AWAKE_OR_BLESSEDNESS01 );
				return;
			}
			g_xRandomOptionProperty->InitializeRandomOption( pItem->GetRandomOptItemIdPtr() );
			g_xRandomOptionProperty->GenRandomOption( pItem->GetRandomOptItemIdPtr(), nRandomOptionKind, pItem->GetProp()->dwParts );
			pUser->UpdateItemEx( (BYTE)( pItem->m_dwObjId ), UI_RANDOMOPTITEMID, pItem->GetRandomOptItemId() );
			pUser->AddGold( -nCost );
			pUser->AddDefinedText( TID_GAME_AWAKENING_SUCCESS );
			// log
			LogItemInfo	log;
			log.Action	= "r";
			log.SendName	= pUser->GetName();
			log.RecvName	= "OnAwakening";
			log.WorldId		= pUser->GetWorld()->GetID();
			log.Gold	= pUser->GetGold() + nCost;
			log.Gold2	= pUser->GetGold();
			log.Gold_1	= -nCost;
			OnLogItem( log, pItem, 1 );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __SYS_IDENTIFY

#ifdef __NPC_BUFF
void	CDPSrvr::OnNPCBuff( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		CHAR	m_szKey[64];
		ar.ReadString(m_szKey, 64);
		LPCHARACTER lpChar = prj.GetCharacter( m_szKey );
		
		if( lpChar )
		{
			if( !CNpcChecker::GetInstance()->IsCloseNpc(MMI_NPC_BUFF, pUser->GetWorld(), pUser->GetPos() ) )
				return;

			vector<NPC_BUFF_SKILL> vecNPCBuff = lpChar->m_vecNPCBuffSkill;
			for( int i=0; i<(int)( vecNPCBuff.size() ); i++ )
			{
				if( pUser->GetLevel() >= vecNPCBuff[i].nMinPlayerLV && pUser->GetLevel() <= vecNPCBuff[i].nMaxPlayerLV )
				{
					ItemProp* pSkillProp = prj.GetSkillProp( vecNPCBuff[i].dwSkillID );
					if( pSkillProp )
					{
						if( vecNPCBuff[i].dwSkillLV < pSkillProp->dwExpertLV || vecNPCBuff[i].dwSkillLV > pSkillProp->dwExpertMax )
							continue;
						
						if(	( pSkillProp->dwID == SI_GEN_EVE_QUICKSTEP && pUser->HasBuff(BUFF_SKILL, SI_ASS_CHEER_QUICKSTEP) )
							|| ( pSkillProp->dwID == SI_GEN_EVE_HASTE && pUser->HasBuff(BUFF_SKILL, SI_ASS_CHEER_HASTE) )
							|| ( pSkillProp->dwID == SI_GEN_EVE_HEAPUP && pUser->HasBuff(BUFF_SKILL, SI_ASS_CHEER_HEAPUP) )
	  						|| ( pSkillProp->dwID == SI_GEN_EVE_ACCURACY && pUser->HasBuff(BUFF_SKILL, SI_ASS_CHEER_ACCURACY) ) )
						{
							pUser->AddDefinedText( TID_GAME_NPCBUFF_FAILED, "\"%s\"", pSkillProp->szName );
							continue;
						}
						
						AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( pSkillProp->dwSubDefine + vecNPCBuff[i].dwSkillLV - 1 );
						if( pAddSkillProp )
						{
							// skill property¸¦ ¼öÁ¤ÇÏ±â ¶§¹®¿¡ ¹é¾÷ÇØµÎ¾ú´Ù°¡
							// ½ºÅ³ ½ÃÀüÈÄ restore½ÃÅ²´Ù.
							DWORD dwReferTarget1Backup = pSkillProp->dwReferTarget1;
							pSkillProp->dwReferTarget1 = NULL_ID;
							DWORD dwReferTarget2Backup = pSkillProp->dwReferTarget2;
							pSkillProp->dwReferTarget2 = NULL_ID;
							DWORD dwSkillTimeBackup = pAddSkillProp->dwSkillTime;
							pAddSkillProp->dwSkillTime = vecNPCBuff[i].dwSkillTime;

							pUser->DoApplySkill( pUser, pSkillProp, pAddSkillProp );
							g_UserMng.AddDoApplySkill( pUser, pUser->GetId(), vecNPCBuff[i].dwSkillID, vecNPCBuff[i].dwSkillLV );

							pSkillProp->dwReferTarget1 = dwReferTarget1Backup;
							pSkillProp->dwReferTarget2 = dwReferTarget2Backup;
							pAddSkillProp->dwSkillTime = dwSkillTimeBackup;
						}
					}
				}
				else
				{
					ItemProp* pSkillProp = prj.GetSkillProp( vecNPCBuff[i].dwSkillID );
					if( pSkillProp )
						pUser->AddDefinedText( TID_GAME_NPCBUFF_LEVELLIMIT, "%d %d \"%s\"", vecNPCBuff[i].nMinPlayerLV, vecNPCBuff[i].nMaxPlayerLV, pSkillProp->szName );
				}
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __NPC_BUFF

#ifdef __JEFF_11_4
void	CDPSrvr::OnArenaEnter( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
// ¾Æ·¹³ª Áö¿ª ÀÔÀå
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->IsBaseJob() )	// 1Â÷ ÀüÁ÷À» ¿Ï·áÇÑ À¯Àú¸¸ °¡´É
			return;
		pUser->SetMarkingPos();
		pUser->REPLACE( g_uIdofMulti, WI_WORLD_ARENA, D3DXVECTOR3( 560.0F, 139.0F, 480.0F ), REPLACE_NORMAL, nDefaultLayer );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnArenaExit( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
		pUser->REPLACE( g_uIdofMulti, pUser->m_idMarkingWorld, pUser->m_vMarkingPos, REPLACE_NORMAL, nTempLayer );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __JEFF_11_4

#ifdef __MARKET_V19
void CDPSrvr::OnMarketJoin( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		pUser->SetMarkingPos();
		pUser->REPLACE( g_uIdofMulti, WI_WORLD_MARKET, D3DXVECTOR3( 735.973F, 100.0F, 824.953F ), REPLACE_NORMAL, nDefaultLayer );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnMarketExit( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		pUser->SetMarkingPos();
		pUser->REPLACE( g_uIdofMulti, WI_WORLD_MADRIGAL, D3DXVECTOR3( 6949.399F, 100.0F, 3215.930F ), REPLACE_FORCE, nDefaultLayer );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __JEFF_11
// ÆêÀ» Á¶°¢À¸·Î ±³È¯
void	CDPSrvr::OnQuePetResurrection( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		int nItem;
		ar >> nItem;
		CItemElem*	pItem	= (CItemElem*)pUser->GetItemId( nItem );
		if( !IsUsableItem( pItem ) )
			return;

		CPet* pPet	= pItem->m_pPet;
		if( !pPet || pUser->GetPetId() == pItem->m_dwObjId || pItem->IsFlag( CItemElem::expired ) )
		{
			pUser->AddQuePetResurrectionResult( FALSE );
			return;
		}

		BYTE nLevel		= pPet->GetLevel();
		if( nLevel < PL_B || nLevel > PL_S )
		{
			pUser->AddQuePetResurrectionResult( FALSE );
			return;
		}

		CItemElem itemElem;
		itemElem.m_nItemNum	= 1;
		switch( nLevel )
		{
			case PL_B:	itemElem.m_dwItemId		= II_SYS_SYS_QUE_PETRESURRECTION01_B;	break;
			case PL_A:	itemElem.m_dwItemId		= II_SYS_SYS_QUE_PETRESURRECTION01_A;	break;
			case PL_S:	itemElem.m_dwItemId		= II_SYS_SYS_QUE_PETRESURRECTION01_S;	break;
		}
		// log
		LogItemInfo	log;
		log.Action	= "x";
		log.SendName	= pUser->GetName();
		log.RecvName	= "OnQuePetResurrection";
		OnLogItem( log, pItem, 1 );

		pUser->RemoveItem( nItem, 1 );
		pUser->CreateItem( &itemElem );
		pUser->AddQuePetResurrectionResult( TRUE );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __JEFF_11

#if __VER >= 12 // __SECRET_ROOM
void	CDPSrvr::OnSecretRoomTenderOpenWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) == FALSE )
		return;

	CSecretRoomMng::GetInstance()->SetTenderOpenWnd( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void	CDPSrvr::OnSecretRoomTender( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	int nPenya;
	ar >> nPenya;

	if( nPenya <= 0 )
		return;

	CSecretRoomMng::GetInstance()->SetTender( pUser, nPenya );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void	CDPSrvr::OnSecretRoomTenderCancelReturn( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) == FALSE )
		return;

	CSecretRoomMng::GetInstance()->SetTenderCancelReturn( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void	CDPSrvr::OnSecretRoomLineUpOpenWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) == FALSE )
		return;

	CSecretRoomMng::GetInstance()->SetLineUpOpenWnd( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void	CDPSrvr::OnSecretRoomLineUpMember( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) == FALSE )
		return;

	set<DWORD> checker;
	vector<DWORD> vecLineUpMember;
	int nSize;
	ar >> nSize;

	if( nSize > CSecretRoomMng::GetInstance()->m_nMaxGuildMemberNum || nSize <= 0 )
		return;

	for( int i=0; i<nSize; i++ )
	{
		DWORD dwIdPlayer;
		ar >> dwIdPlayer;

		// À¯È¿ÇÑ Player ID ÀÎ°¡?
		PlayerData* pData	= CPlayerDataCenter::GetInstance()->GetPlayerData( dwIdPlayer );
		if( !pData )
			return;

		// ID Áßº¹Ã¼Å©		
		if( !checker.insert( dwIdPlayer ).second )
			return;

		vecLineUpMember.push_back( dwIdPlayer );
	}

	CSecretRoomMng::GetInstance()->SetLineUp( pUser, vecLineUpMember );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void	CDPSrvr::OnSecretRoomEntrance( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) == FALSE )
		return;

	CSecretRoomMng::GetInstance()->SetTeleportSecretRoom( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void	CDPSrvr::OnSecretRoomTeleportToNPC( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) == FALSE )
		return;
	pUser->REPLACE( g_uIdofMulti, WI_WORLD_MADRIGAL, CSecretRoomMng::GetInstance()->GetRevivalPos( pUser ), REPLACE_NORMAL, nDefaultLayer );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnSecretRoomTenderView( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) == FALSE )
		return;

	CSecretRoomMng::GetInstance()->GetTenderView( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnTeleportSecretRoomDungeon( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) == FALSE )
		return;
#if __VER >= 12 // __TAX
	if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_SECRET_ENTRANCE_1, pUser->GetWorld(), pUser->GetPos() ) )
		return;

	__TAXINFO* pTaxInfo = CTax::GetInstance()->GetTaxInfo( CTax::GetInstance()->GetContinent( pUser ) );
	if( pTaxInfo && pUser->GetGuild() && (pTaxInfo->dwId == pUser->GetGuild()->GetGuildId()) )
	{
		pUser->SetMarkingPos();
		pUser->SetAngle( 180.0f );
		int nRandx = xRandom(4) - 2;
		int nRandz = xRandom(4) - 2;
		pUser->REPLACE( g_uIdofMulti, WI_DUNGEON_SECRET_0, D3DXVECTOR3( (float)( 295 + nRandx ), 102.0f, (float)( 530 + nRandz ) ), REPLACE_NORMAL, nDefaultLayer );
	}
	else
		pUser->AddDefinedText( TID_GAME_SECRETROOM_NOENTRANCE_1 );
#endif // __TAX
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __SECRET_ROOM

#if __VER >= 12 // __LORD
void CDPSrvr::OnElectionAddDeposit( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		__int64 iTotal;
		ar >> iTotal;

		__int64 iDeposit;
		int nRet	= election::AddDepositRequirements( pUser, iTotal, iDeposit );
		if( nRet )
		{
			pUser->AddDefinedText( nRet );
			return;
		}
		pUser->AddGold( -static_cast<int>( iDeposit ) );
		g_dpDBClient.SendElectionAddDeposit( pUser->m_idPlayer, iDeposit );

		PutPenyaLog( pUser, "d", "DEPOSIT", static_cast<int>( iDeposit ) );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::PutItemLog( CUser* pUser, const char* szAction, const char* szContext, CItemElem* pItem, int nNum )
{	// ¾ÆÀÌÅÛÀÌ Á¦°ÅµÈ ÀÌÈÄ¿¡ È£ÃâµÇÁö ¾Êµµ·Ï ÁÖÀÇÇØ¾ß ÇÔ
#ifdef __SYSSECURITY
try{
#endif
	LogItemInfo	log;
	log.Action	=  szAction;
	log.SendName	= pUser->GetName();
	log.RecvName	= szContext;
	log.WorldId		= pUser->GetWorld() ? pUser->GetWorld()->GetID() : WI_WORLD_NONE;	// chipi_090623 ¼öÁ¤ - Ã¹ Á¢¼Ó½Ã ¸¸·áµÈ ¹öÇÁÀÎ °æ¿ì ¿ùµå°¡ ¾ø´Â »óÅÂ·Î µé¾î¿Â´Ù. 
	log.Gold	= pUser->GetGold();
	log.Gold2	= pUser->GetGold();
	if( nNum == 0 )
		nNum	= pItem->m_nItemNum;
	OnLogItem( log, pItem, nNum );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::PutPenyaLog( CUser* pUser, const char* szAction, const char* szContext,  int nCost )
{	// ¸ðµç °á°ú Ã³¸® ÈÄ È£ÃâµÇ¾î¾ß ÇÔ
#ifdef __SYSSECURITY
try{
#endif
	LogItemInfo	log;
	log.Action	= szAction;
	log.SendName	= pUser->GetName();
	log.RecvName	= szContext;
	log.WorldId		= pUser->GetWorld() ? pUser->GetWorld()->GetID() : WI_WORLD_NONE;	// chipi_090623 ¼öÁ¤ - Ã¹ Á¢¼Ó½Ã ¸¸·áµÈ ¹öÇÁÀÎ °æ¿ì ¿ùµå°¡ ¾ø´Â »óÅÂ·Î µé¾î¿Â´Ù. 
	//log.ItemName	= "SEED";
	_stprintf( log.szItemName, "%d", II_GOLD_SEED1 );
	log.Gold	= pUser->GetGold() + nCost;
	log.Gold2	= pUser->GetGold();
	log.Gold_1	= -nCost;
	OnLogItem( log );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnElectionSetPledge( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	char szPledge[CCandidate::nMaxPledgeLen]	= { 0,};
	ar.ReadString( szPledge, CCandidate::nMaxPledgeLen );
	if( strlen( szPledge ) == 0 )
		return;

	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		int nCost;
		int nRet	= election::SetPledgeRequirements( pUser, nCost );
		if( nRet )
		{
			pUser->AddDefinedText( nRet );
			return;
		}
		pUser->AddGold( -nCost );
		g_dpDBClient.SendElectionSetPledge( pUser->m_idPlayer, szPledge );

		PutPenyaLog( pUser, "p", "PLEDGE", nCost );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnElectionIncVote( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		u_long idPlayer;
		ar >> idPlayer;

		int nRet	= election::IncVoteRequirements( pUser, idPlayer );
		if( nRet )
		{
			pUser->AddDefinedText( nRet );
			return;
		}
		g_dpDBClient.SendElectionIncVote( idPlayer, pUser->m_idPlayer );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnLEventCreate( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		int iEEvent, iIEvent;
		ar >> iEEvent >> iIEvent;
		int nRet	= lordevent::CreateRequirements( pUser, iEEvent, iIEvent );
		if( nRet )
		{
			pUser->AddDefinedText( nRet );
			return;
		}
		ILordEvent* pEvent		= CSLord::Instance()->GetEvent();

		int nPerin	= pUser->RemoveTotalGold( pEvent->GetCost( iEEvent, iIEvent ) );
		char szContext[100]		= { 0,};
		sprintf( szContext, "OnLEventCreate: cost: %d(perin), %I64d(penya)", nPerin, pEvent->GetCost( iEEvent, iIEvent ) - ( nPerin * PERIN_VALUE ) );
		PutPenyaLog( pUser, "e", szContext, 0 );

		g_dpDBClient.SendLEventCreate( pUser->m_idPlayer, iEEvent, iIEvent );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnLordSkillUse( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		int nSkill;
		char szTarget[MAX_PLAYER]	= { 0,};
		ar >> nSkill;
		ar.ReadString( szTarget, MAX_PLAYER );
		u_long idTarget;
		int nRet	= lordskill::UseRequirements( pUser, szTarget, nSkill, idTarget );
		if( nRet )
		{
			pUser->AddDefinedText( nRet );
			return;
		}
		g_dpDBClient.SendLordSkillUse( pUser->m_idPlayer, idTarget, nSkill );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __LORD

#if __VER >= 12 // __TAX
void CDPSrvr::OnSetTaxRate( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	BYTE nCont;
	int nSalesTaxRate, nPurchaseTaxRate;
	ar >> nCont;
	ar >> nSalesTaxRate >> nPurchaseTaxRate;

	__TAXINFO* pTaxInfo = CTax::GetInstance()->GetTaxInfo( nCont );
	if( pTaxInfo && pUser->m_idGuild == pTaxInfo->dwNextId && pUser->IsGuildMaster() )
		CTax::GetInstance()->SetNextTaxRate( nCont, nSalesTaxRate, nPurchaseTaxRate );
	else
		Error( "\"%\"s User Is Not Next Win Guild Master!!!", pUser->GetName() );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __TAX

#if __VER >= 12 // __HEAVEN_TOWER
void CDPSrvr::OnTeleportToHeavenTower( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_HEAVEN_TOWER, pUser->GetWorld(), pUser->GetPos() ) )
		return;
    	
	int nFloor;
	ar >> nFloor;

	int nCost = 0;
	DWORD dwWorldId = NULL_ID;
	float fAngle = 0.0f;
	D3DXVECTOR3 vPos;

	switch( nFloor )
	{
		case 1 :	// 1Ãþ
			nCost = 1;	dwWorldId = WI_WORLD_HEAVEN01; vPos = D3DXVECTOR3( 253, 102, 78 ); fAngle = 183.0f;
			break;
		case 2 :	// 2Ãþ
			nCost = 1;	dwWorldId = WI_WORLD_HEAVEN02; vPos = D3DXVECTOR3( 251, 102, 95 ); fAngle = 183.0f;
			break;
		case 3 :	// 3Ãþ
			nCost = 1;	dwWorldId = WI_WORLD_HEAVEN03; vPos = D3DXVECTOR3( 264, 102, 227 ); fAngle = 183.0f;
			break;
		case 4 :	// 4Ãþ
			nCost = 1;	dwWorldId = WI_WORLD_HEAVEN04; vPos = D3DXVECTOR3( 253, 102, 86 ); fAngle = 174.0f;
			break;
		case 5 :	// 5Ãþ
			nCost = 1;	dwWorldId = WI_WORLD_HEAVEN05; vPos = D3DXVECTOR3( 218, 102, 101); fAngle = 176.0f;
			break;

		default :
			Error( "CDPSrvr::OnTeleportToHeavenTower() - Àß¸øµÈ Ãþ : %d, Name = %s", nFloor, pUser->GetName() );
			return;
	}

	if( pUser->GetGold() < nCost )
	{
		pUser->AddDefinedText( TID_GAME_LACKMONEY );
		return;
	}

#if __VER >= 12 // __TAX
	BYTE nCont = CTax::GetInstance()->GetContinent( pUser );
#endif // __TAX	
	// ÇØ´ç ÃþÀ¸·Î ÅÚ·¹Æ÷Æ® -> ½ÇÆÐ½Ã ±×³É ¸®ÅÏ...
	if( pUser->REPLACE( g_uIdofMulti, dwWorldId, vPos, REPLACE_NORMAL, nDefaultLayer ) )
	{
		pUser->AddGold( -nCost );
		pUser->SetAngle( fAngle );
#if __VER >= 12 // __TAX
		__TAXINFO* pTaxInfo = CTax::GetInstance()->GetTaxInfo( nCont );
		if( pTaxInfo && pTaxInfo->dwId != NULL_ID )
			CTax::GetInstance()->AddTax( nCont, nCost, TAX_ADMISSION );
#endif // __TAX		
		CString strFloor;
		strFloor.Format( "HEAVEN_TOWER_%2d", nFloor );
		PutPenyaLog( pUser, "h", strFloor, nCost );
	}
	else
		return;
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __HEAVEN_TOWER

BOOL CDPSrvr::DoUseItemTarget_GenRandomOption(
											  CUser* pUser, CItemElem* pTarget, int nKind,
											  int nOk, int nMismatchKind, int nHasOption,
											  const char* szOperation, const char* szReceive )
{
//#ifdef __SYSSECURITY
//try{
//#endif
#ifdef __ANTIHACK
if(g_eLocal.GetState(EVE_SPEEDOFF))
{
			if( pUser->m_dwLastAwakeTick + 4000 > GetTickCount() ) // ¾ÆÀÌÅÛ ±¸ÀÔ½Ãµµ ÈÄ 0.5ÃÊÀÌ³»¿¡ ´Ù½Ã ±¸ÀÔ½ÃµµÇÑ °æ¿ì
			{
				Error( "Player : %s try to speed awake", pUser->GetName() );
				CString str;
					str.Format("%s try to speed awake", pUser->GetName() );
				std::cout << str << endl;
				return FALSE;
			}
			pUser->m_dwLastAwakeTick = GetTickCount();
}	
#endif // __ANTIHACK
	int nRandomOptionKind	= g_xRandomOptionProperty->GetRandomOptionKind( pTarget );
	if( nRandomOptionKind != nKind || pTarget->IsFlag( CItemElem::expired ) )
	{
		pUser->AddDefinedText( nMismatchKind );
		return FALSE;
	}

	if( 
#if __VER >= 12 // __J12_0
		// ¿©½ÅÀÇ Ãàº¹°ú ¸ÔÆê °¢¼ºÀº °¢¼º Ãë¼Ò ¾øÀÌ µ¤¾î ¾µ ¼ö ÀÖ°Ô ÇÑ´Ù
		nKind != CRandomOptionProperty::eBlessing && nKind != CRandomOptionProperty::eEatPet &&
#endif	// __J12_0
		g_xRandomOptionProperty->GetRandomOptionSize( pTarget->GetRandomOptItemId() ) > 0
	)
	{
		pUser->AddDefinedText( nHasOption );
		return FALSE;
	}

	if( nOk > 0 )
		pUser->AddDefinedText( nOk );

	// È°¼ºÈ­ µÈ ÇÈ¾÷ÆêÀÌ¸é  ±âÁ¸ È¿°ú¸¦ Á¦°Å	// Ë¬: 2008-09-29 Ãß°¡
	if( pUser->IsUsing( pTarget ) && nKind == CRandomOptionProperty::eEatPet )
		pUser->ResetDestParamRandomOptExtension( pTarget );


	//	mulcom	BEGIN100405	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸®
	//g_xRandomOptionProperty->InitializeRandomOption( pTarget->GetRandomOptItemIdPtr() );
	//g_xRandomOptionProperty->GenRandomOption( pTarget->GetRandomOptItemIdPtr(), nRandomOptionKind, pTarget->GetProp()->dwParts );
	bool	bCheckedSafeFlag	= false;
	bCheckedSafeFlag	= g_xRandomOptionProperty->IsCheckedSafeFlag( pTarget->GetRandomOptItemId() );

	if( bCheckedSafeFlag == true )
	{
		g_xRandomOptionProperty->ResetSafeFlag( pTarget->GetRandomOptItemIdPtr() );

		g_xRandomOptionProperty->InitializeRandomOption( pTarget->GetNewRandomOptionPtr() );
		g_xRandomOptionProperty->GenRandomOption( pTarget->GetNewRandomOptionPtr(), nRandomOptionKind, pTarget->GetProp()->dwParts, true );

		//	mulcom	BEGIN100426	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸® ·Î±×.
// 		WriteLog( "UserID [%d] : ItemSerialNumber[%d] Protect GenNewRandomOption [%I64d]", (int)( pUser->GetId() ), (int)( pTarget->GetSerialNumber() ), pTarget->GetNewRandomOption() );
 
		TCHAR	szNewOption[128];
		::memset( szNewOption, 0, sizeof(szNewOption) );
		::_stprintf( szNewOption, "%I64d", pTarget->GetNewRandomOption() );
		g_DPSrvr.PutItemLog( pUser, "z", szNewOption, pTarget, 1 );
		//	mulcom	END100426	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸® ·Î±×.

		pUser->SendNewRandomOption( (BYTE)( pTarget->m_dwObjId ), (DWORD)( pTarget->GetSerialNumber() ), pTarget->GetNewRandomOption() );

	}
	else
	{
		g_xRandomOptionProperty->InitializeRandomOption( pTarget->GetRandomOptItemIdPtr() );
		g_xRandomOptionProperty->GenRandomOption( pTarget->GetRandomOptItemIdPtr(), nRandomOptionKind, pTarget->GetProp()->dwParts );
	}
	//	mulcom	END100405	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸®

	pUser->UpdateItemEx( (BYTE)( pTarget->m_dwObjId ), UI_RANDOMOPTITEMID, pTarget->GetRandomOptItemId() );

#if __VER >= 12 // __PET_0519
	// È°¼ºÈ­ µÈ ÇÈ¾÷Æê ¶Ç´Â ¸®¾îÆê °¢¼º Á÷ ÈÄ È¿°ú Àû¿ë
	if( pUser->IsUsing( pTarget ) 
		&& ( nKind == CRandomOptionProperty::eSystemPet || nKind == CRandomOptionProperty::eEatPet ) )
		pUser->SetDestParamRandomOptExtension( pTarget );
#endif	// __PET_0519

	// log
	LogItemInfo	log;
	log.Action	= szOperation;
	log.SendName	= pUser->GetName();
	log.RecvName	= szReceive;
	log.WorldId		= pUser->GetWorld()->GetID();
	log.Gold	= pUser->GetGold();
	log.Gold2	= pUser->GetGold();
	OnLogItem( log, pTarget, 1 );
//#ifdef __SYSSECURITY
//}
//catch(...)
//{
//	Error("Error on Line %d in %s",__LINE__,__FILE__);
//}
//#endif
	return TRUE;
}

#ifdef __NEWSCROLLS
BOOL CDPSrvr::DoUseItemTarget_SockelMax( CUser* pUser, CItemElem* pMaterial, CItemElem* pTarget )
{
	if( (pTarget->GetProp()->dwItemKind3 == IK3_SUIT || 
		pTarget->GetProp()->dwItemKind3 == IK3_SHIELD || 
		pTarget->GetProp()->dwItemKind2 == IK2_WEAPON_DIRECT ||
		pTarget->GetProp()->dwItemKind2 == IK2_WEAPON_MAGIC
		)
#ifdef __NEW_ITEM_VARUNA
		&& !pTarget->GetProp()->IsBaruna()
#endif
		)
	{
		if( pTarget && 
			( pTarget->GetProp()->dwItemKind3==IK3_SUIT && pTarget->GetPiercingSize() < MAX_PIERCING_SUIT )
			|| 
			( pTarget->GetProp()->dwItemKind3!=IK3_SUIT && pTarget->GetPiercingSize() < MAX_PIERCING_WEAPON ) 
			)	
		{
			switch(pTarget->GetProp()->dwItemKind3)
			{
			case IK3_SUIT:
				pUser->UpdateItem( (BYTE)pTarget->m_dwObjId, UI_PIERCING_SIZE, MAX_PIERCING_SUIT );
				break;
			default:
				pUser->UpdateItem( (BYTE)pTarget->m_dwObjId, UI_PIERCING_SIZE, MAX_PIERCING_WEAPON );
				break;
			}
		return TRUE;
		}
		else if( pTarget && 
			( pTarget->GetProp()->dwItemKind3==IK3_SUIT && pTarget->GetPiercingSize() >= MAX_PIERCING_SUIT )
			|| 
			( pTarget->GetProp()->dwItemKind3!=IK3_SUIT && pTarget->GetPiercingSize() >= MAX_PIERCING_WEAPON ) 
			)
		{
			pUser->AddText("Item not more pierceable!");
		}
		else
		{
			pUser->AddText("An Error occured!");
		}
	}
	else
		pUser->AddText("Item cannot be pierced!");
	return FALSE;
}
BOOL CDPSrvr::DoUseItemTarget_ElemMax( CUser* pUser, CItemElem* pMaterial, CItemElem* pTarget)
{
	if( pTarget && pTarget->m_bItemResist!=0 && ( pTarget->GetProp()->dwItemKind1==IK1_WEAPON || pTarget->GetProp()->dwItemKind3==IK3_SUIT || pTarget->GetProp()->dwItemKind3==IK3_SHIELD ) )
	{
		if( pTarget->m_nResistAbilityOption!=20 )
		{
			pUser->UpdateItem( (BYTE)( pTarget->m_dwObjId ), UI_RAO,  20 );
			return TRUE;
		}
		else if( pTarget->m_nResistAbilityOption==20 )
			pUser->AddText("Item has already max pierced!");
		else
			pUser->AddText("An Error occured!");
	}
	else if( pTarget && pTarget->m_bItemResist==0 )
		pUser->AddText("Item has no element! Please add an element!");
	else
		pUser->AddText("Item can not be tagged with an element.");
	return FALSE;
}
BOOL CDPSrvr::DoUseItemTarget_ExtMax( CUser* pUser, CItemElem* pMaterial, CItemElem* pTarget )
{
	if( 
#ifdef __NEW_ITEM_VARUNA
		!pTarget->GetProp()->IsBaruna() && 
#endif
	 	(	pTarget->GetProp()->dwItemKind1 == IK1_ARMOR || pTarget->GetProp()->dwItemKind1 == IK1_WEAPON || pTarget->IsAccessory() ) )
	{
		if(!pTarget->IsAccessory())
		{
			if( pTarget && pTarget->GetAbilityOption()!=MAX_PIERCING )
			{
				pUser->UpdateItem( (BYTE)( pTarget->m_dwObjId ), UI_AO,  MAX_PIERCING );
				if( pTarget->GetProp()->dwReferStat1 == WEAPON_ULTIMATE )
					pUser->UpdateItem( (BYTE)pTarget->m_dwObjId, UI_ULTIMATE_PIERCING_SIZE, MAX_PIERCING_ULTIMATE );

				return TRUE;
			}
			else if( pTarget && pTarget->GetAbilityOption()==MAX_PIERCING )
			{
				pUser->AddText("Item no longer upgradeable!");
			}
			else
				pUser->AddText("An Error occured!");
		}
		else if( pTarget->IsAccessory() )//Accessory
		{
			if(pTarget->GetAbilityOption()!=20)
			{
				pUser->UpdateItem( (BYTE)( pTarget->m_dwObjId ), UI_AO,  20 );
				return TRUE;
			}
			else
				pUser->AddText("Jewelry could not be further increased!");		
		}
		else
			pUser->AddText("The item cannot be upgraded!");
	}
	else
		pUser->AddText("The item cannot be upgraded!");
	return FALSE;
}
#endif

BOOL CDPSrvr::DoUseItemTarget_InitializeRandomOption(
											  CUser* pUser, CItemElem* pTarget, int nKind,
											  int nOk, int nError,
											  const char* szOperation, const char* szRecv )
{
//#ifdef __SYSSECURITY
//try{
//#endif
	int nRandomOptionKind	= g_xRandomOptionProperty->GetRandomOptionKind( pTarget );
	if( nRandomOptionKind == nKind && g_xRandomOptionProperty->GetRandomOptionSize( pTarget->GetRandomOptItemId() ) > 0 )
	{
#if __VER >= 12 // __PET_0519
		// ¸ÔÆê ¶Ç´Â ½Ã½ºÅÛ Æê °¢¼º Ãë¼Ò ÈÄ È¿°ú Á¦°Å
		if( pUser->IsUsing( pTarget ) 
			&& ( nKind == CRandomOptionProperty::eSystemPet || nKind == CRandomOptionProperty::eEatPet ) )
			pUser->ResetDestParamRandomOptExtension( pTarget );
#endif	// __PET_0519

		//	mulcom	BEGIN100405	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸®
		//g_xRandomOptionProperty->InitializeRandomOption( pTarget->GetRandomOptItemIdPtr() );
#ifdef __PROTECT_AWAKE
		if( pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_AWAKESAFE ) == TRUE && nKind == CRandomOptionProperty::eAwakening )
		{
			nOk = TID_GAME_REGARDLESS_USE04;
			g_xRandomOptionProperty->SetSafeFlag( pTarget->GetRandomOptItemIdPtr() );

			pUser->RemoveBuff( BUFF_ITEM, II_SYS_SYS_SCR_AWAKESAFE );

			//	mulcom	BEGIN100426	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸® ·Î±×.
			g_DPSrvr.PutItemLog( pUser, "z", "USE_AWAKESAVE_ITEM", pTarget, 1 );
			//	mulcom	END100426	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸® ·Î±×.

		}
		else
		{
			g_xRandomOptionProperty->InitializeRandomOption( pTarget->GetRandomOptItemIdPtr() );
		}
#else	//__PROTECT_AWAKE
		g_xRandomOptionProperty->InitializeRandomOption( pTarget->GetRandomOptItemIdPtr() );
#endif	//__PROTECT_AWAKE
		//	mulcom	END100405	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸®

		pUser->UpdateItemEx( (BYTE)( pTarget->m_dwObjId ), UI_RANDOMOPTITEMID, pTarget->GetRandomOptItemId() );
		pUser->AddText("Erweckte Eigenschaft entfernt!");
		pUser->AddDefinedText( nOk );
		// log
		LogItemInfo	log;
		log.Action	= szOperation;
		log.SendName	= pUser->GetName();
		log.RecvName	= szRecv;
		log.WorldId		= pUser->GetWorld()->GetID();
		log.Gold	= pUser->GetGold();
		log.Gold2	= pUser->GetGold();
		OnLogItem( log, pTarget, 1 );
		return TRUE;
	}
	pUser->AddDefinedText( nError );
//#ifdef __SYSSECURITY
//}
//catch(...)
//{
//	Error("Error on Line %d in %s",__LINE__,__FILE__);
//}
//#endif
	return FALSE;
}

BOOL CDPSrvr::DoUseItemTarget_ItemLevelDown( CUser* pUser, CItemElem* pMaterial, CItemElem* pTarget )
{
//#ifdef __SYSSECURITY
//try{
//#endif
	ItemProp* pProp		= pTarget->GetProp();
	if( pProp->dwParts == NULL_ID || pProp->dwLimitLevel1 == 0xFFFFFFFF )
	{
		pUser->AddDefinedText( TID_GAME_INVALID_TARGET_ITEM );
		return FALSE;
	}

	int nLevelDown	= pTarget->GetLevelDown();
	if( nLevelDown == 0 || ( nLevelDown == -5 && pMaterial->m_dwItemId == II_SYS_SYS_SCR_LEVELDOWN02 ) )
	{
		pTarget->SetLevelDown( pMaterial->m_dwItemId == II_SYS_SYS_SCR_LEVELDOWN01? CItemElem::e5LevelDown: CItemElem::e10LevelDown );
		pUser->UpdateItemEx( (BYTE)( pTarget->m_dwObjId ), UI_RANDOMOPTITEMID, pTarget->GetRandomOptItemId() );
		// log
		LogItemInfo	log;
		log.Action	= "r";
		log.SendName	= pUser->GetName();
		log.RecvName	= "::ItemLevelDown";
		log.WorldId		= pUser->GetWorld()->GetID();
		log.Gold	= pUser->GetGold();
		log.Gold2	= pUser->GetGold();
		OnLogItem( log, pTarget, 1 );
		return TRUE;
	}
	else
		pUser->AddDefinedText( TID_GAME_ITEM_LEVELDOWN01 );
//#ifdef __SYSSECURITY
//}
//catch(...)
//{
//	Error("Error on Line %d in %s",__LINE__,__FILE__);
//}
//#endif
	return FALSE;
}

#ifdef __SCROLL_OF_UNBIND
BOOL CDPSrvr::UnbindScroll( CUser* pUser, CItemElem* pMaterial, CItemElem* pTarget ) 
{ 
	if( pTarget->GetProp() == NULL )
		return FALSE;
    if( pTarget->IsFlag(CItemElem::binds) && pMaterial->m_dwItemId == II_CHR_SYS_SCR_UNBIND && (pTarget->GetProp()->dwFlag & IP_FLAG_EQUIP_BIND) )  
    { 
        pTarget->ResetFlag(CItemElem::binds); 
        pUser->UpdateItem( (BYTE)( pTarget->m_dwObjId ), UI_FLAG, MAKELONG( pTarget->m_dwObjIndex, pTarget->m_byFlag ) ); 

        // log 
        LogItemInfo    log; 
        log.Action    = "r"; 
        log.SendName    = pUser->GetName(); 
        log.RecvName    = "::binds"; 
        log.WorldId        = pUser->GetWorld()->GetID(); 
        log.Gold    = pUser->GetGold(); 
        log.Gold2    = pUser->GetGold(); 
        OnLogItem( log, pTarget, 1 ); 
        return TRUE; 
    } 
    else 
        pUser->AddText("The Item is already absolved."); 

    return FALSE; 
}
#endif // __SCROLL_OF_UNBIND

#if __VER >= 12 // __PET_0519
void CDPSrvr::OnTransformItem( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{	// ¾Ëº¯È¯
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	CTransformStuff stuff;
	stuff.Serialize( ar );	// Àç·á¸¦ ¼ö½Å

	// º¯È¯ ¹øÈ£·ÎºÎÅÍ º¯È¯ ÇÔ¼ö¸¦ °áÁ¤ÇÑ´Ù.
	ITransformer* pTransformer	= ITransformer::Transformer( stuff.GetTransform() );
	pTransformer->Transform( pUser, stuff );	// º¯È¯
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __PET_0519

#if __VER >= 12 // __MOD_TUTORIAL
void CDPSrvr::OnTutorialState( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	int nState;
	char szState[64]	= { 0,};
	char szOut[64]	= { 0,};
	ar >> nState;
	ar.ReadString( szState, 64 );
	MakeTutorialStateString( szOut, nState, pUser->GetName() );
	if( lstrcmp( szOut, szState ) == 0 )
	{
		pUser->SetTutorialState( nState );
		pUser->AddSetTutorialState();
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __MOD_TUTORIAL

#if __VER >= 12 // __PET_0519
// ÇÈ¾÷Æê °¢¼º Ãë¼Ò ¸Þ´º ¼±ÅÃ ÇÚµé·¯
void CDPSrvr::OnPickupPetAwakeningCancel( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;
	if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_PET_AWAK_CANCEL, pUser->GetWorld(), pUser->GetPos() ) )
		return;

	DWORD dwItem;
	ar >> dwItem;
	CItemElem* pItem	= (CItemElem*)pUser->GetItemId( dwItem );
	if( !IsUsableItem( pItem ) )
		return;

	if( DoUseItemTarget_InitializeRandomOption( pUser, pItem, CRandomOptionProperty::eEatPet,
					TID_GAME_PICKUP_PET_AWAKENING_CANCEL_S001, TID_GAME_PICKUP_PET_AWAKENING_CANCEL_E001,
					"k", "PPAC" ) )
	{
		pUser->AddPlaySound( SND_INF_UPGRADESUCCESS );
		if( pUser->IsMode( TRANSPARENT_MODE ) == 0 )
			g_UserMng.AddCreateSfxObj( pUser, XI_INT_SUCCESS, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __PET_0519

#ifdef __AZRIA_1023
void CDPSrvr::OnDoUseItemInput( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	DWORD dwData;
	ar >> dwData;
	char szInput[MAX_INPUT_LEN]		= { 0,};
	ar.ReadString( szInput, MAX_INPUT_LEN );
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;
	pUser->SetInput( szInput );
	pUser->OnDoUseItem( dwData, 0, -1 );
	pUser->ResetInput();
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __AZRIA_1023

#ifdef __PET_1024
void CDPSrvr::OnClearPetName( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		CPet* pPet	= pUser->GetPet();
		if( !pPet )
		{
			pUser->AddDefinedText( TID_GAME_NAME_PET_E00 );
			return;
		}
		pPet->SetName( "" );
		g_UserMng.AddSetPetName( pUser, pPet->GetName() );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __PET_1024

#if __VER >= 13 // __RAINBOW_RACE
void CDPSrvr::OnRainbowRacePrevRankingOpenWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	pUser->AddRainbowRacePrevRankingOpenWnd();
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRainbowRaceApplicationOpenWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	pUser->AddRainbowRaceApplicationOpenWnd();
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnRainbowRaceApplication( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;
	
	CRainbowRaceMng::GetInstance()->SetApplicationUser( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnRainbowRaceMiniGamePacket( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;
	
	BOOL bExt;
	ar >> bExt;

	__MINIGAME_PACKET* pMiniGamePacket;
	if( bExt )	pMiniGamePacket = new __MINIGAME_EXT_PACKET;
	else		pMiniGamePacket = new __MINIGAME_PACKET;

	pMiniGamePacket->Serialize( ar );
	CRainbowRaceMng::GetInstance()->OnMiniGamePacket( pUser, pMiniGamePacket );
	SAFE_DELETE( pMiniGamePacket );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRainbowRaceReqFinish( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	CRainbowRaceMng::GetInstance()->SetRanking( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __RAINBOW_RACE

#if __VER >= 13 // __HOUSING
void CDPSrvr::OnHousingSetupFurniture( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	HOUSINGINFO housingInfo;
	housingInfo.Serialize( ar );

	// ÇÃ·¹ÀÌ¾î°¡ ¹æ¿¡ ÀÖ¾î¾ß ÇÏ°í ÀÚ½ÅÀÇ ·¹ÀÌ¾î¿¡ µé¾î°¡ ÀÖ´Â °æ¿ì¸¸ °¡´É...
	CHousingMng::GetInstance()->ReqSetupFurniture( pUser, housingInfo );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnHousingSetVisitAllow( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	DWORD dwPlayerId;
	BOOL  bAllow;

	ar >> dwPlayerId >> bAllow;

	CHousingMng::GetInstance()->ReqSetAllowVisit( pUser, dwPlayerId, bAllow );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnHousingVisitRoom( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	DWORD dwPlayerId;
	ar >> dwPlayerId;

	CHousingMng::GetInstance()->SetVisitRoom( pUser, dwPlayerId );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnHousingVisitableList( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	CHousingMng::GetInstance()->OnReqVisitableList( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnHousingGoOut( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	CHousingMng::GetInstance()->GoOut( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __HOUSING

#if __VER >= 13 // __QUEST_HELPER
void CDPSrvr::OnReqQuestNPCPos( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	char szCharKey[64] = {0,};
	ar.ReadString( szCharKey, 64 );

	LPCHARACTER lpChar = prj.GetCharacter( szCharKey );
	if( lpChar )
	{
		if( pUser->GetWorld() && pUser->GetWorld()->GetID() == lpChar->m_dwWorldId )
			pUser->AddNPCPos( lpChar->m_vPos );
		else
			pUser->AddDefinedText( TID_GAME_QUESTINFO_FAIL );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __QUEST_HELPER

#if __VER >= 13 // __COUPLE_1117
void CDPSrvr::OnPropose( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		char szPlayer[MAX_PLAYER]	= { 0,};
		ar.ReadString( szPlayer, MAX_PLAYER );
		CCoupleHelper::Instance()->OnPropose( pUser, szPlayer );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRefuse( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
		CCoupleHelper::Instance()->OnRefuse( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnCouple( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
		CCoupleHelper::Instance()->OnCouple( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnDecouple( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
		CCoupleHelper::Instance()->OnDecouple( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif	// __COUPLE_1117

#ifdef __MAP_SECURITY
void CDPSrvr::OnMapKey( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		char szFileName[33] = {0,}, szMapKey[33] = {0,};
		ar.ReadString( szFileName, 33 );
		ar.ReadString( szMapKey, 33 );
		g_WorldMng.CheckMapKey( pUser, szFileName, szMapKey );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __MAP_SECURITY

#ifdef __QUIZ
void CDPSrvr::OnQuizEventEntrance( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );

	if( !IsValidObj( pUser ) )
		return;

	int nResult;
	nResult = CQuiz::GetInstance()->EntranceQuizEvent( pUser );
	if( nResult > 0 )
		pUser->AddDefinedText( nResult );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnQuizEventTeleport( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );

	if( !IsValidObj( pUser ) )
		return;

	int nZone;
	ar >> nZone;

	int nResult;
	nResult = CQuiz::GetInstance()->TeleportToQuizEvent( pUser, nZone );
	if( nResult > 0 )
		pUser->AddDefinedText( nResult );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __QUIZ

#if __VER >= 15 // __PETVIS
void CDPSrvr::OnRemoveVis( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	int nPos;
	ar >> nPos;

	CItemUpgrade::GetInstance()->RemovePetVisItem( pUser, nPos );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnSwapVis( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	int nPos1, nPos2;
	ar >> nPos1 >> nPos2;

	CItemUpgrade::GetInstance()->SwapVis( pUser, nPos1, nPos2 );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __PETVIS

#if __VER >= 15 // __GUILD_HOUSE
void CDPSrvr::OnBuyGuildHouse( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	GuildHouseMng->ReqBuyGuildHouse( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGuildHousePacket( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	int nPacketType, nIndex;
	GH_Fntr_Info gfi;

	ar >> nPacketType >> nIndex;
	gfi.Serialize( ar );

	if( nPacketType == GUILDHOUSE_PCKTTYPE_LISTUP )
		return;

	GuildHouseMng->SendWorldToDatabase( pUser, nPacketType, gfi, nIndex );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGuildHouseEnter( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	GuildHouseMng->EnteranceGuildHouse( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGuildHouseGoOut( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( !IsValidObj( pUser ) )
		return;

	GuildHouseMng->GoOutGuildHouse( pUser );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __GUILD_HOUSE

#if __VER >= 15 // __TELEPORTER
void CDPSrvr::OnTeleporterReq( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) ) 
	{
		CHAR	m_szKey[64];
		int		nIndex;
		ar.ReadString(m_szKey, 64);
		ar >> nIndex;
		
		LPCHARACTER lpChar = prj.GetCharacter( m_szKey );
		if( lpChar )
		{
			if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_TELEPORTER, pUser->GetWorld(), pUser->GetPos() ) )
				return;

			if( (int)( lpChar->m_vecTeleportPos.size() ) <= nIndex )
				return;

			pUser->REPLACE( g_uIdofMulti, WI_WORLD_MADRIGAL, lpChar->m_vecTeleportPos[nIndex], REPLACE_NORMAL, nDefaultLayer );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __TELEPORTER

#if __VER >= 15 // __IMPROVE_QUEST_INTERFACE
void CDPSrvr::OnCheckedQuest( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		int nQuestid;
		BOOL bCheck;
		ar >> nQuestid >> bCheck;
		if( bCheck )
		{
			if( pUser->m_nCheckedQuestSize >= MAX_CHECKED_QUEST )
				return;

			for( int i = 0; i < pUser->m_nCheckedQuestSize; ++i )
			{
				if( pUser->m_aCheckedQuest[ i ] == nQuestid )
				{
					for( int j = i; j < pUser->m_nCheckedQuestSize -1; ++j )
						pUser->m_aCheckedQuest[ j ] = pUser->m_aCheckedQuest[ j+1 ];
					pUser->m_aCheckedQuest[ --pUser->m_nCheckedQuestSize ] = 0;
					break;
				}
			}
			pUser->m_aCheckedQuest[ pUser->m_nCheckedQuestSize++ ] = nQuestid;
		}
		else
		{
			if( pUser->m_nCheckedQuestSize <= 0 )
				return;

			for( int i = 0; i < pUser->m_nCheckedQuestSize; ++i )
			{
				if( pUser->m_aCheckedQuest[ i ] == nQuestid )
				{
					for( int j = i; j < pUser->m_nCheckedQuestSize -1; ++j )
						pUser->m_aCheckedQuest[ j ] = pUser->m_aCheckedQuest[ j+1 ];
					pUser->m_aCheckedQuest[ --pUser->m_nCheckedQuestSize ] = 0;
					break;
				}
			}
		}
		pUser->AddCheckedQuest();
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __IMPROVE_QUEST_INTERFACE

#if __VER >= 15 // __CAMPUS
void CDPSrvr::OnInviteCampusMember( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pRequest = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pRequest ) )
	{
		u_long idTarget;
		ar >> idTarget;

		CUser* pTarget = g_UserMng.GetUserByPlayerID( idTarget );
		if( IsValidObj( pTarget ) )
			CCampusHelper::GetInstance()->OnInviteCampusMember( pRequest, pTarget );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnAcceptCampusMember( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pTarget = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pTarget ) )
	{
		u_long idRequest;
		ar >> idRequest;

		CUser* pRequest = g_UserMng.GetUserByPlayerID( idRequest );
		if( IsValidObj( pRequest ) )
			CCampusHelper::GetInstance()->OnAcceptCampusMember( pRequest, pTarget );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRefuseCampusMember( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pTarget = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pTarget ) )
	{
		u_long idRequest;
		ar >> idRequest;

		CUser* pRequest = g_UserMng.GetUserByPlayerID( idRequest );
		if( IsValidObj( pRequest ) )
			pRequest->AddDefinedText( TID_GAME_TS_REFUSAL, "\"%s\"", pTarget->GetName() );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnRemoveCampusMember( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pRequest = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pRequest ) )
	{
		u_long idTarget;
		ar >> idTarget;

		if( idTarget > 0 )
			CCampusHelper::GetInstance()->OnRemoveCampusMember( pRequest, idTarget );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __CAMPUS




//	mulcom	BEGIN100405	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸®
void	CDPSrvr::OnItemSelectAwakeningValue( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pRequest = g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pRequest ) == TRUE )
	{
		DWORD	dwItemObjID		= 0;
		DWORD	dwSerialNumber	= 0;
		BYTE	bySelectFlag	= 0;

		ar >> dwItemObjID;
		ar >> dwSerialNumber;
		ar >> bySelectFlag;

		pRequest->SelectAwakeningValue( dwItemObjID, dwSerialNumber, bySelectFlag );
	}
	else
	{
		WriteLog( "pUser is invalid in OnItemSelectAwakeningValue function." );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
//	mulcom	END100405	°¢¼º º¸È£ÀÇ µÎ·ç¸¶¸®

#ifdef __GUILD_HOUSE_MIDDLE
void CDPSrvr::OnGuildHouseTenderMainWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == TRUE )
	{
		DWORD dwGHType;
		OBJID objNpcId;
		ar >> dwGHType >> objNpcId;

		GuildHouseMng->ReqTenderGuildHouseList( pUser, dwGHType, objNpcId );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGuildHouseTenderInfoWnd( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == TRUE )
	{
		OBJID objGHId;
		ar >> objGHId;

		GuildHouseMng->ReqTenderGuildHouseInfo( pUser, objGHId );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnGuildHouseTenderJoin( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == TRUE )
	{
		OBJID objGHId;
		int nTenderPerin, nTenderPenya;
		ar >> objGHId >> nTenderPerin >> nTenderPenya;
		
		GuildHouseMng->OnGuildHouseTenderJoin( pUser, objGHId, nTenderPerin, nTenderPenya );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __GUILD_HOUSE_MIDDLE

#ifdef __BURNOUT_SYSTEM
void CDPSrvr::OnActivateBurnout( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long ) 
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser(dpidCache, dpidUser);
	if(IsInvalidObj(pUser))
		return;

	if(((CMover*)pUser)->m_nBurnoutExp >= (200 * pUser->m_nLevel))
	{
	// BURNOUT BUFF RANDOM %4
	int Random = rand() % 4;
	switch( Random )
	{
	  case 0:
		{
		ItemProp* pSkillProp = prj.GetSkillProp( SI_CHEER_BURNOUT );
		AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( SA_BURNOUT_LV1 );
		
		pAddSkillProp->dwSkillTime = MIN(12);
		pUser->DoApplySkill( pUser, pSkillProp, pAddSkillProp );
		g_UserMng.AddDoApplySkill( pUser, pUser->GetId(), SI_CHEER_BURNOUT, 1 ); break;
		}
	  case 1:
		{
		ItemProp* pSkillProp = prj.GetSkillProp( SI_CHEER_BURNOUT1 );
		AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( SA_BURNOUT1_LV1 );
		
		pAddSkillProp->dwSkillTime = MIN(12);
		pUser->DoApplySkill( pUser, pSkillProp, pAddSkillProp );
		g_UserMng.AddDoApplySkill( pUser, pUser->GetId(), SI_CHEER_BURNOUT1, 1 ); break;
		}
	  case 2:
		{
		ItemProp* pSkillProp = prj.GetSkillProp( SI_CHEER_BURNOUT2 );
		AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( SA_BURNOUT2_LV1 );
		
		pAddSkillProp->dwSkillTime = MIN(12);
		pUser->DoApplySkill( pUser, pSkillProp, pAddSkillProp );
		g_UserMng.AddDoApplySkill( pUser, pUser->GetId(), SI_CHEER_BURNOUT2, 1 ); break;
		}
	   case 3:
		{
		ItemProp* pSkillProp = prj.GetSkillProp( SI_CHEER_BURNOUT3 );
		AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( SA_BURNOUT3_LV1 );
		
		pAddSkillProp->dwSkillTime = MIN(12);
		pUser->DoApplySkill( pUser, pSkillProp, pAddSkillProp );
		g_UserMng.AddDoApplySkill( pUser, pUser->GetId(), SI_CHEER_BURNOUT3, 1 ); break;
		}	
    default: Error( "CDPSrvr::OnActivateBurnout (%d): OnActivateBurnout Error.", __LINE__ ); break;
}

		((CMover*)pUser)->m_nBurnoutExp = 0;
		g_UserMng.AddCreateSfxObj(((CMover*)pUser), XI_NPCMETEONYKER);
		pUser->AddPlaySound(SND_NPC_CLOCKWORKSATK4);
		
	} else {
		pUser->AddText("You haven't enough exp for Burnout.");
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __PETFILTER
void CDPSrvr::OnSetPetfilter( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) == TRUE )
	{
		DWORD dwPetFilter;
		ar >> dwPetFilter;
		pUser->m_dwPetfilter = dwPetFilter;
		//pUser->AddText("OnSetPetfilter angekommen");
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif 

#ifdef	__COLOSSEUM
void CDPSrvr::OnColosseum( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		BYTE nState;
		ar >> nState;
		CParty* pParty = g_PartyMng.GetParty( pUser->GetPartyId() );
		switch( nState )
		{
		case 1: // Start Match
			BYTE byDifficult, byMenu;
			ar >> byDifficult >> byMenu;

			if( pParty && pParty->IsLeader( pUser->m_idPlayer ) )
			{
				if( CColosseumMng::GetInstance()->CreateNewMatch( pUser, byDifficult, byMenu ) )
				{
					CColosseumMatch* pColosseumMatch = CColosseumMng::GetInstance()->GetMatchByParty( pParty );
					if( pColosseumMatch )
						pColosseumMatch->EnterRoom( pUser );
					pUser->AddText("Match wurde gestartet");
				}
				else
					pUser->AddText( "Du bist bereits angemeldet" );
			}
			else
				pUser->AddText( "Du hast keine Party oder bist nicht der Party Leader." );

		break;

		case 2:
			if( pParty )
			{
				CColosseumMatch* pColosseumMatch = CColosseumMng::GetInstance()->GetMatchByParty( pParty );
				if( pColosseumMatch )
					if( pColosseumMatch->m_byMenu == 2 )
					{
						if( pColosseumMatch->m_uGuildID == pUser->m_idGuild )
							pColosseumMatch->EnterRoom( pUser );
					}
					else
						pColosseumMatch->EnterRoom( pUser );
			}
		break;

		case 3:
			if( pParty && pParty->IsLeader( pUser->m_idPlayer ) )
			{
				CColosseumMatch* pColosseumMatch = CColosseumMng::GetInstance()->GetMatchByParty( pParty );
				if( pColosseumMatch )
					pColosseumMatch->EndWaitTime();
			}
		break;
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __COLOSSEUM

#ifdef __NEW_ITEM_VARUNA
void CDPSrvr::OnBaruna( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize)
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __QUIZ
		if( pUser->GetWorld() && pUser->GetWorld()->GetID() == WI_WORLD_QUIZ )
			return;
#endif // __QUIZ
		if( pUser->m_vtInfo.GetOther() )
			return;
		if( pUser->m_vtInfo.VendorIsVendor() )
			return;

		CMover*	pBarunaPet = prj.GetMover( pUser->GetEatPetId( ) );
 		if( pBarunaPet && pBarunaPet->GetProp()->dwAI == AII_NONE )
		{
		}
		else
		{
			pUser->AddDefinedText( TID_MMI_NEWSMELT_OPER01 );
			return;
		}

		BYTE nState;
		ar >> nState;
		switch( nState )
		{
			case BARUNA_ENCHANT: 
			{
				DWORD dwItem01, dwItem02, dwItem03, dwItem04;
				ar >> dwItem01 >> dwItem02 >> dwItem03 >> dwItem04;
				CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwItem01 );
				CItemElem* pItemElem1	= pUser->m_Inventory.GetAtId( dwItem02 );
				CItemElem* pItemElem2	= pUser->m_Inventory.GetAtId( dwItem03 );
				CItemElem* pItemElem3	= pUser->m_Inventory.GetAtId( dwItem04 );

				if( IsUsableItem( pItemElem0 ) == FALSE || IsUsableItem( pItemElem1 ) == FALSE )
					return;
				if( IsUsableItem( pItemElem3 ) == FALSE )
					pItemElem3 = NULL;

				CItemUpgrade::GetInstance()->EnchantBaruna( pUser, pItemElem0, pItemElem1, pItemElem2, pItemElem3 );
			}break;
			case BARUNA_CREATE_CRYSTAL:
			{
				DWORD dwItem01, dwItem02;
				ar >> dwItem01 >> dwItem02;
				CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwItem01 );
				CItemElem* pItemElem1	= pUser->m_Inventory.GetAtId( dwItem02 );

				if( IsUsableItem( pItemElem0 ) == FALSE || IsUsableItem( pItemElem1 ) == FALSE )
					return;

				CItemUpgrade::GetInstance()->CreateBarunaCrystal( pUser, pItemElem0, pItemElem1 );
			}break;
			case BARUNA_EXTRACT_CHAOS_GEM:
			{
				DWORD dwItem01;
				ar >> dwItem01;
				CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwItem01 );

				if( IsUsableItem( pItemElem0 ) == FALSE )
					return;

				CItemUpgrade::GetInstance()->BarunaChaosGemExtract( pUser, pItemElem0 );
			}break;
			case BARUNA_CREATE_STONE:
			{
				DWORD dwItem01, dwItem02, dwItem03;
				ar >> dwItem01 >> dwItem02 >> dwItem03;
				CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwItem01 );
				CItemElem* pItemElem1	= pUser->m_Inventory.GetAtId( dwItem02 );
				CItemElem* pItemElem2	= pUser->m_Inventory.GetAtId( dwItem03 );

				if( IsUsableItem( pItemElem0 ) == FALSE || IsUsableItem( pItemElem1 ) == FALSE || IsUsableItem( pItemElem2 ) == FALSE )
					return;

				CItemUpgrade::GetInstance()->CreateStone( pUser, pItemElem0, pItemElem1, pItemElem2 );
			}break;
			case BARUNA_CREATE_CHAOS_GEM:
			{
				DWORD dwItem01, dwItem02;
				ar >> dwItem01 >> dwItem02;
				CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwItem01 );
				CItemElem* pItemElem1	= pUser->m_Inventory.GetAtId( dwItem02 );

				if( IsUsableItem( pItemElem0 ) == FALSE || IsUsableItem( pItemElem1 ) == FALSE )
					return;

				CItemUpgrade::GetInstance()->CreateBarunaChaosGem( pUser, pItemElem0, pItemElem1 );
			}break;
#ifdef __BARUNA_PIERCING
			case BARUNA_PIERCE:
			{
				DWORD dwItem01, dwItem02, dwItem03, dwItem04;
				ar >> dwItem01 >> dwItem02 >> dwItem03 >> dwItem04;
				CItemElem* pItemElem0	= pUser->m_Inventory.GetAtId( dwItem01 );
				CItemElem* pItemElem1	= pUser->m_Inventory.GetAtId( dwItem02 );
				CItemElem* pItemElem2	= pUser->m_Inventory.GetAtId( dwItem03 );
				CItemElem* pItemElem3	= pUser->m_Inventory.GetAtId( dwItem04 );

				if( IsUsableItem( pItemElem0 ) == FALSE || IsUsableItem( pItemElem1 ) == FALSE )
					return;
				if( IsUsableItem( pItemElem2 ) == FALSE )
					pItemElem2 = NULL;
				if( IsUsableItem( pItemElem3 ) == FALSE )
					pItemElem3 = NULL;

				CItemUpgrade::GetInstance()->CreateBarunaPiercing( pUser, pItemElem0, pItemElem1, pItemElem2, pItemElem3 );

			}break;	
#endif // __BARUNA_PIERCING
		}
	}	
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __NEW_ITEM_VARUNA

#ifdef __FASHION_COMBINE
void CDPSrvr::OnFashionCombine( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif	
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		DWORD dwItem = NULL_ID;
		CItemElem* pItemElem[8];

		for( int i = 0; i < 8; i++ )
		{
			ar >> dwItem;
			pItemElem[i] = pUser->m_Inventory.GetAtId( dwItem );
			if( !IsUsableItem( pItemElem[i]))
				return;
		}
		if( xRandom( 10000 ) < 10000 )
		{		
			int nResult = 0;
			nResult = g_xRandomOptionProperty->MergeRandomOption( pItemElem[0], pItemElem[1] );
			nResult += g_xRandomOptionProperty->MergeRandomOption( pItemElem[2], pItemElem[3] );
			nResult += g_xRandomOptionProperty->MergeRandomOption( pItemElem[4], pItemElem[5] );
			nResult += g_xRandomOptionProperty->MergeRandomOption( pItemElem[6], pItemElem[7] );
			if( nResult > 0 )
			{
				Error( "packet editor detected. tried to combine more then 3 awakening on one item. User: %s", pUser->GetName() );
			}
			for( int i = 1; i < 8; i += 2 )
			{
				pUser->UpdateItem( (BYTE)pItemElem[i]->m_dwObjId, UI_NUM, 0 );
			}
			for( int i = 0; i < 8; i += 2 )
			{
				pUser->UpdateItemEx( (BYTE)( pItemElem[i]->m_dwObjId ), UI_RANDOMOPTITEMID, pItemElem[i]->GetRandomOptItemId() );
			}

			pUser->AddDefinedText( TID_COSTUME_COSTUMEMIXCOMPLETE );
		}else
		{
			pUser->AddPlaySound( SND_INF_UPGRADEFAIL );
			if( pUser->IsMode( TRANSPARENT_MODE ) == 0 )
				g_UserMng.AddCreateSfxObj( (CMover *)pUser, XI_INT_FAIL, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z );

			if( pUser->HasBuff( BUFF_ITEM, II_SYS_SYS_SCR_COSTUMEDEFENDER ) )
			{
				pUser->RemoveBuff( BUFF_ITEM, II_SYS_SYS_SCR_COSTUMEDEFENDER );
				pUser->AddDefinedText( TID_MMI_COSTUME_SAFEMIXITEM03 );

			}else
			{
				pUser->AddDefinedText( TID_MMI_COSTUME_COSTUMEMIXFAILED );
				for( int i = 0; i < 8; i++ )
				{
					pUser->UpdateItem( (BYTE)pItemElem[i]->m_dwObjId, UI_NUM, 0 );
				}
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __FASHION_COMBINE

#ifdef __PERIN_CONVERTER
void CDPSrvr::OnGetPerin( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif	
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	u_long idPlayer;
	if( IsValidObj( pUser ) )
	{
		ar >> idPlayer;
		if( idPlayer != pUser->m_idPlayer )
			return;

		if( pUser->m_Inventory.GetEmptyCount() > 0 )
		{
			if( pUser->GetGold() >= PERIN_VALUE )
			{
				CItemElem item;
				item.m_nItemNum = 1;
				item.m_dwItemId = II_SYS_SYS_SCR_PERIN;
				if( pUser->CreateItem( &item ) )
				{
					pUser->AddGold( -PERIN_VALUE );
					pUser->AddText("Perin Successful changed!");
				}
				else
					pUser->AddText("Perin Converter failed");
			}
			else
			{
				pUser->AddText("Not enough Penya.");
				return;
			}
		}
		else
		{
			pUser->AddText("Your Inventory is full.");
			return;
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __APP_TELEPORTER
void CDPSrvr::OnTeleportByAPP( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
#ifdef __NEW_DEBUG
    g_Guard.LogDebug("CDPSrvr::OnTeleportByAPP");
#endif
    CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
    int nCurSel;
	CWorld* pWorld;

    if( IsValidObj( pUser ) && ( pWorld = pUser->GetWorld() ) )
    {
        
		if( pUser->IsCollecting() )
		{
			pUser->AddText( "Du kannst während dem Saugen deinen Teleporter nicht nutzen." );
			return;
		}
		
		if( pUser->GetMatchId() != NULL_ID ) 
		{	
			pUser->AddText( "You are not allowed to leave the CTF map by teleporting!" );			
			return;
		
		}
		
		ar >> nCurSel;
        DWORD dwWorldID;
        D3DXVECTOR3 vPos;
        switch( nCurSel )
        {
            case 0: vPos = D3DXVECTOR3(6944.0F, 100.0F, 3335.0F); dwWorldID = 1; break;
            case 1: vPos = D3DXVECTOR3(8321.0F, 100.0F, 3720.0F); dwWorldID = 1; break;
            case 2: vPos = D3DXVECTOR3(3900.250732F, 59.0F, 4377.806641F); dwWorldID = 1; break;
            case 3: vPos = D3DXVECTOR3(5574.530273F, 75.001129F, 3900.282227F); dwWorldID = 1; break;
            case 4: vPos = D3DXVECTOR3(3240.482910F, 11.316653F, 3409.634766F); dwWorldID = 1; break;
            case 5: vPos = D3DXVECTOR3(881.142883F, 183.273331F, 1008.118652F); dwWorldID = 206; break;
            case 6: vPos = D3DXVECTOR3(8270.522F, 70.000F, 9379.214F); dwWorldID = 1; break;
            case 7: vPos = D3DXVECTOR3(6785.000000F, 100.699989F, 6062.000000F); dwWorldID = 1; break;
            case 8: vPos = D3DXVECTOR3(6641.930F, 58.000F, 6457.651F); dwWorldID = 1; break;
            case 9: vPos = D3DXVECTOR3(4908.647F, 100.000F, 3457.677F); dwWorldID = 1; break;
            case 10: vPos = D3DXVECTOR3(5267.235F, 100.000F, 4719.388F); dwWorldID = 1; break;
            case 11: vPos = D3DXVECTOR3(5946.719F, 100.392F, 5406.160F); dwWorldID = 1; break;
            case 12: vPos = D3DXVECTOR3(6501.000F, 66.000F, 9095.00F); dwWorldID = 1; break; 
            case 13: vPos = D3DXVECTOR3(7065.011F, 90.962F, 6457.552F); dwWorldID = 1; break;
            case 14: vPos = D3DXVECTOR3(6366.140F, 100.000F, 8050.609F); dwWorldID = 1; break;
            case 15: vPos = D3DXVECTOR3(5730.762F, 87.762F, 8141.579F); dwWorldID = 1; break;
            case 16: vPos = D3DXVECTOR3(7956.923F, 70.000F, 8822.327F); dwWorldID = 1; break;
			case 17: vPos = D3DXVECTOR3(5185.603F, 100.000F, 5271.069F); dwWorldID = 1; break;
            case 18: vPos = D3DXVECTOR3(6568.707F, 100.000F, 5082.146F); dwWorldID = 1; break;
            case 19: vPos = D3DXVECTOR3(2697.796F, 150.000F, 5231.717F); dwWorldID = 1; break;
            case 20: vPos = D3DXVECTOR3(2807.454F, 150.000F, 5244.557F); dwWorldID = 1; break;
            case 21: vPos = D3DXVECTOR3(1807.683F, 100.000F, 2757.679F); dwWorldID = 1; break;
            case 22: vPos = D3DXVECTOR3(2060.227F, 100.000F, 2311.566F); dwWorldID = 1; break;           
			default: Error("CDPSrvr::OnTeleportByAPP - %s", pUser->GetName() ); return;
        }
		
		if( pWorld->GetID() == WI_WORLD_GUILDWAR )
			pUser->AddText("You are not allowed to leave the Gw Arena with a Teleporter!");
		else

		pUser->REPLACE( g_uIdofMulti, dwWorldID, vPos, REPLACE_NORMAL, nDefaultLayer );
    }
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif  

#if defined(__HACK_FIXXES) && defined(__ANTIHACK)
void CDPSrvr::OnReportHacker( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	char szHack[128];
	u_long idPlayer;
	ar >> idPlayer;
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
if(g_eLocal.GetState(EVE_HACKER))
{
	if( idPlayer == pUser->m_idPlayer && IsValidObj( pUser ) )
	{
		char szLog[500];
		ar.ReadString( szHack );
		sprintf( szLog, "%s tryed to %s", pUser->GetName(), szHack );
		CString str;
		long sek;
		time( &sek);
		string zeit = ctime( &sek); 
		str.Format("%s try to %s", pUser->GetName(), szHack );
		std::cout << zeit << str << endl;
		//g_Guard.LogGuard( szLog );
		g_UserMng.RemoveUser( pUser->m_dwSerial );
	}
}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef	__USER_PANEL
void CDPSrvr::OnBuffbyButton(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif	
	CUser* pUser	=	g_UserMng.GetUser( dpidCache, dpidUser );
	BOOL bBuff;
	ar >> bBuff;
/*	if( pUser->m_dwLastBuffTick + 5000 > GetTickCount() ) 
	{
		pUser->AddText("Warte ein bisschen");
		return;
	}*/
		if( bBuff == TRUE && IsValidObj( pUser ) )
		{
			pUser->DoBuff(SI_ASS_CHEER_HEAPUP, 20, pUser); 
			pUser->DoBuff(SI_ASS_CHEER_QUICKSTEP, 20, pUser); 
			pUser->DoBuff(SI_ASS_HEAL_PATIENCE, 20, pUser); 
			pUser->DoBuff(SI_ASS_CHEER_CATSREFLEX, 20, pUser); 
			pUser->DoBuff(SI_ASS_CHEER_CANNONBALL, 20, pUser); 
			pUser->DoBuff(SI_ASS_CHEER_MENTALSIGN, 20, pUser); 
			pUser->DoBuff(SI_ASS_CHEER_BEEFUP, 20, pUser); 
			pUser->DoBuff(SI_ASS_CHEER_ACCURACY, 20, pUser); 
			//pUser->DoBuff(SI_RIN_SUP_SPIRITUREFORTUNE, 10, pUser); 
			pUser->DoBuff(SI_ASS_CHEER_HASTE, 20, pUser); 
			pUser->AddText("Buffed successfully!");
		}
		else
			return;

//	pUser->m_dwLastBuffTick = GetTickCount();
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __PMA_GLOW_COL
/*void CDPSrvr::OnGlowColCost( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	
	DWORD dwGlowColCost; 
	 CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	ar >> dwGlowColCost;

if( IsValidObj(pUser) )
{
	if(pUser->GetGold() < 500000000)
	{
		pUser->AddText("You need 500000000 Penya!");
		return;
	}
		pUser->AddGold(-500000000);
		pUser->m_dwGlowColor = dwGlowColCost;
}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
*/
void CDPSrvr::OnGlowCol( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	
	DWORD dwGlowCol; 
	 CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	ar >> dwGlowCol;

	if( IsValidObj(pUser) )
	{
		pUser->m_dwGlowColor = dwGlowCol;
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __SHOPPING_CART
void CDPSrvr::OnBuyItemCart( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	
	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) && pUser->m_vtInfo.GetOther() )
	{
#ifdef __PERIN_BUY_BUG
		if( pUser->m_dwLastBuyItemTick + 500 > GetTickCount() ) // ¾ÆÀÌÅÛ ±¸ÀÔ½Ãµµ ÈÄ 0.5ÃÊÀÌ³»¿¡ ´Ù½Ã ±¸ÀÔ½ÃµµÇÑ °æ¿ì
			return;
#endif // __PERIN_BUY_BUG

		CMover* pVendor = pUser->m_vtInfo.GetOther();
#if __VER >= 11 // __GUILDCOMBATCHIP
		LPCHARACTER lpChar = prj.GetCharacter( pVendor->m_szCharacterKey );
		if( lpChar && lpChar->m_nVenderType != 0 )	// 0 - Æä³Ä »óÀÎ
			return;
#endif // __GUILDCOMBATCHIP

		if( pVendor->IsNPC() == FALSE )		// ÆÇ¸ÅÇÒ ´ë»óÀÌ NPC°¡ ¾Æ´Ï¸é?
			return;

		if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_TRADE, pUser->GetWorld(), pUser->GetPos() ) )
			return;

		CART_ITEM pCartItem;
		pCartItem.Serialize( ar );
		for( int i = 0; i < pCartItem.nCount; i++ )
		{
			if( pCartItem.cTab[i] >= MAX_VENDOR_INVENTORY_TAB || pCartItem.cTab[i] < 0 || pCartItem.dwNum[i] < 1 )
				continue;

			CItemElem* pItemElem = pVendor->m_ShopInventory[pCartItem.cTab[i]]->GetAtId( (BYTE)pCartItem.dwObjID[i] );
			if( NULL == pItemElem )
				continue;

			if( pCartItem.dwItemID[i] != pItemElem->m_dwItemId )
				continue;

			if( pCartItem.dwNum[i] > (DWORD)pItemElem->m_nItemNum )
				pCartItem.dwNum[i] = pItemElem->m_nItemNum;


#ifdef __OCCUPATION_SHOPITEM
			if( CTax::GetInstance()->IsOccupationShopItem( pCartItem.dwItemID[i] ) && !CTax::GetInstance()->IsOccupationGuildMember( pUser ) )
			{
				pUser->AddDefinedText( TID_GAME_SECRETROOM_STORE_BUY );
				continue;
			}
#endif // __OCCUPATION_SHOPITEM
		
			int nCost = (int)pItemElem->GetCost();
				nCost = (int)( prj.m_fShopCost * nCost );

#ifdef __SHOP_COST_RATE
			nCost = (int)( prj.m_EventLua.GetShopBuyFactor() * nCost );
#endif // __SHOP_COST_RATE
		
#if __VER < 8 // __S8_PK
		// Á÷À§¿¡ µû¸¥ »óÁ¡°¡°Ý º¯µ¿
			KarmaProp* pProp = prj.GetKarmaProp( pUser->m_nSlaughter );
			if( pProp )
			{
				if( pProp->nGrade == -6 )
					continue;
	
				if( pProp->fDiscountRate != 0.0f )
					nCost = (int)( nCost * pProp->fDiscountRate );
			}
#endif // __VER < 8 // __S8_PK

#if __VER >= 11 // __MA_VER11_02
			if( pItemElem->m_dwItemId == II_SYS_SYS_SCR_PERIN )
				nCost = PERIN_VALUE;
#endif //__MA_VER11_02
			if( nCost < 1 )
				nCost = 1;
		
			int nPracticable = pUser->GetGold() / nCost;
			if( pCartItem.dwNum[i] > (DWORD)nPracticable )
				pCartItem.dwNum[i] = (short)nPracticable;

			if( pCartItem.dwNum[i] <= 0 )
			{
				pUser->AddDefinedText( TID_GAME_LACKMONEY, "" );
				continue;
			}

#if __VER >= 12 // __TAX
			int nTax = 0;
			if( CTax::GetInstance()->IsApplyTaxRate( pUser, pItemElem ) )
				nTax = (int)( nCost * CTax::GetInstance()->GetPurchaseTaxRate( pUser ) );
			nCost += nTax;
			nTax *= pCartItem.dwNum[i];
#endif // __TAX

			int nGold = nCost * pCartItem.dwNum[i];
			if( nGold <= 0 )
				continue;
			
			if( pUser->GetGold() >= nGold )
			{
				CItemElem itemElem;
				itemElem	= *pItemElem;
				itemElem.m_nItemNum	      = (short)pCartItem.dwNum[i];
				itemElem.SetSerialNumber();

				if( pUser->CreateItem( &itemElem ) )
				{
					LogItemInfo aLogItem;
					aLogItem.Action = "B";
					aLogItem.SendName = pUser->GetName();
					aLogItem.RecvName = pVendor->GetName();
					aLogItem.WorldId = pUser->GetWorld()->GetID();
					aLogItem.Gold = pUser->GetGold();
					aLogItem.Gold2 = pUser->GetGold() - nGold;
					aLogItem.Gold_1 = pVendor->GetGold();

					pItemElem->SetSerialNumber( itemElem.GetSerialNumber() );
					OnLogItem( aLogItem, pItemElem, pCartItem.dwNum[i] );		// why do not pass &itemElem as argument?
					pItemElem->SetSerialNumber( 0 );
					pUser->AddGold( -nGold );	
#if __VER >= 12 // __TAX
					if( nTax )
						CTax::GetInstance()->AddTax( CTax::GetInstance()->GetContinent( pUser ), nTax, TAX_PURCHASE );
#endif // __TAX
				}
				else
					pUser->AddDefinedText( TID_GAME_LACKSPACE, "" );
			}
		}
		pUser->m_dwLastTryBuyItem = 0;
		pUser->m_dwLastBuyItemTick = GetTickCount();
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif //__SHOPPING_CART

#ifdef __PMA_PARTYFINDER
void CDPSrvr::OnPartyAllowJoin( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	 
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	
	if( IsValidObj( pUser ) )
	{
		/*
		if( pUser->m_nJob == JOB_VAGRANT || pUser->m_nJob == JOB_ASSIST || pUser->m_nJob == JOB_RINGMASTER || pUser->m_nJob == JOB_RINGMASTER_MASTER || pUser->m_nJob == JOB_RINGMASTER_HERO || pUser->m_nJob == JOB_FLORIST_HERO )
		{
			pUser->AddText("Not able to join a party with a Ringmaster or a Vagrant!");
			return;
		}
		*/

		int nMode;
		ar >> nMode;
		CParty* pParty = g_PartyMng.GetParty( pUser->GetPartyId() );
	
		if( pParty )
		{
		//if( !pParty->IsLeader( pUser->m_idPlayer ) )
		//	return;

		 pUser->m_bPartyJoin = nMode;
		pUser->AddPartyChangeJoinMode( pUser->m_bPartyJoin );

		for( int i = 1; i < pParty->GetSizeofMember(); i++)
		{
			CUser* pMember	= (CUser*)prj.GetUserByID( pParty->m_aMember[i].m_uPlayerId );
			if( IsValidObj( pMember ) )
				pMember->AddPartyChangeJoinMode( pUser->m_bPartyJoin );
		}
	}
 }
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnPartyList( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif 
 DWORD idParty; 
 CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
 ar >> idParty;
 
	if( IsValidObj( pUser ) )
	{
		/*
		if( pUser->m_nJob == JOB_VAGRANT || pUser->m_nJob == JOB_ASSIST || pUser->m_nJob == JOB_RINGMASTER || pUser->m_nJob == JOB_RINGMASTER_MASTER || pUser->m_nJob == JOB_RINGMASTER_HERO || pUser->m_nJob == JOB_FLORIST_HERO )
		{
			pUser->AddText("Not able to join a party with a Ringmaster or a Vagrant!");
			return;
		}
		*/
  	vector<PARTYFINDER_LIST> vectmp;
	int nCount = 0;
	
	for( C2PartyPtr::iterator i = g_PartyMng.m_2PartyPtr.begin(); i != g_PartyMng.m_2PartyPtr.end(); i++ )
	{
         //if( vectmp.size() == 25 )
		 //	break;
		 
		 CParty* pParty = (CParty*)i->second;

		if( !pParty )
			continue;
		

		if( pParty->GetLeader() )
			if( !pParty->GetLeader()->m_bPartyJoin )
				continue;

		 if( pParty->GetSizeofMember() < MAX_PTMEMBER_SIZE_SPECIAL )
		 {
			PARTYFINDER_LIST partytmp;

			partytmp.m_uPartyId = pParty->m_uPartyId;								// ±Ø´Ü ID
			strcpy( partytmp.m_sParty, pParty->m_sParty );							// ±Ø´Ü ¸íÄª( ´Ü¸·±Ø´Ü : NO, ¼øÈ¸±Ø´Ü : YES )
			partytmp.m_nSizeofMember = pParty->m_nSizeofMember	;								// ±Ø´Ü¿ø ¼ýÀÚ	( 2 ~ 8 )
			partytmp.m_nLevel = pParty->m_nLevel;				
			partytmp.m_nPoint = pParty->m_nPoint;


			PlayerData* pPlayerData	= CPlayerDataCenter::GetInstance()->GetPlayerData( pParty->m_aMember[0].m_uPlayerId );
		if( pPlayerData )
		{
			partytmp.m_nLeaderId =  pParty->m_aMember[0].m_uPlayerId;
			sprintf( partytmp.m_sPartyList, "%s, ", pPlayerData->szPlayer );
		}
		 else
		    sprintf( partytmp.m_sPartyList, "N/A, " );

			for( int i = 1; i < pParty->GetSizeofMember(); i++)
			{
				PlayerData* pPlayerData	= CPlayerDataCenter::GetInstance()->GetPlayerData( pParty->m_aMember[i].m_uPlayerId );
				if(!pPlayerData)
					continue;

				strcat( partytmp.m_sPartyList, pPlayerData->szPlayer );
				strcat( partytmp.m_sPartyList, ", ");
			}
			
			vectmp.push_back( partytmp );
			nCount++;
		 }
	}
	pUser->AddPartyList( vectmp, nCount );

  
 }
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __ITEMLINK
void CDPSrvr::OnItemLink( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif

	CUser* pUser	= g_UserMng.GetUser( dpidCache, dpidUser );

	if( IsValidObj( pUser ) )
	{
		BYTE nId;
		DWORD dwPlayerId,dwObjId;
		ar >> nId >> dwPlayerId >> dwObjId;
		if( nId != BYTE_SEND )	// nID 
			return;

		//if( dwPlayerId == NULL || dwPlayerId == NULL_ID )
		//	return;

		CUser* pOther = g_UserMng.GetUserByPlayerID( dwPlayerId );
		if( !IsValidObj(pOther) )
		{
			pUser->AddText("User is Offline!"); // When User is offline it won't work
			return;
		}

		//if( dwObjId >= pOther->m_Inventory.m_dwItemMax )	// Fix for Item Max. in whole Inventory
		//	return;

		CItemElem* pItemElem = pOther->m_Inventory.GetAtId( dwObjId );
		if( pItemElem == NULL )
		{
			pUser->AddText("There was no link found");
			return;
		}

		pUser->SendItemLink( pItemElem );
	}

#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __ELLDINPOTION
void CDPSrvr::OnFillElldinPotion(CAr &ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
#ifdef __SYSSECURITY
try{
#endif
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	
	if(IsInvalidObj(pUser))
		return;

	DWORD dwPotion, dwMat1, dwMat2;
	CItemElem *pPotion, *pMat[2];
	ar >> dwPotion >> dwMat1 >> dwMat2;

	pPotion = pUser->m_Inventory.GetAtId(dwPotion);
	pMat[0] = pUser->m_Inventory.GetAtId(dwMat1);
	pMat[1] = pUser->m_Inventory.GetAtId(dwMat2);

	if( !IsUsableItem(pPotion) )
		return;

	if( !IsUsableItem(pMat[0]) && !IsUsableItem(pMat[1]) )
		return;

	if( pPotion->GetProp()->dwItemKind3 != IK3_SAVEPOTION )
		return;

	if( pPotion->m_nHitPoint >= ELLDINPOTION_MAX_HP )
		return;

	__int64 nHitPoint = pPotion->m_nHitPoint;
	for(int i = 0; i < 2 ; ++i)
	{
		if( IsUsableItem(pMat[i]) )
		{
			ItemProp *pProp = pMat[i]->GetProp();
			if( pProp )
			{
			    if( pProp->dwItemKind2 == IK2_FOOD )
				{
	#ifdef __PROP_0827
					for( int j = 0; j < 3; j ++ )
	#else	// __PROP_0827
					for( int j = 0; j < 2; j ++ )
	#endif	// __PROP_0827
					{
						if( pProp->dwDestParam[j] == DST_HP )
						{
							nHitPoint += pProp->nAdjParamVal[j] * pMat[i]->m_nItemNum;
						}
					}
					pUser->RemoveItem((BYTE)(pMat[i]->m_dwObjId), pMat[i]->m_nItemNum);
				}//cansave
			}//pProp
		}//usable
	}
	if( nHitPoint > ELLDINPOTION_MAX_HP )
		nHitPoint = ELLDINPOTION_MAX_HP;
	if( (int)nHitPoint < 0 )
		nHitPoint = 0;

	pPotion->m_nHitPoint = (int)nHitPoint;
	pUser->AddFillElldinPotion( dwPotion, (int)nHitPoint );
	char szHP[64];
	char szMaxHP[64];
	sprintf( szHP, "%d", pPotion->m_nHitPoint );
	sprintf( szMaxHP, "%d", ELLDINPOTION_MAX_HP );

	pUser->AddDefinedText(TID_MMI_ELLDINPOTION_TEXT04, "%s %s", szHP, szMaxHP);
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __TRANSFER_AWAKE
void CDPSrvr::OnTransferAwake(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
#ifdef __SYSSECURITY
try{
#endif
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if(IsInvalidObj(pUser))
		return;

	DWORD dwDest,dwSource,dwMaterial;
	ar >> dwDest >> dwSource >> dwMaterial;

	CItemElem *pDest = NULL, *pSource = NULL, *pMaterial = NULL;
	pDest = pUser->m_Inventory.GetAtId(dwDest);
	if(!pDest)
		return;
	pSource = pUser->m_Inventory.GetAtId(dwSource);
	if(!pSource)
		return;
	if( g_xRandomOptionProperty->GetRandomOptionKind(pDest) != g_xRandomOptionProperty->GetRandomOptionKind(pSource) )
	{
		pUser->AddText("The items should have the same random option kind!");
		return;
	}

	if( pDest->GetProp()->dwItemKind3 != pSource->GetProp()->dwItemKind3 )
	{
		pUser->AddText(" The items must correspond to the same type! ");
		return;
	}

	if( pDest->GetProp()->dwItemKind3 == IK3_PET && pDest->GetProp()->dwItemKind3 == IK3_EGG )
	{
		pUser->AddText(" You are not allowed to transfer Pets ");
		return;
	}

	if( pUser->HasActivatedSystemPet() &&  pUser->HasActivatedEatPet() ) 
	{
		pUser->AddText(" Put your pet in! ");
		return;
	}

	if(pSource->GetRandomOptItemId() <= 0 || pDest->GetRandomOptItemId() > 0)
		return;

	pMaterial = pUser->m_Inventory.GetAtId(dwMaterial);
	if(!pMaterial)
		return;
	if(pMaterial->m_dwItemId != II_SYS_SYS_SCR_PRO_AWATRANS)
		return;
	
	pDest->SetRandomOptItemId(pSource->GetRandomOptItemId());
	g_xRandomOptionProperty->InitializeRandomOption(pSource->GetRandomOptItemIdPtr());

				if(pUser->HasActivatedSystemPet() && pSource->GetProp()->dwItemKind3 == IK3_EGG || pUser->HasActivatedEatPet() && pSource->GetProp()->dwItemKind3 == IK3_PET ) 
				{
					char chMessage[100];
					sprintf( chMessage, "Get your pet or cs pet in! Otherwise you can not transfer it." );
					pUser->AddText( chMessage );
				}
else
{
	pUser->UpdateItem( (BYTE)( pMaterial->m_dwObjId ), UI_NUM, pMaterial->m_nItemNum - 1 );
	pUser->UpdateItemEx( (BYTE)( pDest->m_dwObjId ), UI_RANDOMOPTITEMID, pDest->GetRandomOptItemId() );
	pUser->UpdateItemEx( (BYTE)( pSource->m_dwObjId ), UI_RANDOMOPTITEMID, pSource->GetRandomOptItemId() );
}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

void CDPSrvr::OnInfiltration( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	
	CUser *pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
#ifdef __ANTIHACK_EXTENDED
	pUser->AddText( "#[RGuard]# Hack detected." );
	CString strPacket;
	strPacket.Format( "[RGuard] User: %s -> Type: Infiltration", pUser->GetName());
	RGuardLog( strPacket, "..\\RGuard\\Logs\\_blocked.txt" );
#endif
		g_UserMng.RemoveUser( pUser->m_dwSerial );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

#ifdef __CONSIGNMENT_OLD
void CDPSrvr::OnReqAuctionList( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif 	
	if( !g_eLocal.GetState( EVE_AUCTIONHOUSE ) )
		return;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	DWORD dwSortType,dwSortJobType,dwPage;
	WORD wLvMin,wLvMax;
	static TCHAR szSort[64];

	 if( IsValidObj( pUser ) && pUser->m_dwTickAuction < GetTickCount() )
	 {
		 ar >> wLvMin;
		 ar >> wLvMax;
		 ar >> dwSortType;
		 ar >> dwSortJobType;
		 ar.ReadString( szSort );
		 ar >> dwPage;

		 pUser->AddAuctionList( wLvMin, wLvMax, dwSortType, dwSortJobType, szSort, dwPage );

	 }
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}


void CDPSrvr::OnAuctionBid( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	
	if( !g_eLocal.GetState( EVE_AUCTIONHOUSE ) )
		return;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		DWORD dwId;
		int nPriceCash, nPricePerin, nPrice;

		ar >> dwId;
		ar >> nPriceCash;
		ar >> nPricePerin;
		ar >> nPrice;

		CAuctionManager::GetInstance()->AddOffer( dwId, nPricePerin, nPrice, nPriceCash, pUser->m_idPlayer );

	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnAuctionBuy( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	if( !g_eLocal.GetState( EVE_AUCTIONHOUSE ) )
		return;


	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		DWORD dwId;
		ar >> dwId;

		CAuctionManager::GetInstance()->DirectBuy( dwId, pUser->m_idPlayer );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnAuctionFollow( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	if( !g_eLocal.GetState( EVE_AUCTIONHOUSE ) )
		return;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		DWORD dwId;
		ar >> dwId;

		CAuctionManager::GetInstance()->FollowAuction( dwId, pUser->m_idPlayer );

	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnAuctionRemove( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	
	if( !g_eLocal.GetState( EVE_AUCTIONHOUSE ) )
		return;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		DWORD dwId;
		ar >> dwId;

		CAuctionManager::GetInstance()->RemoveAuction( dwId, pUser->m_idPlayer );

	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}

void CDPSrvr::OnAuctionCreate( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	if( !g_eLocal.GetState( EVE_AUCTIONHOUSE ) )
		return;

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		int nDays, nHours, nMinutes, nQuantity, nCash, nPerin, nPenya;
		BOOL bDirect;
		BOOL bExtend;
		DWORD dwObjId;
		static	TCHAR	szDesc[128];

   		ar >> nDays;
		ar >> nHours;
		ar >> nMinutes;
		ar >> nQuantity;
   		ar >> nCash;
		ar >> nPerin;
		ar >> nPenya;
		ar >> bDirect;
		ar >> bExtend;
		ar >> dwObjId;
		ar.ReadString( szDesc );

		CItemElem* pItem = pUser->m_Inventory.GetAtId( dwObjId );

		if( nDays > AUCTION_MAX_DAYS || nHours > 24 || nMinutes > 60 || nCash >= INT_MAX || nPerin >= INT_MAX || nPenya >= INT_MAX )
		{
			//pUser->AddDefinedText( TID_AUCTION_MAX_DAYS );
			return;
		}

		if( nQuantity < 0 || nCash < 0 || nPerin < 0 || nDays  < 0 || nHours < 0 || nMinutes < 0 )
		{
			//pUser->AddDefinedText( TID_AUCTION_FILL_IN );
			return;
		}

		if( bDirect && nPenya < 1 && nPerin < 1 && nCash < 1 )
		{
			//pUser->AddDefinedText( TID_AUCTION_FILL_IN );
			return;
		}
		else if( nPenya < 0 || nPerin < 0 || nCash < 0 )
		{
			//pUser->AddDefinedText( TID_AUCTION_FILL_IN );
			return;
		}

		CTime nEnd = CTime::GetCurrentTime();
		if( nDays || nHours || nMinutes )
			nEnd += CTimeSpan( nDays, nHours, nMinutes, 0 );
		else
			return;

		
		if( pItem )
		{

			if(pItem->IsBinds() || pItem->IsFlag( CItemElem::expired ) )
			{
				//pUser->AddDefinedText( TID_AUCTION_ISBIND ); // you gotta define the tid stuff :)
				return;
			}
		
			if(pUser->m_Inventory.IsEquip( pItem->m_dwObjId ))
			{
				//pUser->AddDefinedText( TID_GAME_EQUIPPUT );
				return;
			}

			if( (int)pItem->GetProp()->dwPackMax < nQuantity )
			{
				//pUser->AddDefinedText( TID_AUCTION_PACKMAX );
				return;
			}

			if( nQuantity == 0 )
				nQuantity++;

			if( pUser->m_Inventory.GetAtItemNum( pItem->m_dwItemId ) < nQuantity )
			{
				//pUser->AddDefinedText( TID_AUCTION_LACK_QUANTITY );
				return;
			}

			CMailBox* pMailBox	= CPost::GetInstance()->GetMailBox( pUser->m_idPlayer );
			if( pMailBox && pMailBox->size() >= MAX_MAIL )
			{
				//pUser->AddDefinedText( TID_GAME_MAILBOX_FULL, "%s", pUser->GetName() );
				return;
			}

			int nTaxPerin = nPerin * (CAuctionManager::GetInstance()->GetItemCount( pUser->m_idPlayer )/20 + 2 + nDays ) / 100;
			int nTaxPenya = nPenya * (CAuctionManager::GetInstance()->GetItemCount( pUser->m_idPlayer )/20+ 2 + nDays ) / 100;
			if( nTaxPerin >= INT_MAX || nTaxPenya >= INT_MAX )
			{
				//pUser->AddDefinedText( TID_AUCTION_MAX_DAYS );
				return;
			}

			if( bDirect )
			{
				nTaxPerin /= 2;
				nTaxPenya /= 2;
			}

			CItemElem* pItemElem = (CItemElem*)pUser->m_Inventory.GetAtItemId( II_SYS_SYS_SCR_PERIN );
			if( IsUsableItem( pItemElem ) == TRUE )
			if( pItemElem->m_nItemNum > nTaxPerin && pUser->GetGold() > nTaxPenya )
			{

				pUser->AddGold( -nTaxPenya );
				pUser->RemoveItemA( II_SYS_SYS_SCR_PERIN, (short)nTaxPerin );
				CAuctionManager::GetInstance()->AddItemDirect( pItem, nQuantity, nCash, nPerin, nPenya, pUser->m_idPlayer, nEnd, bDirect, 0, szDesc, bExtend, TRUE );
				pUser->RemoveItemA( pItem->m_dwItemId, nQuantity );
				
				if( pUser->GetWorld() )
#ifdef __LAYER_1015
						g_dpDBClient.SavePlayer( pUser, pUser->GetWorld()->GetID(), pUser->GetPos(), pUser->GetLayer() );
#else	// __LAYER_1015
						g_dpDBClient.SavePlayer( pUser, pUser->GetWorld()->GetID(), pUser->GetPos() );
#endif	// __LAYER_1015

			}
			else
			{
				pUser->AddDefinedText( TID_GAME_LACKMONEY );
				return;
			}


		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __FASTJOBCHANGE
void CDPSrvr::OnUpdateJob( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif	
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	int nJob;
	if( IsValidObj( pUser ) )
	{
		ar >> nJob;
		int nLevel = pUser->GetLevel();
		int nCurrentJob = pUser->GetJob();
		if( nLevel == MAX_JOB_LEVEL && nCurrentJob == JOB_VAGRANT ) // basejob
		{
			if( nJob > MAX_EXPERT || nJob < JOB_VAGRANT )
			{
				Error("User %s tryed to hack Job, with quickjob.", pUser->GetName() );
				pUser->AddText(" Du kannst nur den Job wählen der aufgelistet ist. ");
				return;
			}
			pUser->InitLevel( nJob, pUser->GetLevel(), TRUE );
		}
		else
		if( nLevel == ( MAX_JOB_LEVEL + MAX_EXP_LEVEL ) && nCurrentJob < MAX_EXPERT ) // normal
		{
			int nNewJob = (nCurrentJob+2)*2;
			if( nJob < nNewJob || nJob > nNewJob+1  )
			{
				Error("User %s tryed to hack Job, with quickjob.", pUser->GetName() );
				pUser->AddText(" Du kannst nur den Job wählen der aufgelistet ist. ");
				return;
			}
			pUser->InitLevel( nJob, pUser->GetLevel(), TRUE );
		}
		else 
		if( nLevel == 120 && !pUser->IsMaster() && nCurrentJob < MAX_PROFESSIONAL && nCurrentJob >= MAX_EXPERT ) // master
		{
			if( nJob-10 != nCurrentJob  )
			{
				Error("User %s tryed to hack Job, with quickjob.", pUser->GetName() );
				pUser->AddText(" Du kannst nur den Job wählen der aufgelistet ist. ");
				return;
			}
			pUser->InitLevel( nCurrentJob+10, ( MAX_JOB_LEVEL + MAX_EXP_LEVEL ), TRUE );
		}
		else 
		if( nLevel == MAX_GENERAL_LEVEL && pUser->IsMaster() && nCurrentJob < MAX_MASTER && nCurrentJob >= MAX_PROFESSIONAL ) // hero
		{
			if( nJob-8 != nCurrentJob )
			{
				Error("User %s tryed to hack Job, with quickjob.", pUser->GetName() );
				pUser->AddText(" Du kannst nur den Job wählen der aufgelistet ist. ");
				return;
			}
			pUser->InitLevel( nCurrentJob+8, MAX_GENERAL_LEVEL+1, TRUE );
		}
		else
		if( nLevel == MAX_LEGEND_LEVEL && pUser->IsHero() && !pUser->IsLegendHero() && nCurrentJob < MAX_HERO && nCurrentJob >= MAX_MASTER )
		{
			if( nJob-8 != nCurrentJob )
			{
				Error("User %s tryed to hack Job, with quickjob.", pUser->GetName() );
				pUser->AddText(" Du kannst nur den Job wählen der aufgelistet ist. ");
				return;
			}
			pUser->InitLevel( nCurrentJob+8, MAX_LEGEND_LEVEL+1, TRUE );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __FASTJOBCHANGE

/*#ifdef __GLOW_PANEL
void CDPSrvr::OnGlowCol( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif 	
	DWORD dwGlowCol; 
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	ar >> dwGlowCol;
	CString str;

	if( IsValidObj(pUser) )
    {
		 pUser->m_dwGlowColor = dwGlowCol;

	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif*/

#ifdef __MODEL_CHANGE
void CDPSrvr::OnSendModelChange( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif 	
			CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
            DWORD pItem1, pItem2;
            ar >> pItem1 >> pItem2;
            if( IsValidObj(pUser) )
            {
                    //if( !CNpcChecker::GetInstance()->IsCloseNpc( MMI_MODEL_CHANGER, pUser->GetWorld(), pUser->GetPos() ) )
					//	return;

					CItemElem *     pItemElem = pUser->m_Inventory.GetAtId( pItem1 );
                    CItemElem *     pItemElem2 = pUser->m_Inventory.GetAtId( pItem2 );
                    
     
                    if( !pItemElem || !pItemElem2 )
                            return;
     
                    //if(!pItemElem3 && !pItemElem3->GetProp() && pItemElem3->GetProp()->dwID != 70001)
                    //{
                    //       pUser->AddText("Fehlerhaftes Material!");
                    //        return;
                    //}
                   
                    if( pItemElem->GetProp() && pItemElem2->GetProp())
                    {
				         if(pItemElem->m_dwnewID != NULL && pItemElem2->m_dwnewID != NULL )
							{
								pUser->AddText("Only Items with unchanged Models!");
							}
							else if(pItemElem->GetProp()->dwItemSex != pItemElem2->GetProp()->dwItemSex )
							{
								pUser->AddText("Only Items with the same sex!");
							}
							else if(pItemElem->GetProp()->dwID == pItemElem2->GetProp()->dwID )
							{
								pUser->AddText("You cant change the Model to the same Model!");
							}
							else if(pItemElem->GetProp()->dwParts != pItemElem2->GetProp()->dwParts )
							{
								pUser->AddText("The Item is not the same Part as the Primary Item!");
							}
							else if(pItemElem->GetProp()->dwItemKind3 != pItemElem2->GetProp()->dwItemKind3)
							{
								pUser->AddText("The Items must have the Same ItemKind!");
							}
							else if( pItemElem->GetProp()->dwHanded != pItemElem2->GetProp()->dwHanded )
							{
								pUser->AddText("You cannot change the model onehanded in twohanded or twohanded in onehanded!");
							}
							else if( pItemElem->GetProp()->dwParts != PARTS_RWEAPON && 
									pItemElem->GetProp()->dwParts != PARTS_LWEAPON && 
									pItemElem->GetProp()->dwParts != PARTS_MASK && 
									pItemElem->GetProp()->dwParts != PARTS_CLOAK && 
									pItemElem->GetProp()->dwParts != PARTS_SHIELD &&
									pItemElem->GetProp()->dwParts != PARTS_HAND	&&
									pItemElem->GetProp()->dwParts != PARTS_FOOT	&&
									pItemElem->GetProp()->dwParts != PARTS_CAP	&&
									pItemElem->GetProp()->dwParts != PARTS_ROBE	&&
									pItemElem->GetProp()->dwParts != PARTS_CLOAK &&
									pItemElem->GetProp()->dwParts != PARTS_HAT	&&
									pItemElem->GetProp()->dwParts != PARTS_CLOTH &&
									pItemElem->GetProp()->dwParts != PARTS_GLOVE &&	
									pItemElem->GetProp()->dwParts != PARTS_BOOTS	)
							{
									pUser->AddText("You cant change the Model from this Part!");
							}
					else if((pItemElem->GetProp()->dwID >= II_ARM_M_CHR_MAJESTY01HAT && pItemElem->GetProp()->dwID <= II_SYS_SYS_SCR_BXFMAJESTY01 ) || pItemElem->GetProp()->dwID == II_ARM_S_CLO_CLO_MAJESTY )
					{
						pUser->AddText("No Lord Cs!");
					}
					else if((pItemElem2->GetProp()->dwID >= II_ARM_M_CHR_MAJESTY01HAT && pItemElem2->GetProp()->dwID <= II_SYS_SYS_SCR_BXFMAJESTY01 ) || pItemElem2->GetProp()->dwID == II_ARM_S_CLO_CLO_MAJESTY )
					{	
						pUser->AddText("No Lord Cs!");
					}
					else if( pUser->m_Inventory.IsEquip( pItem1 ) )
					{
						pUser->AddText("Don't wear any Weapons.");
					    
					}
					else if( pUser->m_Inventory.IsEquip( pItem2 ) )
					{
						pUser->AddText("Don't wear any Weapons.");
					    
					}
					else
					{
							CString Str;

                            Str.Format("The Model was successful changed to: %s", pItemElem2->GetProp()->szName);
                            pUser->UpdateItem( (BYTE)pItemElem->m_dwObjId, UI_MODEL, pItemElem2->GetProp()->dwID );
                            pUser->UpdateItem( (BYTE)pItemElem2->m_dwObjId, UI_NUM, 0);
                            pUser->AddText(Str);

							//CItemElem* pItemElem = NULL; 
							//pItemElem = pUser->m_Inventory.GetAtItemId( II_SYS_SYS_SCR_MODEL_CHANGE ); 
                   
							//pUser->UpdateItem( (BYTE)( pItemElem->m_dwObjId ), UI_NUM, pItemElem->m_nItemNum - 1 );
                            //pUser->AddText ("Scroll of Model Change was succesful removed!");  
                    }
			}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif //__MODEL_CHANGE

#ifdef __GLOW_EXTENDED
void CDPSrvr::OnGlowChangeEx( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	
	int iGlowBody, iGlowHandLeft, iGlowHandRight;
	DWORD dwItem;
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	ar >> iGlowBody >> iGlowHandLeft >> iGlowHandRight >> dwItem;
	CString str;
	
    if( IsValidObj(pUser) )
    {
	    CItemElem *	pItemElem = pUser->m_Inventory.GetAtId( dwItem );
		if(pItemElem && pItemElem->GetProp()->dwID == 230000)
		{
		pUser->UpdateItem( (BYTE)pItemElem->m_dwObjId, UI_NUM, 0 );
		}
		else
		{
			pUser->AddText("You don't have the right Material!");
			g_UserMng.UpdateGlow(pUser, pUser->m_iGlowBody, pUser->m_iGlowHandLeft, pUser->m_iGlowHandRight );
			return;
		}

		 if(((CMover*)pUser))
		 {
		((CMover*)pUser)->m_iGlowBody = iGlowBody;
		((CMover*)pUser)->m_iGlowHandLeft = iGlowHandLeft;
		((CMover*)pUser)->m_iGlowHandRight = iGlowHandRight;
		/*((CMover*)pUser)->m_iGlowArmLeft = iGlowArmLeft;
		((CMover*)pUser)->m_iGlowArmRight = iGlowArmRight;
		((CMover*)pUser)->m_iGlowLegLeft = iGlowLegLeft;
		((CMover*)pUser)->m_iGlowLegRight = iGlowLegRight;
		((CMover*)pUser)->m_dwGlowColor = dwGlowColor;*/
		g_UserMng.UpdateGlow(pUser, iGlowBody, iGlowHandLeft, iGlowHandRight );
		 }
		 else
		 {
			 pUser->AddText("Something went terrible wrong");
		 }
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#if defined(__TREASUREBOX)
void CDPSrvr::OnTreasureBoxOpen( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		DWORD dwBoxID = NULL, dwKeyID = NULL;
		ar >> dwBoxID >> dwKeyID;
		CItemElem* pBox = pUser->m_Inventory.GetAtId( dwBoxID );
		CItemElem* pKey = pUser->m_Inventory.GetAtId( dwKeyID );
		int nFound = 0;
		for( int i=0;i<(int)prj.m_vTreasureBox.size();i++ )
		{
			if( pBox->GetProp()->dwID == prj.m_vTreasureBox.at(i).dwBoxID )
			{
				for( int j=0;j<3;j++ )
				{
					if( prj.m_vTreasureBox.at(i).dwKeyID[j] == pKey->GetProp()->dwID )
						nFound = 1;
				}
			}
		}
		if( nFound == 0 )
		{
			pUser->AddText("Missmatch");
			return;
		}
#ifndef __TABBED_INV
		if( pUser->m_Inventory.GetEmptyCount() < 3 )
		{
			pUser->AddText( "You need more space in the Inventory!" );
			return;
		}
#endif
		//Items erzeugen
		TreasureItem dwIDs[3];
		ZeroMemory( &dwIDs, sizeof(dwIDs) );
		for( int i=0;i<3;i++ )
		{
			int nChance = xRandom( 0, 5000 );
			int nOffset = xRandom( 0, (int)prj.m_vTreasureItem.size() );
			BOOL bFound = FALSE;
			for( int j=nOffset;j<(int)prj.m_vTreasureItem.size();j++ )
			{
				if( pKey->GetProp()->dwID == prj.m_vTreasureItem.at(j).dwKeyID && nChance < prj.m_vTreasureItem.at(j).nChance )
				{
					int nContinue = 0;
					for( int k=0;k<3;k++ )
					{
						if( dwIDs[k].dwItemID == prj.m_vTreasureItem.at(j).dwItemID )
							nContinue++;
					}
					if( nContinue == 0 || (nContinue > 0 && prj.m_vTreasureItem.at(j).nRepeat > nContinue) )
					{
						dwIDs[i] = prj.m_vTreasureItem.at(j);
						bFound = TRUE;
						break;
					}
				}
			}
			if( bFound )
				continue;
			for( int j=0;j<nOffset;j++ )
			{
				if( pKey->GetProp()->dwID == prj.m_vTreasureItem.at(j).dwKeyID && nChance < prj.m_vTreasureItem.at(j).nChance )
				{
					int nContinue = 0;
					for( int k=0;k<3;k++ )
					{
						if( dwIDs[k].dwItemID == prj.m_vTreasureItem.at(j).dwItemID )
							nContinue++;
					}
					if( nContinue == 0 || (nContinue > 0 && prj.m_vTreasureItem.at(j).nRepeat > nContinue) )
					{
						dwIDs[i] = prj.m_vTreasureItem.at(j);
						break;
					}
				}
			}
		}

#ifdef __TABBED_INV
		int nCount[4] = {0,0,0,0};
		for( int i=0;i<3;i++ )
		{
			if( dwIDs[i].dwItemID != NULL )
				nCount[prj.GetItemProp(dwIDs[i].dwItemID)->GetInvenIndex()]++;
		}
		for( int i=0;i<4;i++ )
		{
			if( pUser->m_Inventory.GetEmptyCount(i) < nCount[i] )
			{
				pUser->AddText( "You need more space in the Inventory!" );
				return;
			}
		}
#endif
		//Items hinzufügen und dem User senden
		int nCounter[3];
		ZeroMemory( &nCounter, sizeof(nCounter) );
		for( int i=0;i<3;i++ )
		{
			if( dwIDs[i].dwItemID == NULL )
				continue;
			int nCount = xRandom( dwIDs[i].nLimitamount, dwIDs[i].nMaxamount );
			nCounter[i] = nCount;

			CItemElem itemElem;
			itemElem.m_dwItemId = dwIDs[i].dwItemID;
			itemElem.m_nItemNum	= nCount;
			itemElem.SetSerialNumber();
			itemElem.m_nHitPoint	= 0;

			if( dwIDs[i].bNotice )
			{
				CString str;
				str.Format( prj.GetText( TID_MMI_TREASURE_NOTICETREASUREITEM ), pUser->GetName(), itemElem.GetProp()->szName );
				g_DPCoreClient.SendSystem( str );
			}
						
			pUser->CreateItem( &itemElem );
		}
		pUser->RemoveItem( (BYTE)dwBoxID, 1 );
		pUser->RemoveItem( (BYTE)dwKeyID, 1 );
		pUser->SendTreasure( dwIDs, nCounter );
	}

#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif


#ifdef __RESIZE_CHARACTER
void CDPSrvr::OnResizeChar( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif 
  float vScalex, vScaley, vScalez;
  CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
  ar >> vScalex >> vScaley >> vScalez;
 

 if( IsValidObj( pUser ) )
 {

if(pUser->GetGold() < 1000000000)
{
pUser->AddText("You need 1000000000 Penya!");
return;
}
pUser->AddGold(-1000000000);
   pUser->m_vScale.x = vScalex;
   pUser->m_vScale.y = vScaley;
   pUser->m_vScale.z = vScalez;
   ((CObj*)pUser)->SetScale(D3DXVECTOR3(vScalex, vScaley, vScalez));
      g_UserMng.UpdateResizeChar(pUser, vScalex, vScaley, vScalez);

   }
 #ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __SPEED_FIX
void CDPSrvr::OnGetSpeed( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
	/*
#ifdef __NEW_DEBUG
	g_Guard.LogDebug("CDPSrvr::OnGetSpeed");
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	pUser->AddSpeed( pUser->GetParam( DST_SPEED, 0 ), pUser->GetChgParam( DST_SPEED ) );
*/
}
#endif

#ifdef __CRAFTING_NEW
void CDPSrvr::OnCraftingCMD( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	CMover* pMover = (CMover*)pUser;
	if(!IsValidObj(pUser))
		return;

	const int nMaxMaterialCount = 3;

	CItemElem* pCraftingMaterial[nMaxMaterialCount];
	OBJID	objMaterial[3];
	int tmpExtra;
	CraftingItemProduct* pFoundProduct = NULL;
	for(int i = 0;i < 3;i++)
	{
		ar >> objMaterial[i];
		ar >> tmpExtra;
		pCraftingMaterial[i] = (CItemElem*)pUser->m_Inventory.GetAtId( objMaterial[i] );

		if(!pCraftingMaterial[i])
			return;

		pCraftingMaterial[i]->SetExtra(tmpExtra);

		if((unsigned short)pCraftingMaterial[i]->GetExtra() > (unsigned short)pCraftingMaterial[i]->m_nItemNum)
		{
			pCraftingMaterial[i]->SetExtra(0);
			return;
		}
	}


	for(size_t i = 0;i < prj.m_aCraftingItemProducts.size();i++)
	{
		size_t nMatches = 0;
		CraftingItemProduct* pCraftingProduct = &prj.m_aCraftingItemProducts.at(i);
		if(pCraftingProduct)
		{
			for(size_t j = 0;j < pCraftingProduct->dwCraftingItems.size();j++)
			{
				CraftingItem* pCraftingItem = &pCraftingProduct->dwCraftingItems[j];
				if(pCraftingItem)
				{
					for(size_t k = 0;k < nMaxMaterialCount;k++)
					{
						if(pCraftingItem->dwItemID == pCraftingMaterial[k]->GetProp()->dwID &&
							pCraftingItem->dwCount == (DWORD)pCraftingMaterial[k]->GetExtra())
						{
							nMatches++;
							if(nMatches == pCraftingProduct->dwCraftingItems.size())
							{
								pFoundProduct = pCraftingProduct;
							}

						}
					}
				}
				
			}
			nMatches = 0;
		
		}
		
	}
	

	if(pFoundProduct)
	{
		FLOAT fChance = (FLOAT)xRandomF(100.0f);

		if(fChance > pFoundProduct->fChance)
		{
			pUser->AddText("Too bad it does not always work.");
			for(int i = 0;i < nMaxMaterialCount;i++)
			{
				pMover->RemoveItemA(pCraftingMaterial[i]->GetProp()->dwID, (unsigned short)pCraftingMaterial[i]->GetExtra());
				if(pCraftingMaterial[i]) pCraftingMaterial[i]->SetExtra(0);
			}

			pUser->AddPlaySound( SND_INF_UPGRADEFAIL );
		
			if((pUser->IsMode( TRANSPARENT_MODE ) ) == 0)
				g_UserMng.AddCreateSfxObj( (CMover *)pUser, XI_INT_FAIL, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z );
			return;
		}

		
		CItemElem* pItemElem		= new CItemElem; // Create ItemElem
		pItemElem->m_dwItemId		= pFoundProduct->dwProductID; // Set ItemID
		pItemElem->m_nItemNum		= 1; // Set Itemcount
		pItemElem->m_nHitPoint		= pItemElem->GetProp()->dwEndurance; // Endurence 11 < VER -> MAX
		pItemElem->SetSerialNumber(); // Set Serialnumber


		if(pUser->m_Inventory.IsFull(pItemElem, pItemElem->GetProp(), 1))
		{
			pUser->AddText("Not enough space in your inventory");
			return;
		}

		((CMover*)pUser)->CreateItem(pItemElem);

		for(int i = 0;i < nMaxMaterialCount;i++)
		{
			pMover->RemoveItemA(pCraftingMaterial[i]->GetProp()->dwID, (unsigned short)pCraftingMaterial[i]->GetExtra());
			if(pCraftingMaterial[i]) pCraftingMaterial[i]->SetExtra(0);
		}

		pUser->AddPlaySound( SND_INF_UPGRADESUCCESS );
		
		if((pUser->IsMode( TRANSPARENT_MODE ) ) == 0)
			g_UserMng.AddCreateSfxObj( (CMover *)pUser, XI_INT_SUCCESS, pUser->GetPos().x, pUser->GetPos().y, pUser->GetPos().z );

		pUser->AddText("Item successfully!");
	}
	else
	{
		for(int i = 0;i < nMaxMaterialCount;i++)
		{
			if(pCraftingMaterial[i]) pCraftingMaterial[i]->SetExtra(0);
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __CRAFTING_NEW

#ifdef __REBIRTH
void CDPSrvr::OnDoReb( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	
	//Error(" Packet ist angekommen. ");
	OBJID idScroll;
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		ar >> idScroll;
		CItemElem* pItemElem = pUser->m_Inventory.GetAtId( idScroll );
		if( pItemElem )
		{
			if( pItemElem->GetProp()->dwID == II_SYS_REB_SCROLL && pUser->GetLevel() == 150 && pUser->GetExpPercent() == 9999 )
			{
				if( pUser->m_nReb >= 30 )
				{
					pUser->AddText("You've reached the maximum number of Rebirth level's.");
					return;
				}
				if( pUser->m_Inventory.GetEmptyCount() > 9 ) // wurstbrotqt 14-06-14
				{
					CItemElem* pEQ;
					//if( pUser->CreateItem( &newItem ) )
					{
						for( int i = 0; i < MAX_HUMAN_PARTS; i++ )
						{
							switch( i )
							{
							case PARTS_UPPER_BODY:	pEQ = pUser->m_Inventory.GetEquip( i );  if( pEQ ) { pUser->EquipItem( pEQ, FALSE, i ); } break; 
							case PARTS_CAP:			pEQ = pUser->m_Inventory.GetEquip( i );  if( pEQ ) { pUser->EquipItem( pEQ, FALSE, i ); } break; 
							case PARTS_HAND:		pEQ = pUser->m_Inventory.GetEquip( i );  if( pEQ ) { pUser->EquipItem( pEQ, FALSE, i ); } break; 
							case PARTS_FOOT:		pEQ = pUser->m_Inventory.GetEquip( i );  if( pEQ ) { pUser->EquipItem( pEQ, FALSE, i ); } break; 
							case PARTS_LWEAPON:		pEQ = pUser->m_Inventory.GetEquip( i );  if( pEQ ) { pUser->EquipItem( pEQ, FALSE, i ); } break; 
							case PARTS_RWEAPON:		pEQ = pUser->m_Inventory.GetEquip( i );  if( pEQ ) { pUser->EquipItem( pEQ, FALSE, i ); } break; 
							case PARTS_SHIELD:		pEQ = pUser->m_Inventory.GetEquip( i );  if( pEQ ) { pUser->EquipItem( pEQ, FALSE, i ); } break; 
							}
						}
						
						if( pUser->GetWeaponItem( PARTS_RWEAPON ) )
							return;

						pUser->InitLevel( JOB_VAGRANT, 1 );
						// wurstbrotqt 14-06-14
						//pUser->m_nReb++;
						if( ++pUser->m_nReb == 20 )
						{
							CItemElem itemElem;
							itemElem.m_pPet = new CPet();
							itemElem.m_pPet->SetKind(PK_SPIDER);
							itemElem.m_pPet->SetLevel(PL_S);
							itemElem.m_pPet->SetExp(itemElem.m_pPet->GetMaxExp());
							itemElem.m_pPet->SetLife(99);
							itemElem.m_dwItemId = itemElem.m_pPet->GetItemId();
							itemElem.m_pPet->SetEnergy(itemElem.m_pPet->GetMaxEnergy());
							int nLevel, i;
							for( i = PL_D, nLevel = 1; i <= PL_S; ++i, nLevel += 2 )
							{
								itemElem.m_pPet->SetAvailLevel(i,nLevel);
							}
							itemElem.SetSerialNumber();
							itemElem.m_nItemNum = 1;
							pUser->CreateItem(&itemElem);
						}
						//pUser->AddText("Deinem Inventar wurde ein Item für das Platin Level hinzugefügt.");
						pUser->UpdateItem( (BYTE)( pItemElem->m_dwObjId ), UI_NUM, pItemElem->m_nItemNum - 1 );
						g_UserMng.UpdateUser( pUser, 2 );
					}
				}
				else
					//pUser->AddText("Du brauchst mehr als 8 Slots im Inventar frei um die Scroll zu aktivieren.");
					pUser->AddText("You need more than 9 slots in your Inventory for activating the Scroll."); // wurstbrotqt 14-06-14
			}else{
			
				pUser->AddText("You have to reach lvl 150 & 99.99% exp first to do a Rebirth");
				return;
			}
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __REBIRTH

#ifdef __VIP
void CDPSrvr::OnGetVIP( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif	
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ) )
	{
		if( pUser->IsVIP() )
		{
			pUser->AddText( "You are already Vip." );
			return;
		}
		OBJID idVIPItem;
		ar >> idVIPItem;
		CItemElem* pItemElem = pUser->m_Inventory.GetAtId( idVIPItem );
		if( pItemElem )
		{
			CTime time = CTime::GetCurrentTime();
			switch( pItemElem->GetProp()->dwID )
			{
			case II_SYS_VIP_ACCESS_3: time = ( CTime::GetCurrentTime() + CTimeSpan( 3, NULL, NULL, NULL ) ); break;
			case II_SYS_VIP_ACCESS_14: time = ( CTime::GetCurrentTime() + CTimeSpan( 14, NULL, NULL, NULL ) ); break;
			case II_SYS_VIP_ACCESS_28: time = ( CTime::GetCurrentTime() + CTimeSpan( 28, NULL, NULL, NULL ) ); break;
			default: time = ( CTime::GetCurrentTime() );
			}
			pUser->m_tEndVipTime = time.GetTime();
			pUser->UpdateItem( (BYTE)pItemElem->m_dwObjId, UI_NUM, pItemElem->m_nItemNum -1 );
			g_UserMng.UpdateUser( pUser, 1 );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __NEW_TASKBAR_V19
void CDPSrvr::OnScrollTaskBar(CAr &ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
#ifdef __SYSSECURITY
try{
#endif
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;
	for(int i = 0; i < 10; ++i)
	{
		SHORTCUT scTemp = pUser->m_playTaskBar.m_aSlotItem[0][i];
		pUser->m_playTaskBar.m_aSlotItem[0][i] = pUser->m_playTaskBar.m_aSlotItem[1][i];
		pUser->m_playTaskBar.m_aSlotItem[1][i] = pUser->m_playTaskBar.m_aSlotItem[2][i];
		pUser->m_playTaskBar.m_aSlotItem[2][i] = scTemp;
	
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __FLY_COUPON
void CDPSrvr::OnSendOpenCoupon( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj(pUser) )
		pUser->SendGetCoupnList();
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnSendExChangeCoupon( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	int nIndex;
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj(pUser) )
	{
		ar >> nIndex;
		CouponList * pCouponList = prj.GetCoupon(nIndex);
		if(!pCouponList)
		{
			//pUser->AddText("Du hast ein ungültiges Item ausgewählt!");
			return;
		}

		CItemElem pItemElem;
		pItemElem.m_dwItemId = pCouponList->dwID;
		//Seelen gebunden
		if(pCouponList->dwLockdown == TRUE)
		{
			pItemElem.SetFlag( CItemElem::binds );
		}

		CItemElem pItemElemCoupon;
		pItemElemCoupon.m_dwItemId = pCouponList->dwFlyffCoupon;
		
		if( pUser->m_Inventory.GetAtItemNum( pItemElemCoupon.m_dwItemId ) < (short)pCouponList->dwFlyffCouponcount )
		{
			//pUser->AddText("Du hast zu wenig Coupons für dieses Item!");
			return;
		}
		if( pUser->m_Inventory.IsFull( &pItemElem, pItemElem.GetProp(),  (short)pCouponList->dwProvidecount) )
		{
			pUser->AddDefinedText( TID_GAME_LACKSPACE, "" );
			return;
		}
		
		DWORD dwChipCost = pCouponList->dwFlyffCouponcount;
		if( dwChipCost > 0x7fff )
		{
			for( ; dwChipCost > 0x7fff; )
			{
				pUser->RemoveItemA( pCouponList->dwFlyffCoupon, 0x7fff );
				dwChipCost -= 0x7fff;
			}
		}
		pUser->RemoveItemA( pCouponList->dwFlyffCoupon, (short)pCouponList->dwFlyffCouponcount );

		if( pUser->CreateItem( &pItemElem ) )
		{
			CString str;
			str.Format("You've received %s!", pItemElem.GetProp()->szName);
			pUser->AddText(str);
		}
		else
		{
			CString str;
			str.Format("You've received %s!!", pItemElem.GetProp()->szName);
			pUser->AddText( str );
			g_dpDBClient.SendQueryPostMail( pUser->m_idPlayer, 0, pItemElem, 0, "Coupon", "You've received an item!" ); // Via Mail schicken
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __EXCHANGE_ADV
void CDPSrvr::OnExchangeAdv( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ))
	{
		DWORD dwItemId;
		ar >> dwItemId;
		g_ExchangeAdv->DoExchange( pUser, dwItemId );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif 

#ifdef __USER_OWN_TITLE
void CDPSrvr::OnCreateOwnTitle( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	char str[MAX_CUSTOM_TITLE];
	ar.ReadString( str, MAX_CUSTOM_TITLE );

	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsInvalidObj( pUser ) )
		return;

	BOOL b = FALSE;
	if( str[0] == '$' )
		ar >> b;

	if( !b ) 
	{
		int nLen = strlen( str );
		if( nLen < MIN_CUSTOM_TITLE )
		{
			pUser->AddText( "This title is to short!" );
			return;
		}
		else
		if( nLen > MAX_CUSTOM_TITLE )
		{
			pUser->AddText( "This title is to long!" );
			return;
		}
		else
		if( prj.IsInvalidName( str ) )
		{
			pUser->AddText( "This title contains illegal characters or letters!" );
			return;
		}
		char szH[2];
		char szA[10];
		strcpy( szH, "'" );
		strcpy( szA, "\\" );
		for( int i=0; i<nLen; i++ )
		{
			if(/* str[i] != 0x5c ||*/ str[i] == '_' || str[i] == szH[0] || str[i] == szA[0] || str[i] == '-' || str[i] == ',' || str[i] == '.' || str[i] == '#' 
				|| str[i] == '+' || str[i] == '*' || str[i] == '!' || str[i] == '"' || str[i] == '§' || str[i] == '%' 
				|| str[i] == '&' || str[i] == '/' || str[i] == '(' || str[i] == ')' || str[i] == '=' || str[i] == '?' 
				|| str[i] == '`' || str[i] == '´' || str[i] == '<' || str[i] == '>' || str[i] == '|' 
				|| str[i] == '}' || str[i] == ']' || str[i] == '[' || str[i] == '{' || str[i] == '~' || str[i] == '^'
				|| str[i] == '$' || str[i] == '°' || str[i] == ';' || str[i] == ':' )
			{
				pUser->AddText( "This title contains wrong symbols." );
				return;
			}
		}
	}
	lstrcpy( pUser->m_szOwnTitle, str );
	g_UserMng.UpdateUser( pUser, 3 );
	char szMsg[128];
	if( !b )
	{
		pUser->RemoveItemA( II_SYS_SCR_CUSTOMTITLE, 1 );
		sprintf( szMsg, "Your title was successful changed to %s !", str );
	}
	else
	{
		pUser->RemoveItemA( II_SYS_SCR_REMOVE_CUSTOM, 1 );
		sprintf( szMsg, "Your title was successful removed." );
	}

	pUser->AddText( szMsg );
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __PLAYER_WAR
void CDPSrvr::OnPlayerSiegeJoin( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif	
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	BOOL bNew, bWarJoin;
	if( IsValidObj( pUser ) )
	{
		ar >> bNew;
		ar >> bWarJoin;
		if( bWarJoin )
		{
			if( g_War.GetState() != -1 )
			{
				if( g_War.IsSiegeUser( pUser->m_idPlayer ) )
				{
					WAR_PLAYER sMember = g_War.GetUser( pUser->m_idPlayer );
					if( sMember.m_idPlayer > 0 )
					{
						g_War.CheckUsers( pUser->m_idPlayer, TRUE );
						pUser->REPLACE( g_uIdofMulti, WI_WORLD_RHYOS, D3DXVECTOR3( 159.2f, 107.2f, 277.7f ), REPLACE_NORMAL, nDefaultLayer ); 
						sMember.m_dwRespawnTime = ::GetCurrentTime() + SEC( g_War.WARINFO.m_nRespawnTime );
						g_War.UpdateUser( pUser->m_idPlayer, sMember );
						g_UserMng.AddClientUpdate( pUser->m_idPlayer );
						return;
					}
				}
				else
				{
					pUser->AddText( "You can only join if you're registered." );
					return;
				}
			}
			else
			{
				pUser->AddText( "You can only sign if the FFA-Mode is started up." );
				return;
			}
		}

		if( bNew )
		{
			if( g_War.GetState() == -1 )
			{
				g_War.CheckUsers( pUser->m_idPlayer, TRUE );
				g_War.NewUser( pUser->m_idPlayer );
				pUser->AddWarTime( g_War.m_dwWaitTime - GetTickCount(), g_War.GetState() );
				g_UserMng.AddClientUpdate( pUser->m_idPlayer );
			}
			else
				pUser->AddText("You can not join, the FFA-Mode has been started.");
		}
		else
		{
			if( !bNew && pUser->IsSiegeUser() )
				g_War.RejoinSiegeFight( pUser );
		}
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
void CDPSrvr::OnGetSiegeRanking( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif	
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	BOOL bFightRank;
	if( IsValidObj( pUser ) )
	{
		ar >> bFightRank;
		if( bFightRank != FALSE )
			pUser->AddRankingList();
		else
			g_UserMng.AddClientUpdate( pUser->m_idPlayer );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __COUNTRY_ICON
void CDPSrvr::OnSendCountry( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long )
{
#ifdef __SYSSECURITY
try{
#endif
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	u_long idPlayer;
	if( IsValidObj( pUser ) )
	{
		ar >> idPlayer;
		if( idPlayer != pUser->m_idPlayer )
			return;

		int nCountry;
		ar >> nCountry;
		if( nCountry >= 0 )
			g_dpDBClient.SendCountry( idPlayer, nCountry );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif

#ifdef __RANGE_FIXES_02122012
//PACKETTYPE_SEND_REMOVEUSER
void CDPSrvr::OnRemoveHackUser( CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE lpBuf, u_long uBufSize )
{
#ifdef __SYSSECURITY
try{
#endif
	char szReason[512];
	ar.ReadString( szReason );
	CUser* pUser = g_UserMng.GetUser( dpidCache, dpidUser );
	if( IsValidObj( pUser ))
	{
		FILEOUT( "RangeHacker.txt", "UserID = %07d, UserName = %s, REASON: %s", pUser->m_idPlayer, pUser->GetName(), szReason );
		g_UserMng.RemoveUser( pUser->m_dwSerial );
	}
#ifdef __SYSSECURITY
}
catch(...)
{
	Error("Error on Line %d in %s",__LINE__,__FILE__);
}
#endif
}
#endif // __RANGE_FIXES_02122012

#ifdef __SYS_280514

void CDPSrvr::OnHideCoat(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;

	int nPosition;
	BOOL bHide;
	ar >> nPosition >> bHide;

	if( nPosition >= 5 || nPosition < 0 )
		return;

	if( (bHide == 1) == pUser->m_abHideCoat[nPosition] )
		return;

	pUser->m_abHideCoat[nPosition] = (bHide == 1);

	g_UserMng.AddHideCoat(pUser,nPosition,bHide);
}

#endif // __SYS_280514

#ifdef __CONSIGNMENT
void CDPSrvr::OnConsignment(CAr &ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *p = g_UserMng.GetUser(dpidCache,dpidUser);
	if(IsInvalidObj(p))
		return;

#ifdef __NO_TRADE	
	if(g_eLocal.GetState(EVE_NO_TRADE))
	{	
		if(!p->IsAuthorization(AUTH_GENERAL) && !p->IsAuthorization(AUTH_ADMINISTRATOR) && !p->IsAuthorization(AUTH_DEVELOPER))
		{		
			p->AddText("Unauthorized Action.");
			return;
		}
	}
#endif // __NO_TRADE

	if( p->m_dwAuthorization == AUTH_GENERAL )
	{
		if( !CNpcChecker::GetInstance()->IsCloseNpc(MMI_MARKET_TRADE,p->GetWorld(),p->GetPos()) )
			return;
	}
	if( !g_pConsMng->IsOpened() )
	{
		p->AddText("Not opened!");
		return;
	}
	int nMode;
	bool bRet = true;
	ar >> nMode;
	switch(nMode)
	{
	case CONS_ADDITEM:
		bRet = OnConsignmentAddItem(p,ar);
		break;
	case CONS_REMOVEITEM:
		bRet = OnConsignmentRemoveItem(p,ar);
		break;
	case CONS_BUYITEM:
		{
			DWORD dwItemId = NULL_ID;
			bRet = OnConsignmentBuyItem(p,ar,&dwItemId);
			if(!bRet)
				p->AddDiagText(prj.GetText(TID_MMI_TRADESYSTEM_BUYTEXT02));
			else
			{
				CAr ar2;
				ar2 << NULL_ID << SNAPSHOTTYPE_CONSIGNMENT << nMode;
				ar2.Write(&bRet,sizeof(bool));
				ar2 << dwItemId;
				int nBufSize;
				LPBYTE lpBuf = ar2.GetBuffer(&nBufSize);
				p->AddBlock(lpBuf,nBufSize);
			}
			break;
		}
	case CONS_PAYOUT:
		bRet = OnConsignmentPayOut(p,ar);
		break;
	case CONS_SEARCH:
		bRet = OnConsignmentSearch(p,ar);
		break;
	case CONS_REGISTERED:
		bRet = OnConsignmentGetRegisteredItems(p);
		break;
	case CONS_SOLD:
		bRet = OnConsignmentGetSoldList(p);
		break;
	default:
		bRet = false;
		break;
	}
	if( nMode == CONS_ADDITEM || nMode == CONS_REMOVEITEM || nMode == CONS_PAYOUT )
	{
		CAr ar2;
		ar2 << NULL_ID << SNAPSHOTTYPE_CONSIGNMENT << nMode;
		ar2.Write(&bRet,sizeof(bool));
		int nBufSize;
		LPBYTE lpBuf = ar2.GetBuffer(&nBufSize);
		p->AddBlock(lpBuf,nBufSize);
	}
}
bool CDPSrvr::OnConsignmentAddItem(CUser *pUser, CAr &ar)
{
	UINT nPrice;
	int nCount;
	DWORD dwItemId;
	ar >> dwItemId >> nPrice >> nCount;
#ifdef __CONSIGNMENT_CURRENCY
	char chCurrency;
	ar >> chCurrency;
	return g_pConsMng->AddItem(dwItemId, nPrice, nCount, pUser, chCurrency);
#else
	return g_pConsMng->AddItem(dwItemId, nPrice, nCount, pUser);
#endif
}
bool CDPSrvr::OnConsignmentRemoveItem(CUser *pUser, CAr &ar)
{
	DWORD dwSEQ;
	ar >> dwSEQ;
	return g_pConsMng->RemoveItem(pUser, dwSEQ);
}
bool CDPSrvr::OnConsignmentBuyItem(CUser *pUser, CAr &ar, DWORD *pItemId)
{
	DWORD dwSEQ;
	ar >> dwSEQ;
	return g_pConsMng->BuyItem(pUser,dwSEQ,pItemId);
}
bool CDPSrvr::OnConsignmentPayOut(CUser *pUser, CAr &ar)
{
	DWORD dwSEQ;
	ar >> dwSEQ;
	return g_pConsMng->PayMoney(pUser,dwSEQ);
}
bool CDPSrvr::OnConsignmentSearch(CUser *pUser, CAr &ar)
{
	ConsignmentSearch srch;
	ar.Read(&srch,sizeof(ConsignmentSearch));
	return g_pConsMng->Search(pUser,srch);
}
bool CDPSrvr::OnConsignmentGetRegisteredItems(CUser *pUser)
{
	return g_pConsMng->GetRegisteredItems(pUser);
}
bool CDPSrvr::OnConsignmentGetSoldList(CUser *pUser)
{
	return g_pConsMng->GetSoldItems(pUser);
}

void CDPSrvr::OnConsignmentTeleport(CAr &ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if(IsInvalidObj(pUser))
		return;
	DWORD dwMMI;
	char szKey[MAX_NAME];
	ar >> dwMMI;
	ar.ReadString(szKey,MAX_NAME);

	if( dwMMI >= MAX_MOVER_MENU )
		return;

	LPCHARACTER lpCharacter = prj.GetCharacter(szKey);
	if( !lpCharacter )
		return;

	if( !CNpcChecker::GetInstance()->IsCloseNpc(dwMMI,pUser->GetWorld(),pUser->GetPos()) )
		return;

	if( !lpCharacter->m_abMoverMenu[dwMMI] )
		return;

	map<DWORD,TeleportStruct*>::iterator it = lpCharacter->m_mapTeleportMenuPos.find(dwMMI);
	if( it == lpCharacter->m_mapTeleportMenuPos.end() )
		return;

	pUser->Replace(g_uIdofMulti, it->second->dwWorldID,it->second->vPos,REPLACE_NORMAL,nDefaultLayer);

}
#endif

#ifdef __PVP_MATCH
void CDPSrvr::OnGetPvpMatchData(CAr &ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;
#ifdef __PVP_MATCH_REV
	pUser->AddPvpMatchData();
#else // __PVP_MATCH_REV
	int nIndex;
	ar >> nIndex;
	PPVPMATCHPROP pData = CPvpMatchMng::Instance()->GetProp(nIndex);
	if( pData )
		pUser->AddPvpMatchData(pData);
#endif // __PVP_MATCH_REV
}
void CDPSrvr::OnJoinPvpMatch(CAr &ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;
#ifdef __PVP_MATCH_REV
	DWORD dwMatchId;
	BOOL bParty;
	ar >> dwMatchId >> bParty;
#else // __PVP_MATCH_REV
	int nIndex;
	BOOL bParty;
	ar >> nIndex >> bParty;
#endif // __PVP_MATCH_REV

#ifdef __DUNGEON_BROWSER
	if( pUser->GetDungeonId() )
		return;
#endif
#if __VER >= 12 // __SECRET_ROOM
	if( CSecretRoomMng::GetInstance()->IsInTheSecretRoom(pUser) )
		return;
#endif
	if( g_GuildCombatMng.IsSelectPlayer(pUser) || pUser->GetWorld()->GetID() == WI_WORLD_GUILDWAR )
		return;
	if( g_GuildCombat1to1Mng.IsPossibleUser(pUser) )
		return;

	if( bParty )
	{
		CParty *pParty = g_PartyMng.GetParty(pUser->m_idparty);
		if( !pParty )
			return;
		if( !pParty->IsLeader(pUser->m_idPlayer) )
			return;
#ifdef __PVP_MATCH_REV
		CPvpMatchMng::Instance()->AddParty(pParty,dwMatchId);
#else // __PVP_MATCH_REV
		if( !CPvpMatchMng::Instance()->AddParty(pParty,nIndex) )
			pUser->AddMatchError(CPvpMatchMng::Instance()->GetLastError());
#endif // __PVP_MATCH_REV
	}else{
#ifdef __PVP_MATCH_REV
		CPvpMatchMng::Instance()->AddPlayer(pUser,dwMatchId);
#else // __PVP_MATCH_REV
		if( !CPvpMatchMng::Instance()->AddPlayer(pUser,nIndex) )
			pUser->AddMatchError(CPvpMatchMng::Instance()->GetLastError());
#endif // __PVP_MATCH_REV
	}
}
void CDPSrvr::OnCancelPvpMatch(CAr &ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;
	//if( pUser->GetMatchId() != NULL_ID )
	//{
	DWORD dwMatch = NULL_ID;
	if( (dwMatch = CPvpMatchMng::Instance()->IsPossibleMatchPlayer(pUser->m_idPlayer)) != NULL_ID )
	{
		pUser->SetMatchId(dwMatch);
		CPvpMatchMng::Instance()->RemovePlayer(pUser);
	}
	else
		pUser->SetMatchId(NULL_ID);
	//}
}
#ifdef __PVP_MATCH_REV
void CDPSrvr::OnGetQueueingMatches(CAr &ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;
	pUser->AddQueueingMatches();
}
void CDPSrvr::OnCreatePvpMatch(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;
	DWORD dwType, dwWorld;
	int nDuration, nPlayerCount, nMinLevel, nMaxLevel;
	ar >> dwType >> nDuration >> nPlayerCount >> dwWorld >> nMinLevel >> nMaxLevel;

#ifdef __ARENA_SEASON
	if( dwType == PVP_MATCH_ARENA )
		return;
#endif

	if(CPvpMatchMng::Instance()->AddMatch(pUser,dwType,nPlayerCount,nDuration,nMinLevel,nMaxLevel,dwWorld) == NULL )
		pUser->AddMatchError(TID_GAME_PVPMATCH_ERROR2);
}
#endif // __PVP_MATCH_REV
#endif // __PVP_MATCH

#ifdef __SYS_LOTTERY
void CDPSrvr::OnRouletteStart(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;

	if( !pUser->CanUseRoulette() )
		return;
	pUser->AddRouletteStart();
}
void CDPSrvr::OnRouletteInit(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;
	if( !pUser->CanUseRoulette() )
	{
		CTimeSpan tsNext = pUser->GetNextRouletteUseTime() - CTime::GetCurrentTime();
		CString strError;
		strError.Format("You can use the roulette again in %s", tsNext.Format("%D days, %H hours and %M Minutes"));
		pUser->AddText(strError);
		return;
	}
	pUser->AddRouletteInit();
}
void CDPSrvr::OnRouletteEnd(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;
	if( !pUser->CanUseRoulette() )
		return;
	DWORD dwItemId = pUser->GetRouletteWin();
	if( !prj.GetItemProp(dwItemId) )
		return;

	CItemElem itemElem;
	itemElem.m_dwItemId = dwItemId;
	itemElem.m_nItemNum = 1;
	itemElem.SetFlag(2);
	itemElem.SetSerialNumber();

	if( pUser->m_Inventory.IsFull(&itemElem,prj.GetItemProp(dwItemId),1) )
	{
		pUser->AddDefinedText(TID_GAME_LACKSPACE);
		pUser->SetRouletteWin(NULL_ID);
		return;
	}
	pUser->CreateItem(&itemElem);
	pUser->EndRoulette();
}
void CDPSrvr::OnScratchCardInit(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;

	OBJID objidScratchCard;
	CItemElem *pScratchElem = NULL;
	ar >> objidScratchCard;

	pScratchElem = pUser->m_Inventory.GetAtId(objidScratchCard);
	if( !pScratchElem )
		return;

	if( pScratchElem->GetProp()->dwItemKind3 != IK3_SCRATCH )
		return;

	pUser->InitScratchCard(pScratchElem->m_dwItemId);
	pUser->RemoveItem((BYTE)objidScratchCard,1);
}

void CDPSrvr::OnScratchCardGet(CAr & ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) )
		return;

	DWORD dwItemId;
	DWORD dwCount;
	int nIndex;

	ar >> nIndex;

	if( pUser->GetScratchCardWin(&dwItemId,&dwCount,nIndex) )
	{
		CItemElem itemElem;
		itemElem.m_dwItemId = dwItemId;
		itemElem.m_nItemNum = dwCount;
		itemElem.SetFlag(2);
		itemElem.SetSerialNumber();
		
		if( pUser->m_Inventory.IsFull(&itemElem,itemElem.GetProp(),(short)dwCount) )
		{
			g_dpDBClient.SendQueryPostMail(pUser->m_idPlayer,0,itemElem,0,"Lottery","Your scratch card win!");
		}else
		{
			pUser->CreateItem(&itemElem);
		}
		pUser->SetScratchCardWin(NULL_ID,NULL_ID,nIndex);
	}
}
#endif

#ifdef __WIKI
void CDPSrvr::OnWikiCreateItem(CAr &ar, DPID dpidCache, DPID dpidUser, LPBYTE, u_long)
{
	CUser *pUser = g_UserMng.GetUser(dpidCache,dpidUser);
	if( IsInvalidObj(pUser) || pUser->m_dwAuthorization < AUTH_ADMINISTRATOR )
		return;

	DWORD dwId;
	int nAmount;
	char szName[MAX_PLAYER];

	ar >> dwId >> nAmount;
	ar.ReadString(szName,MAX_PLAYER);

	ItemProp *pPropCreate = prj.GetItemProp(dwId);
	if( !pPropCreate )
		return;
	if( (short)nAmount <= 0 || (short)nAmount > 99 )
		return;
	if( (short)pPropCreate->dwPackMax < nAmount )
		nAmount = (short)pPropCreate->dwPackMax;

	u_long idPlayer = CPlayerDataCenter::GetInstance()->GetPlayerId(szName);

	CItemElem itemElem;
	itemElem.m_dwItemId = dwId;
	itemElem.m_nItemNum = (short)nAmount;
	itemElem.SetSerialNumber();

	if( !idPlayer )
	{
		if( !pUser->CreateItem(&itemElem) )
		{
			g_dpDBClient.SendQueryPostMail(pUser->m_idPlayer,0,itemElem,0,"","");
		}
		if( strlen(szName) )
			pUser->AddText("Spieler nicht gefunden. Das Item wurde für dich Erstellt.");
	}else
	{
		bool bMail = true;
		CUser *pReceiver = g_UserMng.GetUserByPlayerID(idPlayer);
		if( IsValidObj(pReceiver) )
		{
			if( pReceiver->CreateItem(&itemElem) )
				bMail = false;
		}
		if( bMail )
		{
			g_dpDBClient.SendQueryPostMail(idPlayer,0,itemElem,0,"","");
		}
		if( bMail )
			pUser->AddText("Das item wurde erfolgreich an den festgelegten Spieler geschickt.");
		else
			pUser->AddText("Das Item wurde erfolgreich erstellt.");
	}
}
#endif // __WIKI