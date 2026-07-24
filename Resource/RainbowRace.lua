--------------------------------------------------------------------------------
dofile( ".\\LuaFunc\\RainbowRaceFunc.lua" ) ------------------------------------
--------------------------------------------------------------------------------

SetTime( "Sat", "12:00", "20:00", "20:30", 1000000 )	-- Tag, Anmeldung, Anmeldung geschlossen, Countdown Anfang
Wait_Time	= MIN(30)			-- Countdown Meldung
Ready_Time	= MIN(10)			-- System Nachricht wann es beginnt
Progress_Time	= MIN(120)			-- L‰nge

--------------------------------------------------------------------------------
--Rainbow Race NPC's------------------------------------------------------------
--------------------------------------------------------------------------------
-- SetNPC( "strNPCId", "strCharKey", x, y, z ) 
-- SetNPC( "MI_NPC_SNOWGIRL", "MaFl_FlaMayor", 6963, 105, 3232 )
SetNPC( "MI_NPC_RAINBOWNPC01" ,  "MaFl_RainbowRed"    , 9460, 150, 4540 )
SetNPC( "MI_NPC_RAINBOWNPC02" ,  "MaFl_RainbowOrange" , 8314, 190, 1888 )
SetNPC( "MI_NPC_RAINBOWNPC03" ,  "MaFl_RainbowYellow" , 7197, 182, 4046 )
SetNPC( "MI_NPC_RAINBOWNPC04" ,  "MaFl_RainbowGreen"  , 6164, 152, 3787 )
SetNPC( "MI_NPC_RAINBOWNPC05" ,  "MaFl_RainbowBlue"   , 5610, 152, 3695 )
SetNPC( "MI_NPC_RAINBOWNPC06" ,  "MaFl_RainbowIndogo" , 2922, 152, 4708 )
SetNPC( "MI_NPC_RAINBOWNPC07" ,  "MaFl_RainbowViolet" , 3102, 183, 2787 )
--------------------------------------------------------------------------------
--Tag, Gewinn, Anzahl, Nichts, Prozentualer Gewinn der Einnahmen----------------
--------------------------------------------------------------------------------
-- SetPrize( "ø‰¿œ", "ItemId", nItemNum, byFlag, nPenyaRate ) 
-- SetPrize( "Sat", "NoItem", 0, 0,      50 );
SetPrize( "Sat", "NoItem", 0, 0,      50 );
SetPrize( "Sat", "NoItem", 0, 0,      24 );
SetPrize( "Sat", "NoItem", 0, 0,      12 );
SetPrize( "Sat", "NoItem", 0, 0,       6 );
SetPrize( "Sat", "NoItem", 0, 0,       3 );
SetPrize( "Sat", "NoItem", 0, 0,     1.5 );
SetPrize( "Sat", "NoItem", 0, 0,    0.75 );
SetPrize( "Sat", "NoItem", 0, 0,   0.375 );
SetPrize( "Sat", "NoItem", 0, 0,  0.1875 );
SetPrize( "Sat", "NoItem", 0, 0, 0.09375 );

--------------------------------------------------------------------------------
--Tag, Minigame, Gewinn, Anzahl, Nichts-----------------------------------------
--------------------------------------------------------------------------------
-- SetMiniGamePrize( "Sat", 1, "  ", 1, 2 );
-- SetMiniGamePrize( "Sat", 2, "  ", 1, 2 );
SetMiniGamePrize( "Sat", 4, "II_GEN_MAG_TRI_FIRESHOWER"  , 1, 2 );
SetMiniGamePrize( "Sat", 5, "II_SYS_SYS_SCR_BXRAINBOW01" , 1, 2 );
SetMiniGamePrize( "Sat", 6, "II_SYS_SYS_SCR_BXRAINBOW01" , 2, 2 );
SetMiniGamePrize( "Sat", 7, "II_SYS_SYS_SCR_BXRAINBOW01" , 4, 2 );

--------------------------------------------------------------------------------