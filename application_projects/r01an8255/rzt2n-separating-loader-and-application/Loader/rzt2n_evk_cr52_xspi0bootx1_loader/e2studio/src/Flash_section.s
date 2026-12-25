/* This file is used to include the application image into the loader project. */
/* The application images are found through the assembler include paths (-I)
 * of this loader project: <application project>/Debug for both layouts
 * (Application/<project>/e2studio and projects side by side in the workspace). */

.section .IMAGE_APP_FLASH_section, "ax", %progbits
.incbin "rzt2n_evk_cr52_xspi0bootx1_app.bin"

#if (1 == USE_CA55_CPU0)
.section .IMAGE_CA55_CPU0_FLASH_section, "ax", %progbits
.incbin "rzt2n_evk_ca55_xspi0bootx1_app.bin"
#endif
