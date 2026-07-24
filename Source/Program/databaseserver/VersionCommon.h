#ifndef __VERSION_COMMON__
#define __VERSION_COMMON__
#define		__VER	15	// 15Â÷
#define __MAINSERVER
#if !defined( __TESTSERVER ) && !defined( __MAINSERVER )
	#define __INTERNALSERVER
#endif

#undef		__VER
#define		__VER 19

//#define __CASHITEM

#define __PVP_MATCH							   // (Pvp Matches -> 5 Mods)
#ifdef __PVP_MATCH
//#define __ARENA_SEASON
#define __PVP_MATCH_DM
#define __PVP_MATCH_LMS
#define __PVP_MATCH_TD
#define __PVP_MATCH_FLAG
#ifdef __PVP_MATCH_FLAG
#define __PVP_MATCH_HTL
#define __PVP_MATCH_CTF
#endif
#endif

//#define __BOT_FIX

#define __SYS_LOTTERY						   // (Lotto)
#define __SYS_280514						   // (Hide coat)
#define __CONSIGNMENT						   // (Marktplatz)
#define __CONSIGNMENT_CURRENCY				   // (Währung des Marktplatzes)
//#define __Y_INTERFACE_VER3
//#define __NEW_TASKBAR_V19
#define __MADRIGAL_GIFT_POINT
#define __PORT_CHANGE						   // (Port changer!) 	
#define __DEBUG_SALT
//#define __COUNTRY_ICON					   // (Country Icon System)	
#define __PMA_GLOW_COL						   // (Glowchanger)
//#define __GLOW_PANEL						   // (Custom Glow Panel v2)	
#define __PVP_SYSTEM						   // (Allrounder Pvp System 2.0)	
//#define __HARDCORE_MODE					       // (Neues Lvl System)
#define __MODEL_CHANGE						   // (Model Change)	
#define __ITEMLINK							   // (Item verlinkung)	
//#define __SMALL_CHANGES						   // (Buggs & Updates)	
#define __NEW_PROP_PARAMETER				   // new function added called LoadPropItemEx, since both skill and item share the same struct.
#define __3RD_LEGEND16
#define __NEW_ITEM_VARUNA
#define	__SECURITY_FIXES
#define __OLD_NEW_GLOW_V2					   // (Old/New Waffen Ele Change Server-Side!)
//#define __FASTJOBCHANGE					   // (^^)
//#define __CONSIGNMENT_OLD					       // (Läuft.)	
#define __WEAPON_LEVELING
#define __MESSI_STATE						   // (<-----)
#define __VIP								   // (Erweitertes Premium System)
#define __REBIRTH							   // (<-----)
#define __EVENT_HUNT						   // (<-----)
#define __RGUARD							   // (<-----)
#define __USER_OWN_TITLE					   // (Spieler können eigene Titel erstellen!.)
#define __PLAYER_WAR						   // (<-----)	
//#define __SYSSECURITY		
//#define __SYSSECURITY_IP
#define __BURNOUT_SYSTEM					   // (Selfmade Burnout.)	
#define __PARTY_AFK							   // (<-----)

#define		__SERVER					// Å¬¶óÀÌ¾ðÆ® Àü¿ëÄÚµå¸¦ ºôµåÇÏÁö ¾Ê±â À§ÇÑ define
#define		__ITEM_REMOVE_LIST			// ¾ÆÀÌÅÛ Á¦°Å 
#define		__S1108_BACK_END_SYSTEM		// ¹é¾Øµå½Ã½ºÅÛ Trans, World, Neuz

#define		__EVENT_1101				// ÃâÃ½ ÀÌº¥Æ®

// ÇØ¿Ü 6Â÷ Àû¿ë
//	#define		__VERIFY_0201

#define		__LANG_1013
//	mulcom	BEGIN100415	DB_OVERLAPPED_PLUS ¸Þ¸ð¸® Ç® »ç¿ë.
//#define		__TRANS_0413				// Æ®·£½º ¼­¹ö ¸Þ·Î¸® ÃÖÀûÈ­
//	mulcom	END100415	DB_OVERLAPPED_PLUS ¸Þ¸ð¸® Ç® »ç¿ë.

#define		__SKILL_0205				// ½ºÅ³ º¯°æ ºÎºÐ¸¸ ÀúÀå
#define		__STL_0402					// stl

#define		__ITEMDROPRATE				// ¾ÆÀÌÅÛ µå·Ó·ü Á¶Á¤(ÀÌº¥Æ®)
#define		__EVENT_1101_2				// ÃâÃ½ ÀÌº¥Æ® 64ºñÆ® º¯°æ
#define		__GETMAILREALTIME			// ½Ç½Ã°£ ¸ÞÀÏ °¡Áö°í ¿À±â Trans
#define		__S_RECOMMEND_EVE			// ÃßÃµ ÀÌº¥Æ® Neuz, Trans, World
#define		__EXP_ANGELEXP_LOG			// °æÇèÄ¡, ¿£Á© °æÇèÄ¡ ·Î±× °ü·Ã CHARACTER_TBL ÄÃ·³ Ãß°¡

#define		__RULE_0615					// ¸í¸í ±ÔÄ¢ Á¤¸®
#define		__S_BUG_GC					// ±æµå´ëÀü ½ÅÃ»½Ã °°Àº ±Ý¾×À» ½ÅÃ»ÇÏ¸é ±æµå¾ÆÀÌµð·Î ¼îÆ® µÇ¼­ ¼øÀ§°¡ ¹Ù²î´Â ¹®Á¦ ¼öÁ¤( map -> vector ) 

#define		__PROP_0827					// ¾ÆÀÌÅÛ ÇÁ·ÎÆÛÆ¼ Àû¿ë ÆÄ¶ó¹ÌÅÍ È®Àå

//11th
//#define		__MA_VER11_04				// ±æµå Ã¢°í ·Î±× ±â´É world,database
//#define		__MA_VER11_05				// ÄÉ¸¯ÅÍ ºÀÀÎ °Å·¡ ±â´É world,database,neuz
//#define		__CSC_VER11_5				// ÅÂ½ºÅ©¹Ù È®Àå
//#define		__GUILD_COMBAT_1TO1			// ÀÏ´ëÀÏ ±æµå´ëÀü

#define		__EVENTLUA_COUPON			// ÄíÆù ÀÌº¥Æ®
#define		__LOG_PLAYERCOUNT_CHANNEL	// Ã¤³Îº° µ¿Á¢ ·Î±×

//	#define		__SYS_POCKET				// ÁÖ¸Ó´Ï
//	#define		__SYS_COLLECTING			//
//	#define		__SYS_IDENTIFY				// °¢¼º, Ãàº¹
//	#define		__SYS_PLAYER_DATA			// Ä³¸¯ÅÍ ÅëÇÕ Á¤º¸
#define		__RT_1025					// ¸Þ½ÅÀú
#define		__CONV_0906
#define		__INVALID_LOGIN_0320		// ÀúÀåÀÌ ¿Ï·á µÇÁö ¾ÊÀº »ç¿ëÀÚÀÇ Á¢¼Ó ¸·±â(º¹»ç ¹æÁö)
#define		__INVALID_LOGIN_0612		// º¸¿Ï
#define		__VENDOR_1106				// °³ÀÎ»óÁ¡ Á¦¸ñ Çã¿ë ¹®ÀÚ

#define		__JEFF_9_20		// ºñÇà ½Ã°£À» Ä§¹¬ ½Ã°£À¸·Î Àü¿ë
#define		__JEFF_FIX_0

#define	__REMOVE_PLAYER_0221		// Ä³¸¯ÅÍ »èÁ¦ ÆÐÅ¶ Á¶ÀÛ

#define		__SEND_ITEM_ULTIMATE	// ¾óÅÍ¸Ú ¿þÆùµµ ITEM_SEND_TBL¿¡¼­ Áö±Þ°¡´ÉÇÏ°Ô...

#if (_MSC_VER > 1200)
#define		__VS2003		// ÄÄÆÄÀÏ·¯º¯°æ.net
#endif

#define		__AUTO_NOTICE		// ÀÚµ¿ °øÁö

// 12Â÷
//	#define		__SECRET_ROOM
//	#define		__TAX
//	#define		__LORD
//	#define		__EXT_PIERCING				// ¹«±â ÇÇ¾î½Ì
//	#define		__MOD_TUTORIAL	// Æ©Åä¸®¾ó °³¼±

// 13Â÷
//	#define		__RAINBOW_RACE		// ·¹ÀÎº¸¿ì ·¹ÀÌ½º
//	#define		__HOUSING			// ÇÏ¿ìÂ¡ ½Ã½ºÅÛ

#define		__PET_1024
#define		__BUFF_1107	
//	#define		__HONORABLE_TITLE			// ´ÞÀÎ
//	#define		__COUPLE_1117
//	#define		__COUPLE_1202		// Ä¿ÇÃ º¸»ó
//	#define		__POST_1204		// ¿ìÆí »èÁ¦ ÃÖÀûÈ­

#define		__OCCUPATION_SHOPITEM	// Á¡·É±æµå Àü¿ë ±¸¸Å °¡´É ¾ÆÀÌÅÛ

#define		__POST_DUP_1209		// ¿ìÆí ·Îµå ½Ã ¹«°á¼º °Ë»ç

#define		__LAYER_1015	// ·¹ÀÌ¾î ÀúÀå	

#define		__FUNNY_COIN			// ÆÛ´Ï ÄÚÀÎ

#define		__REMOVEITEM_POCKET		// »èÁ¦ ¿¹¾à Å×ÀÌºí¿¡ ÈÞ´ë°¡¹æ Æ÷ÇÔ..

#define		__PERIN_BUY_BUG				// Æä³Ä ¹Ýº¹±¸¸Å ¹ö±× È®ÀÎ¿ë ÄÚµå

// 14Â÷
//	#define		__INSTANCE_DUNGEON			// 14Â÷ ÀÎ½ºÅÏ½º ´øÀü ±â¹Ý
//	#define		__PCBANG				// PC¹æ ÇýÅÃ

#define		__QUIZ					// ÄûÁî ÀÌº¥Æ® ½Ã½ºÅÛ

#define		__ERROR_LOG_TO_DB		// ¿¡·¯ ·Î±× ½Ã½ºÅÛ


// 15Â÷
//	#define		__USING_CONTINENT_DATA		// ´ë·ú °æ°èµ¥ÀÌÅÍ ¿ÜºÎ¿¡¼­ ±Ü¾î¿È! 

//	#define		__PETVIS					// 15Â÷ ºñ½ºÆê
//	#define		__GUILD_HOUSE				// 15Â÷ ±æµåÇÏ¿ì½º

//	#define		__HERO129_VER15				// 15Â÷ È÷¾î·Î ·¹º§È®Àå

//	#define		__IMPROVE_QUEST_INTERFACE	// 15Â÷ Äù½ºÆ® ½Ã½ºÅÛ
//	#define		__CAMPUS					// 15Â÷ »çÁ¦ ½Ã½ºÅÛ
//	#define		__2ND_PASSWORD_SYSTEM		// ·Î±×ÀÎ ½Ã 2Â÷ ºñ¹Ð¹øÈ£ ÀÔ·Â

#if	  defined(__INTERNALSERVER)	// ³»ºÎ »ç¹«½Ç Å×½ºÆ®¼­¹ö 
//	#define	__LANG_1013
//	#define	__RULE_0615

	#define		__SKILL_0205
	#define		__GUILDVOTE				// ±æµå ÅõÇ¥ 
	#define		__VERIFY_MEMPOOL

//	#define		__S_NEW_SKILL_2			// ½ºÅ³ °³¼± ÆÐÅ¶ Àü¼Û Neuz, World, Trans
	#define		__Y_MAX_GENERAL_LEVEL_8			// ¸¸·¦ 120À¸·Î Á¶Á¤... Neuz, World, Trans
//	#define		__INVALID_LOGIN_0320	// ÀúÀåÀÌ ¿Ï·á µÇÁö ¾ÊÀº »ç¿ëÀÚÀÇ Á¢¼Ó ¸·±â(º¹»ç ¹æÁö)
//	#define		__INVALID_LOGIN_0612	// º¸¿Ï

//	#define		__LEGEND				//	9Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans
//	#define		__ULTIMATE				// ¾óÅÍ¸Ú ¿þÆù

//	#define		__PET_0410				// 9, 10Â÷ Æê
//	#define		__AI_0509				// ¸ó½ºÅÍ ÀÎ°øÁö´É

//	#define		__LUASCRIPT				// ·ç¾Æ ½ºÅ©¸³Æ® »ç¿ë (World, Trans, Neuz)
//	#define		__EVENTLUA				// ÀÌº¥Æ® (·ç¾Æ ½ºÅ©¸³Æ® Àû¿ë) - World, Trans, Neuz
//	#define		__SKILL_0706			// ´ëÀÎ¿ë AddSkillProp ÄÃ·³ Ãß°¡ ¹× Àû¿ë

//	#define		__CONV_0906

//	#define		__SYS_POCKET			// ÁÖ¸Ó´Ï
//	#define		__SYS_COLLECTING	//

//	#define		__SYS_IDENTIFY			// °¢¼º, Ãàº¹
//	#define		__SYS_PLAYER_DATA		// Ä³¸¯ÅÍ ÅëÇÕ Á¤º¸
//	#define		__RT_1025				// ¸Þ½ÅÀú

//	#define		__VENDOR_1106			// °³ÀÎ»óÁ¡ Çã¿ë ¹®ÀÚ

	#define		__JEFF_11_2		// ¼ö½ÅÀÚ ¾ø´Â ¸ÞÀÏ ·Îµù ½Ã ¹Ý¼Û

	#define		__VTN_TIMELIMIT

	#define		 __GUILD_HOUSE_MIDDLE	// ±æµåÇÏ¿ì½º ÁßÇü



#elif defined(__TESTSERVER)		// ¿ÜºÎ À¯Àú Å×½ºÆ®¼­¹ö 

//	#define		__NOTIFYSTART0706		// ·±ÃÄ¿¡°Ô ½ÃÀÛ ¾Ë¸² ¹æ½ÄÀ» ÀÌº¥Æ®·Î  
	#define		__GUILDVOTE				// ±æµå ÅõÇ¥ 
	#define		__Y_MAX_GENERAL_LEVEL_8			// ¸¸·¦ 120À¸·Î Á¶Á¤... Neuz, World, Trans
//	#define		__PET_0410				// 9, 10Â÷ Æê
//	#define		__AI_0509				// ¸ó½ºÅÍ ÀÎ°øÁö´É
//	#define		__LEGEND				//	9Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans
//	#define		__ULTIMATE				// ¾óÅÍ¸Ú ¿þÆù
	
//	#define		__LUASCRIPT				// ·ç¾Æ ½ºÅ©¸³Æ® »ç¿ë (World, Trans, Neuz)
//	#undef	__VER
//	#define	__VER	11					// 11Â÷

//	#define		__SYS_POCKET			// ÁÖ¸Ó´Ï
//	#define		__SYS_COLLECTING	//
//	#define		__SYS_IDENTIFY			// °¢¼º, Ãàº¹
//	#define		__SYS_PLAYER_DATA		// Ä³¸¯ÅÍ ÅëÇÕ Á¤º¸
//	#define		__RT_1025				// ¸Þ½ÅÀú
//	#define		__CONV_0906
//	#define		__INVALID_LOGIN_0320	// ÀúÀåÀÌ ¿Ï·á µÇÁö ¾ÊÀº »ç¿ëÀÚÀÇ Á¢¼Ó ¸·±â(º¹»ç ¹æÁö)
//	#define		__INVALID_LOGIN_0612	// º¸¿Ï
//	#define		__VENDOR_1106			// °³ÀÎ»óÁ¡ Çã¿ë ¹®ÀÚ

	#define	__JEFF_11_2		// ¼ö½ÅÀÚ ¾ø´Â ¸ÞÀÏ ·Îµù ½Ã ¹Ý¼Û

	#define __GUILD_HOUSE_MIDDLE	// ±æµåÇÏ¿ì½º ÁßÇü


#elif defined(__MAINSERVER)		// ¿ÜºÎ º»¼· 

	#define		__IDC
//	#define		__TOOMANY_PENDINGLOG1115

#endif	// end - ¼­¹öÁ¾·ùº° define 

#endif