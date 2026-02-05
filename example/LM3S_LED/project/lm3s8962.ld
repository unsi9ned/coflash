
MEMORY 
{ 
        FLASH (rx) : ORIGIN = 0x00000000, LENGTH = 0x40000
        SRAM (rwx) : ORIGIN = 0x20000000, LENGTH = 0x10000 
} 


/* Section Definitions */ 
SECTIONS 
{ 
        .text : 
        { 
                KEEP(*(.isr_vector .isr_vector.*)) 
                *(.text .text.*) 
                *(.rodata .rodata*) 
                _etext = .; 
        } > FLASH 

        .data : AT (_etext) 
        { 
                _data = .; 
                *(.data .data.*) 
                . = ALIGN(4); 
                _edata = . ;
        } > SRAM 

        /* .bss section which is used for uninitialized data */ 
        .bss (NOLOAD) : 
        { 
                _bss = . ; 
                *(.bss .bss.*) 
                *(COMMON) 
                . = ALIGN(4); 
                _ebss = . ; 
        } > SRAM 


        . = ALIGN(4); 
        _end = . ; 
} 