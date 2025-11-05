/**************************************************************************//**
 * @file     core_cm4.h
 * @brief    CMSIS Cortex-M4 Core Peripheral Access Layer Header File
 * @version  V5.0.9
 * @date     08. May 2020
 ******************************************************************************/

#ifndef __CORE_CM4_H_GENERIC
#define __CORE_CM4_H_GENERIC

#include <stdint.h>

#ifdef __cplusplus
 extern "C" {
#endif

/* CMSIS CM4 definitions */
#define __CM4_CMSIS_VERSION_MAIN  (0x05U)                                      /*!< [31:16] CMSIS HAL main version */
#define __CM4_CMSIS_VERSION_SUB   (0x00U)                                      /*!< [15:0]  CMSIS HAL sub version */
#define __CM4_CMSIS_VERSION       ((__CM4_CMSIS_VERSION_MAIN << 16U) | \
                                    __CM4_CMSIS_VERSION_SUB           )        /*!< CMSIS HAL version number */

#define __CORTEX_M                (0x04U)                                      /*!< Cortex-M Core */

/** __FPU_USED indicates whether an FPU is used or not.
    This macro is set by the compiler.
*/
#if defined ( __CC_ARM )
  #if defined __TARGET_FPU_VFP
    #define __FPU_USED       1U
  #else
    #define __FPU_USED       0U
  #endif
#elif defined ( __ARMCC_VERSION ) && ( __ARMCC_VERSION >= 6010050 )
  #if defined __ARM_FP
    #define __FPU_USED       1U
  #else
    #define __FPU_USED       0U
  #endif
#elif defined ( __GNUC__ )
  #if defined (__VFP_FP__) && !defined(__SOFTFP__)
    #define __FPU_USED       1U
  #else
    #define __FPU_USED       0U
  #endif
#elif defined ( __ICCARM__ )
  #if defined __ARMVFP__
    #define __FPU_USED       1U
  #else
    #define __FPU_USED       0U
  #endif
#elif defined ( __TI_ARM__ )
  #if defined __TI_VFP_SUPPORT__
    #define __FPU_USED       1U
  #else
    #define __FPU_USED       0U
  #endif
#else
  #error Unknown compiler
#endif

/* Memory mapping of Cortex-M4 Hardware */
#define SCS_BASE            (0xE000E000UL)                            /*!< System Control Space Base Address */
#define ITM_BASE            (0xE0000000UL)                            /*!< ITM Base Address */

#define CoreDebug_BASE      (0xE000EDF0UL)                            /*!< Core Debug Base Address */
#define SysTick_BASE        (SCS_BASE +  0x0010UL)                    /*!< SysTick Base Address */
#define NVIC_BASE           (SCS_BASE +  0x0100UL)                    /*!< NVIC Base Address */
#define SCB_BASE            (SCS_BASE +  0x0D00UL)                    /*!< System Control Block Base Address */

#define SCB                 ((SCB_Type       *)     SCB_BASE      )   /*!< SCB configuration struct */
#define SysTick             ((SysTick_Type   *)     SysTick_BASE  )   /*!< SysTick configuration struct */
#define NVIC                ((NVIC_Type      *)     NVIC_BASE     )   /*!< NVIC configuration struct */

/* SCB Memory Map */
typedef struct
{
  volatile uint32_t CPUID;                  /*!< Offset: 0x000 (R/ )  CPUID Base Register */
  volatile uint32_t ICSR;                   /*!< Offset: 0x004 (R/W)  Interrupt Control and State Register */
  volatile uint32_t VTOR;                   /*!< Offset: 0x008 (R/W)  Vector Table Offset Register */
  volatile uint32_t AIRCR;                  /*!< Offset: 0x00C (R/W)  Application Interrupt and Reset Control Register */
  volatile uint32_t SCR;                    /*!< Offset: 0x010 (R/W)  System Control Register */
  volatile uint32_t CCR;                    /*!< Offset: 0x014 (R/W)  Configuration Control Register */
  volatile uint8_t  SHP[12U];               /*!< Offset: 0x018 (R/W)  System Handlers Priority Registers (4-7, 8-11, 12-15) */
  volatile uint32_t SHCSR;                  /*!< Offset: 0x024 (R/W)  System Handler Control and State Register */
  volatile uint32_t CFSR;                   /*!< Offset: 0x028 (R/W)  Configurable Fault Status Register */
  volatile uint32_t HFSR;                   /*!< Offset: 0x02C (R/W)  HardFault Status Register */
  volatile uint32_t DFSR;                   /*!< Offset: 0x030 (R/W)  Debug Fault Status Register */
  volatile uint32_t MMFAR;                  /*!< Offset: 0x034 (R/W)  MemManage Fault Address Register */
  volatile uint32_t BFAR;                   /*!< Offset: 0x038 (R/W)  BusFault Address Register */
  volatile uint32_t AFSR;                   /*!< Offset: 0x03C (R/W)  Auxiliary Fault Status Register */
  volatile uint32_t PFR[2U];                /*!< Offset: 0x040 (R/ )  Processor Feature Register */
  volatile uint32_t DFR;                    /*!< Offset: 0x048 (R/ )  Debug Feature Register */
  volatile uint32_t ADR;                    /*!< Offset: 0x04C (R/ )  Auxiliary Feature Register */
  volatile uint32_t MMFR[4U];               /*!< Offset: 0x050 (R/ )  Memory Model Feature Register */
  volatile uint32_t ISAR[5U];               /*!< Offset: 0x060 (R/ )  Instruction Set Attributes Register */
  volatile uint32_t CPACR;                  /*!< Offset: 0x088 (R/W)  Coprocessor Access Control Register */
} SCB_Type;

/* SysTick Memory Map */
typedef struct
{
  volatile uint32_t CTRL;                   /*!< Offset: 0x000 (R/W)  SysTick Control and Status Register */
  volatile uint32_t LOAD;                   /*!< Offset: 0x004 (R/W)  SysTick Reload Value Register */
  volatile uint32_t VAL;                    /*!< Offset: 0x008 (R/W)  SysTick Current Value Register */
  volatile uint32_t CALIB;                  /*!< Offset: 0x00C (R/ )  SysTick Calibration Register */
} SysTick_Type;

/* NVIC Memory Map */
typedef struct
{
  volatile uint32_t ISER[8U];               /*!< Offset: 0x000 (R/W)  Interrupt Set Enable Register */
        uint32_t RESERVED0[24U];
  volatile uint32_t ICER[8U];               /*!< Offset: 0x080 (R/W)  Interrupt Clear Enable Register */
        uint32_t RESERVED1[24U];
  volatile uint32_t ISPR[8U];               /*!< Offset: 0x100 (R/W)  Interrupt Set Pending Register */
        uint32_t RESERVED2[24U];
  volatile uint32_t ICPR[8U];               /*!< Offset: 0x180 (R/W)  Interrupt Clear Pending Register */
        uint32_t RESERVED3[24U];
  volatile uint32_t IABR[8U];               /*!< Offset: 0x200 (R/W)  Interrupt Active Bit Register */
        uint32_t RESERVED4[56U];
  volatile uint8_t  IP[240U];               /*!< Offset: 0x300 (R/W)  Interrupt Priority Register (8Bit wide) */
        uint32_t RESERVED5[644U];
  volatile uint32_t STIR;                   /*!< Offset: 0xE00 ( /W)  Software Trigger Interrupt Register */
} NVIC_Type;

/* Memory mapping defines for peripheral registers */
#define __IM  volatile const      /*! Defines 'read only' structure member permissions */
#define __OM  volatile            /*! Defines 'write only' structure member permissions */
#define __IOM volatile            /*! Defines 'read / write' structure member permissions */

/* Cache and branch predictor configuration */
#define __ICACHE_PRESENT         1U        /*!< Defines if ICache is present */
#define __DCACHE_PRESENT         1U        /*!< Defines if DCache is present */
#define __ITCM_PRESENT           1U        /*!< Defines if ITCM is present */
#define __DTCM_PRESENT           1U        /*!< Defines if DTCM is present */

/* FPU configuration */
#define __FPU_PRESENT            1U        /*!< Defines if FPU is present */

/* MPU configuration */
#define __MPU_PRESENT            1U        /*!< Defines if MPU is present */

/* Vendor-specific configuration */
#define __NVIC_PRIO_BITS          4U       /*!< Number of Bits used for Priority Levels */
#define __Vendor_SysTickConfig    0U       /*!< Set to 1 if different SysTick Config is used */

/* Core Register Access */
#define __get_IPSR()              (__arm_rsr("IPSR"))
#define __get_APSR()              (__arm_rsr("APSR"))
#define __get_xPSR()              (__arm_rsr("xPSR"))
#define __get_PSP()               (__arm_rsr("PSP"))
#define __get_MSP()               (__arm_rsr("MSP"))
#define __get_PRIMASK()           (__arm_rsr("PRIMASK"))
#define __get_BASEPRI()           (__arm_rsr("BASEPRI"))
#define __get_FAULTMASK()         (__arm_rsr("FAULTMASK"))
#define __get_CONTROL()           (__arm_rsr("CONTROL"))

#define __set_PSP(value)          (__arm_wsr("PSP", (value)))
#define __set_MSP(value)          (__arm_wsr("MSP", (value)))
#define __set_PRIMASK(value)      (__arm_wsr("PRIMASK", (value)))
#define __set_BASEPRI(value)      (__arm_wsr("BASEPRI", (value)))
#define __set_FAULTMASK(value)    (__arm_wsr("FAULTMASK", (value)))
#define __set_CONTROL(value)      (__arm_wsr("CONTROL", (value)))

/* Core Feature Access */
#define __DSB()                   __arm_dsb(0xF)
#define __DMB()                   __arm_dmb(0xF)
#define __ISB()                   __arm_isb(0xF)
#define __NOP()                   __arm_nop()
#define __WFI()                   __arm_wfi()
#define __WFE()                   __arm_wfe()
#define __SEV()                   __arm_sev()

/* CMSIS compiler specific functions */
#if defined ( __CC_ARM )
  #define __ASM            __asm                                      /*!< asm keyword for ARM Compiler */
  #define __INLINE         __inline                                   /*!< inline keyword for ARM Compiler */
  #define __STATIC_INLINE  static __inline
#elif defined ( __ARMCC_VERSION ) && ( __ARMCC_VERSION >= 6010050 )
  #define __ASM            __asm                                      /*!< asm keyword for ARM Compiler */
  #define __INLINE         __inline                                   /*!< inline keyword for ARM Compiler */
  #define __STATIC_INLINE  static __inline
#elif defined ( __GNUC__ )
  #define __ASM            __asm                                      /*!< asm keyword for GNU Compiler */
  #define __INLINE         inline                                     /*!< inline keyword for GNU Compiler */
  #define __STATIC_INLINE  static inline
#elif defined ( __ICCARM__ )
  #define __ASM            __asm                                      /*!< asm keyword for IAR Compiler */
  #define __INLINE         inline                                     /*!< inline keyword for IAR Compiler */
  #define __STATIC_INLINE  static inline
#elif defined ( __TI_ARM__ )
  #define __ASM            __asm                                      /*!< asm keyword for TI ARM Compiler */
  #define __INLINE         inline                                     /*!< inline keyword for TI ARM Compiler */
  #define __STATIC_INLINE  static inline
#else
  #error Unknown compiler
#endif

#ifdef __cplusplus
}
#endif

#endif /* __CORE_CM4_H_GENERIC */