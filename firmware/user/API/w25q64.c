#include "w25q64.h"
#include "spi.h"
#include "stdio.h"

//读ID：命令0x90
//W25Q64的中文手册  10.2.25编程
void W25_ReadID_0x90(void)
{
	uint8_t Buff[2]={0};
	GPIO_ResetBits(GPIOB,GPIO_Pin_12);
	
	SPI_Send_Rec_Byte(0x90);
	
	SPI_Send_Rec_Byte(0x00);
	SPI_Send_Rec_Byte(0x00);
	SPI_Send_Rec_Byte(0x01);	
	
	Buff[0]=SPI_Send_Rec_Byte(0xFF);
	Buff[1]=SPI_Send_Rec_Byte(0xFF);	

	GPIO_SetBits(GPIOB,GPIO_Pin_12);	
	printf("W25Q64的0x90返回的结果=%x,%x\r\n",Buff[0],Buff[1]);
}

//读ID：命令0x9F
//W25Q64的英文手册  11.2.28编程
void W25_ReadID_0x9F(void)
{
	uint8_t Buff[3]={0};	
	GPIO_ResetBits(GPIOB,GPIO_Pin_12);
	
	SPI_Send_Rec_Byte(0x9F);  
	Buff[0]=SPI_Send_Rec_Byte(0xFF);
	Buff[1]=SPI_Send_Rec_Byte(0xFF);
	Buff[2]=SPI_Send_Rec_Byte(0xFF);

	GPIO_SetBits(GPIOB,GPIO_Pin_12);	
	printf("W25Q64的0x9F返回的结果=%x,%x,%x\r\n",Buff[0],Buff[1],Buff[2]);
}

//读状态寄存器:命令0x05
//W25Q64的中文手册  10.2.6编程
/**
  * @brief  Polls the status of the Write In Progress (WIP) flag in the FLASH's
  *         status register and loop until write opertaion has completed.
  * @param  None
  * @retval None
  */
void sFLASH_WaitForWriteEnd(void)
{
  uint8_t flashstatus = 0;

  /*!< Select the FLASH: Chip Select low */
  sFLASH_CS_LOW();

  /*!< Send "Read Status Register" instruction */
  sFLASH_SendByte(sFLASH_CMD_RDSR);

  /*!< Loop as long as the memory is busy with a write cycle */
  do
  {
    /*!< Send a dummy byte to generate the clock needed by the FLASH
    and put the value of the status register in FLASH_Status variable */
    flashstatus = sFLASH_SendByte(sFLASH_DUMMY_BYTE);

  }
  while ((flashstatus & sFLASH_WIP_FLAG) == SET); /* Write in progress */

  /*!< Deselect the FLASH: Chip Select high */
  sFLASH_CS_HIGH();
}

//写使能:命令0x06
//W25Q64的英文手册  11.2.4编程
/**
  * @brief  Enables the write access to the FLASH.
  * @param  None
  * @retval None
  */
void sFLASH_WriteEnable(void)
{
  /*!< Select the FLASH: Chip Select low */
  sFLASH_CS_LOW();

  /*!< Send "Write Enable" instruction */
  sFLASH_SendByte(sFLASH_CMD_WREN);

  /*!< Deselect the FLASH: Chip Select high */
  sFLASH_CS_HIGH();
}


//扇区擦除:命令0x20
//W25Q64的中文手册  10.2.16编程
/**
  * @brief  Erases the specified FLASH sector.
  * @param  SectorAddr: address of the sector to erase.
  * @retval None
  */
void sFLASH_EraseSector(uint32_t SectorAddr)
{
  /*!< Send write enable instruction */
  sFLASH_WriteEnable();

  /*!< Sector Erase */
  /*!< Select the FLASH: Chip Select low */
  sFLASH_CS_LOW();
  /*!< Send Sector Erase instruction */
  sFLASH_SendByte(sFLASH_CMD_SE);
  /*!< Send SectorAddr high nibble address byte */
  sFLASH_SendByte((SectorAddr & 0xFF0000) >> 16);   //24位地址的高8位
  /*!< Send SectorAddr medium nibble address byte */
  sFLASH_SendByte((SectorAddr & 0xFF00) >> 8);     //24位地址的中间8位
  /*!< Send SectorAddr low nibble address byte */ 
  sFLASH_SendByte(SectorAddr & 0xFF);               //24位地址的低8位
  /*!< Deselect the FLASH: Chip Select high */
  sFLASH_CS_HIGH();

  /*!< Wait the end of Flash writing */
  sFLASH_WaitForWriteEnd();
}

//页编程:命令0x02
//W25Q64的中文手册  10.2.14编程
/*
参数1   待写入数据的地址
参数2   待写入到W25Q64中的地址
参数3   待写入的数据长度
*/
/**
  * @brief  Writes more than one byte to the FLASH with a single WRITE cycle 
  *         (Page WRITE sequence).
  * @note   The number of byte can't exceed the FLASH page size.
  * @param  pBuffer: pointer to the buffer  containing the data to be written
  *         to the FLASH.
  * @param  WriteAddr: FLASH's internal address to write to.
  * @param  NumByteToWrite: number of bytes to write to the FLASH, must be equal
  *         or less than "sFLASH_PAGESIZE" value.
  * @retval None
  */
void sFLASH_WritePage(uint8_t* pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
{
  /*!< Enable the write access to the FLASH */
  sFLASH_WriteEnable();

  /*!< Select the FLASH: Chip Select low */
  sFLASH_CS_LOW();
  /*!< Send "Write to Memory " instruction */
  sFLASH_SendByte(sFLASH_CMD_WRITE);
  /*!< Send WriteAddr high nibble address byte to write to */
  sFLASH_SendByte((WriteAddr & 0xFF0000) >> 16);
  /*!< Send WriteAddr medium nibble address byte to write to */
  sFLASH_SendByte((WriteAddr & 0xFF00) >> 8);
  /*!< Send WriteAddr low nibble address byte to write to */
  sFLASH_SendByte(WriteAddr & 0xFF);

  /*!< while there is data to be written on the FLASH */
  while (NumByteToWrite--)
  {
    /*!< Send the current byte */
    sFLASH_SendByte(*pBuffer);
    /*!< Point on the next byte to be written */
    pBuffer++;
  }

  /*!< Deselect the FLASH: Chip Select high */
  sFLASH_CS_HIGH();

  /*!< Wait the end of Flash writing */
  sFLASH_WaitForWriteEnd();
}

//任意长度写,底层调用页编程
/*
参数1   待写入数据的地址
参数2   待写入到W25Q64中的地址
参数3   待写入的数据长度
*/
/**
  * @brief  向FLASH写入数据块。该函数通过分页写入方式，减少写入周期。
  * @param  pBuffer: 指向要写入数据的缓冲区指针
  * @param  WriteAddr: FLASH内部写入地址（起始地址）
  * @param  NumByteToWrite: 要写入的字节数
  * @retval 无
  */
void sFLASH_WriteBuffer(uint8_t* pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
{
	uint8_t NumOfPage = 0;    /* 需要写入的完整页数量（每页256字节） */
	uint8_t NumOfSingle = 0;  /* 不够一页的零头字节数（0~255） */
	uint8_t Addr = 0;         /* 起始地址在当前页内的偏移位置（0~255） */
	uint8_t count = 0;        /* 从起始地址到当前页末尾的剩余字节数 */
	uint8_t temp = 0;         /* 临时变量，用于存储跨页时的第二段数据长度 */

  /* 计算起始地址在当前页内的偏移位置（0~255） */
  Addr = WriteAddr % sFLASH_SPI_PAGESIZE;
  /* 计算从当前地址到页尾还剩多少字节空间 */
  count = sFLASH_SPI_PAGESIZE - Addr;
  /* 计算总共需要写多少整页（每页256字节） */
  NumOfPage =  NumByteToWrite / sFLASH_SPI_PAGESIZE;
  /* 计算不够一页的零头字节数 */
  NumOfSingle = NumByteToWrite % sFLASH_SPI_PAGESIZE;

  /* ========== 情况1：起始地址正好是页的起始位置（地址对256取余为0） ========== */
  if (Addr == 0) /* 地址正好在页开头 */
  {
    if (NumOfPage == 0) /* 子情况1.1：要写入的数据不足一页（<256字节） */
    {
      /* 直接一次性写入即可，因为从页头开始写，不会超出一页的范围 */
      sFLASH_WritePage(pBuffer, WriteAddr, NumByteToWrite);
    }
    else /* 子情况1.2：要写入的数据至少一页或更多（>=256字节） */
    {
      /* 先循环写入所有完整的页 */
      while (NumOfPage--)
      {
        /* 每次写入一整页（256字节） */
        sFLASH_WritePage(pBuffer, WriteAddr, sFLASH_SPI_PAGESIZE);
        /* 地址后移一页 */
        WriteAddr +=  sFLASH_SPI_PAGESIZE;
        /* 缓冲区指针后移一页 */
        pBuffer += sFLASH_SPI_PAGESIZE;
      }

      /* 最后把剩下的不足一页的数据写完（可能为0字节） */
      sFLASH_WritePage(pBuffer, WriteAddr, NumOfSingle);
    }
  }
  /* ========== 情况2：起始地址不在页开头（地址对256取余不为0） ========== */
  else /* 地址在页中间某位置 */
  {
    if (NumOfPage == 0) /* 子情况2.1：要写入的数据不足一页（<256字节） */
    {
      /* 判断数据是否会跨页：起始地址偏移 + 数据长度 > 一页大小 */
      if (NumOfSingle > count) /* 数据会跨页！ */
      {
        /* 计算跨页后，第二页需要写入的字节数 */
        temp = NumOfSingle - count;

        /* 第一步：先写当前页的剩余部分（从起始地址写到页尾） */
        sFLASH_WritePage(pBuffer, WriteAddr, count);
        /* 地址移到下一页开头 */
        WriteAddr +=  count;
        /* 缓冲区指针移到剩余数据位置 */
        pBuffer += count;

        /* 第二步：再写下一页的开头部分（跨页的数据） */
        sFLASH_WritePage(pBuffer, WriteAddr, temp);
      }
      else /* 数据不跨页，在当前页内就能写完 */
      {
        /* 直接一次性写入即可 */
        sFLASH_WritePage(pBuffer, WriteAddr, NumByteToWrite);
      }
    }
    else /* 子情况2.2：要写入的数据至少一页或更多（>=256字节），且起始地址在页中间 */
    {
      /* 先处理第一页不完整的部分：从起始地址写到第一页页尾 */
      /* 注意：这里把第一页不完整的部分从总长度中减掉 */
      NumByteToWrite -= count;
      /* 重新计算剩余数据有多少整页 */
      NumOfPage =  NumByteToWrite / sFLASH_SPI_PAGESIZE;
      /* 重新计算剩余数据有多少零头字节 */
      NumOfSingle = NumByteToWrite % sFLASH_SPI_PAGESIZE;

      /* 第一步：写入第一页的剩余部分（从起始地址到页尾） */
      sFLASH_WritePage(pBuffer, WriteAddr, count);
      /* 地址移到下一页开头 */
      WriteAddr +=  count;
      /* 缓冲区指针移到剩余数据位置 */
      pBuffer += count;

      /* 第二步：循环写入所有完整的页 */
      while (NumOfPage--)
      {
        /* 每次写入一整页（256字节） */
        sFLASH_WritePage(pBuffer, WriteAddr, sFLASH_SPI_PAGESIZE);
        /* 地址后移一页 */
        WriteAddr +=  sFLASH_SPI_PAGESIZE;
        /* 缓冲区指针后移一页 */
        pBuffer += sFLASH_SPI_PAGESIZE;
      }

      /* 第三步：最后把剩下不足一页的数据写完（可能为0字节） */
      if (NumOfSingle != 0)
      {
        sFLASH_WritePage(pBuffer, WriteAddr, NumOfSingle);
      }
    }
  }
}
//读数据:命令0x03
//W25Q64的中文手册  10.2.8编程
/*
参数1   存放读取数据的地址
参数2   待读取的W25Q64中的地址
参数3   待读取的数据长度
*/
/**
  * @brief  Reads a block of data from the FLASH.
  * @param  pBuffer: pointer to the buffer that receives the data read from the FLASH.
  * @param  ReadAddr: FLASH's internal address to read from.
  * @param  NumByteToRead: number of bytes to read from the FLASH.
  * @retval None
  */
void sFLASH_ReadBuffer(uint8_t* pBuffer, uint32_t ReadAddr, uint16_t NumByteToRead)
{
  /*!< Select the FLASH: Chip Select low */
  sFLASH_CS_LOW();

  /*!< Send "Read from Memory " instruction */
  sFLASH_SendByte(sFLASH_CMD_READ);

  /*!< Send ReadAddr high nibble address byte to read from */
  sFLASH_SendByte((ReadAddr & 0xFF0000) >> 16);
  /*!< Send ReadAddr medium nibble address byte to read from */
  sFLASH_SendByte((ReadAddr& 0xFF00) >> 8);
  /*!< Send ReadAddr low nibble address byte to read from */
  sFLASH_SendByte(ReadAddr & 0xFF);

  while (NumByteToRead--) /*!< while there is data to be read */
  {
    /*!< Read a byte from the FLASH */
    *pBuffer = sFLASH_SendByte(sFLASH_DUMMY_BYTE);
    /*!< Point to the next location where the byte read will be saved */
    pBuffer++;
  }

  /*!< Deselect the FLASH: Chip Select high */
  sFLASH_CS_HIGH();
}

