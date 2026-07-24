USE [CHARACTER_01_DBF]
GO

/****** Object:  Table [dbo].[LOTTERY_TBL]    Script Date: 06/03/2014 17:08:32 ******/
SET ANSI_NULLS ON
GO

SET QUOTED_IDENTIFIER ON
GO

SET ANSI_PADDING ON
GO

CREATE TABLE [dbo].[LOTTERY_TBL](
	[m_idPlayer] [char](7) NOT NULL,
	[serverindex] [char](2) NOT NULL,
	[m_tmNextRoulette] [bigint] NOT NULL
) ON [PRIMARY]

GO

SET ANSI_PADDING OFF
GO


