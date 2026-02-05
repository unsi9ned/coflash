/**
 *******************************************************************************
 * @file       FlashAlgoFncs.c
 * @version    V0.3
 * @date       2010.12.02
 * @brief      Flash  Algorithm For SAM3U with 128KB Flash Rom	
 *******************************************************************************
 * @copy
 *
 * INTERNAL FILE,DON'T PUBLIC.
 * 
 * <h2><center>&copy; COPYRIGHT 2009 CooCox </center></h2>
 *******************************************************************************
 */ 
 
#include <FlashAlgorithm.h>

typedef volatile unsigned char    vu8;
typedef          unsigned char     u8;
typedef volatile unsigned short   vu16;
typedef          unsigned short    u16;
typedef volatile unsigned long    vu32;
typedef          unsigned long     u32;

#define M8(adr)  (*((vu8  *) (adr)))
#define M16(adr) (*((vu16 *) (adr)))
#define M32(adr) (*((vu32 *) (adr)))

// Peripheral Memory Map
#define IWDG_BASE       0x40003000
#define FLASH_BASE      0x40022000

#define IWDG            ((IWDG_TypeDef *) IWDG_BASE)
#define FLASH           ((FLASH_TypeDef*) FLASH_BASE)

// Independent WATCHDOG
typedef struct {
  vu32 KR;
  vu32 PR;
  vu32 RLR;
  vu32 SR;
} IWDG_TypeDef;


// Flash Registers
typedef struct {
  vu32 ACR;                                     // offset  0x000 Flash access control register (FLASH_ACR)
  vu32 PDKEYR;                                  // offset  0x004 Flash power down key register (FLASH_PDKEYR)
  vu32 KEYR;                                  // offset  0x00C Flash program erase key register (FLASH_PEKEYR)
  vu32 OPTKEYR;                                 // offset  0x014 Flash option key register (FLASH_OPTKEYR)
  vu32 SR;                                      // offset  0x018 Flash status register (FLASH_SR)
  vu32 CR;	
  vu32 ECCR;
  vu32 RESERVED1;
  vu32 OPTR;
  vu32 PCROP1SR;
  vu32 PCROP1ER;
  vu32 WRP1AR;
  vu32 WRP1BR;
  vu32 RESERVED[4];
  vu32 PCROP2SR;
  vu32 PCROP2ER;
  vu32 WRP2AR;
  vu32 WRP2BR;                                   // offset  0x084 Flash write protection register (FLASH_WRPR2)
} FLASH_TypeDef;


// Flash Keys
#define FLASH_KEY1        0x45670123
#define FLASH_KEY2        0xCDEF89AB
#define FLASH_OPTKEY1       0x08192A3B
#define FLASH_OPTKEY2       0x4C5D6E7F

// Flash Control Register definitions
#define FLASH_PG                ((unsigned int)0x00000001)
#define FLASH_PER               ((unsigned int)0x00000002)
#define FLASH_MER1              ((unsigned int)0x00000004)
#define FLASH_BKER              ((unsigned int)0x00000800)
#define FLASH_MER2              ((unsigned int)0x00008000)
#define FLASH_OPTSTRT           ((unsigned int)0x00020000)
#define FLASH_OPTLOCK           ((unsigned int)0x40000000)
#define FLASH_STRT              ((unsigned int)0x00010000)
#define FLASH_LOCK              ((unsigned int)0x80000000)
#define FLASH_PNB_POS			((unsigned int)0x00000003)
#define FLASH_PNB_MSK 			((unsigned int)0x000007F8)

// Flash Option Control Register definitions
//#define FLASH_OPTLOCK           ((unsigned int)0x00000001)
//#define FLASH_OPTSTRT           ((unsigned int)0x00000002)


//#define FLASH_PSIZE_Byte        ((unsigned int)0x00000000)
//#define FLASH_PSIZE_HalfWord    ((unsigned int)0x00000100)
//#define FLASH_PSIZE_Word        ((unsigned int)0x00000200)
//#define FLASH_PSIZE_DoubleWord  ((unsigned int)0x00000300)

#define FLASH_ECCR_ECCC         ((unsigned int)0x40000000)
#define FLASH_ECCR_ECCD         ((unsigned int)0x80000000)
// Flash Status Register definitions
#define FLASH_EOP               ((unsigned int)0x00000001)
#define FLASH_OPERR             ((unsigned int)0x00000002)
#define FLASH_PROGERR           ((unsigned int)0x00000008)
#define FLASH_WRPERR            ((unsigned int)0x00000010)
#define FLASH_PGAERR            ((unsigned int)0x00000020)
#define FLASH_PGPERR            ((unsigned int)0x00000040)
#define FLASH_PGSERR            ((unsigned int)0x00000080)
#define FLASH_MISERR            ((unsigned int)0x00000100)
#define FLASH_FASTERR           ((unsigned int)0x00000200)
#define FLASH_RDERR             ((unsigned int)0x00004000)
#define FLASH_BSY               ((unsigned int)0x00010000)
#define FLASH_OPTVERR           ((unsigned int)0x00008000)         // Option validity error

#define FLASH_PGERR             (FLASH_OPERR|FLASH_PGSERR | FLASH_PGPERR | \
FLASH_PGAERR | FLASH_WRPERR |FLASH_PROGERR | FLASH_MISERR|FLASH_FASTERR| FLASH_RDERR|FLASH_OPTVERR)


/**
 *******************************************************************************
 * @brief      Get Sector Number 
 * @param[in]  addr     Sector Address
 * @param[out] None  
 * @retval     Sector Number		 
 *
 *******************************************************************************
 */
unsigned long GetSecNum (unsigned long addr) 
{
  unsigned long n;

  n = (addr >> 12) & 0x01FF;                            // only bits 12..19
  if (addr & 0x00100000)
    n |=0x00000010;

  return (n);                                            // Sector Number
}

/**
 *******************************************************************************
 * @brief      Initialize before Flash Programming/Erase Functions 
 * @param[in]  baseAddr     Flash device base address.
 * @param[in]  clk     			Flash program clock.
 * @param[in]  operateFuc   Init for what operation
 														(FLASH_OPT_ERASECHIP/FLASH_OPT_ERASESECTORS/FLASH_OPT_PROGRAMPAGE/
 														 FLASH_OPT_VERIFY/ FLASH_OPT_BLANKCHECK).
 * @param[out] None  
 * @retval     0   					All is OK.
 * @retval     others       Some error occurs.		 
 *
 * @par Description
 * @details    This function is called before flash programming/erase. 
 * @note 
 *******************************************************************************
 */
int FlashInit (unsigned long baseAddr,unsigned long clk, unsigned long operateFuc)
{
   if((FLASH->CR & FLASH_LOCK) != 0) 
  {
  	FLASH->KEYR = FLASH_KEY1;                           // Unlock Flash
  	FLASH->KEYR = FLASH_KEY2;
  }
  
  FLASH->ACR  = 0x00000000;                             // Zero Wait State, no Cache, no Prefetch
  FLASH->SR  |= FLASH_PGERR;                            // Reset Error Flags
//  FLASH->ECCR  |= FLASH_ECCR_ECCC;
//
//  if(FLASH_OPTVERR & (FLASH_ECCR_ECCC|FLASH_ECCR_ECCD))
//  {
//	  FLASH->ECCR |=FLASH_OPTVERR & (FLASH_ECCR_ECCC|FLASH_ECCR_ECCD);
//  }
//  if(FLASH_OPTVERR & ~(FLASH_ECCR_ECCC|FLASH_ECCR_ECCD))
//  {
//  	  FLASH->ECCR =FLASH_OPTVERR & ~(FLASH_ECCR_ECCC|FLASH_ECCR_ECCD);
//  }
  if ((FLASH->OPTR & 0x00010000) == 0x00)                    // Test if IWDG is running (IWDG in HW mode)
  {
    // Set IWDG time out to ~32.768 second
    IWDG->KR  = 0x5555;                                 // Enable write access to IWDG_PR and IWDG_RLR
    IWDG->PR  = 0x06;                                   // Set prescaler to 256
    IWDG->RLR = 4095;                                   // Set reload value to 4095
  }
  
  return (0);
}


/**
 *******************************************************************************
 * @brief      Un-Init after Flash Programming/Erase Functions  
 * @param[in]  operateFuc   Init for what operation
 														(FLASH_OPT_ERASECHIP/FLASH_OPT_ERASESECTORS/FLASH_OPT_PROGRAMPAGE/
 														 FLASH_OPT_VERIFY/FLASH_OPT_BLANKCHECK).
 * @param[out] None  
 * @retval     0   					All is OK.
 * @retval     others       Some error occurs.		 
 *
 * @par Description
 * @details    This function is called after flash programming/erase. 
 * @note 
 *******************************************************************************
 */
int FlashUnInit(unsigned long operateFuc)
{
  FLASH->CR |=  FLASH_LOCK;                             // Lock Flash
  
  return (0);
}


/**
 *******************************************************************************
 * @brief      Erase the full chip.  
 * @param[in]  None.
 * @param[out] None  
 * @retval     0   					All is OK.
 * @retval     others       Some error occurs.		 
 *
 * @par Description
 * @details     
 * @note 
 *******************************************************************************
 */
int FlashEraseChip (void)
{
  FLASH->CR |=  FLASH_MER1; 
//#ifdef  STM32L4xx_1024
  FLASH->CR |=  FLASH_MER2;                             // Mass Erase Enabled (sectors 12..23)
//#endif
  FLASH->CR |=  FLASH_STRT;                             // Start Erase
  
  while (FLASH->SR & FLASH_BSY) {
    IWDG->KR = 0xAAAA;                                // Reload IWDG
  }
  
  FLASH->CR &= ~FLASH_MER1;                              // Mass Erase Disabled
//#ifdef STM32L4xx_1024
  FLASH->CR &= ~FLASH_MER2;                             // Mass Erase Disabled
//#endif
  return (0);
}


/**
 *******************************************************************************
 * @brief      Erase the select Sector. 
 * @param[in]  sectorAddr   Sector's start address.
 * @param[out] None  
 * @retval     0   					All is OK.
 * @retval     others       Some error occurs.		 
 *
 * @par Description
 * @details     
 * @note 
 *******************************************************************************
 */
int FlashEraseSector (unsigned long sectorAddr)
{
  unsigned long n;

  n = GetSecNum(sectorAddr); 
  FLASH->SR |= FLASH_PGERR;                             // Reset Error Flags
  FLASH->CR  =  FLASH_PER ;                              // Page Erase Enabled 
  FLASH->CR |=  ((n << FLASH_PNB_POS) & FLASH_PNB_MSK); // Sector Number
  FLASH->CR |=  FLASH_STRT;                             // Start Erase
  
  while (FLASH->SR & FLASH_BSY) 
  {
    IWDG->KR = 0xAAAA;                                  // Reload IWDG
  }

  FLASH->CR &= ~FLASH_PER;                              // Page Erase Disabled 
  
  if (FLASH->SR & FLASH_PGERR)                          // Check for Error
  {                        
    FLASH->SR |= FLASH_PGERR;                           // Reset Error Flags
    return (1);                                         // Failed
  }
  return (0);                 
}



/**
 *******************************************************************************
 * @brief      Proram a page. 
 * @param[in]  pageAddr     Page's start address.
 * @param[in]  size			    Page size
 * @param[in]  buf   			  Source buf point.
 * @param[out] None  
 * @retval     0   					All is OK.
 * @retval     others       Some error occurs.		 
 *
 * @par Description
 * @details     
 * @note 
 *******************************************************************************
 */ 
int FlashProgramPage (unsigned long pageAddr, unsigned long size, unsigned char *buf)
{
   size = (size + 3) & ~3;                               // Adjust size for Words
  
  FLASH->SR |= FLASH_PGERR;                             // Reset Error Flags
  //FLASH->CR  =  0xC0000000;                                      // reset CR

  while (size) 
  {
    FLASH->CR |= FLASH_PG;                           // Programming Enabled;                    

    M32(pageAddr) = *((u32 *)buf);                      // Program Double Word
	M32(pageAddr+4) = *((u32 *)(buf+4)); 
    while (!(FLASH->SR & FLASH_BSY));

    FLASH->CR &= ~FLASH_PG;                             // Programming Disabled

    if (FLASH->SR & FLASH_PGERR)                        // Check for Error
    {                      
      FLASH->SR |= FLASH_PGERR;                         // Reset Error Flags
      return (1);                                       // Failed
    }

    pageAddr += 8;                                      // Go to next Double Word
    buf      += 8;
    size     -= 8;
  }
  return (0);
}


/**
 *******************************************************************************
 * @brief      Page Verify Function. 
 * @param[in]  verifyAddr   Verify Start Address(Usually page start address).
 * @param[in]  size			    Verify size
 * @param[in]  buf   			  Source buf point.
 * @param[out] None  
 * @retval     0   					Verify pass.
 * @retval     others       Some error occurs or verify failed..		 
 *
 * @par Description
 * @details   Optional function. When this function is absence, 
 *            the link will read flash memory directly to do verify.  
 * @note 
 *******************************************************************************
 */ 
//int FlashVerify(unsigned long verifyAddr,unsigned long size,unsigned char *buf)
//{
//  // TODO: your code for the page verify
//  return (0);
//}


/**
 *******************************************************************************
 * @brief      Page Blank Check Function. 
 * @param[in]  checkAddr    Check Start Address(Usually page start address).
 * @param[in]  size			    Check size
 * @param[out] None  
 * @retval     0   					Check pass.
 * @retval     others       Some error occurs or check failed.		 
 *
 * @par Description
 * @details   Optional function. When this function is absence, 
 *            the link will read flash memory directly to do verify.  
 * @note      Sector can be significant.We check the page rather than the sector,
 *            having regard to the actual size of the ram.
 *******************************************************************************
 */ 
//int FlashBlankCheck (unsigned long checkAddr,unsigned long size)
//{
//  // TODO: your code for the page check
//  return (0);
//}
