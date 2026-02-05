
/* Memory Spaces Definitions */
MEMORY
{
    sram0  (W!RX) : ORIGIN = 0x20000100, LENGTH = 0x00007F00 /* Sram0, 32K */
    sram1  (W!RX) : ORIGIN = 0x20080000, LENGTH = 0x00004000 /* Sram1, 16K */
    flash0 (W!RX) : ORIGIN = 0x00080000, LENGTH = 0x00020000 /* Flash0, 128K */
    flash1 (W!RX) : ORIGIN = 0x00100000, LENGTH = 0x00020000 /* Flash1, 128K */
}

_estack = 0x20002000;

/* Section Definitions */ 
SECTIONS 
{ 
        .text : 
        { 
                KEEP(*(.isr_vector .isr_vector.*)) 
                *(.text .text.*) 
                *(.rodata .rodata*) 
                _etext = .;
                _sidata = .;  
        } > flash0 

        .data : AT (_etext) 
        { 
                _sdata = .; 
                *(.data .data.*) 
                . = ALIGN(4); 
                _edata = . ;
        } > sram0 

        /* .bss section which is used for uninitialized data */ 
        .bss (NOLOAD) : 
        { 
                _sbss = . ; 
                *(.bss .bss.*) 
                *(COMMON) 
                . = ALIGN(4); 
                _ebss = . ; 
        } > sram0 


        . = ALIGN(4); 
        _end = . ; 
} 