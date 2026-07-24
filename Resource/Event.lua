----------------------------------------------------------------------
---- 이벤트 관련 루아 함수 로딩 --------------------------------------
----------------------------------------------------------------------
dofile(".\\LuaFunc\\EventFunc.lua")

----------------------------------------------------------------------
-- 자동 공지 (각 서버군 TRANS Server 만 수정하면 돼요 ^^) ------------
----------------------------------------------------------------------
bNotice = true		-- 자동 공지 실행 여부(true or false)
Notice( "Tue 08:44", 5, 10 )	-- 자동공지시간, 공지간격(MIN), 공지 횟수
--{
	AddMessage( "Have Fun on Giants of War" )
	AddMessage( "Any problems or questions? Please ask a Gamemaster." )	
--}

----------------------------------------------------------------------
---- 초기화 ----------------------------------------------------------
----------------------------------------------------------------------

-- 시간대별 아이템 드롭 가중치
tHour = { 505, 409, 324, 280, 220, 203, 202, 212,
	  227, 261, 302, 349, 571, 701, 764, 803,
	  790, 789, 754, 849, 936, 940, 919, 720 }
----------------------------------------------------------------------


----------------------------------------------------------------------------------------------------------------
----  1. AddEvent( strDesc )					-- 이벤트 추가 및 설명 등록
----  2. SetTime( strStartTime, strEndTime )	-- 해당 이벤트의 시작 시간, 종료 시간 등록(여러개 설정 가능)
----											   ( 시간 형식 -- "2007-05-03 17:53" )
----  3. SetItem( ItemId, nMax, nNum, nLevel )	-- 이벤트용 드롭 아이템, 일일 최대량, 드롭 갯수(랜덤),
----   										 	   아이템을 드롭할 몬스터의 최소 레벨 - 여러개 가능
----  4. SetExpFactor( fFactor )				-- 경험지 증가 배수
----  5. SetItemDropRate( fFactor )				-- 아이템 드롭률 증가 배수
----  6. SetPieceItemDropRate( fFactor )		-- 몬스터가 가지고 있는 낱개 아이템의 드랍률 증가 배수
----  7. SetGoldDropFactor( fFactor )			-- 페냐 드롭 배수
----  8. SetAttackPower( nAttackPower )			-- 공격력 증가
----  9. SetDefensePower( nDefensePower )		-- 방어력 증가
---- 10. SetCouponEvent( SEC(n) )				-- 쿠폰 이벤트( 접속시간 - SEC(n) 또는 MIN(n) )
---- 11. SetLevelUpGift( nLevel, "all", ItemId, nNum, byFlag ) -- 레벨업 선물( nLevel달성시 아이템 지급, "all" 부분에 특정 계정 지정 가능(예. "__bu" - 버디, "__an" - 엔젤 )
---- 12. SetCheerExpFactor( fFactor )			-- 응원 경험치 설정
---- 13. SetSpawn( TYPE, strId, nNum )			-- 스폰이벤트 : Type - ITEM 또는 MONSTER, ID, 1일 스폰량 
---- 14. SetKeepConnectEvent( nTime, strItemId, nItemNum )	-- 누적 접속 아이템 지급 이벤트( 접속시간, 아이템 ID, 아이템 개수 )
---- 15. SetRainEvent( fExpFactor, strTitle )			-- 장마이벤트(경험치 증가 배수, 비올때 추력 제목) : 15차에 추가됨
---- 16. SetSnowEvent( fExpFactor, strTitle )			-- 강설이벤트(경험치 증가 배수, 눈올때 추력 제목)
---- *** 이벤트 추가 등록시 1번부터 반복하고 3~16번은 필요에 따라 생략가능하다.
----------------------------------------------------------------------------------------------------------------
--[[ SAMPLE
AddEvent( "EVENT TEST 01" )
--{
	SetTime( "2007-06-08 14:23", "2007-06-08 16:11" )
	SetTime( "2007-06-09 14:23", "2007-06-10 00:00" )
	
	SetItem( "II_SYS_SYS_EVE_HAPPYMONEY01", 30000, 5, 15 )
	SetItem( "II_SYS_SYS_EVE_PUMPKIN01", 2000, 3, 15 )
	SetExpFactor( 2 )
	SetItemDropRate( 2 )
	SetPieceItemDropRate( 2 )
	SetGoldDropFactor( 2 )
	SetAttackPower( 150 )
	SetDefensePower( 100 )
	SetCouponEvent( MIN(120) )
	SetLevelUpGift( 15, "__bu", "II_SYS_SYS_SCR_BX_PET_LAWOLF7", 1, 2 )
	SetCheerExpFactor( 1.3 )
	SetSpawn( ITEM, "II_SYS_SYS_EVE_HAPPYMONEY01", 10000 )
	SetSpawn( MONSTER, "MI_AIBATT1", 2000 )
	SetSpawn( MONSTER, "MI_AIBATT4", 2000 )
	SetKeepConnectEvent( MIN(60), "II_SYS_SYS_SCR_BXTREASURE01", 1 )
	SetRainEvent( 2, "비가오면 경험치가 2배~!" )
	SetSnowEvent( 2, "눈이오면 경험치가 2배~!" )
--}
--]] 
 
-------------------------------------------------------------------------
---- Begin Script -------------------------------------------------------
-------------------------------------------------------------------------
	AddEvent( "Welcome on GoW!" )
	SetTime( "2007-06-08 14:23", "2020-06-08 16:11" )
	AddEvent( "Storm Event is running!" )
	SetTime( "2007-06-08 14:23", "2020-06-08 16:11" )
	SetCheerExpFactor( 1.5 )
	
	SetLevelUpGift( 2, "all","II_CHR_S_CLO_CLO_SLAYER", 1, 2 , 0 )					---GoW Beginnder Cloak
	SetLevelUpGift( 3, "all","II_GEN_FOO_ICE_PINEAPPLECONE", 500, 2, 0 )			---PineappleCone
	SetLevelUpGift( 5, "all","II_SYS_SYS_SCR_BX_PET_AIBATT15", 1, 2, 0 )			---Baby Seru
	SetLevelUpGift( 7, "all","II_SYS_SYS_EVE_FLOWERPOT01EVENT", 2, 2, 0 ) 			---Pot of Love
	SetLevelUpGift( 10, "all","II_SYS_SYS_EVE_CHRISTMASCAKE01EVENT", 5, 2, 0 )		---Christmas Cake
	SetLevelUpGift( 15, "all","II_SYS_SYS_SCR_BAGBAG001EVENT", 2, 2, 0 ) 			---Inventory Bag
	SetLevelUpGift( 20, "all","II_RID_RID_BOR_RIDINGCLOUD", 1, 2, 0 )				---Flying Cloud
	SetLevelUpGift( 25, "all","II_SYS_SYS_EVE_CHOCOLATE08EVENT", 5, 2, 0 )			---Chocolate
	SetLevelUpGift( 30, "all","II_SYS_TICKET_CISLAND01", 1, 2, 0 )					---Coral Ticket
	SetLevelUpGift( 35, "all","II_SYS_SYS_EVE_FLOWERPOT05EVENT", 2, 2, 0) 		---Pot of Thanks
	SetLevelUpGift( 40, "all","II_SYS_SYS_EVE_VICTORYPRIDE01EVENT", 5, 2, 0 ) 		---Pride of Victory
	SetLevelUpGift( 45, "all","II_CHR_SYS_SCR_UPCUTSTONE", 2, 2, 0 )				---Upcut Stone
	SetLevelUpGift( 50, "all","II_CHR_SYS_SCR_SHOUTFULL001", 1, 2, 0 )				---Full Shout
	SetLevelUpGift( 59, "all","II_SYS_SYS_SCR_AMPES_LINK", 1, 2, 0 )				---Amplis
	SetLevelUpGift( 60, "all","II_SYS_TICKET_KEBARAS001", 1, 2, 0 )				---AzriaTicket
	SetLevelUpGift( 65, "all","II_SYS_SYS_EVE_CHOCOLATE08", 5, 2, 0 ) 				---Chocolate
	SetLevelUpGift( 70, "all","II_SYS_SYS_EVE_CHRISTMASCAKE01EVENT", 5, 2, 0 )		---Christmas Cake
	SetLevelUpGift( 80, "all","II_CHR_FOO_COO_REMANTISEVENT", 100, 2, 0 )			---Remantis Laccotte
	SetLevelUpGift( 90, "all","II_SYS_SYS_SCR_AMPES_LINK", 1, 2, 0 )				---Amplis
	SetLevelUpGift( 100, "all","II_SYS_SYS_EVE_CHOCOLATE08", 5, 2, 0 ) 			---Chocolate
	SetLevelUpGift( 110, "all","II_SYS_SYS_EVE_VICTORYPRIDE01EVENT", 5, 2, 0 )		---Pride of Victory
	SetLevelUpGift( 116, "all","II_CHR_FOO_COO_GRILLEDEEL_1", 5, 2, 0 )			---Grilled Eel
	SetLevelUpGift( 150, "all","II_SYS_REB_SCROLL", 3, 2, 0)						---RebirthScroll 3x
	
	
	SetLevelUpGift( 122, "all","II_CHIP_FARM", 1000, 0, 4)
	SetLevelUpGift( 123, "all","II_CHIP_FARM", 1000, 0, 5)
	SetLevelUpGift( 124, "all","II_CHIP_FARM", 1000, 0, 6)
	SetLevelUpGift( 125, "all","II_CHIP_FARM", 1000, 0, 7)
	SetLevelUpGift( 126, "all","II_CHIP_FARM", 2000, 0, 8)
	SetLevelUpGift( 127, "all","II_CHIP_FARM", 2000, 0, 9)
	SetLevelUpGift( 128, "all","II_CHIP_FARM", 2000, 0, 10)
	SetLevelUpGift( 129, "all","II_CHIP_FARM", 2000, 0, 11)
	SetLevelUpGift( 131, "all","II_CHIP_FARM", 2100, 0, 12)
	SetLevelUpGift( 132, "all","II_CHIP_FARM", 2200, 0, 13)
	SetLevelUpGift( 133, "all","II_CHIP_FARM", 2300, 0, 14)
	SetLevelUpGift( 134, "all","II_CHIP_FARM", 2400, 0, 15)
	SetLevelUpGift( 135, "all","II_CHIP_FARM", 2500, 0, 16)
	SetLevelUpGift( 136, "all","II_CHIP_FARM", 2600, 0, 17)
	SetLevelUpGift( 137, "all","II_CHIP_FARM", 2700, 0, 18)
	SetLevelUpGift( 138, "all","II_CHIP_FARM", 2800, 0, 19)
	SetLevelUpGift( 139, "all","II_SYS_SYS_GM_PETSCROLL", 1, 0, 20)
	SetLevelUpGift( 140, "all","II_CHIP_FARM", 3000, 0, 21)
	SetLevelUpGift( 141, "all","II_CHIP_FARM", 3500, 0, 22)
	SetLevelUpGift( 142, "all","II_CHIP_FARM", 4000, 0, 23)
	SetLevelUpGift( 143, "all","II_CHIP_FARM", 5500, 0, 24)
	SetLevelUpGift( 144, "all","II_CHIP_FARM", 6500, 0, 25)
	SetLevelUpGift( 145, "all","II_CHIP_FARM", 8000, 0, 26)
	SetLevelUpGift( 146, "all","II_CHIP_FARM", 10000, 0, 27)
	SetLevelUpGift( 147, "all","II_CHIP_FARM", 15000, 0, 28)
	SetLevelUpGift( 148, "all","II_CHIP_FARM", 20000, 0, 29)
	SetLevelUpGift( 149, "all","II_SYS_SYS_EVE_JEWCHIP", 500, 0, 30)
	

	

	----SetKeepConnectEvent( MIN(60), "II_SYS_SYS_EVE_FLY01", 1 )
	----SetKeepConnectEvent( MIN(120), "II_SYS_SYS_EVE_FOR01", 1 )
	----SetKeepConnectEvent( MIN(180), "II_SYS_SYS_EVE_FUN01", 1 )
	
--AddEvent( "EXP Weekend Event x1.5" )
	--SetTime( "2014-05-16 18:00", "2014-05-19 00:01" )
	--SetExpFactor( 1.5 )
--}
--]] 