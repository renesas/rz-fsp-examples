#include "loader_table.h"

#if defined(__ICCARM__)
 #pragma section="APPLICATION_PRG_RBLOCK"
 #pragma section="APPLICATION_PRG_WBLOCK"

 #define application_prg_flash_addr (__section_begin("APPLICATION_PRG_RBLOCK"))
 #define application_prg_start_addr (__section_begin("APPLICATION_PRG_WBLOCK"))
 #define application_prg_size       (__section_size("APPLICATION_PRG_RBLOCK"))

 #if (1 == USE_CA55_CPU0)
  #pragma section="CA55_CPU0_PRG_RBLOCK"
  #pragma section="CA55_CPU0_PRG_WBLOCK"

  #define ca55_cpu0_prg_flash_addr (__section_begin("CA55_CPU0_PRG_RBLOCK"))
  #define ca55_cpu0_prg_start_addr (__section_begin("CA55_CPU0_PRG_WBLOCK"))
  #define ca55_cpu0_prg_size       (__section_size("CA55_CPU0_PRG_RBLOCK"))
 #endif

#elif defined(__GNUC__)
extern uint32_t IMAGE_APP_RAM_start;
extern uint32_t IMAGE_APP_FLASH_section_start;
extern uint32_t IMAGE_APP_FLASH_section_size;

 #define application_prg_flash_addr (&IMAGE_APP_FLASH_section_start)
 #define application_prg_start_addr (&IMAGE_APP_RAM_start)
 #define application_prg_size       (&IMAGE_APP_FLASH_section_size)

 #if (1 == USE_CA55_CPU0)
 extern uint32_t IMAGE_CA55_CPU0_RAM_start;
 extern uint32_t IMAGE_CA55_CPU0_FLASH_section_start;
 extern uint32_t IMAGE_CA55_CPU0_FLASH_section_size;

  #define ca55_cpu0_prg_flash_addr (&IMAGE_CA55_CPU0_FLASH_section_start)
  #define ca55_cpu0_prg_start_addr (&IMAGE_CA55_CPU0_RAM_start)
  #define ca55_cpu0_prg_size       (&IMAGE_CA55_CPU0_FLASH_section_size)
 #endif
#endif
/*
 * table = { Src, Dst, Size, Enable flag(enable:1 disable:0) }
 * table0: Load Application program to System SRAM from flash memory
 * table1: Disable table (If using CA55_CPU0, load ca55_cpu0 program to System SRAM from flash memory)
 * table2: Disable table
 * table3: Disable table
 */
const loader_table table[TABLE_ENTRY_NUM] BSP_PLACE_IN_SECTION("CPU0_LOADER_TABLE") =
{
  { (uintptr_t *)application_prg_flash_addr, (uintptr_t *)application_prg_start_addr, (uintptr_t)application_prg_size, (uint32_t)TABLE_ENABLE },
#if (1 == USE_CA55_CPU0)
  { (uintptr_t *)ca55_cpu0_prg_flash_addr, (uintptr_t *)ca55_cpu0_prg_start_addr, (uintptr_t)ca55_cpu0_prg_size, (uint32_t)TABLE_ENABLE },
#else
  { (uintptr_t *)TABLE_INVALID_VALUE, (uintptr_t *)TABLE_INVALID_VALUE, (uintptr_t)TABLE_INVALID_VALUE, (uint32_t)TABLE_DISABLE },
#endif
  { (uintptr_t *)TABLE_INVALID_VALUE, (uintptr_t *)TABLE_INVALID_VALUE, (uintptr_t)TABLE_INVALID_VALUE, (uint32_t)TABLE_DISABLE },
  { (uintptr_t *)TABLE_INVALID_VALUE, (uintptr_t *)TABLE_INVALID_VALUE, (uintptr_t)TABLE_INVALID_VALUE, (uint32_t)TABLE_DISABLE }
};
